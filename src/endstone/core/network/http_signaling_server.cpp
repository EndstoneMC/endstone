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
#include "endstone/core/network/http_signaling_server.h"

#include <cerrno>
#include <chrono>
#include <cstdlib>
#include <format>

#include <asio/as_tuple.hpp>
#include <asio/post.hpp>
#include <asio/use_awaitable.hpp>

#include "bedrock/shared_constants.h"
#include "endstone/core/logger_factory.h"

namespace endstone::core {

using namespace std::chrono_literals;

namespace {

class CompletedSessionResult final : public Bedrock::Threading::IAsyncResult<NetherNet::ESessionError> {
public:
    [[nodiscard]] Bedrock::Threading::AsyncStatus getStatus() const override { return Bedrock::Threading::Completed; }

    [[nodiscard]] std::error_code getError() const override { return {}; }

    NetherNet::ESessionError getResult() const override { return NetherNet::eSessionErrorNone; }

    void cancel() override {}

    void addOnComplete(CompletionHandler handler) override
    {
        if (handler) {
            handler(*this);
        }
    }
};

}  // namespace

EndstoneHttpSignalingServer::EndstoneHttpSignalingServer(const std::uint16_t port, std::string bind_address,
                                                         const int connection_throttle,
                                                         ServerInfoCallback get_server_info)
    : HttpServer(port, std::move(bind_address)), get_server_info_(std::move(get_server_info)),
      connection_throttle_(connection_throttle)
{
}

EndstoneHttpSignalingServer::~EndstoneHttpSignalingServer()
{
    stop();
}

NetherNet::Subscription EndstoneHttpSignalingServer::RegisterEventHandler(NetherNet::ISignalingEventHandler *handler)
{
    event_handler_ = handler;
    return {};
}

Bedrock::Threading::Async<NetherNet::ESessionError> EndstoneHttpSignalingServer::SendSignal(
    NetherNet::NetworkID, const NetherNet::NetworkID to, const std::string &signal)
{
    asio::post(io_context_, [this, to, signal] { _completePendingJoin(to, signal); });
    Bedrock::Threading::Async<NetherNet::ESessionError> async;
    static_cast<std::shared_ptr<Bedrock::Threading::IAsyncResult<NetherNet::ESessionError>> &>(async) =
        std::make_shared<CompletedSessionResult>();
    return async;
}

asio::awaitable<std::optional<HttpResponse>> EndstoneHttpSignalingServer::onRequest(HttpRequest request)
{
    if (request.method == "GET" && request.path == "/v1/join") {
        co_return _handleJoinGET(request);
    }
    if (request.method == "POST" && request.path.starts_with("/v1/join/")) {
        co_return co_await _handleJoinPOST(request);
    }
    co_return HttpResponse::error(404, "Not Found");
}

std::optional<HttpResponse> EndstoneHttpSignalingServer::_handleJoinGET(const HttpRequest &request)
{
    auto json = get_server_info_(request);
    if (!json) {
        return std::nullopt;
    }
    return HttpResponse{200, "OK", "application/json", std::move(*json)};
}

asio::awaitable<HttpResponse> EndstoneHttpSignalingServer::_handleJoinPOST(const HttpRequest &request)
{
    if (std::error_code ec;
        connection_throttle_.count() > 0 && !asio::ip::make_address(request.remote_address, ec).is_loopback()) {
        const auto now = std::chrono::steady_clock::now();
        if (const auto last = throttle_tracker_.find(request.remote_address);
            last != throttle_tracker_.end() && now - last->second < connection_throttle_) {
            last->second = now;
            co_return HttpResponse::error(429, "Too Many Requests");
        }
        throttle_tracker_[request.remote_address] = now;
        if (++throttle_counter_ > 200) {
            throttle_counter_ = 0;
            std::erase_if(throttle_tracker_,
                          [&](const auto &entry) { return now - entry.second > connection_throttle_; });
        }
    }

    const auto text = request.path.substr(std::string_view("/v1/join/").size());
    const auto first = text.find_first_not_of(" \t\n\v\f\r");
    errno = 0;
    char *end = nullptr;
    const auto remote_id = std::strtoull(text.c_str(), &end, 0);
    if (text.empty() || text.size() > 127 || first == std::string::npos || text[first] == '-' || errno == ERANGE ||
        end != text.c_str() + text.size()) {
        co_return HttpResponse::error(400, "Expected /v1/join/{networkId}");
    }
    if (remote_id == 0) {
        co_return HttpResponse::error(400, "Invalid networkId");
    }
    if (request.body.empty()) {
        co_return HttpResponse::error(400, "Missing SDP offer in request body");
    }

    if (pending_join_promises_.size() >= static_cast<std::size_t>(SharedConstants::NetworkDefaultMaxConnections)) {
        co_return HttpResponse::error(503, "Service Unavailable");
    }
    auto join = std::make_shared<PendingJoin>(io_context_);
    static std::atomic<std::uint64_t> next_session_id{1};
    const PendingKey key{NetherNet::NetworkID(NetherNet::P2P::NetworkID(remote_id)),
                         std::to_string(next_session_id.fetch_add(1))};
    pending_join_promises_.emplace(key, join);

    if (auto *handler = event_handler_.load()) {
        NetherNet::SignalingEvents::MessageReceived event;
        event.mFrom = key.first;
        event.mMessage = std::format("CONNECTREQUEST {} {}", key.second, request.body);
        handler->OnSignalingEvent(event);
    }

    join->timer.expires_after(10s);
    co_await join->timer.async_wait(asio::as_tuple(asio::use_awaitable));
    if (!join->response) {
        _timeoutPendingJoin(key);
        co_return HttpResponse::error(504, "Gateway Timeout");
    }
    co_return std::move(*join->response);
}

void EndstoneHttpSignalingServer::_completePendingJoin(const NetherNet::NetworkID &remote_id, const std::string &signal)
{
    const auto first = signal.find(' ');
    const auto second = signal.find(' ', first + 1);
    if (first == std::string::npos) {
        return;
    }
    const auto it = pending_join_promises_.find({remote_id, signal.substr(first + 1, second - first - 1)});
    if (it == pending_join_promises_.end()) {
        return;
    }
    const auto join = it->second;
    pending_join_promises_.erase(it);

    auto payload = second == std::string::npos ? std::string{} : signal.substr(second + 1);
    join->response = HttpResponse{200, "OK", "application/sdp", std::move(payload)};
    join->timer.cancel();
}

void EndstoneHttpSignalingServer::_timeoutPendingJoin(const PendingKey &key)
{
    if (pending_join_promises_.erase(key) > 0) {
        LoggerFactory::getLogger("HttpSignalingServer")
            .debug("Timed out waiting for SDP answer for peer {} session {}", key.first.toString(), key.second);
    }
}

}  // namespace endstone::core
