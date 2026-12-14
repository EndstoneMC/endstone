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

#include "bedrock/entity/components/projectile_component.h"

#include <memory>
#include <vector>

#include "bedrock/entity/components/on_hit_subcomponent.h"
#include "bedrock/world/actor/actor.h"
#include "endstone/runtime/hook.h"

namespace {
struct ProjectileDescriptionComponent {
    ProjectileDescriptionComponent() = default;
    ProjectileDescriptionComponent(const ProjectileDescriptionComponent &) = delete;
    ProjectileDescriptionComponent(ProjectileDescriptionComponent &&) = default;
    ProjectileDescriptionComponent &operator=(const ProjectileDescriptionComponent &) = delete;
    ProjectileDescriptionComponent &operator=(ProjectileDescriptionComponent &&) = default;

    std::vector<std::unique_ptr<OnHitSubcomponent>> on_hit_commands;
};
}  // namespace

void ProjectileComponent::initFromDefinition(Actor &owner)
{
    ENDSTONE_HOOK_CALL_ORIGINAL(&ProjectileComponent::initFromDefinition, this, owner);
    auto &description = owner.getEntity().getOrAddComponent<ProjectileDescriptionComponent>();
    description.on_hit_commands.clear();
    for (auto *command : on_hit_commands_) {
        description.on_hit_commands.emplace_back(command);
    }
}
