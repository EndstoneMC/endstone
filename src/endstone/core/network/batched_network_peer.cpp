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

#include "endstone/core/network/batched_network_peer.h"

#include <chrono>
#include <cstdint>
#include <format>
#include <limits>
#include <optional>
#include <string>
#include <utility>

#include <gsl/util>

#include "bedrock/network/packet.h"
#include "bedrock/network/packet/clientbound_map_item_data_packet.h"
#include "bedrock/network/packet/resource_pack_stack_packet.h"
#include "bedrock/network/packet/resource_packs_info_packet.h"
#include "bedrock/network/packet/start_game_packet.h"
#include "bedrock/network/server_network_system.h"
#include "bedrock/server/server_instance.h"
#include "endstone/core/level/level.h"
#include "endstone/core/map/map_view.h"
#include "endstone/core/network/compressed_network_peer.h"
#include "endstone/core/player.h"
#include "endstone/core/plugin/plugin_manager.h"
#include "endstone/core/server.h"
#include "endstone/core/util/socket_address.h"
#include "endstone/event/server/packet_receive_event.h"
#include "endstone/event/server/packet_send_event.h"

namespace {
void patchPacket(const StartGamePacket &packet)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    if (const auto *level = server.getEndstoneLevel(); level && !level->getHandle().isClientSideGenerationEnabled()) {
        auto &pk = const_cast<StartGamePacket &>(packet);
        pk.payload.settings.setRandomSeed(0);
    }
}

void patchPacket(const ResourcePacksInfoPacket &packet)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    auto &pk = const_cast<ResourcePacksInfoPacket &>(packet);
    for (auto &pack_info : pk.payload.resource_packs) {
        if (const auto *key = server.getContentKey(pack_info.pack_id_version)) {
            pack_info.content_key = *key;
        }
    }
}

void patchPacket(const ResourcePackStackPacket &packet)
{
    if (packet.payload.texture_pack_required) {
        const auto &server = endstone::core::EndstoneServer::getInstance();
        if (server.getAllowClientPacks()) {
            auto &pk = const_cast<ResourcePackStackPacket &>(packet);
            // false, otherwise the client will remove its own non-server-supplied resource packs.
            pk.payload.texture_pack_required = false;
        }
    }
}

// Bedrock keys map decorations by tracked actor and replaces on a match; Java keys them by slot.
// The client rebuilds its list from every packet, so a slot works here too -- at an impossible y.
MapItemTrackedActor::UniqueId decorationKey(std::size_t slot)
{
    return BlockPos{static_cast<int>(slot), std::numeric_limits<int>::min(), 0};
}

void patchPacket(const ClientboundMapItemDataPacket &packet, endstone::core::EndstonePlayer &player)
{
    const auto &server = endstone::core::EndstoneServer::getInstance();
    auto *map = static_cast<endstone::core::EndstoneMapView *>(server.getMap(packet.payload.getMapId().raw_id));
    if (!map || map->isVanilla()) {
        return;  // Nothing renders on top, so BDS already filled in the pixels and the decorations
    }

    auto &pk = const_cast<ClientboundMapItemDataPacket &>(packet);
    if (pk.payload.map_pixels.empty() && pk.payload.decorations.empty()) {
        return;  // Map creation, no data to be patched
    }

    const auto &render = map->render(player);

    // Patch pixels only when this packet carries a texture update
    if (!pk.payload.map_pixels.empty()) {
        if (pk.payload.start_x < 0 || pk.payload.start_y < 0 || pk.payload.width <= 0 || pk.payload.height <= 0 ||
            pk.payload.start_x + pk.payload.width > MapConstants::MAP_SIZE ||
            pk.payload.start_y + pk.payload.height > MapConstants::MAP_SIZE) {
            return;  // Out of bounds
        }
        for (auto x = 0; x < pk.payload.width; ++x) {
            for (auto y = 0; y < pk.payload.height; ++y) {
                pk.payload.map_pixels[x + (y * pk.payload.width)] =
                    render.buffer[(pk.payload.start_x + x) + ((pk.payload.start_y + y) * MapConstants::MAP_SIZE)];
            }
        }
    }

    // Tracked actor ids and decorations go on the wire as parallel arrays.
    pk.payload.unique_ids.clear();
    pk.payload.decorations.clear();
    for (const auto &cursor : render.cursors) {
        if (cursor.isVisible()) {
            pk.payload.unique_ids.emplace_back(decorationKey(pk.payload.decorations.size()));
            pk.payload.decorations.emplace_back(
                std::make_shared<MapDecoration>(static_cast<MapDecoration::Type>(cursor.getType()), cursor.getX(),
                                                cursor.getY(), cursor.getDirection(), cursor.getCaption(),
                                                mce::Color::WHITE  // TODO(map): support different colors
                                                ));
        }
    }
}

