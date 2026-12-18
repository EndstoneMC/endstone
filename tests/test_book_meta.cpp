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

#include <optional>
#include <string>

#include <gtest/gtest.h>

#include "endstone/core/inventory/meta/book_meta.h"

namespace endstone::core {
namespace {
const std::string euro = "\xE2\x82\xAC";

std::string repeat(const std::string &unit, int count)
{
    std::string text;
    for (int i = 0; i < count; ++i) {
        text += unit;
    }
    return text;
}
}  // namespace

TEST(BookMetaTest, PageIsCutOnCharacterBoundary)
{
    EndstoneBookMeta meta{nullptr};
    const auto euros = repeat(euro, 86);
    meta.addPage({euros});
    EXPECT_EQ(meta.getPage(1), repeat(euro, 85));
}

TEST(BookMetaTest, PageWithinLimitIsKept)
{
    EndstoneBookMeta meta{nullptr};
    const auto text = std::string(256, 'a');
    meta.addPage({text});
    EXPECT_EQ(meta.getPage(1), text);
}

TEST(BookMetaTest, TitleOverLimitIsRefused)
{
    EndstoneBookMeta meta{nullptr};
    EXPECT_TRUE(meta.setTitle("short"));
    EXPECT_FALSE(meta.setTitle(repeat(euro, 6)));
    EXPECT_EQ(meta.getTitle(), "short");
}

TEST(BookMetaTest, TitleAtLimitIsSetAndNulloptClearsIt)
{
    EndstoneBookMeta meta{nullptr};
    EXPECT_TRUE(meta.setTitle(std::string(16, 'a')));
    EXPECT_EQ(meta.getTitle(), std::string(16, 'a'));
    EXPECT_TRUE(meta.setTitle(std::nullopt));
    EXPECT_FALSE(meta.hasTitle());
}

TEST(BookMetaTest, UntitledBookReadsNoTitleAndNoAuthor)
{
    EndstoneBookMeta meta{nullptr};
    EXPECT_FALSE(meta.hasTitle());
    EXPECT_FALSE(meta.hasAuthor());
    EXPECT_EQ(meta.getTitle(), std::nullopt);
    EXPECT_EQ(meta.getAuthor(), std::nullopt);
}

TEST(BookMetaTest, TitleAndAuthorReadBack)
{
    EndstoneBookMeta meta{nullptr};
    EXPECT_TRUE(meta.setTitle("Title"));
    meta.setAuthor("Author");
    EXPECT_EQ(meta.getTitle(), "Title");
    EXPECT_EQ(meta.getAuthor(), "Author");
}
}  // namespace endstone::core
