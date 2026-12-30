from endstone_test import run_command

TABLE = (1, 1, 1)
SWORD = "minecraft:diamond_sword"
LAPIS = "lapis_lazuli"
LEVELS = 30


async def test_enchanting_with_the_first_offer_enchants_the_item_for_one_lapis(env, server, bot):
    player = server.get_player(bot.name)
    inventory = player.inventory
    start = player.exp_level

    def enchanted():
        assert bot.current_window is None
        swords = list(inventory.all(SWORD).values())
        assert len(swords) == 1
        assert swords[0].item_meta.has_enchants
        env.assert_player_has_item(bot.name, LAPIS, quantity=2)
        env.assert_level(bot.name, start + LEVELS - 1)

    run_command(f"clear {bot.name}")
    assert run_command(f"gamemode survival {bot.name}")
    try:
        assert run_command(f"replaceitem entity {bot.name} slot.hotbar 0 {SWORD}")
        assert run_command(f"replaceitem entity {bot.name} slot.hotbar 1 {LAPIS} 3")
        assert run_command(f"xp {LEVELS}L {bot.name}")
        env.set_block_type("minecraft:enchanting_table", TABLE)
        await env.until(lambda: bot.held_item is not None and bot.held_item.id != 0)
        await env.until(lambda: bot.block_runtime_id(TABLE) is not None)
        bot.selected_slot_index = 0
        bot.interact_with_block(TABLE)
        await env.until(lambda: bot.current_window is not None)
        bot.put_target_item(0)
        bot.put_lapis(1)
        await env.until(lambda: bot.enchantments)
        bot.enchant(0)
        bot.close_window()
        await env.until(enchanted)
    finally:
        run_command(f"xp {start - player.exp_level}L {bot.name}")
        assert run_command(f"gamemode creative {bot.name}")
        run_command(f"clear {bot.name}")
