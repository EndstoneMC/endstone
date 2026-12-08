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
#include <unordered_set>

#include "bedrock/platform/threading/mutex_details.h"
#include "bedrock/resources/resource_pack_loader.h"
#include "bedrock/resources/resource_pack_stack.h"

class ResourcePackManager : public ResourcePackLoader {
public:
    [[nodiscard]] ResourcePackStack const &getStack(ResourcePackStackType stack_type) const;
    bool setStack(std::unique_ptr<ResourcePackStack> stack, ResourcePackStackType stack_type);

private:
    std::unordered_set<gsl::not_null<ResourcePackListener *>> listeners_set_;  // +240
    std::unique_ptr<ResourcePackStack> level_stack_;                           // +304
    std::unique_ptr<ResourcePackStack> global_stack_;                          // +312
    std::unique_ptr<ResourcePackStack> treatment_stack_;                       // +320
    std::unique_ptr<ResourcePackStack> base_game_stack_;                       // +328
    std::unique_ptr<PackSourceReport> loading_report_;                         // +336
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown0_;
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown1_;
    std::string locale_code_;
    bool initializing_;
    bool pending_restack_;
    bool use_global_pack_stack_;
    bool gameplay_resources_loaded_;
    Bedrock::Threading::SharedMutex full_stack_access_;
    Bedrock::NotNullNonOwnerPtr<const IContentTierManager> content_tier_manager_;
    SemVersion full_stack_min_engine_version_DEPRECATED_DONOTUSE_;  // NOLINT
};
BEDROCK_STATIC_ASSERT_SIZE(ResourcePackManager, 456, 560);
