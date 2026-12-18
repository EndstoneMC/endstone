

# File block\_from\_to\_event.h

[**File List**](files.md) **>** [**block**](dir_992e9ad7dc69726476903ba283e33c71.md) **>** [**block\_from\_to\_event.h**](block__from__to__event_8h.md)

[Go to the documentation of this file](block__from__to__event_8h.md)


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

#include <memory>
#include <utility>

#include "endstone/event/block/block_event.h"
#include "endstone/event/cancellable.h"
#include "endstone/util/pointers.h"

namespace endstone {
class BlockFromToEvent : public Cancellable<BlockEvent> {
public:
    ENDSTONE_EVENT(BlockFromToEvent);
    explicit BlockFromToEvent(const NotNull<Block> &block, const NotNull<Block> &to_block)
        : Cancellable(block), to_(to_block)
    {
    }

    [[nodiscard]] const NotNull<Block> &getToBlock() const { return to_; }

protected:
    NotNull<Block> to_;
};

}  // namespace endstone
```


