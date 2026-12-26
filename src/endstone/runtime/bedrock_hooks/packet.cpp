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

#include "bedrock/network/packet.h"

#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <utility>
#include <variant>

#include "bedrock/entity/components/user_entity_identifier_component.h"
#include "bedrock/network/net_event_callback.h"
#include "bedrock/network/network_identifier.h"
#include "bedrock/network/packet/book_edit_packet.h"
#include "bedrock/network/packet/boss_event_packet.h"
#include "bedrock/network/packet/correct_player_move_prediction_packet.h"
#include "bedrock/network/packet/emote_packet.h"
#include "bedrock/network/packet/mob_equipment_packet.h"
#include "bedrock/network/packet/player_action_packet.h"
#include "bedrock/network/packet/player_auth_input_packet.h"
#include "bedrock/network/packet/player_skin_packet.h"
#include "bedrock/network/packet/set_local_player_as_initialized_packet.h"
#include "bedrock/network/server_network_handler.h"
#include "bedrock/server/server_player.h"
#include "bedrock/world/actor/player/player_list_entry.h"
#include "bedrock/world/actor/provider/actor_offset.h"
#include "bedrock/world/item/writable_book_item.h"
#include "bedrock/world/level/level.h"
#include "endstone/block/block.h"
#include "endstone/color_format.h"
#include "endstone/core/boss/boss_bar.h"
#include "endstone/core/event/event_factory.h"
#include "endstone/core/inventory/item_factory.h"
#include "endstone/core/inventory/item_stack.h"
#include "endstone/core/player.h"
#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/server.h"
#include "endstone/core/skin.h"
#include "endstone/event/actor/actor_toggle_glide_event.h"
#include "endstone/event/actor/actor_toggle_swim_event.h"
#include "endstone/event/block/block_damage_abort_event.h"
#include "endstone/event/player/player_edit_book_event.h"
#include "endstone/event/player/player_emote_event.h"
#include "endstone/event/player/player_interact_event.h"
#include "endstone/event/player/player_item_held_event.h"
#include "endstone/event/player/player_jump_event.h"
#include "endstone/event/player/player_move_event.h"
#include "endstone/event/player/player_skin_change_event.h"
#include "endstone/event/player/player_toggle_crawl_event.h"
#include "endstone/event/player/player_toggle_flight_event.h"
#include "endstone/event/player/player_toggle_sneak_event.h"
#include "endstone/event/player/player_toggle_sprint_event.h"
#include "endstone/inventory/meta/book_meta.h"
#include "endstone/inventory/meta/writable_book_meta.h"
#include "endstone/runtime/hook.h"
#include "endstone/variant.h"

namespace endstone::core {

class EndstonePacketHandler {
public:
    EndstonePacketHandler(const NetworkIdentifier &network_id, NetEventCallback &callback,
                          const IPacketHandlerDispatcher &original, std::shared_ptr<Packet> &packet)
        : network_id_(network_id), callback_(callback), original_(original), packet_(packet)
    {
    }

    template <typename T>
    void handle(T &packet);

private:
    ServerPlayer *getPlayer()
    {
        if (player_ == nullptr) {
            auto &network_handler = static_cast<ServerNetworkHandler &>(callback_);
            player_ = network_handler.getServerPlayer(network_id_, packet_->getSenderSubId());
        }
        return player_;
    }

    void handle() const { original_.handle(network_id_, callback_, packet_); }

    const NetworkIdentifier &network_id_;
    NetEventCallback &callback_;
    const IPacketHandlerDispatcher &original_;
    std::shared_ptr<Packet> &packet_;
    ServerPlayer *player_ = nullptr;
};

template <>
void EndstonePacketHandler::handle(MobEquipmentPacket &packet)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
    const auto from_slot = endstone_player->getInventory()->getHeldItemSlot();
    const auto to_slot = packet.payload.selected_slot;
    if (from_slot == to_slot) {
        handle();
        return;
    }
    auto e = EndstoneEventFactory::call<PlayerItemHeldEvent>(endstone_player, from_slot, to_slot);
    if (e->isCancelled()) {
        endstone_player->getInventory()->setHeldItemSlot(from_slot);
        return;
    }
    handle();
}

