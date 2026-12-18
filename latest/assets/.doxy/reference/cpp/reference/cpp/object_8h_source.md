

# File object.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**object.h**](object_8h.md)

[Go to the documentation of this file](object_8h.md)


```C++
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

#include <cstddef>
#include <cstring>
#include <functional>
#include <memory>
#include <type_traits>
#include <typeinfo>

namespace endstone {

template <class T>
class NotNull;
template <class T>
class Nullable;
template <class T>
class WeakReference;

class ClassInfo {
public:
    ClassInfo(const std::type_info &info) noexcept : info_(&info) {}  // NOLINT(*-explicit-constructor)

    [[nodiscard]] const char *name() const noexcept { return info_->name(); }

    [[nodiscard]] const std::type_info &info() const noexcept { return *info_; }

    bool operator==(const ClassInfo &other) const noexcept
    {
        return info_ == other.info_ || std::strcmp(name(), other.name()) == 0;
    }

private:
    const std::type_info *info_;
};

class Object : public std::enable_shared_from_this<Object> {
public:
    virtual ~Object() = default;

    [[nodiscard]] virtual ClassInfo getClassInfo() const = 0;

    [[nodiscard]] virtual bool isInstanceOf(ClassInfo target) const = 0;

    template <typename T>
        requires std::is_base_of_v<Object, T>
    T *as()
    {
        if (isInstanceOf(typeid(T))) {
            return static_cast<T *>(this);
        }
        return nullptr;
    }

    template <typename T>
        requires std::is_base_of_v<Object, T>
    const T *as() const
    {
        if (isInstanceOf(typeid(T))) {
            return static_cast<const T *>(this);
        }
        return nullptr;
    }

    template <typename T>
        requires std::is_base_of_v<Object, T>
    [[nodiscard]] bool is() const
    {
        return isInstanceOf(typeid(T));
    }

private:
    using std::enable_shared_from_this<Object>::shared_from_this;
    using std::enable_shared_from_this<Object>::weak_from_this;
    template <class T>
    friend class NotNull;
    template <class T>
    friend class Nullable;
    template <class T>
    friend class WeakReference;
};

}  // namespace endstone

template <>
struct std::hash<endstone::ClassInfo> {
    std::size_t operator()(const endstone::ClassInfo &info) const noexcept
    {
        std::size_t hash = 5381;
        for (const auto *ptr = info.name(); *ptr != '\0'; ++ptr) {
            hash = hash * 33 ^ static_cast<unsigned char>(*ptr);
        }
        return hash;
    }
};
```


