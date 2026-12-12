import bedrock_protocol as bp
from endstone_test import listen

from endstone.event import PacketReceiveEvent, PacketSendEvent

TARGET = (8, 1, 8)


def _near(position, world_pos):
    return abs(position[0] - world_pos[0]) < 1 and abs(position[2] - world_pos[2]) < 1


def _packet_class(bot, name):
    return {packet.__name__: packet for packet in bot.codec.packets.values()}[name]


def _decode(bot, packet_class, payload):
    return bot.codec.decode(packet_class, bytes(payload))


def _teleport(server, bot, world_pos):
    x, y, z = world_pos
    assert server.dispatch_command(server.command_sender, f"teleport {bot.name} {x} {y} {z}")


async def test_receive_event_carries_the_auth_input_the_bot_sent(env, server, bot):
    auth_input = _packet_class(bot, "PlayerAuthInputPacket")
    received = []

    def record(event):
        if event.packet_id == auth_input.ID and event.player is not None and event.player.name == bot.name:
            received.append(_decode(bot, auth_input, event.payload))

    with listen(PacketReceiveEvent, record):
        await env.until(lambda: len(received) >= 3)
    position = bot.position
    assert len(set(packet.client_tick for packet in received)) == len(received)
    assert all(abs(packet.pos.x - position[0]) < 1 and abs(packet.pos.z - position[2]) < 1 for packet in received)


async def test_cancelled_auth_input_with_block_actions_keeps_the_block(env, server, bot):
    auth_input = _packet_class(bot, "PlayerAuthInputPacket")
    env.set_block_type("minecraft:stone", (1, 1, 1))
    dropped = []

    def drop_block_actions(event):
        if event.packet_id == auth_input.ID and _decode(bot, auth_input, event.payload).player_block_actions:
            event.cancel()
            dropped.append(event.packet_id)

    with listen(PacketReceiveEvent, drop_block_actions):
        bot.break_block((1, 1, 1))
        await env.until(lambda: dropped)
        await env.idle(20)
    env.assert_block_present("minecraft:stone", (1, 1, 1))


async def test_send_event_carries_the_move_packet_the_bot_decodes(env, server, bot):
    move_player = _packet_class(bot, "MovePlayerPacket")
    target = env.world_block_location(TARGET)
    sent = []

    def record(event):
        if event.packet_id == move_player.ID and event.player is not None and event.player.name == bot.name:
            sent.append(_decode(bot, move_player, event.payload))

    with listen(PacketSendEvent, record):
        _teleport(server, bot, target)
        await env.until(lambda: _near(bot.position, target))
    assert len(sent) == 1
    assert sent[0].player_id == bot.runtime_id
    assert sent[0].reset_position == bp.PlayerPositionModeComponent.PositionMode.TELEPORT
    assert _near((sent[0].pos.x, sent[0].pos.y, sent[0].pos.z), target)


async def test_cancelled_send_keeps_the_packet_from_the_bot(env, server, bot):
    move_player = _packet_class(bot, "MovePlayerPacket")
    correction = _packet_class(bot, "CorrectPlayerMovePredictionPacket")
    target = env.world_block_location(TARGET)
    start = bot.position
    dropped = []

    def drop(event):
        if (
            event.packet_id in (move_player.ID, correction.ID)
            and event.player is not None
            and event.player.name == bot.name
        ):
            event.cancel()
            dropped.append(event.packet_id)

    with listen(PacketSendEvent, drop):
        _teleport(server, bot, target)
        await env.until(lambda: move_player.ID in dropped)
        await env.idle(20)
        assert _near(bot.position, start)
