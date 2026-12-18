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

#include <optional>
#include <string>

#include "endstone/core/inventory/meta/book_meta_base.h"
#include "endstone/inventory/meta/book_meta.h"

namespace endstone::core {
class EndstoneBookMeta : public EndstoneBookMetaBase<EndstoneBookMeta, BookMeta> {
    using Base = EndstoneBookMetaBase;

public:
    explicit EndstoneBookMeta(const Nullable<ItemMeta> &meta);
    explicit EndstoneBookMeta(const ::CompoundTag &tag);

    [[nodiscard]] bool hasTitle() const override;
    [[nodiscard]] std::optional<std::string> getTitle() const override;
    bool setTitle(std::optional<std::string> title) override;
    [[nodiscard]] bool hasAuthor() const override;
    [[nodiscard]] std::optional<std::string> getAuthor() const override;
    void setAuthor(std::optional<std::string> author) override;
    [[nodiscard]] bool hasGeneration() const override;
    [[nodiscard]] std::optional<BookMeta::Generation> getGeneration() const override;
    void setGeneration(std::optional<BookMeta::Generation> generation) override;

    void applyToItem(::CompoundTag &tag) const override;
    [[nodiscard]] bool isEmpty() const override;
    [[nodiscard]] bool equalsCommon(const ItemMeta &meta) const override;
    [[nodiscard]] bool notUncommon(const ItemMeta &meta) const override;

private:
    [[nodiscard]] bool isBookEmpty() const;

    std::optional<std::string> title_;
    std::optional<std::string> author_;
    std::optional<BookMeta::Generation> generation_;
};
}  // namespace endstone::core
