import asyncio
import threading

import bedrock_protocol as bp

from .client import Client

TICK_SECONDS = 0.05
CLOSE_TIMEOUT_SECONDS = 5


class Bot:
    def __init__(self, host, port, name, protocol, minecraft_version):
        self.name = name
        self._client = Client(host, port, name, protocol, minecraft_version)
        self._tick = 0
        self._loop = asyncio.new_event_loop()
        self._thread = threading.Thread(target=self._loop.run_forever, name=f"bot-{name}", daemon=True)
        self._thread.start()
        self._ticking = asyncio.run_coroutine_threadsafe(self._join(), self._loop)

    @property
    def spawned(self):
        self._raise_error()
        return self._client.spawned.is_set()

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
        if self._client.teleported:
            input_data.append(input_packet.InputData.HANDLED_TELEPORT)
            self._client.teleported = False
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
            )
        )
        self._tick += 1