template <>
void EndstonePacketHandler::handle(BookEditPacket &packet)
{
    const auto writable_book = ItemTypeId::minecraft("writable_book");
    const auto written_book = ItemTypeId::minecraft("written_book");

    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
    const auto inventory = endstone_player->getInventory();
    const auto slot = packet.payload.book_slot;
    if (slot < 0 || slot >= inventory->getSize()) {
        handle();
        return;
    }

    const auto item = inventory->getItem(slot);
    if (!item || item->getType().getId() != writable_book || !player->getInventory().getItem(slot).hasUserData()) {
        handle();
        return;
    }

    auto &item_factory = EndstoneItemFactory::instance();
    const auto meta = item->getItemMeta();
    if (!meta) {
        handle();
        return;
    }
    const auto previous_book_meta = item_factory.asMetaFor(meta.value(), written_book).as<BookMeta>();
    if (!previous_book_meta) {
        handle();
        return;
    }

    auto edited_book = player->getInventory().getItem(slot);
    const auto page_of = [](const auto &action) {
        PageContent page;
        page.text = action.page_text;
        page.photo_name = action.photo_name;
        return page;
    };
    std::visit(overloaded{
                   [&](const BookEditAction::ReplacePage &action) {
                       if (action.page_index >= 0) {
                           WritableBookItem::replacePage(edited_book, action.page_index, page_of(action));
                       }
                   },
                   [&](const BookEditAction::AddPage &action) {
                       if (action.page_index >= 0) {
                           WritableBookItem::addPageAt(edited_book, action.page_index, page_of(action));
                       }
                   },
                   [&](const BookEditAction::DeletePage &action) {
                       WritableBookItem::deletePage(edited_book, action.page_index);
                   },
                   [&](const BookEditAction::SwapPages &action) {
                       WritableBookItem::swapPages(edited_book, action.page_index, action.swap_with_index);
                   },
                   [&](const BookEditAction::Finalize &action) {
                       WritableBookItem::signBook(edited_book, action.title, std::nullopt, action.author, std::nullopt,
                                                  action.xuid);
                   },
               },
               packet.payload.operation);
    const auto edited_book_meta = EndstoneItemStack::getItemMeta(&edited_book);
    if (!edited_book_meta) {
        handle();
        return;
    }
    const auto new_book_meta = item_factory.asMetaFor(edited_book_meta.value(), written_book).as<BookMeta>();
    if (!new_book_meta) {
        handle();
        return;
    }
    const auto is_signing = std::holds_alternative<BookEditAction::Finalize>(packet.payload.operation);

    const auto e = EndstoneEventFactory::call<PlayerEditBookEvent>(endstone_player, slot, previous_book_meta.value(),
                                                                   new_book_meta.value(), is_signing);
    if (e->isCancelled()) {
        inventory->clear(slot);
        inventory->setItem(slot, item);
        return;
    }

    const auto result_book_meta = e->getNewBookMeta();
    if (e->isSigning() != is_signing) {
        auto edited_item = *item;
        edited_item.setType(e->isSigning() ? written_book : writable_book);
        const auto converted_meta = item_factory.asMetaFor(result_book_meta, edited_item.getType().getId());
        if (converted_meta && edited_item.setItemMeta(converted_meta)) {
            inventory->setItem(slot, std::move(edited_item));
        }
        return;
    }

    const auto meta_changed = !item_factory.equals(result_book_meta, new_book_meta);

    handle();

    if (!meta_changed) {
        return;
    }
    auto edited_item = inventory->getItem(slot);
    if (!edited_item) {
        return;
    }
    const auto applied_meta = edited_item->getItemMeta().as<WritableBookMeta>();
    const auto edit_applied = edited_item->getType().getId() == (is_signing ? written_book : writable_book) &&
                              applied_meta && applied_meta->getPages() == new_book_meta->getPages();
    if (!edit_applied) {
        return;
    }
    const auto converted_meta = item_factory.asMetaFor(result_book_meta, edited_item->getType().getId());
    if (converted_meta && edited_item->setItemMeta(converted_meta)) {
        inventory->setItem(slot, std::move(edited_item));
    }
}

