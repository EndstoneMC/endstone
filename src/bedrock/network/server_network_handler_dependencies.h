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
#include <string>

#include "bedrock/bedrock.h"
#include "bedrock/core/utility/non_owner_pointer.h"
#include "bedrock/forward.h"
#include "bedrock/server/server_text_settings.h"

struct ServerNetworkHandlerDependencies {
    // TODO(fixme): check the name
    std::unique_ptr<std::uint64_t> unknown_polymorphic_;
    // TODO(fixme): check the name
    std::unique_ptr<ServerTextSettings> server_text_settings_;
    // TODO(fixme): check the name
    Bedrock::NonOwnerPointer<std::uint64_t> unknown_non_owner_;
    // TODO(fixme): check the name
    bool unknown_flag_;
    // TODO(fixme): check the name
    std::string unknown_strings_[4];
    // TODO(fixme): check the name
    std::uint64_t unknown_tail_[2];
};
BEDROCK_STATIC_ASSERT_SIZE(ServerNetworkHandlerDependencies, 192, 160);
