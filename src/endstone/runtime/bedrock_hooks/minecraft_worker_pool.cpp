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

#include "bedrock/core/threading/minecraft_worker_pool.h"

#include "bedrock/symbol.h"
#include "endstone/runtime/hook.h"

void MinecraftWorkerPool::createSingletons()
{
    ENDSTONE_HOOK_CALL_ORIGINAL(&MinecraftWorkerPool::createSingletons);
    auto &async = *BEDROCK_VAR(Bedrock::NonOwnerPointer<WorkerPool> *, "MinecraftWorkerPool::ASYNC");
    if (async) {
        async->min_backlog_duration_seconds_ = 0.0F;
    }
}
