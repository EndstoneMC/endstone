import gc

import pytest

from endstone.plugin import ConfigurationBuilder, ConfigurationProvider


def test_provider_order_and_lifetime(tmp_path, monkeypatch):
    class CustomProvider(ConfigurationProvider):
        def load(self) -> dict[str, str]:
            return {"DATABASE:HOST": "custom", "extra:value": "42"}

    path = tmp_path / "config.toml"
    path.write_text("[database]\nhost = 'file'\nport = 5432\n", encoding="utf-8")
    monkeypatch.setenv("ENDSTONE_PROVIDER_TEST__DATABASE__PORT", "1234")
    builder = (
        ConfigurationBuilder()
        .add_defaults({"database:port": "1"})
        .add_toml(path)
        .add_environment("ENDSTONE_PROVIDER_TEST")
        .add_provider(CustomProvider())
    )
    gc.collect()
    first = builder.build()
    assert first.get("database:host") == "custom"
    assert first.get_int("database:port") == 1234
    assert first.get_int("extra:value") == 42
    monkeypatch.setenv("ENDSTONE_PROVIDER_TEST__DATABASE__PORT", "5678")
    assert first.get_int("database:port") == 1234
    assert builder.build().get_int("database:port") == 5678
    assert "1234" not in path.read_text(encoding="utf-8")


def test_provider_exception_and_collision():
    class BrokenProvider(ConfigurationProvider):
        def load(self) -> dict[str, str]:
            raise RuntimeError("provider failed")

    with pytest.raises(RuntimeError, match="provider failed"):
        ConfigurationBuilder().add_provider(BrokenProvider()).build()
    with pytest.raises(ValueError):
        ConfigurationBuilder().add_defaults({"some-key": "1", "some_key": "2"}).build()
