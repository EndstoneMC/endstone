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

#include <string>

#include "bedrock/bedrock.h"
#include "bedrock/entity/entity_id.h"
#include "bedrock/gamerefs/enable_get_weak_ref.h"
#include "bedrock/platform/brstd/function.h"

template <typename>
class WeakRef;

class EntityContext;
class EntityRegistry : public EnableGetWeakRef<EntityRegistry>, public std::enable_shared_from_this<EntityRegistry> {
public:
    WeakRef<EntityRegistry> getWeakRef();

protected:
    template <typename EntityContextT, typename... Components>
    friend class ViewT;
    friend class EntityContext;
    friend class StrictEntityContext;
    friend class OwnerStorageEntity;
    using EntityInvokeCallbackFunc = brstd::experimental::function<void(EntityId)>;
    void _destroyEntity(EntityContext entity);

#ifdef BEDROCK_PREVIEW_SUPPORT
    bool is_viewing_;
#endif
    std::string debug_name_;
    EnTTRegistry registry_;
    std::uint32_t id_;
    EntityInvokeCallbackFunc pre_entity_invoke_;
    EntityInvokeCallbackFunc post_entity_invoke_;
};
BEDROCK_STATIC_ASSERT_SIZE(EntityRegistry, 488, 432);
