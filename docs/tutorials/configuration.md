# Configuration and environment variables

The read-only configuration API combines `config.toml` with environment
variables. Environment values take precedence and can also add new keys.
Reading configuration never modifies the file. A configuration object is a
snapshot; obtain a new one to reread the file and process environment.

The server reads `endstone.toml` with the `ENDSTONE` prefix:

```sh
export ENDSTONE__NETWORK__IPV6=true
export ENDSTONE__SETTINGS__ALLOW_CLIENT_PACKS=true
export ENDSTONE__NETWORK__STUN_SERVERS__0=stun:example.org:3478
```

In the environment, `__` separates path segments. In API calls, use `:`.
Keys are case-insensitive, and `-` and `_` are equivalent within a segment.
TOML keys that collide under these rules are rejected. Keys containing `:`
or `__` are not supported. Environment keys that normalize to the same path
are also rejected. Arrays use numeric path segments; overriding one index does
not remove other indices.

## C++ plugins

```cpp
auto config = getConfiguration("MY_PLUGIN");  // config.toml + MY_PLUGIN__...
auto host = config.get("database:host").value_or("localhost");
auto port = config.getInt("database:port").value_or(5432);
auto enabled = config.getBool("database:enabled").value_or(false);
```

An empty prefix disables environment overrides. `get` returns an optional
string; `getInt`, `getDouble`, and `getBool` convert the value, returning an
empty optional for a missing key and throwing `std::invalid_argument` for an
invalid value. `getChildren` lists immediate child segments.

## Python plugins

```python
class MyPlugin(Plugin):
    config_prefix = "MY_PLUGIN"

    def on_enable(self):
        config = self.configuration
        port = config.get_int("database:port")
```

The C++ configuration API powers the Python `configuration` property as well.
The existing `config`, `reload_config()` and `save_config()` methods still
work with the TOML file only. Thus, saving `config` does not persist
environment values. To change the file, modify `config` and call
`save_config()`; obtain a new `configuration` snapshot to see the change.

If a TOML file is absent, configuration starts empty. Invalid TOML, ambiguous
keys, and invalid requested conversions raise an error; environment values are
never included in conversion error messages. Boolean values are `true` or
`false` (case-insensitive), integers are decimal, and floating-point values
use standard numeric syntax.

## Configuration providers

Use `ConfigurationBuilder` to choose sources and their order. Each provider is
loaded when `build()` is called; later providers override earlier providers for
the same key. Building again reloads the sources and leaves existing snapshots
unchanged. Errors raised by a provider are propagated to the caller.

```cpp
auto config = endstone::ConfigurationBuilder()
    .addDefaults({{"database:port", "5432"}})
    .addToml(getDataFolder() / "config.toml")
    .addEnvironment("MY_PLUGIN")
    .build();
```

In C++, implement `ConfigurationProvider::load()` and register a
`std::shared_ptr<ConfigurationProvider>` with `addProvider()`. Return a map of
colon-separated paths to strings. Providers must not modify their sources
while loading. Invalid paths or keys that collide after normalization within
one provider are rejected.

Python plugins can implement the same C++ interface:

```python
from endstone.plugin import ConfigurationBuilder, ConfigurationProvider

class CustomProvider(ConfigurationProvider):
    def load(self) -> dict[str, str]:
        return {"database:host": "db.example.com"}

config = (ConfigurationBuilder()
          .add_defaults({"database:port": "5432"})
          .add_toml(self.data_folder / "config.toml")
          .add_provider(CustomProvider())
          .add_environment("MY_PLUGIN")
          .build())
```

`Plugin.configuration` and C++ `Plugin::getConfiguration()` remain
convenience shortcuts for TOML followed by ENV. Use a builder when additional
providers or a different order are needed.
