// Copyright (c) 2024, The Endstone Project. (https://endstone.dev) All Rights Reserved.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//     http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
#include "endstone/core/network/stun_client.h"

#include <algorithm>
#include <array>
#include <bit>
#include <charconv>
#include <cstdint>
#include <cstring>
#include <future>
#include <memory>
#include <random>
#include <string_view>
#include <system_error>
#include <thread>
#include <utility>

#include <asio/as_tuple.hpp>
#include <asio/buffer.hpp>
#include <asio/co_spawn.hpp>
#include <asio/detached.hpp>
#include <asio/error.hpp>
#include <asio/io_context.hpp>
#include <asio/ip/address_v4.hpp>
#include <asio/ip/udp.hpp>
#include <asio/steady_timer.hpp>
#include <asio/this_coro.hpp>
#include <asio/use_awaitable.hpp>

namespace endstone::core {

namespace {

using asio::ip::udp;

constexpr std::string_view StunScheme = "stun:";
constexpr std::uint16_t DefaultStunPort = 3478;
constexpr std::uint16_t BindingRequest = 0x0001;
constexpr std::uint16_t BindingSuccessResponse = 0x0101;
constexpr std::uint16_t MappedAddress = 0x0001;
constexpr std::uint16_t XorMappedAddress = 0x0020;
constexpr std::uint8_t FamilyIpv4 = 0x01;
constexpr std::uint32_t MagicCookie = 0x2112A442;
constexpr std::size_t HeaderSize = 20;
constexpr std::size_t MaxResponseSize = 1500;
constexpr auto RetransmitInterval = std::chrono::milliseconds(500);

using TransactionId = std::array<std::uint8_t, 12>;
using Request = std::array<std::uint8_t, HeaderSize>;

template <typename T>
T readBigEndian(const std::uint8_t *data)
{
    T value;
    std::memcpy(&value, data, sizeof(T));
    return std::endian::native == std::endian::big ? value : std::byteswap(value);
}

template <typename T>
void writeBigEndian(std::uint8_t *data, const T value)
{
    const auto big = std::endian::native == std::endian::big ? value : std::byteswap(value);
    std::memcpy(data, &big, sizeof(T));
}

// [stun:]host[:port]
std::optional<std::pair<std::string, std::uint16_t>> parseUri(std::string_view uri)
{
    if (uri.starts_with(StunScheme)) {
        uri.remove_prefix(StunScheme.size());
    }
    auto host = uri;
    auto port = DefaultStunPort;
    if (const auto colon = uri.rfind(':'); colon != std::string_view::npos) {
        host = uri.substr(0, colon);
        const auto text = uri.substr(colon + 1);
        const auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), port);
        if (ec != std::errc{} || ptr != text.data() + text.size() || port == 0) {
            return std::nullopt;
        }
    }
    if (host.empty() || host.find_first_of(":/@?") != std::string_view::npos) {
        return std::nullopt;
    }
    return std::pair{std::string{host}, port};
}

asio::awaitable<std::vector<udp::endpoint>> resolve(const std::vector<std::string> &uris)
{
    udp::resolver resolver(co_await asio::this_coro::executor);
    std::vector<udp::endpoint> servers;
    for (const auto &uri : uris) {
        const auto target = parseUri(uri);
        if (!target) {
            continue;
        }
        const auto [error, results] =
            co_await resolver.async_resolve(udp::v4(), target->first, "", asio::as_tuple(asio::use_awaitable));
        if (!error && !results.empty()) {
            auto endpoint = results.begin()->endpoint();
            endpoint.port(target->second);
            servers.push_back(endpoint);
        }
    }
    co_return servers;
}

Request makeBindingRequest(const TransactionId &id)
{
    Request message{};
    writeBigEndian(message.data(), BindingRequest);
    writeBigEndian(message.data() + 4, MagicCookie);
    std::ranges::copy(id, message.begin() + 8);
    return message;
}

