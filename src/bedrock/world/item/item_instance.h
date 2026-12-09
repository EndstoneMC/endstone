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

#include "bedrock/world/item/item_stack_base.h"

class ItemInstance final : public ItemStackBase {
public:
    static const ItemInstance EMPTY_ITEM;
    ItemInstance() = default;
    explicit ItemInstance(const ItemStackBase &);
    explicit ItemInstance(const Block &block, int count, const CompoundTag *user_data);
    explicit ItemInstance(std::string_view name, int count, int aux_value, const CompoundTag *user_data);
    explicit ItemInstance(const Item &item, int count, int aux_value, const CompoundTag *user_data);
    void reinit(const Block &block, int count) override;
    void reinit(const Item &item, int count, int aux_value) override;
    void reinit(std::string_view name, int count, int aux_value) override;
    static ItemInstance fromTag(const CompoundTag &tag);
};

struct SortItemInstanceIdAux {
    bool operator()(const ItemInstance &lhs, const ItemInstance &rhs) const;
};
static_assert(sizeof(SortItemInstanceIdAux) == 1);
