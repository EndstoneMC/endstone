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
        self.error = None
        self._connection = Connection(host, port)
        self._login = Login(name, f"{host}:{port}", minecraft_version)
        self._framer = Framer()
        self._queue = []
        self._receiver = None

    @property
    def server_auth_block_breaking(self):
        return self.start_game.movement_settings.server_auth_block_breaking

    async def connect(self):
        await self._connection.connect(self._login.create_signer())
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
                connection_request=self._login.create_connection_request(),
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

    async def _on_PacketViolationWarningPacket(self, packet):
        raise RuntimeError(
            f"the server reported a packet violation: type {packet.violation_type!r}, "
            f"severity {packet.violation_severity!r}, packet {packet.violating_packet_id!r}, "
            f"context {packet.violation_context!r}"
        )

    async def _on_DisconnectPacket(self, packet):
        self.error = RuntimeError(f"the server disconnected the bot: {packet.reason!r}, {packet.messages!r}")
        await self.close()