std::optional<std::string> parseBindingResponse(const std::uint8_t *data, const std::size_t size,
                                                const TransactionId &id)
{
    if (size < HeaderSize || readBigEndian<std::uint16_t>(data) != BindingSuccessResponse ||
        readBigEndian<std::uint32_t>(data + 4) != MagicCookie || !std::equal(id.begin(), id.end(), data + 8)) {
        return std::nullopt;
    }

    const auto end = HeaderSize + std::min<std::size_t>(readBigEndian<std::uint16_t>(data + 2), size - HeaderSize);
    std::optional<asio::ip::address_v4> mapped;
    for (auto offset = HeaderSize; offset + 4 <= end;) {
        const auto type = readBigEndian<std::uint16_t>(data + offset);
        const auto length = readBigEndian<std::uint16_t>(data + offset + 2);
        const auto *value = data + offset + 4;
        if (offset + 4 + length > end) {
            break;
        }
        if ((type == XorMappedAddress || type == MappedAddress) && length >= 8 && value[1] == FamilyIpv4) {
            asio::ip::address_v4::bytes_type bytes;
            std::copy_n(value + 4, bytes.size(), bytes.begin());
            if (type == XorMappedAddress) {
                std::array<std::uint8_t, 4> cookie{};
                writeBigEndian(cookie.data(), MagicCookie);
                std::ranges::transform(bytes, cookie, bytes.begin(), std::bit_xor{});
            }
            mapped.emplace(bytes);
            if (type == XorMappedAddress) {
                break;
            }
        }
        offset += 4 + ((length + 3) & ~std::size_t{3});
    }
    if (!mapped) {
        return std::nullopt;
    }
    return mapped->to_string();
}

asio::awaitable<void> sendRequests(udp::socket &socket, const std::vector<udp::endpoint> &servers,
                                   const Request &request)
{
    asio::steady_timer timer(co_await asio::this_coro::executor);
    for (;;) {
        for (const auto &server : servers) {
            std::error_code ignored;
            socket.send_to(asio::buffer(request), server, 0, ignored);
        }
        timer.expires_after(RetransmitInterval);
        if (const auto [error] = co_await timer.async_wait(asio::as_tuple(asio::use_awaitable)); error) {
            co_return;
        }
    }
}

asio::awaitable<std::optional<std::string>> query(std::vector<std::string> uris)
{
    const auto servers = co_await resolve(uris);
    if (servers.empty()) {
        co_return std::nullopt;
    }

    TransactionId id{};
    std::random_device random;
    for (auto &byte : id) {
        byte = static_cast<std::uint8_t>(random());
    }
    const auto request = makeBindingRequest(id);

    udp::socket socket(co_await asio::this_coro::executor);
    std::error_code error;
    socket.open(udp::v4(), error);
    if (!error) {
        socket.bind(udp::endpoint(udp::v4(), 0), error);
    }
    if (error) {
        co_return std::nullopt;
    }

    asio::co_spawn(socket.get_executor(), sendRequests(socket, servers, request), asio::detached);
    std::array<std::uint8_t, MaxResponseSize> buffer{};
    udp::endpoint sender;
    for (;;) {
        const auto [ec, size] =
            co_await socket.async_receive_from(asio::buffer(buffer), sender, asio::as_tuple(asio::use_awaitable));
        if (ec == asio::error::operation_aborted) {
            co_return std::nullopt;
        }
        if (ec) {
            continue;
        }
        if (auto result = parseBindingResponse(buffer.data(), size, id)) {
            co_return result;
        }
    }
}

}  // namespace

bool isValidStunServer(const std::string_view uri)
{
    return parseUri(uri).has_value();
}

std::optional<std::string> queryPublicAddress(std::vector<std::string> uris, const std::chrono::milliseconds timeout)
{
    const auto deadline = std::chrono::steady_clock::now() + timeout;
    auto promise = std::make_shared<std::promise<std::optional<std::string>>>();
    auto future = promise->get_future();
    try {
        std::thread([uris = std::move(uris), promise, deadline]() mutable {
            std::optional<std::string> result;
            try {
                asio::io_context io;
                asio::co_spawn(io, query(std::move(uris)),
                               [&](const std::exception_ptr &error, std::optional<std::string> address) {
                                   if (!error) {
                                       result = std::move(address);
                                   }
                                   io.stop();
                               });
                io.run_until(deadline);
            }
            catch (...) {
                result.reset();
            }
            promise->set_value(std::move(result));
        }).detach();
    }
    catch (const std::system_error &) {
        return std::nullopt;
    }
    if (future.wait_until(deadline) != std::future_status::ready) {
        return std::nullopt;
    }
    return future.get();
}

}  // namespace endstone::core
