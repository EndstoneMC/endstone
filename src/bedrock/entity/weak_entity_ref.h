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

#include "bedrock/entity/gamerefs_entity/gamerefs_entity.h"

class WeakEntityRef {
public:
    WeakEntityRef() = default;
    WeakEntityRef(WeakRef<EntityContext> weak_entity)
        : weak_entity(std::move(weak_entity)) {}  // NOLINT(*-explicit-constructor)
    WeakEntityRef(nullptr_t) {}                   // NOLINT(*-explicit-constructor)
    template <typename T, typename... Args>
    T *tryUnwrap(Args &&...args) const
    {
        const StackResultStorageEntity stack_result(*this);
        if (!stack_result._hasValue()) {
            return nullptr;
        }
        return T::tryGetFromEntity(stack_result._getStackRef(), std::forward<Args>(args)...);
    }
    bool operator==(const WeakEntityRef &other) const  // Endstone: by reference
    {
        return weak_entity == other.weak_entity;
    }
    operator WeakRef<EntityContext>() const  // NOLINT(*-explicit-constructor)
    {
        return weak_entity;
    }
    WeakRef<EntityContext> weak_entity;
};
