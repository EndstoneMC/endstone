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

#include <memory>

template <typename T>
class WeakStorageSharePtr {
public:
    bool operator==(const WeakStorageSharePtr &other) const
    {
        return !handle_.owner_before(other.handle_) && !other.handle_.owner_before(handle_);
    }

protected:
    WeakStorageSharePtr() = default;
    explicit WeakStorageSharePtr(std::weak_ptr<T> const &handle) : handle_(handle) {};
    [[nodiscard]] bool _isSet() const { return !handle_.expired(); }

private:
    friend T;
    template <typename U>
    friend class StackResultStorageSharePtr;
    std::weak_ptr<T> handle_;
};
