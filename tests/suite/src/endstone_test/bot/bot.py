import asyncio
import threading

import bedrock_protocol as bp

from .client import Client

TICK_SECONDS = 0.05
CLOSE_TIMEOUT_SECONDS = 5


class Bot:
    def __init__(self, host, port, name, protocol, minecraft_version, world_block_location):
        self.name = name
        self._world_block_location = world_block_location
        self._client = Client(host, port, name, protocol, minecraft_version)
        self._tick = 0
        self._block_actions = []
        self._loop = asyncio.new_event_loop()
        self._thread = threading.Thread(target=self._loop.run_forever, name=f"bot-{name}", daemon=True)
        self._thread.start()
        self._ticking = asyncio.run_coroutine_threadsafe(self._join(), self._loop)

    @property
    def spawned(self):
        self._raise_error()
        return self._client.spawned.is_set()

    @property
    def login(self):
        return self._client.login

    @property
    def runtime_id(self):
        return self._client.runtime_id

    @property
    def codec(self):
        return self._client.codec

    @property
    def position(self):
        self._raise_error()
        pos = self._client.pos
        return (pos.x, pos.y, pos.z)

    def disconnect(self):
        if self._loop.is_closed():
            return
        self._ticking.cancel()
        try:
            asyncio.run_coroutine_threadsafe(self._client.close(), self._loop).result(CLOSE_TIMEOUT_SECONDS)
        finally:
            self._loop.call_soon_threadsafe(self._loop.stop)
            self._thread.join(CLOSE_TIMEOUT_SECONDS)
            if not self._thread.is_alive():
                self._loop.close()

    def break_block(self, pos, direction=1):
        self._raise_error()
        if not self._client.server_auth_block_breaking:
            raise RuntimeError("the server does not use server-authoritative block breaking")
        x, y, z = self._world_block_location(pos)
        self._loop.call_soon_threadsafe(self._break_block, x, y, z, direction)

    def _break_block(self, x, y, z, face):
        pos = bp.BlockPos(x=x, y=y, z=z)
        self._press_block(pos, face)
        self._release_block(pos)

    def _press_block(self, pos, face):
        self._client.queue(
            self._client.packets["PlayerActionPacket"](
                runtime_id=self._client.runtime_id,
                action=bp.PlayerActionType.CREATIVE_DESTROY_BLOCK,
                pos=pos,
                face=face,
            )
        )
        self._queue_block_actions(
            pos, face, bp.PlayerActionType.START_DESTROY_BLOCK, bp.PlayerActionType.PREDICT_DESTROY_BLOCK
        )

    def _release_block(self, pos):
        self._queue_block_actions(pos, 0, bp.PlayerActionType.ABORT_DESTROY_BLOCK)

    def _queue_block_actions(self, pos, face, *actions):
        self._block_actions.append(
            [bp.PlayerBlockActionData(player_action_type=action, pos=pos, facing=face) for action in actions]
        )

    def _raise_error(self):
        error = self._client.error
        if error is None and self._ticking.done() and not self._ticking.cancelled():
            error = self._ticking.exception()
        if error is not None:
            raise RuntimeError(f"the bot failed: {error!r}") from error

    async def _join(self):
        await self._client.connect()
        await self._client.spawned.wait()
        await asyncio.sleep(TICK_SECONDS)
        await self._client.initialize_player()
        await self._run_ticks()

    async def _run_ticks(self):
        deadline = self._loop.time()
        while not self._client.closed:
            self._send_input()
            await self._client.flush()
            deadline += TICK_SECONDS
            await asyncio.sleep(max(0.0, deadline - self._loop.time()))

    def _send_input(self):
        input_packet = self._client.packets["PlayerAuthInputPacket"]
        input_data = []
        actions = self._block_actions.pop(0) if self._block_actions else None
        if self._client.teleported:
            input_data.append(input_packet.InputData.HANDLED_TELEPORT)
            self._client.teleported = False
        if actions:
            input_data.append(input_packet.InputData.PERFORM_BLOCK_ACTIONS)
        rot = self._client.rot
        self._client.queue(
            input_packet(
                pos=self._client.pos,
                rot=rot,
                y_head_rot=rot.y,
                pos_delta=bp.Vec3(x=0.0, y=0.0, z=0.0),
                input_data=input_data,
                input_mode=bp.InputMode.MOUSE,
                play_mode=bp.ClientPlayMode.NORMAL,
                new_interaction_model=bp.NewInteractionModel.CLASSIC,
                client_tick=self._tick,
                player_block_actions=actions,
            )
        )
        self._tick += 1
