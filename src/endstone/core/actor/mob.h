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

#include "bedrock/world/actor/mob.h"
#include "bedrock/world/effect/mob_effect.h"
#include "bedrock/world/effect/mob_effect_instance.h"
#include "endstone/actor/mob.h"
#include "endstone/core/actor/actor.h"

namespace endstone::core {
template <typename Interface, typename Handle>
    requires std::is_base_of_v<Mob, Interface> && std::is_base_of_v<::Mob, Handle>
class EndstoneMobBase : public EndstoneActorBase<Interface, Handle> {
    using Base = EndstoneActorBase<Interface, Handle>;

public:
    using Base::Base;

    void setRotation(float yaw, float pitch) override
    {
        Base::setRotation(yaw, pitch);
        Base::getHandle().setYBodyRotation(yaw);
    }

    bool teleport(const Location &location) override
    {
        Preconditions::checkArgument(location.getDimension() != nullptr, "Target dimension cannot be null.");
        if (getHealth() == 0) {
            return false;
        }
        return Base::teleport(location);
    }

    [[nodiscard]] bool isGliding() const override { return Base::getHandle().isGliding(); }

    [[nodiscard]] bool isSwimming() const override { return Base::getHandle().isSwimming(); }

    [[nodiscard]] int getHealth() const override { return Base::getHandle().getHealth(); }

    void setHealth(int health) const override
    {
        Preconditions::checkArgument(health >= 0 && health <= getMaxHealth(),  //
                                     "Health value ({}) must be between 0 and {}.", health, getMaxHealth());
        auto mutable_attr = Base::getHandle().getMutableAttribute("minecraft:health");
        Preconditions::checkState(mutable_attr.isValid(), "Attribute not found: minecraft:health.");
        mutable_attr->setCurrentValue(static_cast<float>(health));
    }

    [[nodiscard]] int getMaxHealth() const override { return Base::getHandle().getMaxHealth(); }

    void setMaxHealth(int health) const override
    {
        Preconditions::checkArgument(health > 0, "Max health amount ({}) must be greater than 0", health);
        auto mutable_attr = Base::getHandle().getMutableAttribute("minecraft:health");
        Preconditions::checkState(mutable_attr.isValid(), "Attribute not found: minecraft:health.");
        mutable_attr->setMaxValue(static_cast<float>(health));
    }

    bool addEffect(const Effect &effect) override
    {
        Preconditions::checkState(Base::getServer().isPrimaryThread(),
                                  "Effects can only be added from the server thread.");
        const auto *mob_effect = getMobEffect(effect.getType());
        Preconditions::checkArgument(mob_effect != nullptr, "Unknown effect type: {}", effect.getType());
        const ::MobEffectInstance instance{mob_effect->getId(),   ::EffectDuration{effect.getDuration()},
                                           effect.getAmplifier(), effect.isAmbient(),
                                           effect.hasParticles(), false};
        const auto before = getEffect(effect.getType());
        Base::getHandle().addEffect(instance);
        return getEffect(effect.getType()) != before;
    }

    bool addEffects(const std::vector<Effect> &effects) override
    {
        bool success = true;
        for (const auto &effect : effects) {
            success &= addEffect(effect);
        }
        return success;
    }

    void removeEffect(EffectId type) override
    {
        const auto *mob_effect = getMobEffect(type);
        Preconditions::checkArgument(mob_effect != nullptr, "Unknown effect type: {}", type);
        Base::getHandle().removeEffect(static_cast<int>(mob_effect->getId()));
    }

    bool clearActiveEffects() override
    {
        const auto before = getActiveEffects();
        Base::getHandle().removeAllEffects();
        return getActiveEffects() != before;
    }

    [[nodiscard]] bool hasEffect(EffectId type) const override { return getEffect(type).has_value(); }

    [[nodiscard]] std::optional<Effect> getEffect(EffectId type) const override
    {
        const auto *mob_effect = getMobEffect(type);
        if (mob_effect == nullptr) {
            return std::nullopt;
        }
        const auto *instance = Base::getHandle().getEffect(mob_effect->getId());
        if (instance == nullptr) {
            return std::nullopt;
        }
        return fromMinecraft(*mob_effect, *instance);
    }

    [[nodiscard]] std::vector<Effect> getActiveEffects() const override
    {
        std::vector<Effect> effects;
        for (const auto &instance : Base::getHandle().getAllEffects()) {
            if (instance.getId() == ::MobEffectInstance::NO_EFFECT) {
                continue;
            }
            if (const auto *mob_effect = ::MobEffect::getById(instance.getId()); mob_effect) {
                effects.push_back(fromMinecraft(*mob_effect, instance));
            }
        }
        return effects;
    }

private:
    static const ::MobEffect *getMobEffect(const EffectId &type)
    {
        if (type.getNamespace() != EffectId::Minecraft) {
            return nullptr;
        }
        const auto *mob_effect = ::MobEffect::getByName(std::string{type.getKey()});
        if (mob_effect == nullptr || mob_effect->getId() == ::MobEffectInstance::NO_EFFECT) {
            return nullptr;
        }
        return mob_effect;
    }

    static Effect fromMinecraft(const ::MobEffect &mob_effect, const ::MobEffectInstance &instance)
    {
        return {EffectId::minecraft(mob_effect.getResourceName()), instance.getDuration().getValue(),
                instance.getAmplifier(), instance.isAmbient(), instance.isEffectVisible()};
    }
};

class EndstoneMob : public EndstoneMobBase<Mob, ::Mob> {
public:
    using EndstoneMobBase::EndstoneMobBase;
};
}  // namespace endstone::core
