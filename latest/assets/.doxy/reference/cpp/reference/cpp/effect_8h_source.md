

# File effect.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**potion**](dir_3aeea1eb013bc4968668ceaff3f9e2f0.md) **>** [**effect.h**](effect_8h.md)

[Go to the documentation of this file](effect_8h.md)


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

#include <utility>

#include "endstone/potion/effect_type.h"

namespace endstone {
class Effect {
public:
    static constexpr int InfiniteDuration = -1;

    Effect(EffectId type, int duration, int amplifier, bool ambient = true, bool particles = true)
        : type_(std::move(type)), duration_(duration), amplifier_(amplifier), ambient_(ambient), particles_(particles)
    {
    }

    bool operator==(const Effect &other) const noexcept = default;

    [[nodiscard]] EffectId getType() const { return type_; }

    [[nodiscard]] int getDuration() const noexcept { return duration_; }

    [[nodiscard]] bool isInfinite() const noexcept { return duration_ == InfiniteDuration; }

    [[nodiscard]] int getAmplifier() const noexcept { return amplifier_; }

    [[nodiscard]] bool isAmbient() const noexcept { return ambient_; }

    [[nodiscard]] bool hasParticles() const noexcept { return particles_; }

private:
    EffectId type_;
    int duration_;
    int amplifier_;
    bool ambient_;
    bool particles_;
};
}  // namespace endstone
```


