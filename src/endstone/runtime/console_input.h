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

#include <chrono>
#include <string>
#include <thread>

#include "bedrock/core/threading/spsc_queue.h"

namespace endstone::runtime {

// Returns false if shutdown interrupts delivery of a line already read from stdin.
template <typename ReadLine, typename Reading>
[[nodiscard]] bool readConsoleInput(SPSCQueue<std::string> &queue, ReadLine read_line, Reading reading)
{
    while (reading()) {
        const auto line = read_line();
        if (!line) {
            break;
        }
        if (line->empty()) {
            continue;
        }

        // BDS owns the bounded queue and does not signal when it frees a slot.
        // Keep this line on the reader thread until it fits, including "stop".
        while (!queue.try_enqueue(*line)) {
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
            if (!reading()) {
                return false;
            }
        }
        if (*line == "stop") {
            break;
        }
    }
    return true;
}

}  // namespace endstone::runtime