void patchPacket(Packet &packet, endstone::Player *player)
{
    switch (packet.getId()) {
    case MinecraftPacketIds::StartGame:
        patchPacket(static_cast<const StartGamePacket &>(packet));
        break;
    case MinecraftPacketIds::ResourcePacksInfo:
        patchPacket(static_cast<const ResourcePacksInfoPacket &>(packet));
        break;
    case MinecraftPacketIds::ResourcePackStack:
        patchPacket(static_cast<const ResourcePackStackPacket &>(packet));
        break;
    case MinecraftPacketIds::MapData:
        if (player) {
            patchPacket(static_cast<const ClientboundMapItemDataPacket &>(packet),
                        static_cast<endstone::core::EndstonePlayer &>(*player));
        }
        break;
    default:
        break;
    }
}

bool isPatched(MinecraftPacketIds id)
{
    return id == MinecraftPacketIds::StartGame || id == MinecraftPacketIds::ResourcePacksInfo ||
           id == MinecraftPacketIds::ResourcePackStack || id == MinecraftPacketIds::MapData;
}

Compressibility getCompressibleState(std::size_t compressible_bytes, std::size_t data_to_send)
{
    const auto ratio = static_cast<float>(compressible_bytes) / static_cast<float>(data_to_send);
    return ratio <= 0.2F ? Compressibility::Incompressible : Compressibility::Compressible;
}
}  // namespace

