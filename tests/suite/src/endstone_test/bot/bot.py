import asyncio
import math
import threading

import bedrock_protocol as bp

from .client import Client

TICK_SECONDS = 0.05
CLOSE_TIMEOUT_SECONDS = 5
MOVE_STEP_BLOCKS = 0.2
JUMP_RISE_BLOCKS = 0.2
SENT_DELTAS_KEPT = 200
NO_MOVEMENT = bp.Vec3(x=0.0, y=0.0, z=0.0)
FACE_CENTERS = (
    (0.5, 0.0, 0.5),
    (0.5, 1.0, 0.5),
    (0.5, 0.5, 0.0),
    (0.5, 0.5, 1.0),
    (0.0, 0.5, 0.5),
    (1.0, 0.5, 0.5),
)


class Bot:
    def __init__(self, host, port, name, protocol, minecraft_version, world_block_location):
        self.name = name
        self._world_block_location = world_block_location
        self._client = Client(host, port, name, protocol, minecraft_version)
        self._tick = 0
        self._block_actions = []
        self._steps = []
        self._selected_slot = 0
        self._loop = asyncio.new_event_loop()
        self._thread = threading.Thread(target=self._loop.run_forever, name=f"bot-{name}", daemon=True)
        self._thread.start()
        self._ticking = asyncio.run_coroutine_threadsafe(self._join(), self._loop)
        self._respawning = None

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

    @property
    def selected_slot_index(self):
        return self._selected_slot

    @selected_slot_index.setter
    def selected_slot_index(self, slot):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._select_slot, slot)

    @property
    def held_item(self):
        return self._client.inventory.get(self._selected_slot)

    @property
    def messages(self):
        return list(self._client.texts)

    @property
    def kicked(self):
        return self._client.disconnect_packet

    def block_runtime_id(self, pos):
        return self._client.block_runtime_ids.get(self._world_block_location(pos))

    def disconnect(self):
        if self._loop.is_closed():
            return
        self._ticking.cancel()
        if self._respawning is not None:
            self._respawning.cancel()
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

    def use_item_on_block(self, pos, direction=1, face_location=None):
        self._raise_error()
        x, y, z = self._world_block_location(pos)
        runtime_id = self._client.block_runtime_ids.get((x, y, z))
        if runtime_id is None:
            raise RuntimeError(f"the bot has not seen a block update at {pos}")
        self._loop.call_soon_threadsafe(self._use_item_on_block, x, y, z, direction, face_location, runtime_id)

    def interact_with_block(self, pos, direction=1):
        self.use_item_on_block(pos, direction)

    def chat(self, message):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._chat, message)

    def wake(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._wake)

    def respawn(self):
        self._raise_error()
        self._respawning = asyncio.run_coroutine_threadsafe(self._respawn(), self._loop)

    def move_to_location(self, location):
        self._raise_error()
        x, _, z = self._world_block_location(location)
        self._loop.call_soon_threadsafe(self._move_to, x, z)

    def jump(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._jump)

    def drop_selected_item(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._drop_selected_item)

    def use_item_in_slot(self, slot):
        self._raise_error()
        self.selected_slot_index = slot
        self._loop.call_soon_threadsafe(self._use_selected_item)

    def _move_to(self, x, z):
        pos = self._client.pos
        dx, dz = x - pos.x, z - pos.z
        steps = math.ceil(math.hypot(dx, dz) / MOVE_STEP_BLOCKS)
        if steps == 0:
            return
        yaw = math.degrees(math.atan2(-dx, dz))
        step = bp.Vec3(x=dx / steps, y=0.0, z=dz / steps)
        forward = [self._client.packets["PlayerAuthInputPacket"].InputData.UP]
        self._steps.append((forward, step, bp.Vec2(x=0.0, y=1.0), yaw))
        for _ in range(steps - 1):
            self._steps.append((forward, step, bp.Vec2(x=0.0, y=1.0), None))

    def _jump(self):
        input_data = self._client.packets["PlayerAuthInputPacket"].InputData
        rise = bp.Vec3(x=0.0, y=JUMP_RISE_BLOCKS, z=0.0)
        fall = bp.Vec3(x=0.0, y=-JUMP_RISE_BLOCKS, z=0.0)
        pressed = [
            input_data.JUMP_DOWN,
            input_data.JUMPING,
            input_data.START_JUMPING,
            input_data.JUMP_PRESSED_RAW,
            input_data.JUMP_CURRENT_RAW,
        ]
        no_move = bp.Vec2(x=0.0, y=0.0)
        self._steps.append((pressed, rise, no_move, None))
        self._steps.append(([input_data.JUMP_RELEASED_RAW], fall, no_move, None))

    def _held_item(self):
        slot = self._selected_slot
        if slot not in self._client.inventory:
            raise RuntimeError(f"the bot has not received inventory slot {slot} from the server")
        return self._client.inventory[slot]

    def _select_slot(self, slot):
        self._selected_slot = slot
        self._client.queue(
            self._client.packets["MobEquipmentPacket"](
                runtime_id=self._client.runtime_id,
                item=self._held_item(),
                slot=slot,
                selected_slot=slot,
                container_id=bp.ContainerID.INVENTORY,
            )
        )

    def _drop_selected_item(self):
        held = self._held_item()
        remaining = bp.SerializedNetworkItemStackDescriptor()
        if held.stack_size > 1:
            remaining = self._stack_of(held, held.stack_size - 1)
        world = bp.InventoryAction(
            source=bp.InventorySource(type=bp.InventorySourceType.WORLD_INTERACTION, flags=0),
            slot=0,
            from_item_descriptor=bp.SerializedNetworkItemStackDescriptor(),
            to_item_descriptor=self._stack_of(held, 1),
        )
        container = bp.InventoryAction(
            source=bp.InventorySource(
                type=bp.InventorySourceType.CONTAINER_INVENTORY, container_id=bp.ContainerID.INVENTORY
            ),
            slot=self._selected_slot,
            from_item_descriptor=held,
            to_item_descriptor=remaining,
        )
        transaction = bp.NormalTransactionData(transaction=bp.InventoryTransaction(actions=[world, container]))
        self._client.queue(self._client.packets["InventoryTransactionPacket"](variant_transaction=transaction))

    @staticmethod
    def _stack_of(item, count):
        return bp.SerializedNetworkItemStackDescriptor(
            id=item.id,
            stack_size=count,
            aux_value=item.aux_value,
            net_id_variant=item.net_id_variant,
            block_runtime_id=item.block_runtime_id,
            user_data_buffer=item.user_data_buffer,
        )

    def _use_selected_item(self):
        transaction = bp.ItemUseInventoryTransaction(
            transaction=bp.InventoryTransaction(actions=[]),
            action_type=bp.ItemUseInventoryTransaction.ActionType.USE,
            pos=bp.BlockPos(x=0, y=0, z=0),
            face=255,
            slot=self._selected_slot,
            hand=bp.HandSlot.MAINHAND,
            item=self._held_item(),
            from_pos=self._client.pos,
            click_pos=NO_MOVEMENT,
        )
        self._client.queue(self._client.packets["InventoryTransactionPacket"](variant_transaction=transaction))

    def _use_item_on_block(self, x, y, z, face, face_location, runtime_id):
        offset = face_location or FACE_CENTERS[face]
        transaction = bp.ItemUseInventoryTransaction
        self._client.queue(
            self._client.packets["InventoryTransactionPacket"](
                variant_transaction=transaction(
                    action_type=transaction.ActionType.PLACE,
                    trigger_type=transaction.TriggerType.PLAYER_INPUT,
                    pos=bp.BlockPos(x=x, y=y, z=z),
                    face=face,
                    slot=self._selected_slot,
                    hand=bp.HandSlot.MAINHAND,
                    item=self._held_item(),
                    from_pos=self._client.pos,
                    click_pos=bp.Vec3(x=offset[0], y=offset[1], z=offset[2]),
                    target_block_id=runtime_id,
                    client_predicted_result=transaction.PredictedResult.SUCCESS,
                )
            )
        )

    def _chat(self, message):
        text = self._client.packets["TextPacket"]
        self._client.queue(
            text(
                localize=False,
                body=text.AuthorAndMessage(type=bp.TextPacketType.CHAT, author=self.name, message=message),
            )
        )

    def _wake(self):
        self._client.queue(
            self._client.packets["PlayerActionPacket"](
                runtime_id=self._client.runtime_id,
                action=bp.PlayerActionType.STOP_SLEEPING,
                pos=bp.BlockPos(x=0, y=0, z=0),
                face=0,
            )
        )

    async def _respawn(self):
        await self._client.searching_for_spawn.wait()
        self._client.queue(
            self._client.packets["RespawnPacket"](
                pos=bp.Vec3(x=0.0, y=0.0, z=0.0),
                state=bp.PlayerRespawnState.CLIENT_READY_TO_SPAWN,
                runtime_id=self._client.runtime_id,
            )
        )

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
        packet = self._client.disconnect_packet
        if error is None and packet is not None:
            error = RuntimeError(f"the server disconnected the bot: {packet.reason!r}, {packet.messages!r}")
        if error is None and self._ticking.done() and not self._ticking.cancelled():
            error = self._ticking.exception()
        respawning = self._respawning
        if error is None and respawning is not None and respawning.done() and not respawning.cancelled():
            error = respawning.exception()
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
        pos_delta = NO_MOVEMENT
        move = bp.Vec2(x=0.0, y=0.0)
        if self._steps:
            step_input, pos_delta, move, yaw = self._steps.pop(0)
            input_data.extend(step_input)
            self._advance(pos_delta, yaw)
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
                pos_delta=pos_delta,
                move=move,
                raw_move_vector=move,
                input_data=input_data,
                input_mode=bp.InputMode.MOUSE,
                play_mode=bp.ClientPlayMode.NORMAL,
                new_interaction_model=bp.NewInteractionModel.CLASSIC,
                client_tick=self._tick,
                player_block_actions=actions,
            )
        )
        self._tick += 1

    def _advance(self, delta, yaw):
        pos = self._client.pos
        self._client.pos = bp.Vec3(x=pos.x + delta.x, y=pos.y + delta.y, z=pos.z + delta.z)
        if yaw is not None:
            self._client.rot = bp.Vec2(x=self._client.rot.x, y=yaw)
        sent = self._client.sent_deltas
        sent.append((self._tick, delta))
        del sent[:-SENT_DELTAS_KEPT]
