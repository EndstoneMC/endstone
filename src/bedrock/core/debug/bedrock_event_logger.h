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

#include <string>
#include <string_view>

#ifdef __linux__
#include <cstdlib>  // malloc for fmt/format.h

#include <fmt/base.h>
#endif

#include "bedrock/bedrock.h"
#include "bedrock/core/file/file_stream.h"
#include "bedrock/core/file/path.h"
#include "bedrock/diagnostics/log_area.h"
#include "bedrock/platform/threading/mutex_details.h"

namespace BedrockLog {
using MessasgeId = int;
struct LogDetails {
#ifdef _WIN32
private:
    ENDSTONE_HOOK void _log(LogAreaID area, unsigned int priority, std::string_view function, int line,
                            MessasgeId message_id, std::string message);
#elif __linux__
public:
    ENDSTONE_HOOK void log_fmt(LogAreaID area, unsigned int priority, std::string_view function, int line,
                               MessasgeId message_id, fmt::string_view format, fmt::format_args args);
#endif

private:
    Bedrock::Threading::RecursiveMutex log_mutex_;
    bool log_filtering_enabled_;
    bool use_log_file_;
    bool log_file_created_;
    Core::HeapPathBuffer debug_log_file_name_;
    Core::HeapPathBuffer log_file_path_;
    Core::OutputFileStream log_file_;
    bool flush_immediate_;
    bool timestamp_;
    bool trace_;
    bool priority_;
    bool area_;
    bool thread_id_;
    bool append_;
    bool process_id_;
    bool message_id_;
    bool silent_;
    unsigned int priority_filter_;
    LogAreaFilter area_filter_;
    // ...
};
}  // namespace BedrockLog
