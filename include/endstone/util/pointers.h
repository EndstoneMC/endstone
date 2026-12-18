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
#include <concepts>
#include <cstddef>
#include <functional>
#include <memory>
#include <type_traits>
#include <utility>

#include "endstone/check.h"
#include "endstone/object.h"

namespace endstone {
template <class T>
class Nullable;

template <class T>
class NotNull {
public:
    using pointer_type = std::shared_ptr<T>;
    using element_type = T;

    NotNull() = delete;
    NotNull(std::shared_ptr<T> ptr) : ptr_(std::move(ptr)) {}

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

    /** Covariant conversion from a shared_ptr of a convertible type. */
    template <class U>
        requires(!std::is_same_v<U, T>) && std::is_convertible_v<U *, T *>
    NotNull(std::shared_ptr<U> ptr) : NotNull(std::shared_ptr<T>(std::move(ptr)))
    {
    }

    /** Covariant conversion from a NotNull of a convertible type. */
    template <class U>
        requires(!std::is_same_v<U, T>) && std::is_convertible_v<U *, T *>
    NotNull(const NotNull<U> &other) : ptr_(other.get())
    {
    }

    /** Explicit conversion from a Nullable the caller knows holds a value. */
    explicit NotNull(const Nullable<T> &other);

    const pointer_type &get() const noexcept { return ptr_; }
    T *operator->() const
    {
        Preconditions::checkState(ptr_ != nullptr, "NotNull holds no value.");
        return ptr_.get();
    }

    T &operator*() const { return *operator->(); }

    /**
     * Checks if the pointee is an instance of the given type U (or a subclass of U).
     *
     * @tparam U Type to check against (must derive from Object)
     * @return `true` if the pointee is an instance of U
     */
    template <class U>
        requires std::is_base_of_v<Object, T> && std::is_base_of_v<Object, U>
    [[nodiscard]] bool is() const
    {
        return ptr_->template is<U>();
    }

    /**
     * Attempts to narrow the pointee to the given type U, keeping the shared ownership.
     *
     * Returns a null Nullable if the pointee is not an instance of U (or a subclass of U).
     *
     * @tparam U Target type to narrow to (must derive from Object)
     * @return A Nullable holding this as U, or a null Nullable if the narrowing is invalid
     */
    template <class U>
        requires std::is_base_of_v<Object, T> && std::is_base_of_v<Object, U>
    [[nodiscard]] Nullable<U> as() const
    {
        if (auto *raw = ptr_->template as<U>()) {
            return std::shared_ptr<U>(ptr_, raw);
        }
        return nullptr;
    }

    /** @internal Statically downcasts to a related type, keeping the shared ownership. Prefer as(). */
    template <class U>
    [[nodiscard]] NotNull<U> cast() const
    {
        return std::static_pointer_cast<U>(ptr_);
    }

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

    bool operator==(std::nullptr_t) const noexcept { return ptr_ == nullptr; }

private:
    pointer_type ptr_;
};

template <class T>
class Nullable {
public:
    using pointer_type = std::shared_ptr<T>;
    using element_type = T;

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

    /** Covariant conversion from a shared_ptr of a convertible type. */
    template <class U>
        requires(!std::is_same_v<U, T>) && std::is_convertible_v<U *, T *>
    Nullable(std::shared_ptr<U> ptr) : ptr_(std::move(ptr))
    {
    }

    /** Covariant conversion from a Nullable of a convertible type. */
    template <class U>
        requires(!std::is_same_v<U, T>) && std::is_convertible_v<U *, T *>
    Nullable(const Nullable<U> &other) : ptr_(other.get())
    {
    }

    /** Covariant conversion from a NotNull of a convertible type. */
    template <class U>
        requires(!std::is_same_v<U, T>) && std::is_convertible_v<U *, T *>
    Nullable(const NotNull<U> &other) : ptr_(other.get())
    {
    }

    const pointer_type &get() const noexcept { return ptr_; }
    T *operator->() const
    {
        Preconditions::checkState(ptr_ != nullptr, "Nullable holds no value.");
        return ptr_.get();
    }

    T &operator*() const { return *operator->(); }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    /**
     * Checks if the pointee is an instance of the given type U (or a subclass of U).
     *
     * @tparam U Type to check against (must derive from Object)
     * @return `true` if a value is held and the pointee is an instance of U
     */
    template <class U>
        requires std::is_base_of_v<Object, T> && std::is_base_of_v<Object, U>
    [[nodiscard]] bool is() const
    {
        return ptr_ != nullptr && ptr_->template is<U>();
    }

    /**
     * Attempts to narrow the pointee to the given type U, keeping the shared ownership.
     *
     * Returns a null Nullable if this is null, or if the pointee is not an instance of U (or a subclass of U).
     *
     * @tparam U Target type to narrow to (must derive from Object)
     * @return A Nullable holding this as U, or a null Nullable if the narrowing is invalid
     */
    template <class U>
        requires std::is_base_of_v<Object, T> && std::is_base_of_v<Object, U>
    [[nodiscard]] Nullable<U> as() const
    {
        if (ptr_) {
            if (auto *raw = ptr_->template as<U>()) {
                return std::shared_ptr<U>(ptr_, raw);
            }
        }
        return nullptr;
    }

    /** @internal Statically downcasts to a related type, keeping the shared ownership. Prefer as(). */
    template <class U>
    [[nodiscard]] Nullable<U> cast() const
    {
        return std::static_pointer_cast<U>(ptr_);
    }

    /** Returns the contained value as a NotNull, throwing `std::runtime_error` if this is null. */
    NotNull<T> value() const
    {
        Preconditions::checkState(ptr_ != nullptr, "Nullable holds no value.");
        return ptr_;
    }

