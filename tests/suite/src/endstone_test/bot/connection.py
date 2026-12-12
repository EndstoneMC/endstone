import asyncio

import nethernet

TRANSPORT_CLOSE_TIMEOUT_SECONDS = 1


class Connection:
    def __init__(self, host, port):
        self._target = f"{host}:{port}"
        self._manager = None
        self._connection = None

    async def connect(self, signer):
        manager = nethernet.connect(self._target, identity_signer=signer)
        self._connection = await manager.__aenter__()
        self._manager = manager

    async def send(self, data):
        await self._connection.send(data)

    async def recv(self):
        return await self._connection.recv()

    async def close(self):
        if self._manager is None:
            return
        manager, self._manager = self._manager, None
        try:
            await asyncio.wait_for(manager.__aexit__(None, None, None), TRANSPORT_CLOSE_TIMEOUT_SECONDS)
        except TimeoutError:
            return
