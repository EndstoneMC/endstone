import uuid

from endstone.scoreboard import Criteria


def test_added_objective_is_seen_by_vanilla(env, server):
    name = f"suite_{uuid.uuid4().hex[:8]}"
    server.scoreboard.add_objective(name, Criteria.DUMMY)
    try:
        env.assert_objective_present(name)
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {name}")


def test_unregistered_objective_is_gone_for_vanilla(env, server):
    name = f"suite_{uuid.uuid4().hex[:8]}"
    objective = server.scoreboard.add_objective(name, Criteria.DUMMY)
    try:
        env.assert_objective_present(name)
        objective.unregister()
        env.assert_objective_present(name, is_present=False)
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {name}")


def test_vanilla_objective_is_listed(server):
    name = f"suite_{uuid.uuid4().hex[:8]}"
    assert server.dispatch_command(server.command_sender, f"scoreboard objectives add {name} dummy")
    try:
        assert name in [objective.name for objective in server.scoreboard.objectives]
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {name}")


def test_vanilla_score_is_read_back(server):
    name = f"suite_{uuid.uuid4().hex[:8]}"
    assert server.dispatch_command(server.command_sender, f"scoreboard objectives add {name} dummy")
    try:
        assert server.dispatch_command(server.command_sender, f"scoreboard players set suite_entry {name} 3")
        objective = server.scoreboard.get_objective(name)
        assert objective is not None
        score = objective.get_score("suite_entry")
        assert score.is_score_set
        assert score.value == 3
        assert not objective.get_score("suite_unset_entry").is_score_set
    finally:
        server.dispatch_command(server.command_sender, f"scoreboard objectives remove {name}")