namespace endstone::core {

const void *EndstoneBatchedNetworkPeer::vtable_ = nullptr;

EndstoneBatchedNetworkPeer::EndstoneBatchedNetworkPeer(NetworkIdentifier id,
                                                       std::shared_ptr<EndstoneCompressedNetworkPeer> peer,
                                                       std::shared_ptr<::BatchedNetworkPeer> async_peer)
    : id_(std::move(id)), async_peer_(std::move(async_peer)), compressed_peer_(peer)
{
    vtable_ = *reinterpret_cast<void *const *>(this);
    peer_ = std::move(peer);
    compressible_bytes_ = 0;
    max_batch_size_ = -1;
    incoming_data_.emplace(incoming_data_buffer_, false);
    sent_packets_ = 0;
    async_enabled_ = false;
    async_peer_->async_enabled_ = true;

    const auto &limiter = EndstoneServer::getInstance().getPacketLimiter();
    if (limiter.all_packets.isEnabled()) {
        all_packet_counts_.emplace(static_cast<std::int64_t>(limiter.all_packets.interval * 1.0e9));
    }
    if (limiter.all_packets.interval > 0.0 && limiter.decompressed_bytes_per_second > 0.0) {
        decompressed_bytes_.emplace(static_cast<std::int64_t>(limiter.all_packets.interval * 1.0e9));
    }
}

EndstoneBatchedNetworkPeer *EndstoneBatchedNetworkPeer::from(::BatchedNetworkPeer *peer)
{
    if (!peer || *reinterpret_cast<void *const *>(peer) != vtable_) {
        return nullptr;
    }
    return static_cast<EndstoneBatchedNetworkPeer *>(peer);
}

void EndstoneBatchedNetworkPeer::sendPacket(const std::string &data, Reliability /*reliability*/,
                                            Compressibility compressible)
{
    const auto &server = EndstoneServer::getInstance();
    ReadOnlyBinaryStream peek(data, false);
    const auto raw_header = peek.getUnsignedVarInt().discardError();
    const auto id = raw_header ? std::optional{PacketHeader::fromRaw(raw_header.value()).getPacketId()} : std::nullopt;
    if (id == MinecraftPacketIds::ResourcePacksInfo || id == MinecraftPacketIds::ResourcePackChunkData ||
        id == MinecraftPacketIds::StartGame) {
        last_progress_ = std::chrono::steady_clock::now();
    }
    if (id && !isPatched(*id) && !server.getEndstonePluginManager().isEventRegistered<PacketSendEvent>()) {
        writePacket(data, compressible);
        return;
    }

    auto &network = server.getServer().getNetwork();
    // A packet a plugin sends from here would overwrite data, which sendToMultiple then sends to the next player
    auto buffer = network.send_stream_.getAndReleaseData();
    const auto restore = gsl::finally([&] {
        network.send_stream_.getAndReleaseData();
        network.send_buffer_ = std::move(buffer);
    });

    ReadOnlyBinaryStream stream(buffer, false);
    auto result = stream.getUnsignedVarInt().discardError();
    if (!result) {
        server.getLogger().critical("BatchedNetworkPeer::sendPacket: Failed to parse raw packet header!");
        return;
    }

    // Parse packet header
    auto header = PacketHeader::fromRaw(result.value());
    if (header.getPacketId() == MinecraftPacketIds::ResourcePacksInfo) {
        login_finished_ = true;
        if (const auto compressed = compressed_peer_.lock()) {
            compressed->setMaxDecompressedSize(16 * 1024 * 1024);
        }
    }

    endstone::Player *player = getPlayer(header.getRecipientSubId());

    // Create packet send event
    auto payload = stream.getView().substr(stream.getReadPointer());
    const auto address = player ? player->getAddress() : EndstoneSocketAddress::fromNetworkIdentifier(id_);
    PacketSendEvent e{player, std::to_underlying(header.getPacketId()), payload, address,
                      static_cast<int>(header.getRecipientSubId())};

    // Patch specific outbound packets (deserialize -> modify -> re-serialize)
    switch (header.getPacketId()) {
    case MinecraftPacketIds::StartGame:
    case MinecraftPacketIds::ResourcePacksInfo:
    case MinecraftPacketIds::ResourcePackStack:
    case MinecraftPacketIds::MapData: {
        auto packet = MinecraftPackets::createPacket(header.getPacketId());
        if (!packet) {
            server.getLogger().critical("BatchedNetworkPeer::sendPacket: Unknown packet id: {}",
                                        std::to_underlying(header.getPacketId()));
            return;
        }

        if (!packet->readNoHeader(stream, network.getPacketReflectionCtx(), header.getSenderSubId()).ignoreError()) {
            server.getLogger().critical("BatchedNetworkPeer::sendPacket: Failed to parse packet with id: {}",
                                        std::to_underlying(packet->getId()));
            return;
        }

        patchPacket(*packet, player);

        BinaryStream out;
        packet->writeWithSerializationMode(out, network.getPacketReflectionCtx(),
                                           network.getPacketOverrides().getOverrideModeForPacket(packet->getId()));
        e.setPayload(out.getBuffer());
        break;
    }
    default:
        break;
    }

    server.getPluginManager().callEvent(e);
    if (e.isCancelled()) {
        return;
    }

    if (e.getPayload().data() != payload.data()) {
        BinaryStream out;
        header.write(out);
        const auto new_payload = e.getPayload();
        const auto *bytes = reinterpret_cast<const unsigned char *>(new_payload.data());
        out.writeRawBytes({bytes, bytes + new_payload.size()}, nullptr, nullptr);
        writePacket(out.getBuffer(), compressible);
    }
    else {
        writePacket(buffer, compressible);
    }
}

NetworkPeer::NetworkStatus EndstoneBatchedNetworkPeer::getNetworkStatus() const
{
    return peer_->getNetworkStatus();
}

void EndstoneBatchedNetworkPeer::update()
{
    flush({});
    if (peer_) {
        peer_->update();
    }
}

void EndstoneBatchedNetworkPeer::flush(std::function<void()> &&callback)
{
    if (async_enabled_) {
        // The peer BDS built queues the batch on its TaskGroup, which sends it on the network worker
        batchingPeer().flush(std::move(callback));
        return;
    }

    const auto data = outgoing_data_.getAndReleaseData();
    if (data.empty()) {
        if (callback) {
            callback();
        }
        return;
    }

    peer_->sendPacket(data, Reliability::ReliableOrdered, getCompressibleState(compressible_bytes_, data.size()));
    if (callback) {
        callback();
    }
    compressible_bytes_ = 0;
}

NetworkPeer::DataStatus EndstoneBatchedNetworkPeer::_receivePacket(std::string &out_data,
                                                                   const PacketRecvTimepointPtr &timepoint_ptr)
{
    const auto &server = EndstoneServer::getInstance();
    if (!server.getEndstonePluginManager().isEventRegistered<PacketReceiveEvent>()) {
        return readPacket(out_data, timepoint_ptr);
    }

    while (true) {
        const auto status = readPacket(out_data, timepoint_ptr);
        if (status != DataStatus::HasData) {
            return status;
        }

        ReadOnlyBinaryStream stream(out_data, false);
        auto result = stream.getUnsignedVarInt().discardError();
        if (!result) {
            return status;
        }

        const auto header = PacketHeader::fromRaw(result.value());
        auto *player = getPlayer(header.getSenderSubId());

        const auto payload = stream.getView().substr(stream.getReadPointer());
        const auto address = player ? player->getAddress() : EndstoneSocketAddress::fromNetworkIdentifier(id_);
        PacketReceiveEvent e{player, std::to_underlying(header.getPacketId()), payload, address,
                             static_cast<int>(header.getSenderSubId())};
        server.getPluginManager().callEvent(e);
        if (e.isCancelled()) {
            continue;
        }

        if (e.getPayload().data() == payload.data()) {
            return status;  // Nothing to do, the packet is the same, return immediately
        }

        // Plugins have changed the payload, keep header and replace the rest
        out_data.resize(stream.getReadPointer());
        out_data.append(e.getPayload().data(), e.getPayload().size());
        return status;
    }
}

void EndstoneBatchedNetworkPeer::writePacket(std::string_view data, Compressibility compressible)
{
    auto &batch = batchingPeer();
    batch.outgoing_data_.writeString(data, nullptr, nullptr);
    if (compressible == Compressibility::Compressible) {
        batch.compressible_bytes_ += data.size();
    }
    if (getCompressibleState(batch.compressible_bytes_, batch.outgoing_data_.getBuffer().size()) ==
        Compressibility::Incompressible) {
        flush({});
    }
}

NetworkPeer::DataStatus EndstoneBatchedNetworkPeer::readPacket(std::string &out_data,
                                                               const PacketRecvTimepointPtr &timepoint_ptr)
{
    while (!stop_reading_packets_) {
        if (const auto now = std::chrono::steady_clock::now();
            login_finished_ ? !initialized_ && now - last_progress_ > std::chrono::seconds(300)
                            : now - created_ > std::chrono::seconds(30) ||
                                  (!login_received_ && now - created_ > std::chrono::seconds(10))) {
            disconnect("Took too long to log in!");
            break;
        }

        auto first_in_batch = false;
        if (incoming_data_->getUnreadLength() == 0) {
            if (incoming_data_buffer_.capacity() > 1024 * 1024) {
                std::string().swap(incoming_data_buffer_);
                incoming_data_.emplace(incoming_data_buffer_, false);
            }
            const auto status = peer_->_receivePacket(incoming_data_buffer_, timepoint_ptr);
            if (status == DataStatus::NoData) {
                return status;
            }
            if (status == DataStatus::BrokenData || incoming_data_buffer_.empty()) {
                disconnect("Network Protocol Error");
                return DataStatus::BrokenData;
            }
            if (decompressed_bytes_) {
                decompressed_bytes_->updateAndAdd(static_cast<std::int64_t>(incoming_data_buffer_.size()));
                const auto &server = EndstoneServer::getInstance();
                if (decompressed_bytes_->getRate() >= server.getPacketLimiter().decompressed_bytes_per_second) {
                    const auto *player = getPlayer(SubClientId::PrimaryClient);
                    server.getLogger().warning(
                        "{} kicked for exceeding the decompressed bytes limit",
                        player ? player->getName()
                               : std::format("{}", EndstoneSocketAddress::fromNetworkIdentifier(id_)));
                    disconnect(server.getPacketLimiter().kick_message);
                    return DataStatus::BrokenData;
                }
            }
            incoming_data_.emplace(incoming_data_buffer_, false);
            first_in_batch = true;
        }

        auto status = DataStatus::NoData;
        if (incoming_data_->getUnreadLength() != 0) {
            out_data.clear();
            std::optional<std::string_view> packet;
            if (const auto length = incoming_data_->getUnsignedVarInt().discardError()) {
                const auto start = incoming_data_->getReadPointer();
                if (length.value() > incoming_data_->getUnreadLength()) {
                    incoming_data_->setReadPointer(incoming_data_->getLength());
                }
                else {
                    packet = incoming_data_->getView().substr(start, length.value());
                    incoming_data_->setReadPointer(start + length.value());
                }
            }
            if (!login_finished_) {
                std::optional<MinecraftPacketIds> id;
                if (packet) {
                    if (const auto raw_header =
                            ReadOnlyBinaryStream(*packet, false).getUnsignedVarInt().discardError()) {
                        id = PacketHeader::fromRaw(raw_header.value()).getPacketId();
                    }
                }
                const auto oversized =
                    packet && packet->size() > (id == MinecraftPacketIds::Login ? 10U * 1024 * 1024 : 4096U);
                if (oversized || (!login_received_ && first_in_batch && id != MinecraftPacketIds::Login &&
                                  id != MinecraftPacketIds::RequestNetworkSettings)) {
                    EndstoneServer::getInstance().getLogger().warning(
                        "{} kicked for {} packet: {}", EndstoneSocketAddress::fromNetworkIdentifier(id_),
                        oversized ? "an oversized" : "an unexpected",
                        id ? std::to_string(std::to_underlying(*id)) : "unknown");
                    disconnect("Network Protocol Error");
                    return DataStatus::BrokenData;
                }
                if (id == MinecraftPacketIds::Login && !login_received_) {
                    login_received_ = true;
                    if (const auto compressed = compressed_peer_.lock()) {
                        compressed->setMaxDecompressedSize(64 * 1024);
                    }
                }
            }
            if (packet) {
                out_data.assign(*packet);
            }
            status = DataStatus::HasData;
        }

        if (incoming_data_->hasOverflowed()) {
            disconnect("Network Protocol Error");
            return DataStatus::BrokenData;
        }

        if (status == DataStatus::HasData) {
            ReadOnlyBinaryStream stream(out_data, false);
            const auto raw_header = stream.getUnsignedVarInt().discardError();
            if (!isAllowed(raw_header ? std::optional{raw_header.value()} : std::nullopt)) {
                continue;
            }
            if (raw_header && initialized_ &&
                PacketHeader::fromRaw(raw_header.value()).getPacketId() ==
                    MinecraftPacketIds::ResourcePackChunkRequest) {
                const auto *player = getPlayer(PacketHeader::fromRaw(raw_header.value()).getSenderSubId());
                EndstoneServer::getInstance().getLogger().warning(
                    "{} kicked for a resource pack chunk request after spawning",
                    player ? player->getName() : std::format("{}", EndstoneSocketAddress::fromNetworkIdentifier(id_)));
                disconnect("Network Protocol Error");
                return DataStatus::BrokenData;
            }
            if (raw_header && login_finished_ && !initialized_) {
                const auto header = PacketHeader::fromRaw(raw_header.value());
                if (header.getPacketId() == MinecraftPacketIds::SetLocalPlayerAsInit) {
                    initialized_ = true;
                    requested_chunks_.clear();
                }
                else if (header.getPacketId() == MinecraftPacketIds::ResourcePackChunkRequest) {
                    last_progress_ = std::chrono::steady_clock::now();
                    auto pack = stream.getString(256).discardError();
                    const auto chunk = stream.getSignedInt().discardError();
                    if (pack && chunk && !requested_chunks_.emplace(std::move(pack.value()), chunk.value()).second) {
                        const auto *player = getPlayer(header.getSenderSubId());
                        EndstoneServer::getInstance().getLogger().warning(
                            "{} kicked for a duplicate resource pack chunk request",
                            player ? player->getName()
                                   : std::format("{}", EndstoneSocketAddress::fromNetworkIdentifier(id_)));
                        disconnect("Network Protocol Error");
                        return DataStatus::BrokenData;
                    }
                }
                else if (header.getPacketId() == MinecraftPacketIds::ResourcePackClientResponse) {
                    last_progress_ = std::chrono::steady_clock::now();
                }
            }
        }
        return status;
    }
    return DataStatus::NoData;
}

bool EndstoneBatchedNetworkPeer::isAllowed(const std::optional<std::uint32_t> raw_header)
{
    const auto &limiter = EndstoneServer::getInstance().getPacketLimiter();
    const auto time =
        std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::steady_clock::now().time_since_epoch())
            .count();
    const auto header = raw_header ? std::optional{PacketHeader::fromRaw(*raw_header)} : std::nullopt;
    const auto sub_id = header ? header->getSenderSubId() : SubClientId::PrimaryClient;

