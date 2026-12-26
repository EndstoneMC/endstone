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

#include "bedrock/server/console_input_reader.h"

#include "endstone/core/console/console.h"
#include "endstone/runtime/console_input.h"
#include "endstone/runtime/hook.h"

using endstone::core::EndstoneConsole;

namespace {
struct ThreadProxyArgs {
#ifndef _WIN32
    void *thread_state;
#endif
    ConsoleInputReader *reader;
};
}  // namespace

void *ConsoleInputReader::run(void *arg)
{
    auto *self = static_cast<ThreadProxyArgs *>(arg)->reader;
    auto &console = EndstoneConsole::getInstance();
    const auto reading = [&] {
        return self->read_console_ && !console.isInterrupted();
    };
    if (!endstone::runtime::readConsoleInput(self->console_input_, [&] { return console.readLine("> "); }, reading)) {
        console.printAbove("Console input stopped before a pending command could be queued.");
        self->read_console_ = false;
    }
    return ENDSTONE_HOOK_CALL_ORIGINAL(&ConsoleInputReader::run, arg);
}
