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

enum class ObjectiveRenderType : std::uint8_t {
    Integer = 0,
    Hearts = 1,
};

class ObjectiveCriteria {
public:
    ObjectiveCriteria(const std::string &name, bool read_only, ObjectiveRenderType render_type);

    [[nodiscard]] const std::string &getName() const { return name_; }

    [[nodiscard]] bool isReadOnly() const { return read_only_; }

    [[nodiscard]] ObjectiveRenderType getRenderType() const { return render_type_; }

private:
    const std::string name_;
    const bool read_only_;
    const ObjectiveRenderType render_type_;
};
