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

#include <cstddef>
#include <cstdint>

namespace Bedrock {
namespace detail {
class small_vector_header {
public:
    using size_type = std::uint32_t;

protected:
    std::byte *data_;
    size_type size_;
    size_type capacity_;
};
}  // namespace detail

template <typename T>
class small_vector_base : public detail::small_vector_header {};

template <typename T, std::uint32_t N>
class small_vector : public small_vector_base<T> {
public:
    static constexpr std::uint32_t INLINE_CAPACITY = N;

private:
    // TODO(fixme): check the name
    alignas(T) std::byte inline_storage_[N * sizeof(T)];
};
}  // namespace Bedrock
