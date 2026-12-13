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

#include "bedrock/world/inventory/transaction/complex_inventory_transaction.h"

#include <utility>

#include "bedrock/world/actor/player/player.h"
#include "endstone/core/entity/components/inventory_transaction_restore_component.h"
#include "endstone/runtime/hook.h"

namespace {
void restore(Player &player, int slot, const ItemStack &drop)
{
    auto &container = player.getInventory();
    const auto &current = container.getItem(slot);
    if (current.isNull()) {
        container.setItemWithForceBalance(slot, drop, true);
    }
    else if (current.matchesItem(drop) && current.getCount() + drop.getCount() <= current.getMaxStackSize()) {
        auto restored = current;
        restored.set(current.getCount() + drop.getCount());
        container.setItemWithForceBalance(slot, restored, true);
    }
    else {
        auto leftover = drop;
        container.addItemWithForceBalance(leftover);
    }
}
}  // namespace

InventoryTransactionError ComplexInventoryTransaction::handle(Player &player, bool is_sender_authority) const
{
    using endstone::core::InventoryTransactionRestoreComponent;
    ++player.getEntity().getOrAddComponent<InventoryTransactionRestoreComponent>().depth;
    auto result = ENDSTONE_HOOK_CALL_ORIGINAL(&ComplexInventoryTransaction::handle, this, player, is_sender_authority);
    auto *state = player.tryGetComponent<InventoryTransactionRestoreComponent>();
    if (state && --state->depth == 0) {
        auto restores = std::move(state->pending_restores);
        player.addOrRemoveComponent<InventoryTransactionRestoreComponent>(false);
        if (result == InventoryTransactionError::NoError) {
            for (const auto &[slot, drop] : restores) {
                restore(player, slot, drop);
            }
        }
    }
    return result;
}
