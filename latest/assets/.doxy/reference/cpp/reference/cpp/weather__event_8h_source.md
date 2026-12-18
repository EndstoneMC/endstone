

# File weather\_event.h

[**File List**](files.md) **>** [**endstone**](dir_6cf277b678674f97c7a2b6b3b2447b33.md) **>** [**event**](dir_f1d783c0ad83ee143d16e768ebca51c8.md) **>** [**weather**](dir_7fcf87d2683114df01ea446fea23c187.md) **>** [**weather\_event.h**](weather__event_8h.md)

[Go to the documentation of this file](weather__event_8h.md)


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

#include "endstone/event/event.h"
#include "endstone/level/level.h"
#include "endstone/util/pointers.h"

namespace endstone {

class WeatherEvent : public Event {
public:
    explicit WeatherEvent(const NotNull<Level> &level) : level_(level) {};
    ~WeatherEvent() override = default;

    [[nodiscard]] const NotNull<Level> &getLevel() const { return level_; }

private:
    NotNull<Level> level_;
};

}  // namespace endstone
```


