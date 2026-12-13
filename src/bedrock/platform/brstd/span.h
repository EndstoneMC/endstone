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

#include <array>
#include <cstddef>
#include <initializer_list>
#include <iterator>
#include <ranges>
#include <stdexcept>
#include <type_traits>

#include "bedrock/bedrock.h"

namespace brstd {
inline constexpr std::size_t dynamic_extent = static_cast<std::size_t>(-1);

template <typename T, std::size_t Extent = dynamic_extent>
class span;

namespace detail {
template <typename T, std::size_t Extent>
struct span_base {
    constexpr span_base() noexcept = default;
    constexpr span_base(T *data, std::size_t) noexcept : m_data(data) {}

    T *m_data{nullptr};
    static constexpr std::size_t m_size = Extent;
};

template <typename T>
struct span_base<T, dynamic_extent> {
    constexpr span_base() noexcept = default;
    constexpr span_base(T *data, std::size_t size) noexcept : m_data(data), m_size(size) {}

    T *m_data{nullptr};
    std::size_t m_size{0};
};

template <typename>
inline constexpr bool is_span = false;
template <typename T, std::size_t E>
inline constexpr bool is_span<span<T, E>> = true;

template <typename>
inline constexpr bool is_std_array = false;
template <typename T, std::size_t N>
inline constexpr bool is_std_array<std::array<T, N>> = true;
}  // namespace detail

template <typename T, std::size_t Extent>
class span : private detail::span_base<T, Extent> {
    using base = detail::span_base<T, Extent>;

    template <typename U>
    static constexpr bool is_compatible = std::is_convertible_v<U (*)[], T (*)[]>;

public:
    using element_type = T;
    using value_type = std::remove_cv_t<T>;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using pointer = T *;
    using const_pointer = const T *;
    using reference = T &;
    using const_reference = const T &;
    using iterator = pointer;
    using const_iterator = const_pointer;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    static constexpr size_type extent = Extent;

    constexpr span() noexcept
        requires(Extent == 0 || Extent == dynamic_extent)
    = default;

    template <std::contiguous_iterator It>
        requires(is_compatible<std::remove_reference_t<std::iter_reference_t<It>>>)
    constexpr explicit(Extent != dynamic_extent) span(It first, size_type count) : base(std::to_address(first), count)
    {
    }

    template <std::contiguous_iterator It, std::sized_sentinel_for<It> End>
        requires(is_compatible<std::remove_reference_t<std::iter_reference_t<It>>> &&
                 !std::is_convertible_v<End, size_type>)
    constexpr explicit(Extent != dynamic_extent) span(It first, End last)
        : base(std::to_address(first), static_cast<size_type>(last - first))
    {
    }

    template <std::size_t N>
        requires(Extent == dynamic_extent || Extent == N)
    constexpr span(std::type_identity_t<T> (&arr)[N]) noexcept : base(arr, N)
    {
    }

    template <typename U, std::size_t N>
        requires(is_compatible<U> && (Extent == dynamic_extent || Extent == N))
    constexpr span(std::array<U, N> &arr) noexcept : base(arr.data(), N)
    {
    }

    template <typename U, std::size_t N>
        requires(is_compatible<const U> && (Extent == dynamic_extent || Extent == N))
    constexpr span(const std::array<U, N> &arr) noexcept : base(arr.data(), N)
    {
    }

    template <typename R>
        requires(std::ranges::contiguous_range<R> && std::ranges::sized_range<R> &&
                 (std::ranges::borrowed_range<R> || std::is_const_v<T>) && !detail::is_span<std::remove_cvref_t<R>> &&
                 !detail::is_std_array<std::remove_cvref_t<R>> && !std::is_array_v<std::remove_cvref_t<R>> &&
                 is_compatible<std::remove_reference_t<std::ranges::range_reference_t<R>>>)
    constexpr explicit(Extent != dynamic_extent) span(R &&range)
        : base(std::ranges::data(range), std::ranges::size(range))
    {
    }

    constexpr span(std::initializer_list<value_type> list) noexcept
        requires(std::is_const_v<T> && (Extent == dynamic_extent || Extent == 0))
        : base(list.begin(), list.size())
    {
    }

    template <typename U, std::size_t N>
        requires((Extent == dynamic_extent || N == dynamic_extent || Extent == N) && is_compatible<U>)
    constexpr explicit(Extent != dynamic_extent && N == dynamic_extent) span(const span<U, N> &other) noexcept
        : base(other.data(), other.size())
    {
    }

    constexpr span(const span &) noexcept = default;
    constexpr span &operator=(const span &) noexcept = default;

    [[nodiscard]] constexpr size_type size() const noexcept { return this->m_size; }

    [[nodiscard]] constexpr size_type size_bytes() const noexcept { return size() * sizeof(element_type); }

    [[nodiscard]] constexpr bool empty() const noexcept { return size() == 0; }

    [[nodiscard]] constexpr pointer data() const noexcept { return this->m_data; }

    [[nodiscard]] constexpr reference operator[](size_type index) const { return data()[index]; }

    [[nodiscard]] constexpr reference at(size_type index) const
    {
        if (index >= size()) {
            throw std::out_of_range("brstd::span::at");
        }
        return data()[index];
    }

    [[nodiscard]] constexpr reference front() const { return data()[0]; }

    [[nodiscard]] constexpr reference back() const { return data()[size() - 1]; }

    [[nodiscard]] constexpr iterator begin() const noexcept { return data(); }

    [[nodiscard]] constexpr iterator end() const noexcept { return data() + size(); }

    [[nodiscard]] constexpr const_iterator cbegin() const noexcept { return begin(); }

    [[nodiscard]] constexpr const_iterator cend() const noexcept { return end(); }

    [[nodiscard]] constexpr reverse_iterator rbegin() const noexcept { return reverse_iterator(end()); }

    [[nodiscard]] constexpr reverse_iterator rend() const noexcept { return reverse_iterator(begin()); }

    [[nodiscard]] constexpr const_reverse_iterator crbegin() const noexcept { return rbegin(); }

    [[nodiscard]] constexpr const_reverse_iterator crend() const noexcept { return rend(); }

    [[nodiscard]] constexpr span<T> first(size_type count) const { return {data(), count}; }

    [[nodiscard]] constexpr span<T> last(size_type count) const { return {data() + (size() - count), count}; }

    [[nodiscard]] constexpr span<T> subspan(size_type offset, size_type count = dynamic_extent) const
    {
        return {data() + offset, count == dynamic_extent ? size() - offset : count};
    }
};

template <typename T, std::size_t N>
span(T (&)[N]) -> span<T, N>;

template <typename T, std::size_t N>
span(std::array<T, N> &) -> span<T, N>;

template <typename T, std::size_t N>
span(const std::array<T, N> &) -> span<const T, N>;

template <std::contiguous_iterator It, typename EndOrSize>
span(It, EndOrSize) -> span<std::remove_reference_t<std::iter_reference_t<It>>>;

template <typename R>
span(R &&) -> span<std::remove_reference_t<std::ranges::range_reference_t<R>>>;

}  // namespace brstd

BEDROCK_STATIC_ASSERT_SIZE(brstd::span<int>, 16, 16);
static_assert(sizeof(brstd::span<int, 4>) == sizeof(int *));
static_assert(std::is_trivially_copyable_v<brstd::span<int>>);
static_assert(std::is_trivially_copyable_v<brstd::span<int, 4>>);
