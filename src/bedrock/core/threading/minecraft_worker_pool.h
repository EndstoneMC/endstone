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

#include <cstdint>
#include <memory>
#include <optional>
#include <string_view>

#include "bedrock/bedrock.h"
#include "bedrock/core/threading/worker_pool.h"
#include "bedrock/core/utility/non_owner_pointer.h"
#include "bedrock/forward.h"
#include "bedrock/platform/threading/thread_util.h"
#include "bedrock/profiler/profiler_common.h"

struct ThreadConfiguration {
    Bedrock::Threading::OSThreadPriority priority;
    std::optional<std::uint64_t> core_affinity_mask;
    std::int32_t ideal_core;
};
BEDROCK_STATIC_ASSERT_SIZE(ThreadConfiguration, 32, 32);

struct WorkerConfiguration : ThreadConfiguration {
    std::uint32_t num_workers;
};
BEDROCK_STATIC_ASSERT_SIZE(WorkerConfiguration, 40, 32);

Bedrock::NonOwnerPointer<WorkerPool> createWorkerPool(std::string_view name, Core::Profile::ThreadFrameType frame_type,
                                                      const WorkerConfiguration &config,
                                                      std::shared_ptr<Bedrock::WorkerPoolHandleInterface> &dest_handle);

class MinecraftWorkerPool {
public:
    ENDSTONE_HOOK static void createSingletons();
};
