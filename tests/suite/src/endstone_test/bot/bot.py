import asyncio
import math
import struct
import threading

import bedrock_protocol as bp

from .client import Client

TICK_SECONDS = 0.05
CLOSE_TIMEOUT_SECONDS = 5
MOVE_STEP_BLOCKS = 0.2
JUMP_RISE_BLOCKS = 0.2
SENT_DELTAS_KEPT = 200
NO_MOVEMENT = bp.Vec3(x=0.0, y=0.0, z=0.0)
JUMP_RISE = bp.Vec3(x=0.0, y=JUMP_RISE_BLOCKS, z=0.0)
FLY_TRIGGER_TICKS = 7
GLIDE_TICKS_BEFORE_STOP = 10
SPRINT_MOVE_THRESHOLD = 0.70710677
ENCHANTING_INPUT_SLOT = (bp.ContainerEnumName.ENCHANTING_INPUT_CONTAINER, 14)
ENCHANTING_MATERIAL_SLOT = (bp.ContainerEnumName.ENCHANTING_MATERIAL_CONTAINER, 15)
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
        self._sneak_down = False
        self._sneak_was_down = False
        self._sprint_down = False
        self._was_jumping = False
        self._fly_trigger_ticks = 0
        self._glide_ticks = 0
        self._request_id = -1
        self._callback_error = None
        self._loop = asyncio.new_event_loop()
        self._loop.set_exception_handler(self._keep_callback_error)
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
    def is_sneaking(self):
        return self._sneak_down

    @is_sneaking.setter
    def is_sneaking(self, sneaking):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._hold_sneak, sneaking)

    @property
    def is_sprinting(self):
        return self._sprint_down

    @is_sprinting.setter
    def is_sprinting(self, sprinting):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._hold_sprint, sprinting)

    @property
    def metadata(self):
        return self._client.metadata

    @property
    def flying_updates(self):
        return self._client.flying_updates

    @property
    def held_item(self):
        return self._client.inventory.get(self._selected_slot)

    @property
    def messages(self):
        return list(self._client.texts)

    @property
    def entities(self):
        self._raise_error()
        return set(self._client.entities)

    @property
    def players(self):
        self._raise_error()
        return set(self._client.players)

    @property
    def actor_identifiers(self):
        return self._client.actor_identifiers

    @property
    def available_commands(self):
        return self._client.available_commands

    @property
    def kicked(self):
        return self._client.disconnect_packet

    @property
    def current_window(self):
        self._raise_error()
        return self._client.window

    @property
    def enchantments(self):
        self._raise_error()
        return self._client.enchant_options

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

    def fly(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._fly)

    def stop_flying(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._stop_flying)

    def glide(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._glide)

    def stop_gliding(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._stop_gliding)

    def drop_selected_item(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._drop_selected_item)

    def use_item_in_slot(self, slot):
        self._raise_error()
        self.selected_slot_index = slot
        self._loop.call_soon_threadsafe(self._use_selected_item)

    def put_target_item(self, slot):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._put_item, slot, ENCHANTING_INPUT_SLOT, 1)

    def put_lapis(self, slot):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._put_item, slot, ENCHANTING_MATERIAL_SLOT, None)

    def enchant(self, choice):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._enchant, choice)

    def close_window(self):
        self._raise_error()
        self._loop.call_soon_threadsafe(self._close_window)

    def _move_to(self, x, z):
        pos = self._client.pos
        dx, dz = x - pos.x, z - pos.z
        steps = math.ceil(math.hypot(dx, dz) / MOVE_STEP_BLOCKS)
        if steps == 0:
            return
        yaw = math.degrees(math.atan2(-dx, dz))
        step = bp.Vec3(x=dx / steps, y=0.0, z=dz / steps)
        forward = [self._input_data().UP]
        self._steps.append((forward, step, bp.Vec2(x=0.0, y=1.0), yaw, False))
        for _ in range(steps - 1):
            self._steps.append((forward, step, bp.Vec2(x=0.0, y=1.0), None, False))

    def _jump(self):
        fall = bp.Vec3(x=0.0, y=-JUMP_RISE_BLOCKS, z=0.0)
        self._tap_jump([self._input_data().START_JUMPING], JUMP_RISE, fall)

    def _fly(self):
        self._tap_jump([self._input_data().START_JUMPING], JUMP_RISE)
        self._tap_jump()

    def _stop_flying(self):
        self._tap_jump()
        self._tap_jump()

    def _glide(self):
        self._tap_jump(can_glide=True)

    def _stop_gliding(self):
        self._tap_jump()

    def _tap_jump(self, actions=(), rise=NO_MOVEMENT, fall=NO_MOVEMENT, can_glide=False):
        input_data = self._input_data()
        pressed = [
            input_data.JUMP_DOWN,
            input_data.JUMPING,
            input_data.WANT_UP,
            input_data.JUMP_PRESSED_RAW,
            input_data.JUMP_CURRENT_RAW,
        ]
        no_move = bp.Vec2(x=0.0, y=0.0)
        self._steps.append(([*pressed, *actions], rise, no_move, None, can_glide))
        self._steps.append(([input_data.JUMP_RELEASED_RAW], fall, no_move, None, False))

    def _fly_input(self, pressed):
        input_data = self._input_data()
        client = self._client
        flags = []
        if pressed and (client.flying or (client.may_fly and not client.riding)):
            if self._fly_trigger_ticks > 0:
                flags.append(input_data.STOP_FLYING if client.flying else input_data.START_FLYING)
                client.set_ability(
                    bp.SerializedAbilitiesData.SerializedAbilitiesLayer.BASE,
                    bp.AbilitiesIndex.FLYING,
                    not client.flying,
                )
                self._fly_trigger_ticks = 0
            else:
                self._fly_trigger_ticks = FLY_TRIGGER_TICKS
        if self._fly_trigger_ticks > 0:
            self._fly_trigger_ticks -= 1
        return flags

    def _glide_input(self, pressed, can_glide):
        input_data = self._input_data()
        client = self._client
        self._glide_ticks = self._glide_ticks + 1 if client.gliding else 0
        jump_stop = pressed and not client.instabuild and self._glide_ticks > GLIDE_TICKS_BEFORE_STOP
        if client.gliding and (client.flying or client.riding or jump_stop):
            client.gliding = False
            return [input_data.STOP_GLIDING]
        if pressed and can_glide and not client.gliding and not client.flying and not client.riding:
            client.gliding = True
            return [input_data.START_GLIDING]
        return []

    def _hold_sneak(self, down):
        self._sneak_down = down

    def _hold_sprint(self, down):
        self._sprint_down = down

    def _sneak_input(self):
        input_data = self._input_data()
        client = self._client
        flags = []
        if self._sneak_down:
            flags += [input_data.SNEAK_DOWN, input_data.SNEAKING, input_data.WANT_DOWN, input_data.SNEAK_CURRENT_RAW]
        if self._sneak_down and not self._sneak_was_down:
            flags.append(input_data.SNEAK_PRESSED_RAW)
        if self._sneak_was_down and not self._sneak_down:
            flags.append(input_data.SNEAK_RELEASED_RAW)
        self._sneak_was_down = self._sneak_down
        wanted = self._sneak_down and not client.flying
        if wanted != client.sneaking:
            flags.append(input_data.START_SNEAKING if wanted else input_data.STOP_SNEAKING)
            client.sneaking = wanted
        return flags

    def _sprint_input(self, move):
        input_data = self._input_data()
        client = self._client
        flags = []
        walking = (
            move.y > 0 and math.hypot(move.x, move.y) >= SPRINT_MOVE_THRESHOLD and abs(move.x) <= SPRINT_MOVE_THRESHOLD
        )
        if self._sprint_down:
            flags += [input_data.SPRINT_DOWN, input_data.SPRINTING]
        if self._sprint_down and move.y >= SPRINT_MOVE_THRESHOLD and not client.sprinting:
            flags.append(input_data.START_SPRINTING)
            client.sprinting = True
        if client.sprinting and not walking:
            flags.append(input_data.STOP_SPRINTING)
            client.sprinting = False
        return flags

    def _input_data(self):
        return self._client.packets["PlayerAuthInputPacket"].InputData

    def _held_item(self):
        return self._item_in_slot(self._selected_slot)

    def _item_in_slot(self, slot):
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
            remaining = self._stack_of(held, held.stack_size - 1, held.net_id_variant)
        world = bp.InventoryAction(
            source=bp.InventorySource(type=bp.InventorySourceType.WORLD_INTERACTION, flags=0),
            slot=0,
            from_item_descriptor=bp.SerializedNetworkItemStackDescriptor(),
            to_item_descriptor=self._stack_of(held, 1, held.net_id_variant),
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
    def _stack_of(item, count, net_id):
        return bp.SerializedNetworkItemStackDescriptor(
            id=item.id,
            stack_size=count,
            aux_value=item.aux_value,
            net_id_variant=net_id,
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

    def _put_item(self, slot, destination, amount):
        item = self._item_in_slot(slot)
        count = amount or item.stack_size
        window_item = self._client.window_items.get(destination, bp.SerializedNetworkItemStackDescriptor())
        request_id = self._next_request_id()
        place = bp.ItemStackRequestCereal.PlaceActionData(
            amount=count,
            source=self._request_slot((bp.ContainerEnumName.HOTBAR_CONTAINER, slot), item.net_id_variant),
            destination=self._request_slot(destination, window_item.net_id_variant),
        )
        remaining = bp.SerializedNetworkItemStackDescriptor(net_id_variant=request_id)
        if item.stack_size > count:
            remaining = self._stack_of(item, item.stack_size - count, request_id)
        self._client.inventory[slot] = remaining
        self._client.window_items[destination] = self._stack_of(item, count, request_id)
        self._send_requests([(request_id, [place])])

    def _enchant(self, choice):
        cereal = bp.ItemStackRequestCereal
        option = self._client.enchant_options[choice]
        target = self._client.window_items[ENCHANTING_INPUT_SLOT]
        nbt_type = bp.nbt.Type
        enchants = [enchant for group in option.enchants.item_enchants for enchant in group]
        ench = struct.pack("<bh4sbi", nbt_type.LIST, 4, b"ench", nbt_type.COMPOUND, len(enchants))
        for enchant in enchants:
            ench += struct.pack("<bh2sh", nbt_type.SHORT, 2, b"id", enchant.enchant_type)
            ench += struct.pack("<bh3sh", nbt_type.SHORT, 3, b"lvl", enchant.level)
            ench += struct.pack("<b", nbt_type.END)
        header = struct.pack("<hbbh", -1, 1, nbt_type.COMPOUND, 0)
        name = self._client.item_names[target.id]
        count = target.stack_size
        aux = target.aux_value
        entries = {}
        rest = target.user_data_buffer[2:]
        if name == "minecraft:book":
            name = "minecraft:enchanted_book"
            count = 1
            aux = 0
            rest = struct.pack("<ii", 0, 0)
        elif target.user_data_buffer.startswith(header):
            entries, end = _nbt_entries(target.user_data_buffer, len(header))
            rest = target.user_data_buffer[end:]
        entries[b"ench"] = ench
        tag = b"".join(entries[key] for key in sorted(entries))
        user_data = header + tag + struct.pack("<b", nbt_type.END) + rest
        request_id = self._next_request_id()
        enchanted = bp.SerializedNetworkItemStackDescriptor(
            id=next(item_id for item_id, item_name in self._client.item_names.items() if item_name == name),
            stack_size=count,
            aux_value=aux,
            net_id_variant=request_id,
            block_runtime_id=target.block_runtime_id,
            user_data_buffer=user_data,
        )
        actions = [
            cereal.CraftRecipeActionData(recipe_net_id=option.enchant_net_id, num_crafts=1),
            cereal.CraftResultsActionData(
                craft_results=[
                    cereal.NetworkItemInstanceDescriptorData(
                        item_descriptor=cereal.ItemNameDescriptorData(full_name=name, aux_value=aux),
                        stack_size=count,
                        block_runtime_id=target.block_runtime_id,
                        user_data_buffer=user_data,
                    )
                ],
                num_crafts=1,
            ),
            cereal.ConsumeActionData(
                amount=target.stack_size, source=self._request_slot(ENCHANTING_INPUT_SLOT, target.net_id_variant)
            ),
            cereal.PlaceActionData(
                amount=count,
                source=self._request_slot((bp.ContainerEnumName.CREATED_OUTPUT_CONTAINER, 50), request_id),
                destination=self._request_slot(ENCHANTING_INPUT_SLOT, request_id),
            ),
        ]
        self._client.window_items[ENCHANTING_INPUT_SLOT] = enchanted
        if not self._client.instabuild:
            material = self._client.window_items[ENCHANTING_MATERIAL_SLOT]
            actions.append(
                cereal.ConsumeActionData(
                    amount=choice + 1, source=self._request_slot(ENCHANTING_MATERIAL_SLOT, material.net_id_variant)
                )
            )
            self._client.window_items[ENCHANTING_MATERIAL_SLOT] = self._stack_of(
                material, material.stack_size - choice - 1, request_id
            )
        self._send_requests([(request_id, actions)])

    def _close_window(self):
        inventory = self._client.inventory
        window_items = self._client.window_items
        requests = []
        for slot in (ENCHANTING_INPUT_SLOT, ENCHANTING_MATERIAL_SLOT):
            item = window_items.get(slot)
            if item is None or item.stack_size == 0:
                continue
            if any(held.id == item.id for held in inventory.values()):
                raise RuntimeError("the bot cannot return an item to an inventory that holds the same item")
            index = next((index for index, held in inventory.items() if held.id == 0), None)
            if index is None:
                raise RuntimeError("the bot has no empty inventory slot to return the item to")
            request_id = self._next_request_id()
            place = bp.ItemStackRequestCereal.PlaceActionData(
                amount=item.stack_size,
                source=self._request_slot(slot, item.net_id_variant),
                destination=self._request_slot(
                    (bp.ContainerEnumName.COMBINED_HOTBAR_AND_INVENTORY_CONTAINER, index),
                    inventory[index].net_id_variant,
                ),
            )
            inventory[index] = self._stack_of(item, item.stack_size, request_id)
            requests.append((request_id, [place]))
        if requests:
            self._send_requests(requests)
        self._client.queue(
            self._client.packets["ContainerClosePacket"](
                container_id=self._client.window.container_id,
                container_type=bp.ContainerType.NONE,
                server_initiated_close=False,
            )
        )
        self._client.window = None
        self._client.server_closed_container_type = None
        window_items.clear()
        self._client.enchant_options = []

    @staticmethod
    def _request_slot(slot, net_id):
        name, index = slot
        return bp.ItemStackRequestCereal.SlotInfoData(
            full_container_name=bp.FullContainerName(name=name), slot=index, net_id_variant=net_id or 0
        )

    def _next_request_id(self):
        self._request_id -= 2
        return self._request_id

    def _send_requests(self, requests):
        self._client.queue(
            self._client.packets["ItemStackRequestPacket"](
                requests=[
                    bp.ItemStackRequestPacketData.RequestData(
                        client_request_id=bp.ItemStackRequestId(raw_id=request_id),
                        actions=actions,
                        strings_to_filter=[],
                        strings_to_filter_origin=bp.TextProcessingEventOrigin.UNKNOWN,
                    )
                    for request_id, actions in requests
                ]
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

    def _keep_callback_error(self, loop, context):
        if self._callback_error is None:
            self._callback_error = context.get("exception")
        loop.default_exception_handler(context)

    def _raise_error(self):
        error = self._client.error or self._callback_error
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
            window = self._client.window
            if window is not None and window.type == self._client.server_closed_container_type:
                self._close_window()
            self._send_input()
            await self._client.flush()
            deadline += TICK_SECONDS
            await asyncio.sleep(max(0.0, deadline - self._loop.time()))

    def _send_input(self):
        input_packet = self._client.packets["PlayerAuthInputPacket"]
        input_data = []
        pos_delta = NO_MOVEMENT
        move = bp.Vec2(x=0.0, y=0.0)
        can_glide = False
        if self._steps:
            step_input, pos_delta, move, yaw, can_glide = self._steps.pop(0)
            input_data.extend(step_input)
            self._advance(pos_delta, yaw)
        jumping = input_packet.InputData.JUMPING in input_data
        jump_pressed = jumping and not self._was_jumping
        self._was_jumping = jumping
        input_data.extend(self._fly_input(jump_pressed))
        input_data.extend(self._glide_input(jump_pressed, can_glide))
        input_data.extend(self._sneak_input())
        input_data.extend(self._sprint_input(move))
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


def _nbt_entries(data, pos):
    entries = {}
    while data[pos] != bp.nbt.Type.END:
        (name_length,) = struct.unpack_from("<H", data, pos + 1)
        end = _nbt_payload_end(data, pos + 3 + name_length, data[pos])
        entries[data[pos + 3 : pos + 3 + name_length]] = data[pos:end]
        pos = end
    return entries, pos + 1


def _nbt_payload_end(data, pos, tag_type):
    if tag_type == bp.nbt.Type.COMPOUND:
        return _nbt_entries(data, pos)[1]
    if tag_type == bp.nbt.Type.LIST:
        item_type, count = struct.unpack_from("<bi", data, pos)
        pos += 5
        for _ in range(count):
            pos = _nbt_payload_end(data, pos, item_type)
        return pos
    if tag_type == bp.nbt.Type.STRING:
        return pos + 2 + struct.unpack_from("<H", data, pos)[0]
    if tag_type == bp.nbt.Type.BYTE_ARRAY:
        return pos + 4 + struct.unpack_from("<i", data, pos)[0]
    if tag_type == bp.nbt.Type.INT_ARRAY:
        return pos + 4 + 4 * struct.unpack_from("<i", data, pos)[0]
    return (
        pos
        + {
            bp.nbt.Type.BYTE: 1,
            bp.nbt.Type.SHORT: 2,
            bp.nbt.Type.INT: 4,
            bp.nbt.Type.INT64: 8,
            bp.nbt.Type.FLOAT: 4,
            bp.nbt.Type.DOUBLE: 8,
        }[tag_type]
    )