template <>
void EndstonePacketHandler::handle(PlayerSkinPacket &packet)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    if (player->getPersistentComponent<UserEntityIdentifierComponent>()->getClientUUID() == packet.payload.uuid) {
        const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
        auto &server = static_cast<EndstoneServer &>(endstone_player->getServer());
        Message skin_change_message = Translatable(ColorFormat::Yellow + (packet.payload.skin.getIsPersona()
                                                                              ? "%multiplayer.player.changeToPersona"
                                                                              : "%multiplayer.player.changeToSkin"),
                                                   {endstone_player->getName()});
        auto e = EndstoneEventFactory::call<PlayerSkinChangeEvent>(
            endstone_player, EndstoneSkin::fromMinecraft(packet.payload.skin), skin_change_message);
        if (e->isCancelled()) {
            auto new_packet = MinecraftPackets::createPacket(MinecraftPacketIds::PlayerSkin);
            auto &new_pk = static_cast<PlayerSkinPacket &>(*new_packet);
            new_pk.payload.uuid = packet.payload.uuid;
            const auto &player_list = player->getLevel().getPlayerList();
            const auto it = std::ranges::find(player_list, packet.payload.uuid,
                                              [](const auto &pair) -> const mce::UUID & { return pair.first; });
            new_pk.payload.skin = it != player_list.end() ? it->second.skin : player->getSkin();
            new_pk.payload.localized_new_skin_name = packet.payload.localized_old_skin_name;
            new_pk.payload.localized_old_skin_name = packet.payload.localized_new_skin_name;
            player->sendNetworkPacket(new_pk);
            return;
        }

        skin_change_message = e->getSkinChangeMessage().value_or("");
        if (server.isServerTextEnabled(ServerTextEvent::PlayerChangedSkin) &&
            (!std::holds_alternative<std::string>(skin_change_message) ||
             !std::get<std::string>(skin_change_message).empty())) {
            server.broadcastMessage(skin_change_message);
        }
    }
    handle();
}

template <>
void EndstonePacketHandler::handle(SetLocalPlayerAsInitializedPacket & /*packet*/)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    player->getEndstoneActor<EndstonePlayer>()->doFirstSpawn();
    handle();
}

template <>
void EndstonePacketHandler::handle(BossEventPacket &packet)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    if (packet.payload.event_type == BossEventUpdateType::Query) {
        EndstoneBossBar::resend(*player->getEndstoneActor<EndstonePlayer>(), packet.payload.boss_id);
    }
    handle();
}

template <>
void EndstonePacketHandler::handle(EmotePacket &packet)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    if (packet.isServerSide()) {
        handle();
        return;
    }
    const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();
    auto e = EndstoneEventFactory::call<PlayerEmoteEvent>(endstone_player, packet.payload.piece_id,
                                                          packet.isEmoteChatMuted());
    if (e->isCancelled()) {
        return;
    }
    if (e->isMuted()) {
        packet.payload.flags |= std::to_underlying(EmotePacket::Flags::MUTE_EMOTE_CHAT);
    }
    else {
        packet.payload.flags &= ~std::to_underlying(EmotePacket::Flags::MUTE_EMOTE_CHAT);
    }
    handle();
}

