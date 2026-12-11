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

#include <concepts>
#include <cstddef>
#include <memory>
#include <type_traits>
#include <utility>

#include "endstone/check.h"
#include "endstone/object.h"

namespace endstone {
template <class T>
class NotNull {
public:
    using pointer_type = std::shared_ptr<T>;
    NotNull() = delete;
    NotNull(std::shared_ptr<T> ptr) : ptr_(std::move(ptr))
    {
        Preconditions::checkArgument(ptr_ != nullptr, "pointer must not be null.");
    }

    /**
     * Shares ownership of an Object already owned by a std::shared_ptr.
     *
     * @param obj The object to share
     * @throws std::bad_weak_ptr if no std::shared_ptr owns obj
     */
    template <class U>
        requires std::derived_from<U, T> && std::derived_from<U, Object> && std::is_convertible_v<U *, T *>
    NotNull(U &obj)
        : ptr_(
              std::static_pointer_cast<U>(std::shared_ptr<std::conditional_t<std::is_const_v<U>, const Object, Object>>(
                  static_cast<std::conditional_t<std::is_const_v<U>, const Object, Object> &>(obj).weak_from_this())))
    {
    }

    NotNull(const NotNull &other) = default;
    NotNull &operator=(const NotNull &other) = default;
    const pointer_type &get() const noexcept { return ptr_; }
    T *operator->() const noexcept { return ptr_.get(); }
    T &operator*() const noexcept { return *get(); }

    NotNull(std::nullptr_t) = delete;
    NotNull &operator=(std::nullptr_t) = delete;
    NotNull &operator++() = delete;
    NotNull &operator--() = delete;
    NotNull operator++(int) = delete;
    NotNull operator--(int) = delete;
    NotNull &operator+=(std::ptrdiff_t) = delete;
    NotNull &operator-=(std::ptrdiff_t) = delete;
    void operator[](std::ptrdiff_t) const = delete;
    void swap(NotNull &other) noexcept { std::swap(ptr_, other.ptr_); }

private:
    pointer_type ptr_;
};

template <class T>
class Nullable {
public:
    constexpr Nullable() noexcept = default;
    constexpr Nullable(std::nullptr_t) noexcept {}
    Nullable(std::shared_ptr<T> ptr) : ptr_(std::move(ptr)) {}
    Nullable(const NotNull<T> &other) : ptr_(other.get()) {}

    /**
     * Shares ownership of an Object already owned by a std::shared_ptr.
     *
     * @param obj The object to share
     * @throws std::bad_weak_ptr if no std::shared_ptr owns obj
     */
    template <class U>
        requires std::derived_from<U, T> && std::derived_from<U, Object> && std::is_convertible_v<U *, T *>
    Nullable(U &obj)
        : ptr_(
              std::static_pointer_cast<U>(std::shared_ptr<std::conditional_t<std::is_const_v<U>, const Object, Object>>(
                  static_cast<std::conditional_t<std::is_const_v<U>, const Object, Object> &>(obj).weak_from_this())))
    {
    }

    const std::shared_ptr<T> &get() const noexcept { return ptr_; }
    T *operator->() const noexcept { return ptr_.get(); }
    T &operator*() const noexcept { return *get(); }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }
    bool operator==(const Nullable &) const = default;
    bool operator!=(const Nullable &) const = default;
    bool operator==(std::nullptr_t) const noexcept { return ptr_ == nullptr; }
    bool operator!=(std::nullptr_t) const noexcept { return ptr_ != nullptr; }

private:
    std::shared_ptr<T> ptr_;
};
}  // namespace endstone
