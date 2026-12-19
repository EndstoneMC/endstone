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

#include "endstone/event/cancellable.h"
#include "endstone/event/player/player_event.h"
#include "endstone/inventory/meta/book_meta.h"

namespace endstone {

/**
 * @brief Called when a player edits or signs a book and quill item. If the event is cancelled, no changes are made to
 * the BookMeta.
 */
class PlayerEditBookEvent : public Cancellable<PlayerEvent> {
public:
    ENDSTONE_EVENT(PlayerEditBookEvent);

    PlayerEditBookEvent(const NotNull<Player> &player, int slot, const NotNull<BookMeta> &previous_book_meta,
                        const NotNull<BookMeta> &new_book_meta, bool signing)
        : Cancellable(player), slot_(slot), previous_book_meta_(previous_book_meta->clone().cast<BookMeta>()),
          new_book_meta_(new_book_meta->clone().cast<BookMeta>()), signing_(signing)
    {
    }

    /**
     * @brief Gets the book meta currently on the book.
     *
     * @note This is a copy of the book meta. You cannot use this object to change the existing book meta.
     *
     * @return the book meta currently on the book
     */
    [[nodiscard]] NotNull<BookMeta> getPreviousBookMeta() const
    {
        return previous_book_meta_->clone().cast<BookMeta>();
    }

    /**
     * @brief Gets the book meta that the player is attempting to add to the book.
     *
     * @note This is a copy of the proposed new book meta. Use setNewBookMeta() to change what will actually be added to
     * the book.
     *
     * @return the book meta that the player is attempting to add
     */
    [[nodiscard]] NotNull<BookMeta> getNewBookMeta() const { return new_book_meta_->clone().cast<BookMeta>(); }

    /**
     * @brief Gets the inventory slot number for the book item that triggered this event.
     *
     * This is a slot number in the player's inventory, where 0-8 is the hotbar.
     *
     * @return the inventory slot number that the book item occupies
     */
    [[nodiscard]] int getSlot() const { return slot_; }

    /**
     * @brief Sets the book meta that will actually be added to the book.
     *
     * @param new_book_meta new book meta
     */
    void setNewBookMeta(const NotNull<BookMeta> &new_book_meta)
    {
        new_book_meta_ = new_book_meta->clone().cast<BookMeta>();
    }

    /**
     * @brief Gets whether the book is being signed.
     *
     * If a book is signed the item type changes from `minecraft:writable_book` to `minecraft:written_book`.
     *
     * @return true if the book is being signed
     */
    [[nodiscard]] bool isSigning() const { return signing_; }

    /**
     * @brief Sets whether the book is being signed.
     *
     * If a book is signed the item type changes from `minecraft:writable_book` to `minecraft:written_book`.
     *
     * @param signing whether the book is being signed
     */
    void setSigning(bool signing) { signing_ = signing; }

private:
    int slot_;
    NotNull<BookMeta> previous_book_meta_;
    NotNull<BookMeta> new_book_meta_;
    bool signing_;
};

}  // namespace endstone
