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

namespace SharedTypes::Legacy {
enum class ActorLocation {
    Feet = 0,
    Body = 1,
    WeaponAttachPoint = 2,
    Head = 3,
    DropAttachPoint = 4,
    ExplosionPoint = 5,
    Eyes = 6,
    BreathingPoint = 7,
    Mouth = 8,
    Count = 9
};
}  // namespace SharedTypes::Legacy

using ActorLocation = SharedTypes::Legacy::ActorLocation;
