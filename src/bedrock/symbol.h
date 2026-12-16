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

#pragma once

#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "endstone/detail.h"

#ifdef _WIN32
#include "bedrock/symbols/windows.h"
#else
#include "bedrock/symbols/linux.h"
#endif

namespace endstone::runtime {

void *get_module_base();
std::string get_module_pathname();
void *get_executable_base();
std::string get_executable_pathname();

consteval std::size_t get_symbol(const std::string_view symbol)
{
    for (const auto &[key, value] : symbols) {
        if (key == symbol) {
            return value;
        }
    }
    throw "symbol not found";
}

namespace mangling {
constexpr std::vector<std::string_view> split_qualified_name(std::string_view name)
{
    std::vector<std::string_view> parts;
    while (true) {
        const auto pos = name.find("::");
        const auto part = name.substr(0, pos);
        if (part.empty()) {
            throw "empty component in qualified name";
        }
        parts.push_back(part);
        if (pos == std::string_view::npos) {
            return parts;
        }
        name.remove_prefix(pos + 2);
    }
}

constexpr void append_length(std::string &out, std::size_t length)
{
    if (length >= 10) {
        append_length(out, length / 10);
    }
    out += static_cast<char>('0' + length % 10);
}

constexpr std::string itanium_fragment(std::string_view name)
{
    const auto parts = split_qualified_name(name);
    std::string out = parts.size() > 1 ? "N" : "";
    for (const auto part : parts) {
        append_length(out, part.size());
        out += part;
    }
    if (parts.size() > 1) {
        out += 'E';
    }
    return out;
}

constexpr std::string msvc_fragment(std::string_view name)
{
    const auto parts = split_qualified_name(name);
    std::string out = "?";
    for (auto it = parts.rbegin(); it != parts.rend(); ++it) {
        out += *it;
        out += '@';
    }
    out += '@';
    return out;
}

constexpr bool itanium_matches(std::string_view key, std::string_view fragment)
{
    if (!key.starts_with("_Z")) {
        return false;
    }
    key.remove_prefix(2);
    if (!fragment.starts_with('N')) {
        return key.starts_with(fragment);
    }
    if (!key.starts_with('N')) {
        return false;
    }
    key.remove_prefix(1);
    fragment.remove_prefix(1);
    while (!key.empty() && std::string_view("rVKRO").find(key.front()) != std::string_view::npos) {
        key.remove_prefix(1);
    }
    return key.starts_with(fragment);
}

constexpr bool msvc_matches(std::string_view key, std::string_view fragment)
{
    return key.starts_with(fragment);
}
}  // namespace mangling

consteval std::string_view find_symbol(const std::string_view name)
{
#ifdef _WIN32
    const auto fragment = mangling::msvc_fragment(name);
    constexpr auto matches = mangling::msvc_matches;
#else
    const auto fragment = mangling::itanium_fragment(name);
    constexpr auto matches = mangling::itanium_matches;
#endif
    std::string_view found;
    for (const auto &[key, value] : symbols) {
        if (key == name || matches(key, fragment)) {
            if (!found.empty()) {
                throw "more than one symbol matches";
            }
            found = key;
        }
    }
    if (found.empty()) {
        throw "no symbol matches";
    }
    return found;
}

template <typename Func>
constexpr void foreach_symbol(Func &&func)
{
    for (const auto &[key, value] : symbols) {
        std::invoke(std::forward<Func>(func), key, value);
    }
}

template <typename Func, typename... Args>
constexpr decltype(auto) invoke(const char *function, Func &&func, Args &&...args)
{
    (void)function;
    return std::invoke(func, std::forward<Args>(args)...);
}

template <std::size_t Offset, typename Class, typename... Args>
void (*get_ctor())(Class *, Args...)
{
    auto *addr = static_cast<char *>(get_executable_base()) + Offset;
    return reinterpret_cast<void (*)(Class *, Args...)>(addr);
}
}  // namespace endstone::runtime

#define BEDROCK_CALL(fp, ...)                                                                         \
    endstone::runtime::invoke(                                                                        \
        __FUNCDNAME__,                                                                                \
        endstone::detail::fp_cast(fp, static_cast<char *>(endstone::runtime::get_executable_base()) + \
                                          endstone::runtime::get_symbol(__FUNCDNAME__)),              \
        ##__VA_ARGS__)

#define BEDROCK_VAR(type, name)                                                            \
    reinterpret_cast<type>(static_cast<char *>(endstone::runtime::get_executable_base()) + \
                           endstone::runtime::get_symbol(name));

#define BEDROCK_CTOR(type, ...) \
    endstone::runtime::get_ctor<endstone::runtime::get_symbol(__FUNCDNAME__), type, ##__VA_ARGS__>()
