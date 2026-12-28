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
#include <unordered_map>

#include "bedrock/entity/weak_entity_ref.h"
#include "bedrock/world/container.h"
#include "endstone/inventory/inventory.h"
#include "endstone/inventory/item_type.h"

class Player;

namespace endstone::core {

class EndstoneBlock;

class EndstoneInventory : public Inventory {
public:
    [[nodiscard]] int getSize() const override;
    [[nodiscard]] int getMaxStackSize() const override;
    [[nodiscard]] std::optional<ItemStack> getItem(int index) const override;
    void setItem(int index, std::optional<ItemStack> item) override;
    std::unordered_map<int, ItemStack> addItem(std::vector<ItemStack> items) override;
    std::unordered_map<int, ItemStack> removeItem(std::vector<ItemStack> items) override;
    [[nodiscard]] std::vector<std::optional<ItemStack>> getContents() const override;
    void setContents(std::vector<std::optional<ItemStack>> items) override;
    [[nodiscard]] bool contains(ItemTypeId type) const override;
    [[nodiscard]] bool contains(const ItemStack &item) const override;
    [[nodiscard]] bool contains(const ItemStack &item, int amount) const override;
    [[nodiscard]] bool containsAtLeast(ItemTypeId type, int amount) const override;
    [[nodiscard]] bool containsAtLeast(const ItemStack &item, int amount) const override;
    [[nodiscard]] std::unordered_map<int, ItemStack> all(ItemTypeId type) const override;
    [[nodiscard]] std::unordered_map<int, ItemStack> all(const ItemStack &item) const override;
    [[nodiscard]] int first(ItemTypeId type) const override;
    [[nodiscard]] int first(const ItemStack &item) const override;
    [[nodiscard]] int firstEmpty() const override;
    [[nodiscard]] bool isEmpty() const override;
    void remove(ItemTypeId type) override;
    void remove(const ItemStack &item) override;
    void clear(int index) override;
    void clear() override;

protected:
    [[nodiscard]] virtual ::Container &getHandle() const = 0;

private:
    [[nodiscard]] int first(const ItemStack &item, bool with_amount) const;
    [[nodiscard]] int firstPartial(const ItemStack &item) const;
};

class EndstoneBlockInventory final : public EndstoneInventory {
public:
    EndstoneBlockInventory(const NotNull<EndstoneBlock> &block, const ::Container &container)
        : block_(block), identity_(reinterpret_cast<std::uintptr_t>(&container)),
          runtime_id_(container.getContainerRuntimeId()), size_(container.getContainerSize())
    {
    }

    [[nodiscard]] static ::Container *resolve(const EndstoneBlock &block);
    [[nodiscard]] bool isValid() const;

protected:
    [[nodiscard]] ::Container &getHandle() const override;

private:
    [[nodiscard]] ::Container *tryGetHandle() const;
    NotNull<EndstoneBlock> block_;
    std::uintptr_t identity_;
    ContainerRuntimeId runtime_id_;
    int size_;
};

class EndstoneEnderChest : public EndstoneInventory {
public:
    explicit EndstoneEnderChest(::Player &player);

protected:
    [[nodiscard]] ::Container &getHandle() const override;

private:
    [[nodiscard]] ::Player &getPlayer() const;

    WeakEntityRef player_;
};

}  // namespace endstone::core
