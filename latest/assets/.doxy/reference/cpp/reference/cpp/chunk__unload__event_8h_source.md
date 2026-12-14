

# File chunk\_unload\_event.h

[**File List**](files.md) **>** [**chunk**](dir_7eabd153c13720ffd29490c98a6f4dde.md) **>** [**chunk\_unload\_event.h**](chunk__unload__event_8h.md)

[Go to the documentation of this file](chunk__unload__event_8h.md)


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

#include "endstone/event/chunk/chunk_event.h"

namespace endstone {

class ChunkUnloadEvent : public ChunkEvent {
public:
    ENDSTONE_EVENT(ChunkUnloadEvent);

    explicit ChunkUnloadEvent(const NotNull<Chunk> &chunk) : ChunkEvent(chunk) {}
    ~ChunkUnloadEvent() override = default;
};

}  // namespace endstone
```


