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

#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "endstone/core/inventory/meta/book_meta.h"
#include "endstone/core/inventory/meta/writable_book_meta.h"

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

std::vector<std::string> pagesOf(int count)
{
    return std::vector<std::string>(count, "page");
}

std::string messageOf(const std::function<void()> &call)
{
    try {
        call();
    }
    catch (const std::invalid_argument &e) {
        return e.what();
    }
    return "";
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

TEST(BookMetaTest, BookWithoutGenerationReadsOriginal)
{
    EndstoneBookMeta meta{nullptr};
    EXPECT_FALSE(meta.hasGeneration());
    EXPECT_EQ(meta.getGeneration(), BookMeta::Generation::Original);
}

TEST(BookMetaTest, OriginalGenerationIsNoGeneration)
{
    EndstoneBookMeta meta{nullptr};
    meta.setGeneration(BookMeta::Generation::Original);
    EXPECT_FALSE(meta.hasGeneration());
    EXPECT_EQ(meta.getGeneration(), BookMeta::Generation::Original);
}

TEST(BookMetaTest, GenerationReadsBackAndNulloptClearsIt)
{
    EndstoneBookMeta meta{nullptr};
    meta.setGeneration(BookMeta::Generation::CopyOfCopy);
    EXPECT_TRUE(meta.hasGeneration());
    EXPECT_EQ(meta.getGeneration(), BookMeta::Generation::CopyOfCopy);
    meta.setGeneration(std::nullopt);
    EXPECT_FALSE(meta.hasGeneration());
    EXPECT_EQ(meta.getGeneration(), BookMeta::Generation::Original);
}

TEST(BookMetaTest, SetPagesWithEmptyListRemovesThePages)
{
    EndstoneBookMeta meta{nullptr};
    meta.setPages(pagesOf(2));
    EXPECT_TRUE(meta.hasPages());
    EXPECT_FALSE(meta.isEmpty());
    meta.setPages(std::vector<std::string>{});
    EXPECT_FALSE(meta.hasPages());
    EXPECT_EQ(meta.getPageCount(), 0);
    EXPECT_TRUE(meta.isEmpty());
}

TEST(BookMetaTest, AddingNoPagesLeavesNoPageList)
{
    EndstoneWritableBookMeta meta{nullptr};
    meta.addPage(std::vector<std::string>{});
    EXPECT_TRUE(meta.isEmpty());
    meta.addPage({"a"});
    EXPECT_FALSE(meta.isEmpty());
    meta.setPages(std::vector<std::string>{});
    EXPECT_TRUE(meta.isEmpty());
}

TEST(BookMetaTest, WritableBookKeepsAtMostFiftyPages)
{
    EndstoneWritableBookMeta meta{nullptr};
    meta.addPage(pagesOf(60));
    EXPECT_EQ(meta.getPageCount(), 50);
    meta.setPages(pagesOf(70));
    EXPECT_EQ(meta.getPageCount(), 50);
}

TEST(BookMetaTest, WrittenBookKeepsAtMostFiftyPages)
{
    EndstoneBookMeta meta{nullptr};
    meta.addPage(pagesOf(60));
    EXPECT_EQ(meta.getPageCount(), 50);
}

TEST(BookMetaTest, InvalidPageNumberThrowsInvalidArgument)
{
    EndstoneBookMeta written{nullptr};
    EXPECT_EQ(messageOf([&] { written.getPage(1); }), "Invalid page number (1)");
    EXPECT_EQ(messageOf([&] { written.setPage(1, "a"); }), "Invalid page number (1/0)");
    written.addPage({"a"});
    EXPECT_EQ(messageOf([&] { written.getPage(0); }), "Invalid page number (0)");
    EXPECT_EQ(messageOf([&] { written.setPage(2, "a"); }), "Invalid page number (2/1)");

    EndstoneWritableBookMeta writable{nullptr};
    EXPECT_THROW(writable.getPage(1), std::invalid_argument);
    EXPECT_THROW(writable.setPage(1, "a"), std::invalid_argument);
}

TEST(BookMetaTest, SetPageReplacesAndCutsTheText)
{
    EndstoneWritableBookMeta meta{nullptr};
    meta.addPage({"a"});
    meta.setPage(1, std::string(300, 'b'));
    EXPECT_EQ(meta.getPage(1), std::string(256, 'b'));
}

TEST(BookMetaTest, WritableBooksCompareTheirPages)
{
    EndstoneWritableBookMeta none{nullptr};
    EndstoneWritableBookMeta first{nullptr};
    EndstoneWritableBookMeta second{nullptr};
    first.addPage({"a"});
    second.addPage({"a"});
    EXPECT_TRUE(first.equalsCommon(second));
    second.addPage({"b"});
    EXPECT_FALSE(first.equalsCommon(second));
    EXPECT_FALSE(first.equalsCommon(none));
    EXPECT_FALSE(none.equalsCommon(first));
    EXPECT_TRUE(none.equalsCommon(EndstoneWritableBookMeta{nullptr}));
}

TEST(BookMetaTest, WrittenBooksCompareEveryField)
{
    EndstoneBookMeta a{nullptr};
    EndstoneBookMeta b{nullptr};
    EXPECT_TRUE(a.equalsCommon(b));
    EXPECT_TRUE(a.setTitle("t"));
    EXPECT_FALSE(a.equalsCommon(b));
    EXPECT_TRUE(b.setTitle("t"));
    EXPECT_TRUE(a.equalsCommon(b));
    a.setAuthor("x");
    EXPECT_FALSE(a.equalsCommon(b));
    b.setAuthor("x");
    a.setGeneration(BookMeta::Generation::CopyOfOriginal);
    EXPECT_FALSE(a.equalsCommon(b));
    b.setGeneration(BookMeta::Generation::CopyOfOriginal);
    a.addPage({"p"});
    EXPECT_FALSE(a.equalsCommon(b));
    b.addPage({"p"});
    EXPECT_TRUE(a.equalsCommon(b));
}

TEST(BookMetaTest, WrittenAndWritableBooksOnlyCompareAsEqualWhenBookIsEmpty)
{
    EndstoneBookMeta written{nullptr};
    EndstoneWritableBookMeta writable{nullptr};
    EXPECT_TRUE(written.equalsCommon(writable));
    EXPECT_TRUE(writable.equalsCommon(written));
    EXPECT_TRUE(written.notUncommon(writable));
    EXPECT_TRUE(writable.notUncommon(written));

    writable.addPage({"a"});
    EXPECT_TRUE(written.equalsCommon(writable));
    EXPECT_TRUE(written.notUncommon(writable));
    EXPECT_FALSE(writable.notUncommon(written));

    EXPECT_TRUE(written.setTitle("t"));
    EXPECT_FALSE(written.notUncommon(writable));
    EXPECT_FALSE(writable.notUncommon(written));
}

TEST(BookMetaTest, EmptyWritableBookIsUncommonToAWrittenBookWithAuthor)
{
    EndstoneBookMeta written{nullptr};
    EndstoneWritableBookMeta writable{nullptr};
    written.setAuthor("x");
    EXPECT_TRUE(writable.notUncommon(written));
    EXPECT_FALSE(written.notUncommon(writable));
}

TEST(BookMetaTest, CopyingBetweenBookTypesKeepsThePages)
{
    auto written = std::make_shared<EndstoneBookMeta>(nullptr);
    written->addPage({"a", "b"});
    ASSERT_TRUE(written->setTitle("t"));
    EndstoneWritableBookMeta writable{Nullable<ItemMeta>{written}};
    EXPECT_EQ(writable.getPages(), (std::vector<std::string>{"a", "b"}));

    EndstoneBookMeta back{Nullable<ItemMeta>{std::make_shared<EndstoneWritableBookMeta>(writable)}};
    EXPECT_EQ(back.getPages(), (std::vector<std::string>{"a", "b"}));
    EXPECT_FALSE(back.hasTitle());
}

TEST(BookMetaTest, CopyingABookWithoutPagesLeavesNoPageList)
{
    auto written = std::make_shared<EndstoneBookMeta>(nullptr);
    EndstoneWritableBookMeta writable{Nullable<ItemMeta>{written}};
    EXPECT_TRUE(writable.isEmpty());
    EndstoneBookMeta back{Nullable<ItemMeta>{std::make_shared<EndstoneWritableBookMeta>(writable)}};
    EXPECT_TRUE(back.isEmpty());
}

TEST(BookMetaTest, CopyingAWrittenBookKeepsEveryField)
{
    auto written = std::make_shared<EndstoneBookMeta>(nullptr);
    ASSERT_TRUE(written->setTitle("t"));
    written->setAuthor("x");
    written->setGeneration(BookMeta::Generation::CopyOfCopy);
    written->addPage({"p"});
    EndstoneBookMeta copy{Nullable<ItemMeta>{written}};
    EXPECT_TRUE(copy.equalsCommon(*written));
    EXPECT_EQ(copy.getGeneration(), BookMeta::Generation::CopyOfCopy);
}

TEST(BookMetaTest, WrittenAndWritableBooksCompareTheirCommonFields)
{
    EndstoneBookMeta written{nullptr};
    EndstoneWritableBookMeta writable{nullptr};
    EXPECT_TRUE(written.equalsCommon(writable));
    EXPECT_TRUE(writable.equalsCommon(written));
    written.setDisplayName("name");
    EXPECT_FALSE(written.equalsCommon(writable));
    EXPECT_FALSE(writable.equalsCommon(written));
    writable.setDisplayName("name");
    EXPECT_TRUE(written.equalsCommon(writable));
    writable.setRepairCost(3);
    EXPECT_FALSE(written.equalsCommon(writable));
    EXPECT_FALSE(writable.equalsCommon(written));
}

TEST(BookMetaTest, WritableBookCopiesCommonFieldsFromWrittenBook)
{
    const auto written = std::make_shared<EndstoneBookMeta>(nullptr);
    written->setDisplayName("name");
    written->setLore(std::vector<std::string>{"a", "b"});
    written->setRepairCost(2);
    written->setDamage(5);
    written->setUnbreakable(true);
    EndstoneWritableBookMeta writable{written};
    EXPECT_EQ(writable.getDisplayName(), "name");
    EXPECT_EQ(writable.getLore(), (std::vector<std::string>{"a", "b"}));
    EXPECT_EQ(writable.getRepairCost(), 2);
    EXPECT_EQ(writable.getDamage(), 5);
    EXPECT_TRUE(writable.isUnbreakable());
    EXPECT_TRUE(written->equalsCommon(writable));
}
}  // namespace endstone::core