template <>
void EndstonePacketHandler::handle(PlayerAuthInputPacket &packet)
{
    auto *player = getPlayer();
    if (player == nullptr) {
        return;
    }
    const auto endstone_player = player->getEndstoneActor<EndstonePlayer>();

    if (packet.getInput(PlayerAuthInputPacket::InputData::MissedSwing)) {
        auto e = EndstoneEventFactory::call<PlayerInteractEvent>(
            endstone_player, PlayerInteractEvent::Action::LeftClickAir,
            endstone_player->getInventory()->getItemInMainHand(), nullptr, BlockFace::South, std::nullopt);
        if (e->isCancelled()) {
            packet.setInput(PlayerAuthInputPacket::InputData::MissedSwing, false);
        }
    }

    const auto &server = endstone::core::EndstoneServer::getInstance();
    const auto &plugin_manager = server.getEndstonePluginManager();
    if (plugin_manager.isEventRegistered<PlayerToggleSprintEvent>()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartSprinting) && !player->isSprinting()) {
            EndstoneEventFactory::call<PlayerToggleSprintEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopSprinting) && player->isSprinting()) {
            EndstoneEventFactory::call<PlayerToggleSprintEvent>(endstone_player, false);
        }
    }
    if (plugin_manager.isEventRegistered<PlayerToggleSneakEvent>()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartSneaking) && !player->isSneaking()) {
            EndstoneEventFactory::call<PlayerToggleSneakEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopSneaking) && player->isSneaking()) {
            EndstoneEventFactory::call<PlayerToggleSneakEvent>(endstone_player, false);
        }
    }
    if (plugin_manager.isEventRegistered<ActorToggleSwimEvent>()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartSwimming) && !player->isSwimming()) {
            EndstoneEventFactory::call<ActorToggleSwimEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopSwimming) && player->isSwimming()) {
            EndstoneEventFactory::call<ActorToggleSwimEvent>(endstone_player, false);
        }
    }
    if (plugin_manager.isEventRegistered<ActorToggleGlideEvent>()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartGliding) && !player->isGliding()) {
            EndstoneEventFactory::call<ActorToggleGlideEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopGliding) && player->isGliding()) {
            EndstoneEventFactory::call<ActorToggleGlideEvent>(endstone_player, false);
        }
    }
    if (plugin_manager.isEventRegistered<PlayerToggleCrawlEvent>()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartCrawling) && !player->isCrawling()) {
            EndstoneEventFactory::call<PlayerToggleCrawlEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopCrawling) && player->isCrawling()) {
            EndstoneEventFactory::call<PlayerToggleCrawlEvent>(endstone_player, false);
        }
    }
    if (plugin_manager.isEventRegistered<PlayerToggleFlightEvent>() && endstone_player->getAllowFlight()) {
        if (packet.getInput(PlayerAuthInputPacket::InputData::StartFlying) && !player->isFlying()) {
            EndstoneEventFactory::call<PlayerToggleFlightEvent>(endstone_player, true);
        }
        if (packet.getInput(PlayerAuthInputPacket::InputData::StopFlying) && player->isFlying()) {
            EndstoneEventFactory::call<PlayerToggleFlightEvent>(endstone_player, false);
        }
    }

    auto &actions = packet.payload.player_block_actions.actions_;
    for (auto it = actions.begin(); it != actions.end();) {
        const auto &action = *it;
        if (action.player_action_type == PlayerActionType::StartDestroyBlock) {
            const auto item = endstone_player->getInventory()->getItemInMainHand();
            const auto block = endstone_player->getDimension()->getBlockAt(action.pos.x, action.pos.y, action.pos.z);
            auto e = EndstoneEventFactory::call<PlayerInteractEvent>(
                endstone_player, PlayerInteractEvent::Action::LeftClickBlock, item, block,
                static_cast<BlockFace>(action.facing), std::nullopt);
            if (e->isCancelled()) {
                it = actions.erase(it);
                continue;
            }
        }
        else if (action.player_action_type == PlayerActionType::AbortDestroyBlock &&
                 plugin_manager.isEventRegistered<BlockDamageAbortEvent>()) {
            const auto block = endstone_player->getDimension()->getBlockAt(action.pos.x, action.pos.y, action.pos.z);
            EndstoneEventFactory::call<BlockDamageAbortEvent>(block, endstone_player,
                                                              endstone_player->getInventory()->getItemInMainHand());
        }
        ++it;
    }

    const bool jump_registered = plugin_manager.isEventRegistered<PlayerJumpEvent>();
    const bool move_registered = plugin_manager.isEventRegistered<PlayerMoveEvent>();
    if (!jump_registered && !move_registered) {
        handle();
        return;
    }

    const auto pos = player->getPosition();
    const auto rot = player->getRotation();
    const auto &input = packet.payload;
    const auto delta = input.pos - pos;
    const auto delta_angle = input.rot - rot;
    const auto on_ground = player->isOnGround();

    const Location from = endstone_player->getLocation();
    const auto height_offset = ActorOffset::getHeightOffset(player->getEntity());
    const Location to{endstone_player->getDimension(),
                      input.pos.x,
                      input.pos.y - height_offset,
                      input.pos.z,
                      input.rot.x,
                      input.rot.y};

    if (jump_registered && packet.getInput(PlayerAuthInputPacket::InputData::Jumping) && on_ground && delta.y > 0.0F) {
        auto e = EndstoneEventFactory::call<PlayerJumpEvent>(endstone_player, from, to);
        if (e->isCancelled()) {
            player->getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().internal_teleport = true;
            auto destination = e->getFrom();
            destination.setDimension(endstone_player->getDimension());
            endstone_player->teleport(destination);
            return;
        }
    }

    // Prevent intensive event calls on tiny movement using the thresholds from Spigot
    if (move_registered && (delta.lengthSquared() > 1.0F / 256 || delta_angle.lengthSquared() > 10.0F)) {
        auto e = EndstoneEventFactory::call<PlayerMoveEvent>(endstone_player, from, to);
        if (e->isCancelled() || !e->getTo().isDimensionLoaded()) {
            if (delta_angle.lengthSquared() > 0.0F) {
                player->getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().internal_teleport =
                    true;
                endstone_player->teleport(from);
            }
            else {
                auto correction = MinecraftPackets::createPacket(MinecraftPacketIds::CorrectPlayerMovePredictionPacket);
                auto &payload = static_cast<CorrectPlayerMovePredictionPacket &>(*correction).payload;
                payload.pos = pos;
                payload.pos_delta = Vec3::ZERO;
                payload.vehicle_rotation = Vec2::ZERO;
                payload.vehicle_angular_velocity = std::nullopt;
                payload.tick = input.client_tick;
                payload.on_ground = on_ground;
                payload.prediction_type = RewindType::Player;
                player->sendNetworkPacket(*correction);
            }
            return;
        }
        if (to != e->getTo()) {
            player->getEntity().getComponent<endstone::core::EndstoneServerPlayerComponent>().internal_teleport = true;
            endstone_player->teleport(e->getTo());
            return;
        }
    }
    handle();
}

