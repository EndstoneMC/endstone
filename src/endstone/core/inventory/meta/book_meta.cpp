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

#include "endstone/core/inventory/meta/book_meta.h"

#include "bedrock/world/item/written_book_item.h"
#include "endstone/core/inventory/meta/writable_book_meta.h"

namespace endstone::core {
EndstoneBookMeta::EndstoneBookMeta(const Nullable<ItemMeta> &meta) : Base(meta)
{
    if (!meta) {
        return;
    }
    if (meta->as<BookMeta>()) {
        const auto m = meta.cast<EndstoneBookMeta>();
        pages_ = m->pages_;
        title_ = m->title_;
        author_ = m->author_;
        generation_ = m->generation_;
    }
    else if (meta->as<WritableBookMeta>()) {
        pages_ = meta.cast<EndstoneWritableBookMeta>()->getPageList();
    }
}

EndstoneBookMeta::EndstoneBookMeta(const ::CompoundTag &tag) : Base(tag)
{
    if (tag.contains(WrittenBookItem::TAG_TITLE)) {
        title_ = tag.getString(WrittenBookItem::TAG_TITLE);
    }
    if (tag.contains(WrittenBookItem::TAG_AUTHOR)) {
        author_ = tag.getString(WrittenBookItem::TAG_AUTHOR);
    }
    if (tag.contains(WrittenBookItem::TAG_GENERATION)) {
        generation_ = tag.getInt(WrittenBookItem::TAG_GENERATION);
    }
}

bool EndstoneBookMeta::hasTitle() const
{
    return title_.has_value();
}

std::optional<std::string> EndstoneBookMeta::getTitle() const
{
    return title_;
}

bool EndstoneBookMeta::setTitle(std::optional<std::string> title)
{
    if (!title.has_value()) {
        title_.reset();
        return true;
    }
    if (title->size() > static_cast<std::size_t>(WrittenBookItem::MAX_TITLE_LENGTH)) {
        return false;
    }
    title_ = std::move(*title);
    return true;
}

bool EndstoneBookMeta::hasAuthor() const
{
    return author_.has_value();
}

std::optional<std::string> EndstoneBookMeta::getAuthor() const
{
    return author_;
}

void EndstoneBookMeta::setAuthor(std::optional<std::string> author)
{
    author_ = std::move(author);
}

bool EndstoneBookMeta::hasGeneration() const
{
    return generation_ != 0;
}

std::optional<BookMeta::Generation> EndstoneBookMeta::getGeneration() const
{
    return static_cast<BookMeta::Generation>(generation_);
}

void EndstoneBookMeta::setGeneration(std::optional<BookMeta::Generation> generation)
{
    generation_ = generation.has_value() ? static_cast<int>(*generation) : 0;
}

void EndstoneBookMeta::applyToItem(::CompoundTag &tag) const
{
    Base::applyToItem(tag);

    tag.putString(WrittenBookItem::TAG_TITLE, title_.value_or(""));
    tag.putString(WrittenBookItem::TAG_AUTHOR, author_.value_or(""));

    tag.putInt(WrittenBookItem::TAG_GENERATION, generation_);
}

bool EndstoneBookMeta::isEmpty() const
{
    return Base::isEmpty() && isBookEmpty();
}

bool EndstoneBookMeta::equalsCommon(const ItemMeta &meta) const
{
    if (!EndstoneItemMetaBase<BookMeta>::equalsCommon(meta)) {
        return false;
    }
    if (meta.as<BookMeta>()) {
        auto &that = static_cast<const EndstoneBookMeta &>(meta);
        return title_ == that.title_ && author_ == that.author_ && pages_ == that.pages_ &&
               generation_ == that.generation_;
    }
    return true;
}

bool EndstoneBookMeta::notUncommon(const ItemMeta &meta) const
{
    return EndstoneItemMetaBase::notUncommon(meta) && (meta.as<BookMeta>() || isBookEmpty());
}

bool EndstoneBookMeta::isBookEmpty() const
{
    return !pages_.has_value() && !hasTitle() && !hasAuthor() && !hasGeneration();
}
}  // namespace endstone::core