    if (all_packet_counts_) {
        all_packet_counts_->updateAndAdd(1, time);
        if (all_packet_counts_->getRate() >= limiter.all_packets.max_packet_rate) {
            killForPacketSpam(header ? std::to_string(std::to_underlying(header->getPacketId())) : "unknown", sub_id);
            return false;
        }
    }
    if (!header) {
        return true;
    }

    const auto packet_id = std::to_underlying(header->getPacketId());
    const auto limit = limiter.overrides.find(packet_id);
    if (limit == limiter.overrides.end() || !limit->second.isEnabled()) {
        return true;
    }
    auto &counter =
        packet_specific_limits_.try_emplace(packet_id, static_cast<std::int64_t>(limit->second.interval * 1.0e9))
            .first->second;
    counter.updateAndAdd(1, time);
    if (counter.getRate() < limit->second.max_packet_rate) {
        return true;
    }
    if (limit->second.kick) {
        killForPacketSpam(std::to_string(packet_id), sub_id);
    }
    return false;
}

void EndstoneBatchedNetworkPeer::killForPacketSpam(const std::string &packet, const SubClientId sub_id)
{
    const auto &server = EndstoneServer::getInstance();
    const auto *player = getPlayer(sub_id);
    server.getLogger().warning(
        "{} kicked for packet spamming: {}",
        player ? player->getName() : std::format("{}", EndstoneSocketAddress::fromNetworkIdentifier(id_)), packet);
    disconnect(server.getPacketLimiter().kick_message);
}