namespace {
template <typename T>
class EndstonePacketHandlerDispatcher : public IPacketHandlerDispatcher {
public:
    static void set(const IPacketHandlerDispatcher **handler)
    {
        if (*handler == nullptr) {
            return;
        }
        static EndstonePacketHandlerDispatcher dispatcher{**handler};
        *handler = &dispatcher;
    }

    void handle(const NetworkIdentifier &network_id, NetEventCallback &callback,
                std::shared_ptr<Packet> &packet) const override
    {
        EndstonePacketHandler handler{network_id, callback, original_, packet};
        handler.handle(static_cast<T &>(*packet));
    }

private:
    explicit EndstonePacketHandlerDispatcher(const IPacketHandlerDispatcher &original) : original_(original) {}

    const IPacketHandlerDispatcher &original_;
};
}  // namespace

}  // namespace endstone::core

std::shared_ptr<Packet> MinecraftPackets::createPacket(MinecraftPacketIds id)
{
    using endstone::core::EndstonePacketHandlerDispatcher;
    auto packet = ENDSTONE_HOOK_CALL_ORIGINAL(&MinecraftPackets::createPacket, id);
    switch (id) {
    case MinecraftPacketIds::PlayerEquipment: {
        using Dispatcher = EndstonePacketHandlerDispatcher<MobEquipmentPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::BookEdit: {
        using Dispatcher = EndstonePacketHandlerDispatcher<BookEditPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::PlayerSkin: {
        using Dispatcher = EndstonePacketHandlerDispatcher<PlayerSkinPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::SetLocalPlayerAsInit: {
        using Dispatcher = EndstonePacketHandlerDispatcher<SetLocalPlayerAsInitializedPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::PlayerAuthInputPacket: {
        using Dispatcher = EndstonePacketHandlerDispatcher<PlayerAuthInputPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::Emote: {
        using Dispatcher = EndstonePacketHandlerDispatcher<EmotePacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    case MinecraftPacketIds::BossEvent: {
        using Dispatcher = EndstonePacketHandlerDispatcher<BossEventPacket>;
        Dispatcher::set(&packet->handler_);
        break;
    }
    default:
        break;
    }
    return packet;
}
