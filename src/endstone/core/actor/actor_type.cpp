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

#include "endstone/core/actor/actor_type.h"

#include <format>

namespace endstone::core {
EndstoneActorType::EndstoneActorType(ActorTypeId id) : id_(std::move(id)) {}

ActorTypeId EndstoneActorType::getId() const
{
    return id_;
}

std::string EndstoneActorType::getTranslationKey() const
{
    return id_.getNamespace() == ActorTypeId::Minecraft ? std::format("entity.{}.name", id_.getKey())
                                                        : std::format("entity.{}.name", id_);
}
}  // namespace endstone::core
