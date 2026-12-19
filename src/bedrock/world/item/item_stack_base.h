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

#include <chrono>
#include <optional>
#include <string>
#include <string_view>

#include "bedrock/shared_ptr.h"
#include "bedrock/world/item/item_descriptor.h"
#include "bedrock/world/item/vanilla_item_tag.h"
#include "bedrock/world/level/block/block_type.h"
#include "bedrock/world/level/tick.h"

class Item;
class ItemComponent;

class CompoundTag;

class ItemStackBase {
protected:
    ItemStackBase();
    explicit ItemStackBase(const Block &block, int count, const CompoundTag *user_data);
    explicit ItemStackBase(std::string_view name, int count = 1, int aux_value = 0,
                           CompoundTag const *user_data = nullptr);
    explicit ItemStackBase(Item const &item, int count = 1, int aux_value = 0, CompoundTag const *user_data = nullptr);
    ItemStackBase(const ItemStackBase &);
    ItemStackBase &operator=(const ItemStackBase &);

public:
    struct ComparisonOptions {
        bool compare_aux;
        bool compare_relevant_user_data;
        bool compare_damage;
    };

    virtual ~ItemStackBase();
    virtual void reinit(Item const &, int, int) = 0;
    virtual void reinit(Block const &, int) = 0;
    virtual void reinit(std::string_view name, int count, int aux_value) = 0;
    [[nodiscard]] ItemDescriptor getDescriptor() const;
    virtual void setNull(std::optional<std::string>);
    [[nodiscard]] virtual explicit operator bool() const;
    [[nodiscard]] virtual std::string toString() const;
    [[nodiscard]] virtual std::string toDebugString() const;

    [[nodiscard]] bool isNull() const;
    bool operator==(const ItemStackBase &) const;
    bool operator!=(const ItemStackBase &) const;
    [[nodiscard]] bool matchesItem(const ItemStackBase &) const;
    [[nodiscard]] bool sameItem(const ItemStackBase &other, const ComparisonOptions &options) const;
    [[nodiscard]] bool isStackable() const;
    [[nodiscard]] bool isStackable(const ItemStackBase &other) const;
    void set(int count);
    [[nodiscard]] bool hasTag(const ItemTag &tag) const;
    [[nodiscard]] bool hasUserData() const;
    [[nodiscard]] bool hasSameUserData(const ItemStackBase &other) const;
    void setUserData(std::unique_ptr<CompoundTag>);
    [[nodiscard]] const CompoundTag *getUserData() const;
    CompoundTag *getUserData();
    [[nodiscard]] const Item *getItem() const;
    [[nodiscard]] WeakPtr<Item> getItemPtr() const;
    [[nodiscard]] const Block *getBlock() const;
    [[nodiscard]] std::int16_t getId() const;
    [[nodiscard]] int getIdAux() const;
    [[nodiscard]] bool isBlock() const;
    [[nodiscard]] ItemComponent *getComponent(const HashedString &id) const;
    [[nodiscard]] const BlockType *getBlockType() const;
    [[nodiscard]] bool isValid_DeprecatedSeeComment() const;
    [[nodiscard]] std::uint8_t getMaxStackSize() const;
    [[nodiscard]] bool isDamageableItem() const;
    [[nodiscard]] bool isDamaged() const;
    [[nodiscard]] bool isUnbreakable() const;
    [[nodiscard]] std::int16_t getDamageValue() const;
    [[nodiscard]] bool hasDamageValue() const;
    void removeDamageValue();
    void setDamageValue(std::int16_t);
    [[nodiscard]] std::int16_t getAuxValue() const;
    void setAuxValue(std::int16_t);
    [[nodiscard]] std::string getName() const;
    [[nodiscard]] std::string getDescriptionId() const;
    [[nodiscard]] std::string getCustomName() const;
    [[nodiscard]] bool hasCustomHoverName() const;
    void deserializeComponents(IDataInput &input);
    [[nodiscard]] std::uint8_t getCount() const;  // Endstone
    [[nodiscard]] bool canPlaceOn(const Block *block) const;
    [[nodiscard]] bool canDestroy(const Block *block) const;
    bool setCanPlaceOn(const std::vector<std::string> &block_ids);
    bool setCanDestroy(const std::vector<std::string> &block_ids);
    [[nodiscard]] const std::vector<const BlockType *> &getCanPlaceOn() const;
    [[nodiscard]] const std::vector<const BlockType *> &getCanDestroy() const;
    void setWasPickedUp(bool was_picked_up);
    [[nodiscard]] bool getWasPickedUp() const;

    static const std::string TAG_DISPLAY;
    static const std::string TAG_DISPLAY_NAME;
    static const std::string TAG_LORE;
    static const std::string TAG_REPAIR_COST;
    static const std::string TAG_ENCHANTS;
    static const std::string TAG_UNBREAKABLE;
    static const std::string TAG_STORE_CAN_PLACE_ON;
    static const std::string TAG_STORE_CAN_DESTROY;
    static const std::string TAG_CHARGED_ITEM;
    static const ComparisonOptions COMPARISONOPTIONS_RELEVANTUSERDATA;
    static constexpr int ID_MASK = 0xffff;
    static constexpr int ENCHANT_MASK = 0x8000;
    static constexpr int AUX_VALUE_MASK = 0x7fff;

protected:
    void init(const BlockType &block, int count);
    void init(const Item &item, int count, int aux_value, const CompoundTag *user_data, bool do_remap);
    void init(int id, int count, int aux_value, bool do_remap);

    WeakPtr<Item> item_{nullptr};                      // +8
    std::unique_ptr<CompoundTag> user_data_{nullptr};  // +16
    const Block *block_{nullptr};                      // +24
    std::int16_t aux_value_{0};                        // +32
    std::uint8_t count_{0};                            // +34

private:
    bool valid_deprecated_see_comment_{true};
    bool _setItem(int id, bool do_remap);

protected:
    bool show_pick_up_{true};                              // +36
    bool was_picked_up_{false};                            // +37
    std::chrono::steady_clock::time_point pick_up_time_;   // +40
    std::vector<const BlockType *> can_place_on_;          // +48
    std::size_t can_place_on_hash_{0};                     // +72
    std::vector<const BlockType *> can_destroy_;           // +80
    std::size_t can_destroy_hash_{0};                      // +104
    Tick blocking_tick_{};                                 // +112
    std::unique_ptr<ItemInstance> charged_item_{nullptr};  // +120

private:
    friend class Item;
    void _updateCompareHashes();
    void _checkForItemWorldCompatibility();
    static bool _loadBlocksForCanPlaceOnCanDestroy(std::vector<const BlockType *> &block_list,
                                                   const std::string &block_name);
};
BEDROCK_STATIC_ASSERT_SIZE(ItemStackBase, 128, 128);
