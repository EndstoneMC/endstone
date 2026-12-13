from endstone_test import FLOOR_BLOCK


def test_server_answers_a_vanilla_command(env):
    env.assert_block_present(FLOOR_BLOCK, (0, 0, 0))
