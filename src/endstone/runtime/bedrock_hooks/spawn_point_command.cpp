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

#include "bedrock/server/commands/standard/spawn_point_command.h"

#include <utility>

#include "endstone/runtime/hook.h"

namespace endstone::runtime {
thread_local bool executing_spawn_point_command = false;

bool isExecutingSpawnPointCommand()
{
    return executing_spawn_point_command;
}
}  // namespace endstone::runtime

void SpawnPointCommand::execute(CommandOrigin const &origin, CommandOutput &output) const
{
    const auto executing = std::exchange(endstone::runtime::executing_spawn_point_command, true);
    ENDSTONE_HOOK_CALL_ORIGINAL(&SpawnPointCommand::execute, this, origin, output);
    endstone::runtime::executing_spawn_point_command = executing;
}
