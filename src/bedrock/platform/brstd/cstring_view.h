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

#include <compare>
#include <cstddef>
#include <ostream>
#include <string>
#include <string_view>

#include "bedrock/bedrock.h"

namespace brstd {
struct null_terminated_t {
    explicit null_terminated_t() = default;
};
inline constexpr null_terminated_t null_terminated{};

template <typename Char, typename Traits = std::char_traits<char>>
class basic_cstring_view {
public:
    using string_view_type = std::basic_string_view<Char, Traits>;
    using const_pointer = typename string_view_type::const_pointer;
    using const_reference = typename string_view_type::const_reference;
    using const_iterator = typename string_view_type::const_iterator;
    using const_reverse_iterator = typename string_view_type::const_reverse_iterator;
    using size_type = typename string_view_type::size_type;
    static constexpr size_type npos = string_view_type::npos;

    constexpr basic_cstring_view() noexcept : sv_("") {}
    constexpr basic_cstring_view(const basic_cstring_view &) noexcept = default;
    constexpr basic_cstring_view &operator=(const basic_cstring_view &) noexcept = default;
    constexpr basic_cstring_view(const Char *str) : sv_(str) {}
    constexpr basic_cstring_view(null_terminated_t, const Char *str, size_type size) : sv_(str, size) {}
    constexpr basic_cstring_view(null_terminated_t, const string_view_type &sv) : sv_(sv) {}
    basic_cstring_view(const std::basic_string<Char> &str) : sv_(str) {}
    constexpr basic_cstring_view(std::nullptr_t) noexcept : sv_("") {}

    [[nodiscard]] constexpr const_iterator begin() const noexcept { return sv_.begin(); }
    [[nodiscard]] constexpr const_iterator end() const noexcept { return sv_.end(); }
    [[nodiscard]] constexpr const_iterator cbegin() const noexcept { return sv_.cbegin(); }
    [[nodiscard]] constexpr const_iterator cend() const noexcept { return sv_.cend(); }
    [[nodiscard]] constexpr const_reverse_iterator rbegin() const noexcept { return sv_.rbegin(); }
    [[nodiscard]] constexpr const_reverse_iterator rend() const noexcept { return sv_.rend(); }
    [[nodiscard]] constexpr const_reverse_iterator crbegin() const noexcept { return sv_.crbegin(); }
    [[nodiscard]] constexpr const_reverse_iterator crend() const noexcept { return sv_.crend(); }

    [[nodiscard]] constexpr size_type size() const noexcept { return sv_.size(); }
    [[nodiscard]] constexpr size_type length() const noexcept { return sv_.length(); }
    [[nodiscard]] constexpr size_type max_size() const noexcept { return sv_.max_size(); }
    [[nodiscard]] constexpr bool empty() const noexcept { return sv_.empty(); }

    [[nodiscard]] constexpr const_reference operator[](size_type pos) const { return sv_[pos]; }
    [[nodiscard]] constexpr const_reference at(size_type pos) const { return sv_.at(pos); }
    [[nodiscard]] constexpr const_reference front() const { return sv_.front(); }
    [[nodiscard]] constexpr const_reference back() const { return sv_.back(); }
    [[nodiscard]] constexpr const_pointer data() const noexcept { return sv_.data(); }
    [[nodiscard]] constexpr const Char *c_str() const noexcept { return sv_.data(); }

    constexpr operator string_view_type() const noexcept { return sv_; }  // NOLINT(*-explicit-constructor)

    [[nodiscard]] constexpr bool operator==(const basic_cstring_view &other) const noexcept { return sv_ == other.sv_; }

    [[nodiscard]] constexpr std::strong_ordering operator<=>(const basic_cstring_view &other) const noexcept
    {
        return sv_.compare(other.sv_) <=> 0;
    }

    constexpr void remove_prefix(size_type n) { sv_.remove_prefix(n); }

    constexpr void swap(basic_cstring_view &other) noexcept { sv_.swap(other.sv_); }

    constexpr size_type copy(Char *dest, size_type count, size_type pos = 0) const
    {
        return sv_.copy(dest, count, pos);
    }

    [[nodiscard]] constexpr basic_cstring_view substr(size_type pos) const
    {
        return basic_cstring_view(null_terminated, sv_.substr(pos));
    }

    [[nodiscard]] constexpr string_view_type substr(size_type pos, size_type count) const
    {
        return sv_.substr(pos, count);
    }

    [[nodiscard]] constexpr int compare(string_view_type sv) const noexcept { return sv_.compare(sv); }
    [[nodiscard]] constexpr int compare(const Char *s) const { return sv_.compare(s); }

    [[nodiscard]] constexpr bool starts_with(string_view_type sv) const noexcept { return sv_.starts_with(sv); }
    [[nodiscard]] constexpr bool starts_with(Char c) const noexcept { return sv_.starts_with(c); }
    [[nodiscard]] constexpr bool starts_with(const Char *s) const { return sv_.starts_with(s); }
    [[nodiscard]] constexpr bool ends_with(string_view_type sv) const noexcept { return sv_.ends_with(sv); }
    [[nodiscard]] constexpr bool ends_with(Char c) const noexcept { return sv_.ends_with(c); }
    [[nodiscard]] constexpr bool ends_with(const Char *s) const { return sv_.ends_with(s); }

    [[nodiscard]] constexpr size_type find(string_view_type sv, size_type pos = 0) const noexcept
    {
        return sv_.find(sv, pos);
    }
    [[nodiscard]] constexpr size_type find(Char c, size_type pos = 0) const noexcept { return sv_.find(c, pos); }
    [[nodiscard]] constexpr size_type rfind(string_view_type sv, size_type pos = npos) const noexcept
    {
        return sv_.rfind(sv, pos);
    }
    [[nodiscard]] constexpr size_type rfind(Char c, size_type pos = npos) const noexcept { return sv_.rfind(c, pos); }
    [[nodiscard]] constexpr size_type find_first_of(string_view_type sv, size_type pos = 0) const noexcept
    {
        return sv_.find_first_of(sv, pos);
    }
    [[nodiscard]] constexpr size_type find_last_of(string_view_type sv, size_type pos = npos) const noexcept
    {
        return sv_.find_last_of(sv, pos);
    }
    [[nodiscard]] constexpr size_type find_first_not_of(string_view_type sv, size_type pos = 0) const noexcept
    {
        return sv_.find_first_not_of(sv, pos);
    }
    [[nodiscard]] constexpr size_type find_last_not_of(string_view_type sv, size_type pos = npos) const noexcept
    {
        return sv_.find_last_not_of(sv, pos);
    }

private:
    string_view_type sv_;
};

template <typename Char, typename Traits>
std::basic_ostream<Char> &operator<<(std::basic_ostream<Char> &os, basic_cstring_view<Char, Traits> str)
{
    return os << std::basic_string_view<Char, Traits>(str);
}

using cstring_view = basic_cstring_view<char, std::char_traits<char>>;
}  // namespace brstd

BEDROCK_STATIC_ASSERT_SIZE(brstd::cstring_view, 16, 16);
