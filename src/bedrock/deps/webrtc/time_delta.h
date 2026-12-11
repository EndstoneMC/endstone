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

#include "bedrock/bedrock.h"

namespace webrtc {

namespace rtc_units_impl {
template <typename T>
class UnitBase {
private:
    std::int64_t value_;
};

template <typename T>
class RelativeUnit : public UnitBase<T> {};
}  // namespace rtc_units_impl

class TimeDelta : public rtc_units_impl::RelativeUnit<TimeDelta> {};
BEDROCK_STATIC_ASSERT_SIZE(TimeDelta, 8, 8);

}  // namespace webrtc
