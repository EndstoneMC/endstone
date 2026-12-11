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
#include <cstring>
#include <source_location>
#include <string_view>

#include "bedrock/bedrock.h"

namespace brstd {
struct source_location {
    static source_location current(std::source_location location = std::source_location::current())
    {
        return location;
    };
    source_location(std::source_location &&location)
        : file_name_(location.file_name()), function_name_(location.function_name()), line_(location.line()),
          column_(location.column()), file_name_size_(std::strlen(file_name_)),
          function_name_size_(std::strlen(function_name_))
    {
    }

    [[nodiscard]] const char *file_name() const { return file_name_; }

    [[nodiscard]] const char *function_name() const { return function_name_; }

    [[nodiscard]] std::uint_least32_t line() const { return line_; }

    [[nodiscard]] std::uint_least32_t column() const { return column_; }

    [[nodiscard]] std::string_view file_name_view() const { return {file_name_, file_name_size_}; }

    [[nodiscard]] std::string_view function_name_view() const { return {function_name_, function_name_size_}; }

private:
    const char *const file_name_;
    const char *const function_name_;
    const std::uint_least32_t line_;
    const std::uint_least32_t column_;
    const std::uint32_t file_name_size_;
    const std::uint32_t function_name_size_;
};
}  // namespace brstd

BEDROCK_STATIC_ASSERT_SIZE(brstd::source_location, 32, 32);