void EndstoneBatchedNetworkPeer::disconnect(const std::string &message)
{
    stop_reading_packets_ = true;
    std::string().swap(incoming_data_buffer_);
    incoming_data_.emplace(incoming_data_buffer_, false);
    EndstoneServer::getInstance().getServer().getMinecraft()->getServerNetworkHandler()->disconnect(
        id_, SubClientId::PrimaryClient, message);
}

::BatchedNetworkPeer &EndstoneBatchedNetworkPeer::batchingPeer()
{
    if (!async_enabled_) {
        return *this;
    }
    if (!outgoing_data_.getBuffer().empty()) {
        // Hand over what was batched before BDS switched the connection to async flushing
        const auto pending = outgoing_data_.getAndReleaseData();
        const auto *bytes = reinterpret_cast<const unsigned char *>(pending.data());
        async_peer_->outgoing_data_.writeRawBytes({bytes, bytes + pending.size()}, nullptr, nullptr);
        async_peer_->compressible_bytes_ += compressible_bytes_;
        compressible_bytes_ = 0;
    }
    return *async_peer_;
}

EndstonePlayer *EndstoneBatchedNetworkPeer::getPlayer(SubClientId sub_id)
{
    const auto index = static_cast<std::size_t>(sub_id);
    if (index < players_.size()) {
        if (auto *player = players_[index].tryUnwrap<::Player>()) {
            return &player->getEndstoneActor<EndstonePlayer>();
        }
    }

    const auto &server = EndstoneServer::getInstance();
    auto *player = server.getServer().getMinecraft()->getServerNetworkHandler()->getServerPlayer(id_, sub_id);
    if (!player) {
        return nullptr;
    }
    if (index < players_.size()) {
        players_[index] = player->getWeakEntity();
    }
    return &player->getEndstoneActor<EndstonePlayer>();
}

}  // namespace endstone::core
