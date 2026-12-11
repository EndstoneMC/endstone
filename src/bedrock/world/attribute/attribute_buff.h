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

#include <optional>

#include "bedrock/bedrock.h"
#include "bedrock/world/actor/actor_damage_cause.h"
#include "bedrock/world/actor/actor_damage_source.h"
#include "bedrock/world/actor/hurt_effects_settings.h"
#include "bedrock/world/attribute/amplifier.h"
#include "bedrock/world/effect/effect_duration.h"

enum class AttributeBuffType : int {
    Hunger = 0,
    Saturation = 1,
    Regeneration = 2,
    Heal = 3,
    Harm = 4,
    Magic = 5,
    Wither = 6,
    Poison = 7,
    FatalPoison = 8,
    SelfHeal = 9,
    SelfDestruct = 10,
    TotemOfUndying = 11,
    Unknown = 12,
    None = 13,
};

class AttributeBuff {
public:
    virtual ~AttributeBuff() = default;
    [[nodiscard]] virtual bool isInstantaneous() const = 0;
    [[nodiscard]] virtual bool isSerializable() const = 0;
    virtual void setDurationAmplifier(std::shared_ptr<const Amplifier>);

    [[nodiscard]] float getAmount() const;
    [[nodiscard]] AttributeBuffType getType() const;
    [[nodiscard]] ActorDamageCause getCause() const;
    [[nodiscard]] const ActorDamageSource &getSource() const { return *source_; }
    [[nodiscard]] const std::optional<HurtEffectsSettings> &getHurtEffectsSettings() const
    {
        return hurt_effects_settings_;
    }
    bool operator==(const AttributeBuff &) const;
    void setValueAmplifier(std::shared_ptr<const Amplifier>);
    void setAmplificationAmount(int, float);
    void setSource(Actor *);
    [[nodiscard]] std::size_t getId() const;
    void setId(std::size_t);
    [[nodiscard]] int getOperand() const;
    void setOperand(int);
    static ActorDamageCause buffTypeToDamageCause(AttributeBuffType);

protected:
    AttributeBuff(float, int, AttributeBuffType);
    AttributeBuff(float, int, const ActorDamageSource &, AttributeBuffType, const std::optional<HurtEffectsSettings> &);

    float amount_;
    AttributeBuffType type_;
    std::shared_ptr<const ActorDamageSource> source_;
    std::optional<HurtEffectsSettings> hurt_effects_settings_;
    std::shared_ptr<const Amplifier> value_amplifier_;
    std::shared_ptr<const Amplifier> duration_amplifier_;
    float scale_;
    int amplification_;
    size_t id_;
    int operand_;
};
static_assert(sizeof(AttributeBuff) == 120);

class InstantaneousAttributeBuff : public AttributeBuff {
public:
    InstantaneousAttributeBuff(float, AttributeBuffType);
    InstantaneousAttributeBuff(float, const ActorDamageSource &, const std::optional<HurtEffectsSettings> &);
    [[nodiscard]] bool isInstantaneous() const override;
    [[nodiscard]] bool isSerializable() const override;
};
static_assert(sizeof(InstantaneousAttributeBuff) == 120);

class TemporalAttributeBuff : public AttributeBuff {
public:
    [[nodiscard]] virtual bool shouldBuff() const = 0;
    [[nodiscard]] virtual bool isComplete() const = 0;
    [[nodiscard]] bool isInstantaneous() const override = 0;
    [[nodiscard]] bool isSerializable() const override = 0;
    void setDurationAmplifier(std::shared_ptr<const Amplifier>) override = 0;

private:
    EffectDuration duration_;
    int life_timer_;
    float base_amount_;
    bool is_serializable_;
};
BEDROCK_STATIC_ASSERT_SIZE(TemporalAttributeBuff, 136, 136);
