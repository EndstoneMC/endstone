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

#include <cstdint>

#include <gtest/gtest.h>

#include "bedrock/world/level/chunk/level_chunk.h"

namespace {
struct Expected {
    std::uint8_t x;
    std::uint8_t z;
    std::uint16_t y;
};

struct Vector {
    std::uint32_t value;
    std::int16_t height;
    std::uint32_t next;
    Expected linux_pos;
    Expected windows_pos;
};

constexpr Vector Vectors[] = {
    {0x00000000, 16, 0x3c6ef35f, {7, 12, 11}, {7, 12, 11}},
    {0x00000000, 64, 0x3c6ef35f, {7, 12, 27}, {7, 12, 27}},
    {0x00000000, 128, 0x3c6ef35f, {7, 12, 27}, {7, 12, 27}},
    {0x00000000, 240, 0x3c6ef35f, {7, 12, 27}, {7, 12, 27}},
    {0x00000000, 384, 0x3c6ef35f, {7, 12, 27}, {7, 12, 27}},
    {0x00000001, 16, 0x3c6ef362, {8, 12, 11}, {8, 12, 11}},
    {0x00000001, 64, 0x3c6ef362, {8, 12, 27}, {8, 12, 27}},
    {0x00000001, 128, 0x3c6ef362, {8, 12, 27}, {8, 12, 27}},
    {0x00000001, 240, 0x3c6ef362, {8, 12, 27}, {8, 12, 27}},
    {0x00000001, 384, 0x3c6ef362, {8, 12, 27}, {8, 12, 27}},
    {0x7fffffff, 16, 0xbc6ef35c, {7, 12, 11}, {9, 3, 4}},
    {0x7fffffff, 64, 0xbc6ef35c, {7, 12, 27}, {9, 3, 36}},
    {0x7fffffff, 128, 0xbc6ef35c, {7, 12, 27}, {9, 3, 100}},
    {0x7fffffff, 240, 0xbc6ef35c, {7, 12, 59}, {9, 3, 4}},
    {0x7fffffff, 384, 0xbc6ef35c, {7, 12, 155}, {9, 3, 100}},
    {0x80000000, 16, 0xbc6ef35f, {7, 12, 11}, {9, 3, 4}},
    {0x80000000, 64, 0xbc6ef35f, {7, 12, 27}, {9, 3, 36}},
    {0x80000000, 128, 0xbc6ef35f, {7, 12, 27}, {9, 3, 100}},
    {0x80000000, 240, 0xbc6ef35f, {7, 12, 59}, {9, 3, 4}},
    {0x80000000, 384, 0xbc6ef35f, {7, 12, 155}, {9, 3, 100}},
    {0xffffffff, 16, 0x3c6ef35c, {7, 12, 11}, {7, 12, 11}},
    {0xffffffff, 64, 0x3c6ef35c, {7, 12, 27}, {7, 12, 27}},
    {0xffffffff, 128, 0x3c6ef35c, {7, 12, 27}, {7, 12, 27}},
    {0xffffffff, 240, 0x3c6ef35c, {7, 12, 27}, {7, 12, 27}},
    {0xffffffff, 384, 0x3c6ef35c, {7, 12, 27}, {7, 12, 27}},
    {0x12345678, 16, 0x730bf6c7, {1, 13, 2}, {1, 13, 2}},
    {0x12345678, 64, 0x730bf6c7, {1, 13, 2}, {1, 13, 2}},
    {0x12345678, 128, 0x730bf6c7, {1, 13, 66}, {1, 13, 66}},
    {0x12345678, 240, 0x730bf6c7, {1, 13, 162}, {1, 13, 162}},
    {0x12345678, 384, 0x730bf6c7, {1, 13, 66}, {1, 13, 66}},
    {0xdeadbeef, 16, 0xd878302c, {11, 12, 14}, {5, 3, 1}},
    {0xdeadbeef, 64, 0xd878302c, {11, 12, 30}, {5, 3, 33}},
    {0xdeadbeef, 128, 0xd878302c, {11, 12, 30}, {5, 3, 97}},
    {0xdeadbeef, 240, 0xd878302c, {11, 12, 174}, {5, 3, 129}},
    {0xdeadbeef, 384, 0xd878302c, {11, 12, 30}, {5, 3, 225}},
    {0x52e17fd9, 16, 0x351372ea, {10, 12, 4}, {10, 12, 4}},
    {0x52e17fd9, 64, 0x351372ea, {10, 12, 4}, {10, 12, 4}},
    {0x52e17fd9, 128, 0x351372ea, {10, 12, 68}, {10, 12, 68}},
    {0x52e17fd9, 240, 0x351372ea, {10, 12, 36}, {10, 12, 36}},
    {0x52e17fd9, 384, 0x351372ea, {10, 12, 324}, {10, 12, 324}},
    {0x822a87dc, 16, 0xc2ee8af3, {12, 2, 11}, {4, 13, 4}},
    {0x822a87dc, 64, 0xc2ee8af3, {12, 2, 59}, {4, 13, 4}},
    {0x822a87dc, 128, 0xc2ee8af3, {12, 2, 59}, {4, 13, 68}},
    {0x822a87dc, 240, 0xc2ee8af3, {12, 2, 235}, {4, 13, 68}},
    {0x822a87dc, 384, 0xc2ee8af3, {12, 2, 187}, {4, 13, 68}},
    {0x9eba409f, 16, 0x189db53c, {15, 13, 7}, {15, 13, 7}},
    {0x9eba409f, 64, 0x189db53c, {15, 13, 39}, {15, 13, 39}},
    {0x9eba409f, 128, 0x189db53c, {15, 13, 39}, {15, 13, 39}},
    {0x9eba409f, 240, 0x189db53c, {15, 13, 135}, {15, 13, 135}},
    {0x9eba409f, 384, 0x189db53c, {15, 13, 39}, {15, 13, 39}},
    {0xcc73abe9, 16, 0xa1c9f71a, {6, 13, 2}, {10, 2, 13}},
    {0xcc73abe9, 64, 0xa1c9f71a, {6, 13, 50}, {10, 2, 13}},
    {0xcc73abe9, 128, 0xa1c9f71a, {6, 13, 114}, {10, 2, 13}},
    {0xcc73abe9, 240, 0xa1c9f71a, {6, 13, 34}, {10, 2, 29}},
    {0xcc73abe9, 384, 0xa1c9f71a, {6, 13, 370}, {10, 2, 269}},
    {0x022bbed8, 16, 0x42f22fe7, {9, 11, 12}, {9, 11, 12}},
    {0x022bbed8, 64, 0x42f22fe7, {9, 11, 60}, {9, 11, 60}},
    {0x022bbed8, 128, 0x42f22fe7, {9, 11, 60}, {9, 11, 60}},
    {0x022bbed8, 240, 0x42f22fe7, {9, 11, 204}, {9, 11, 204}},
    {0x022bbed8, 384, 0x42f22fe7, {9, 11, 60}, {9, 11, 60}},
    {0x43d283ef, 16, 0x07e67f2c, {11, 15, 9}, {11, 15, 9}},
    {0x43d283ef, 64, 0x07e67f2c, {11, 15, 57}, {11, 15, 57}},
    {0x43d283ef, 128, 0x07e67f2c, {11, 15, 121}, {11, 15, 121}},
    {0x43d283ef, 240, 0x07e67f2c, {11, 15, 25}, {11, 15, 25}},
    {0x43d283ef, 384, 0x07e67f2c, {11, 15, 121}, {11, 15, 121}},
    {0xfb9c9161, 16, 0x2f44a782, {0, 9, 1}, {0, 9, 1}},
    {0xfb9c9161, 64, 0x2f44a782, {0, 9, 17}, {0, 9, 17}},
    {0xfb9c9161, 128, 0x2f44a782, {0, 9, 81}, {0, 9, 81}},
    {0xfb9c9161, 240, 0x2f44a782, {0, 9, 145}, {0, 9, 145}},
    {0xfb9c9161, 384, 0x2f44a782, {0, 9, 337}, {0, 9, 337}},
    {0x27a004fd, 16, 0xb34f0256, {5, 0, 3}, {11, 15, 12}},
    {0x27a004fd, 64, 0xb34f0256, {5, 0, 19}, {11, 15, 44}},
    {0x27a004fd, 128, 0xb34f0256, {5, 0, 83}, {11, 15, 44}},
    {0x27a004fd, 240, 0xb34f0256, {5, 0, 195}, {11, 15, 108}},
    {0x27a004fd, 384, 0xb34f0256, {5, 0, 339}, {11, 15, 300}},
    {0xd278fadc, 16, 0xb3d9e3f3, {12, 8, 6}, {4, 7, 9}},
    {0xd278fadc, 64, 0xb3d9e3f3, {12, 8, 54}, {4, 7, 9}},
    {0xd278fadc, 128, 0xb3d9e3f3, {12, 8, 118}, {4, 7, 9}},
    {0xd278fadc, 240, 0xb3d9e3f3, {12, 8, 230}, {4, 7, 73}},
    {0xd278fadc, 384, 0xb3d9e3f3, {12, 8, 374}, {4, 7, 265}},
};
}  // namespace

TEST(RandomTickSamplerTest, StepsTheValueAsBedrockDoes)
{
    for (const auto &v : Vectors) {
        EXPECT_EQ(LevelChunk::nextRandomTickValue(v.value), v.next) << std::hex << v.value;
    }
}

TEST(RandomTickSamplerTest, PicksTheBlockBedrockReads)
{
    for (const auto &v : Vectors) {
#ifdef _WIN32
        const auto &expected = v.windows_pos;
#else
        const auto &expected = v.linux_pos;
#endif
        const auto pos = LevelChunk::getRandomTickPos(v.next, v.height);
        EXPECT_EQ(pos.x, expected.x) << std::hex << v.next << std::dec << " " << v.height;
        EXPECT_EQ(pos.z, expected.z) << std::hex << v.next << std::dec << " " << v.height;
        EXPECT_EQ(pos.y, expected.y) << std::hex << v.next << std::dec << " " << v.height;
    }
}
