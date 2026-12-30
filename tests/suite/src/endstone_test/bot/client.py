import asyncio
import importlib

import bedrock_protocol as bp

from .connection import Connection
from .framer import Framer
from .login import Login

VIEW_DISTANCE_CHUNKS = 4
MAX_CHUNK_RADIUS = 5


class Client:
    def __init__(self, host, port, name, protocol, minecraft_version):
        version = bp.ProtocolVersion.get(protocol)
        if version is None:
            raise RuntimeError(
                f"Unsupported server protocol {protocol} (Minecraft {minecraft_version}): "
                "no bedrock-protocol release supports it"
            )
        self.protocol = version.protocol
        self.codec = importlib.import_module(f"bedrock_protocol.v{self.protocol}")
        self.packets = {packet_class.__name__: packet_class for packet_class in self.codec.packets.values()}
        self.name = name
        self.spawned = asyncio.Event()
        self.closed = False
        self.start_game = None
        self.runtime_id = None
        self.pos = None
        self.rot = None
        self.teleported = False
        self.searching_for_spawn = asyncio.Event()
        self._ability_layers = {}
        self.riding = False
        self.sneaking = False
        self.sprinting = False
        self.gliding = False
        self.metadata = {}
        self.flying_updates = []
        self.inventory = {}
        self.item_names = {}
        self.window = None
        self.server_closed_container_type = None
        self.window_items = {}
        self.enchant_options = []
        self.sent_deltas = []
        self.block_runtime_ids = {}
        self.texts = []
        self.entities = set()
        self.players = set()
        self.actor_identifiers = None
        self.available_commands = None
        self.disconnect_packet = None
        self.error = None
        self._connection = Connection(host, port)
        self.login = Login(name, f"{host}:{port}", minecraft_version)
        self._framer = Framer()
        self._queue = []
        self._receiver = None

    @property
    def server_auth_block_breaking(self):
        return self.start_game.movement_settings.server_auth_block_breaking

    @property
    def flying(self):
        return self._ability(bp.AbilitiesIndex.FLYING)

    @property
    def may_fly(self):
        return self._ability(bp.AbilitiesIndex.MAY_FLY)

    @property
    def instabuild(self):
        return self._ability(bp.AbilitiesIndex.INSTABUILD)

    def set_ability(self, layer, index, value):
        abilities_set, ability_values = self._ability_layers.get(layer, (0, 0))
        mask = 1 << index
        ability_values = ability_values | mask if value else ability_values & ~mask
        self._ability_layers[layer] = (abilities_set | mask, ability_values)

    def _ability(self, index):
        for layer in sorted(self._ability_layers, reverse=True):
            abilities_set, ability_values = self._ability_layers[layer]
            if bit(abilities_set, index):
                return bit(ability_values, index)
        return False

    async def connect(self):
        await self._connection.connect(self.login.create_signer())
        self._receiver = asyncio.create_task(self._receive())
        await self.write(self.packets["RequestNetworkSettingsPacket"](client_network_version=self.protocol))

    async def write(self, packet):
        await self._connection.send(self._framer.encode([self._serialize(packet)]))

    def queue(self, packet):
        self._queue.append(self._serialize(packet))

    async def flush(self):
        if self._queue:
            packets, self._queue = self._queue, []
            await self._connection.send(self._framer.encode(packets))

    async def initialize_player(self):
        await self.write(self.packets["SetLocalPlayerAsInitializedPacket"](player_id=self.runtime_id))

    async def close(self):
        self.closed = True
        if self._receiver is not None and self._receiver is not asyncio.current_task():
            self._receiver.cancel()
        await self._connection.close()

    def _serialize(self, packet):
        return type(packet).ID, self.codec.encode(packet)

    async def _receive(self):
        try:
            while not self.closed:
                for packet_id, body in self._framer.decode(await self._connection.recv()):
                    await self._handle(packet_id, body)
        except asyncio.CancelledError:
            raise
        except Exception as error:
            if not self.closed:
                self.error = error
                self.closed = True

    async def _handle(self, packet_id, body):
        packet_class = self.codec.packets.get(packet_id)
        handler = getattr(self, f"_on_{packet_class.__name__}", None) if packet_class else None
        if handler is not None:
            await handler(self.codec.decode(packet_class, body))

    async def _on_NetworkSettingsPacket(self, packet):
        self._framer.update_compressor_settings(packet)
        await self.write(
            self.packets["LoginPacket"](
                client_network_version=self.protocol,
                connection_request=self.login.create_connection_request(),
            )
        )

    async def _on_ServerToClientHandshakePacket(self, packet):
        await self.write(self.packets["ClientToServerHandshakePacket"]())

    async def _on_PlayStatusPacket(self, packet):
        if packet.status == bp.PlayStatus.LOGIN_SUCCESS:
            await self.write(self.packets["ClientCacheStatusPacket"](enabled=False))
        elif packet.status == bp.PlayStatus.PLAYER_SPAWN:
            await self.write(
                self.packets["ServerboundLoadingScreenPacket"](
                    serverbound_loading_screen_packet_type=bp.ServerboundLoadingScreenPacketType.END_LOADING_SCREEN
                )
            )
            self.spawned.set()
        else:
            raise RuntimeError(f"the server refused the login: {packet.status!r}")

    async def _on_ResourcePacksInfoPacket(self, packet):
        if packet.resource_packs:
            raise RuntimeError("the server requires resource packs, which the bot does not download")
        response = self.packets["ResourcePackClientResponsePacket"]
        await self.write(response(response=response.DownloadingFinished()))

    async def _on_ResourcePackStackPacket(self, packet):
        response = self.packets["ResourcePackClientResponsePacket"]
        await self.write(response(response=response.ResourcePackStackFinished()))

    async def _on_StartGamePacket(self, packet):
        self.start_game = packet
        self.runtime_id = packet.runtime_id
        self.pos = packet.pos
        self.rot = packet.rot
        loading_screen = self.packets["ServerboundLoadingScreenPacket"]
        self.queue(
            loading_screen(
                serverbound_loading_screen_packet_type=bp.ServerboundLoadingScreenPacketType.START_LOADING_SCREEN
            )
        )
        self.queue(
            self.packets["RequestChunkRadiusPacket"](
                chunk_radius=VIEW_DISTANCE_CHUNKS, max_chunk_radius=MAX_CHUNK_RADIUS
            )
        )
        await self.flush()

    async def _on_MovePlayerPacket(self, packet):
        if packet.player_id == self.runtime_id:
            self.pos = packet.pos
            self.rot = packet.rot
            self.teleported = packet.reset_position == bp.PlayerPositionModeComponent.PositionMode.TELEPORT

    async def _on_ChangeDimensionPacket(self, packet):
        if not packet.respawn:
            self.queue(
                self.packets["PlayerActionPacket"](
                    runtime_id=self.runtime_id,
                    action=bp.PlayerActionType.CHANGE_DIMENSION_ACK,
                )
            )

    async def _on_RespawnPacket(self, packet):
        if not self.spawned.is_set():
            return
        if packet.state == bp.PlayerRespawnState.SEARCHING_FOR_SPAWN:
            self.searching_for_spawn.set()
        elif packet.state == bp.PlayerRespawnState.READY_TO_SPAWN:
            self.searching_for_spawn.clear()
            self.pos = packet.pos
            self.queue(
                self.packets["PlayerActionPacket"](
                    runtime_id=self.runtime_id,
                    action=bp.PlayerActionType.RESPAWN,
                    face=-1,
                )
            )

    async def _on_ShowCreditsPacket(self, packet):
        show_credits = self.packets["ShowCreditsPacket"]
        if packet.player_id == self.runtime_id and packet.credits_state == show_credits.CreditsState.START:
            self.queue(show_credits(player_id=self.runtime_id, credits_state=show_credits.CreditsState.FINISHED))

    async def _on_UpdateAbilitiesPacket(self, packet):
        if packet.data.target_player != self.start_game.entity_id:
            return
        self._ability_layers = {
            layer.serialized_layer: (layer.abilities_set, layer.ability_values) for layer in packet.data.layers
        }
        self.flying_updates.append(self.flying)

    async def _on_UpdatePlayerGameTypePacket(self, packet):
        if packet.target_player != self.start_game.entity_id:
            return
        layer = bp.SerializedAbilitiesData.SerializedAbilitiesLayer
        self._ability_layers.pop(layer.SPECTATOR, None)
        if packet.player_game_type == bp.GameType.CREATIVE:
            self.set_ability(layer.BASE, bp.AbilitiesIndex.MAY_FLY, True)
            self.set_ability(layer.BASE, bp.AbilitiesIndex.INSTABUILD, True)
        elif packet.player_game_type in (bp.GameType.SURVIVAL, bp.GameType.ADVENTURE):
            self.set_ability(layer.BASE, bp.AbilitiesIndex.FLYING, False)
            self.set_ability(layer.BASE, bp.AbilitiesIndex.MAY_FLY, False)
            self.set_ability(layer.BASE, bp.AbilitiesIndex.INSTABUILD, False)
        elif packet.player_game_type == bp.GameType.SPECTATOR:
            self.set_ability(layer.SPECTATOR, bp.AbilitiesIndex.FLYING, True)
            self.set_ability(layer.SPECTATOR, bp.AbilitiesIndex.MAY_FLY, False)
            self.set_ability(layer.SPECTATOR, bp.AbilitiesIndex.INSTABUILD, False)

    async def _on_SetActorDataPacket(self, packet):
        if packet.id != self.runtime_id:
            return
        for item in packet.packed_items.data:
            self.metadata[item.id] = item.payload.value
            if item.id == bp.ActorDataIDs.RESERVED_0:
                self.sneaking = bit(item.payload.value, bp.ActorFlags.SNEAKING)
                self.sprinting = bit(item.payload.value, bp.ActorFlags.SPRINTING)
                self.gliding = bit(item.payload.value, bp.ActorFlags.GLIDING)

    async def _on_SetActorLinkPacket(self, packet):
        if packet.link.b == self.start_game.entity_id:
            self.riding = packet.link.type != bp.ActorLinkType.NONE

    async def _on_CorrectPlayerMovePredictionPacket(self, packet):
        if packet.prediction_type == bp.RewindType.PLAYER:
            x, y, z = packet.pos.x, packet.pos.y, packet.pos.z
            for tick, delta in self.sent_deltas:
                if tick > packet.tick:
                    x, y, z = x + delta.x, y + delta.y, z + delta.z
            self.pos = bp.Vec3(x=x, y=y, z=z)

    async def _on_InventoryContentPacket(self, packet):
        if packet.inventory_id == bp.ContainerID.INVENTORY:
            self.inventory = dict(enumerate(packet.slots))

    async def _on_InventorySlotPacket(self, packet):
        if packet.inventory_id == bp.ContainerID.INVENTORY:
            self.inventory[packet.slot] = packet.item

    async def _on_ItemRegistryPacket(self, packet):
        self.item_names = {item.id: item.name for item in packet.items}

    async def _on_ContainerOpenPacket(self, packet):
        self.window = packet

    async def _on_ContainerClosePacket(self, packet):
        if (
            packet.server_initiated_close
            and self.window is not None
            and packet.container_type == bp.ContainerType.ENCHANTMENT
        ):
            self.server_closed_container_type = packet.container_type

    async def _on_PlayerEnchantOptionsPacket(self, packet):
        self.enchant_options = packet.options

    async def _on_ItemStackResponsePacket(self, packet):
        for response in packet.responses:
            request_id = response.client_request_id.raw_id
            if response.result != bp.ItemStackNetResult.SUCCESS:
                raise RuntimeError(f"the server rejected item stack request {request_id}: {response.result!r}")
            for container in response.containers:
                name = container.full_container_name.name
                for slot in container.slots:
                    if name in (
                        bp.ContainerEnumName.HOTBAR_CONTAINER,
                        bp.ContainerEnumName.COMBINED_HOTBAR_AND_INVENTORY_CONTAINER,
                    ):
                        item = self.inventory.get(slot.slot)
                    else:
                        item = self.window_items.get((name, slot.slot))
                    if item is not None and item.net_id_variant == request_id:
                        net_id = slot.item_stack_net_id
                        item.net_id_variant = None if net_id is None else net_id.raw_id

    async def _on_UpdateBlockPacket(self, packet):
        if packet.layer == 0:
            self.block_runtime_ids[(packet.pos.x, packet.pos.y, packet.pos.z)] = packet.runtime_id

    async def _on_UpdateSubChunkBlocksPacket(self, packet):
        for block in packet.blocks_changed.standards:
            self.block_runtime_ids[(block.pos.x, block.pos.y, block.pos.z)] = block.runtime_id

    async def _on_AddActorPacket(self, packet):
        self.entities.add(packet.entity_id)

    async def _on_AddPlayerPacket(self, packet):
        self.entities.add(packet.abilities_data.target_player)

    async def _on_AddItemActorPacket(self, packet):
        self.entities.add(packet.id)

    async def _on_AddPaintingPacket(self, packet):
        self.entities.add(packet.entity_id)

    async def _on_RemoveActorPacket(self, packet):
        self.entities.discard(packet.entity_id)

    async def _on_PlayerListPacket(self, packet):
        for entry in packet.entries:
            if entry.action == bp.PlayerListPacketType.ADD:
                self.players.add(entry.uuid)
            else:
                self.players.discard(entry.uuid)

    async def _on_AvailableActorIdentifiersPacket(self, packet):
        self.actor_identifiers = packet.identifier_list

    async def _on_AvailableCommandsPacket(self, packet):
        self.available_commands = packet

    async def _on_TextPacket(self, packet):
        self.texts.append(packet)

    async def _on_PacketViolationWarningPacket(self, packet):
        raise RuntimeError(
            f"the server reported a packet violation: type {packet.violation_type!r}, "
            f"severity {packet.violation_severity!r}, packet {packet.violating_packet_id!r}, "
            f"context {packet.violation_context!r}"
        )

    async def _on_DisconnectPacket(self, packet):
        self.disconnect_packet = packet
        await self.close()


def bit(value, index):
    return (value >> index) & 1 == 1
