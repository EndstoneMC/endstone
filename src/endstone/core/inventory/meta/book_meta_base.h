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
#include <format>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

#include "bedrock/world/item/written_book_item.h"
#include "endstone/core/inventory/meta/item_meta.h"
#include "endstone/inventory/meta/book_meta.h"

namespace endstone::core {
template <typename Derived, typename Interface>
class EndstoneBookMetaBase : public EndstoneItemMetaBase<Interface> {
    using Base = EndstoneItemMetaBase<Interface>;

public:
    explicit EndstoneBookMetaBase(const Nullable<ItemMeta> &meta) : Base(meta) {}

    explicit EndstoneBookMetaBase(const ::CompoundTag &tag) : Base(tag)
    {
        if (const auto *pages_list = tag.getList(WrittenBookItem::TAG_PAGES)) {
            pages_.emplace();
            pages_list->forEachCompoundTag([&](const ::CompoundTag &page_tag) {
                if constexpr (IsWrittenBook) {
                    pages_->emplace_back(page_tag.getString(WrittenBookItem::TAG_PAGE_TEXT));
                }
                else if (static_cast<int>(pages_->size()) < WrittenBookItem::MAX_PAGES) {
                    pages_->emplace_back(validatePage(page_tag.getString(WrittenBookItem::TAG_PAGE_TEXT)));
                }
            });
        }
    }

    [[nodiscard]] bool hasPages() const override { return pages_.has_value() && !pages_->empty(); }

    [[nodiscard]] std::string getPage(int page) const override
    {
        if (!isValidPage(page)) {
            throw std::invalid_argument(std::format("Invalid page number ({})", page));
        }
        return (*pages_)[page - 1];
    }

    void setPage(int page, std::string data) override
    {
        if (!isValidPage(page)) {
            throw std::invalid_argument(std::format("Invalid page number ({}/{})", page, getPageCount()));
        }
        (*pages_)[page - 1] = validatePage(std::move(data));
    }

    [[nodiscard]] std::vector<std::string> getPages() const override
    {
        return pages_.value_or(std::vector<std::string>{});
    }

    void setPages(std::vector<std::string> pages) override
    {
        if (pages.empty()) {
            pages_.reset();
            return;
        }
        pages_.emplace();
        addPage(std::move(pages));
    }

    void addPage(std::vector<std::string> pages) override
    {
        for (auto &page : pages) {
            page = validatePage(std::move(page));
            if (!pages_.has_value()) {
                pages_.emplace();
            }
            else if (static_cast<int>(pages_->size()) >= WrittenBookItem::MAX_PAGES) {
                return;
            }
            pages_->push_back(std::move(page));
        }
    }

    [[nodiscard]] int getPageCount() const override
    {
        return pages_.has_value() ? static_cast<int>(pages_->size()) : 0;
    }

    void applyToItem(::CompoundTag &tag) const override
    {
        Base::applyToItem(tag);
        std::unique_ptr<::ListTag> list;
        if (IsWrittenBook || pages_.has_value()) {
            const auto *previous = tag.getList(WrittenBookItem::TAG_PAGES);
            const auto &pages = pages_.value_or(std::vector<std::string>{});
            list = std::make_unique<::ListTag>();
            for (auto i = 0; i < static_cast<int>(pages.size()); ++i) {
                const auto *previous_page = previous && i < previous->size() ? previous->getCompound(i) : nullptr;
                if (previous_page && previous_page->getString(WrittenBookItem::TAG_PAGE_TEXT) == pages[i]) {
                    list->add(previous_page->clone());
                    continue;
                }
                auto page_tag = std::make_unique<::CompoundTag>();
                page_tag->putString(WrittenBookItem::TAG_PAGE_TEXT, pages[i]);
                page_tag->putString(WrittenBookItem::TAG_PAGE_PHOTO_NAME, "");
                list->add(std::move(page_tag));
            }
        }
        tag.remove(WrittenBookItem::TAG_PAGES);
        if (list) {
            tag.put(WrittenBookItem::TAG_PAGES, std::move(list));
        }
    }

    [[nodiscard]] bool isEmpty() const override { return Base::isEmpty() && !pages_.has_value(); }

    [[nodiscard]] const std::optional<std::vector<std::string>> &getPageList() const { return pages_; }

    [[nodiscard]] NotNull<ItemMeta> clone() const override
    {
        return std::make_shared<Derived>(static_cast<const Derived &>(*this));
    }

protected:
    static std::string validatePage(std::string page)
    {
        if (page.size() > static_cast<std::size_t>(WrittenBookItem::MAX_PAGE_LENGTH)) {
            std::size_t length = WrittenBookItem::MAX_PAGE_LENGTH;
            while (length > 0 && (static_cast<unsigned char>(page[length]) & 0xC0) == 0x80) {
                --length;
            }
            page.resize(length);
        }
        return page;
    }

    [[nodiscard]] bool isValidPage(int page) const { return page > 0 && page <= getPageCount(); }

    static constexpr bool IsWrittenBook = std::is_same_v<Interface, BookMeta>;

    std::optional<std::vector<std::string>> pages_;
};
}  // namespace endstone::core