    bool operator==(std::nullptr_t) const noexcept { return ptr_ == nullptr; }

private:
    std::shared_ptr<T> ptr_;
};

template <class T>
NotNull<T>::NotNull(const Nullable<T> &other) : NotNull(other.get())
{
}

/**
 * @brief Weak reference to an object, which does not prevent the object from being destroyed.
 *
 * A WeakReference is never empty when it is created, and it does not share ownership of the object it refers to.
 */
template <class T>
class WeakReference {
public:
    using element_type = T;

    WeakReference() = delete;

    /**
     * Refers to an Object already owned by a std::shared_ptr, without sharing its ownership.
     *
     * @param obj The object to refer to
     * @throws std::bad_weak_ptr if no std::shared_ptr owns obj
     */
    template <class U>
        requires std::derived_from<U, T> && std::derived_from<U, Object> && std::is_convertible_v<U *, T *>
    WeakReference(U &obj)
        : ptr_(
              std::static_pointer_cast<U>(std::shared_ptr<std::conditional_t<std::is_const_v<U>, const Object, Object>>(
                  static_cast<std::conditional_t<std::is_const_v<U>, const Object, Object> &>(obj).weak_from_this())))
    {
    }

    /** Refers to the object of a NotNull of a convertible type. */
    template <class U>
        requires std::is_convertible_v<U *, T *>
    WeakReference(const NotNull<U> &other) : ptr_(other.get())
    {
    }

    /** Explicit conversion from a Nullable the caller knows holds a value. */
    template <class U>
        requires std::is_convertible_v<U *, T *>
    explicit WeakReference(const Nullable<U> &other) : ptr_(other.get())
    {
        Preconditions::checkArgument(!ptr_.expired(), "pointer must not be null.");
    }

    WeakReference(const WeakReference &other) = default;
    WeakReference &operator=(const WeakReference &other) = default;

    /**
     * Returns this reference object's referent. If this reference object has been cleared, this method returns an
     * empty handle.
     *
     * @return The referent, or an empty handle if it has been destroyed
     */
    [[nodiscard]] Nullable<T> get() const noexcept { return ptr_.lock(); }

    /**
     * Tells whether the referent has been destroyed.
     *
     * @return true if get() returns an empty handle
     */
    [[nodiscard]] bool expired() const noexcept { return ptr_.expired(); }

    WeakReference(std::nullptr_t) = delete;
    WeakReference &operator=(std::nullptr_t) = delete;

private:
    template <class>
    friend struct std::owner_less;

    std::weak_ptr<T> ptr_;
};

template <class T, class U>
bool operator==(const NotNull<T> &lhs, const NotNull<U> &rhs) noexcept
{
    return lhs.get() == rhs.get();
}

template <class T, class U>
std::strong_ordering operator<=>(const NotNull<T> &lhs, const NotNull<U> &rhs) noexcept
{
    return lhs.get() <=> rhs.get();
}

template <class T, class U>
bool operator==(const Nullable<T> &lhs, const Nullable<U> &rhs) noexcept
{
    return lhs.get() == rhs.get();
}

template <class T, class U>
std::strong_ordering operator<=>(const Nullable<T> &lhs, const Nullable<U> &rhs) noexcept
{
    return lhs.get() <=> rhs.get();
}

template <class T, class U>
bool operator==(const NotNull<T> &lhs, const Nullable<U> &rhs) noexcept
{
    return lhs.get() == rhs.get();
}

template <class T, class U>
std::strong_ordering operator<=>(const NotNull<T> &lhs, const Nullable<U> &rhs) noexcept
{
    return lhs.get() <=> rhs.get();
}

template <class T, class U>
bool operator==(const NotNull<T> &lhs, const std::shared_ptr<U> &rhs) noexcept
{
    return lhs.get() == rhs;
}

template <class T, class U>
std::strong_ordering operator<=>(const NotNull<T> &lhs, const std::shared_ptr<U> &rhs) noexcept
{
    return lhs.get() <=> rhs;
}

template <class T, class U>
bool operator==(const Nullable<T> &lhs, const std::shared_ptr<U> &rhs) noexcept
{
    return lhs.get() == rhs;
}

template <class T, class U>
std::strong_ordering operator<=>(const Nullable<T> &lhs, const std::shared_ptr<U> &rhs) noexcept
{
    return lhs.get() <=> rhs;
}

template <class T, class U>
bool operator==(const NotNull<T> &lhs, const U *rhs) noexcept
{
    return lhs.get().get() == rhs;
}

template <class T, class U>
std::strong_ordering operator<=>(const NotNull<T> &lhs, const U *rhs) noexcept
{
    return lhs.get().get() <=> rhs;
}

template <class T, class U>
bool operator==(const Nullable<T> &lhs, const U *rhs) noexcept
{
    return lhs.get().get() == rhs;
}

template <class T, class U>
std::strong_ordering operator<=>(const Nullable<T> &lhs, const U *rhs) noexcept
{
    return lhs.get().get() <=> rhs;
}
}  // namespace endstone

template <class T>
struct std::hash<endstone::NotNull<T>> {
    std::size_t operator()(const endstone::NotNull<T> &value) const noexcept
    {
        return std::hash<std::shared_ptr<T>>{}(value.get());
    }
};

template <class T>
struct std::owner_less<endstone::WeakReference<T>> {
    bool operator()(const endstone::WeakReference<T> &lhs, const endstone::WeakReference<T> &rhs) const noexcept
    {
        return lhs.ptr_.owner_before(rhs.ptr_);
    }
};

template <class T>
struct std::hash<endstone::Nullable<T>> {
    std::size_t operator()(const endstone::Nullable<T> &value) const noexcept
    {
        return std::hash<std::shared_ptr<T>>{}(value.get());
    }
};
