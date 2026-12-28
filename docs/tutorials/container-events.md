# Handle container events

Use `InventoryOpenAttemptEvent` to deny a block interaction, `InventoryOpenEvent` to work with a container
that actually opened, and `InventoryCloseEvent` to observe the end of a session.

## Choose a listener

| Event | When it fires | Cancellable |
| --- | --- | --- |
| `InventoryOpenAttemptEvent` | After an allowed `PlayerInteractEvent`, before the server handles a supported block interaction | Yes |
| `InventoryOpenEvent` | When the server reports a successful open | No |
| `InventoryCloseEvent` | When the server reports a close for a tracked session | No |

Cancelling an attempt stops the entire interaction. Allowing it still leaves the decision to the server.
For example, a solid block above a chest can prevent the chest from opening. Record successful visits in
the open listener. Changes a plugin makes to inventory contents take effect immediately, even if the
plugin later cancels the attempt.

The attempt listener covers chests, trapped chests, barrels, ender chests, shulker boxes, furnaces,
blast furnaces, smokers, hoppers, dispensers, droppers and brewing stands. It skips sneaking players
holding an item so they can place blocks. Entity containers and opens outside the block interaction
path can produce an open notification without an attempt. Do not rely on this listener alone for
access control across all container types.

## Check permissions and inspect a container

The examples use a plugin permission named `example.container.open`. Declare it in your plugin and
grant it to players who should have access. See [Register event listeners](register-event-listeners.md)
for plugin setup.

=== ":fontawesome-brands-python: Python"

    ``` python
    from endstone.event import (
        InventoryCloseEvent,
        InventoryOpenAttemptEvent,
        InventoryOpenEvent,
        event_handler,
    )
    from endstone.plugin import Plugin

    class ContainerPlugin(Plugin):
        api_version = "{{ git.short_tag[1:].rsplit('.', 1)[0] }}"

        def on_enable(self) -> None:
            self.register_events(self)

        @event_handler
        def on_attempt(self, event: InventoryOpenAttemptEvent):
            if not event.player.has_permission("example.container.open"):
                event.cancel()

        @event_handler
        def on_open(self, event: InventoryOpenEvent):
            inventory = event.inventory
            if inventory is not None:
                self.logger.info(f"{event.player.name} opened {inventory.size} slots")

        @event_handler
        def on_close(self, event: InventoryCloseEvent):
            self.logger.info(f"{event.player.name} closed {event.inventory_type.name}")
    ```

=== ":simple-cplusplus: C++"

    ``` c++
    #include <endstone/endstone.hpp>

    class ContainerPlugin : public endstone::Plugin {
    public:
        void onEnable() override
        {
            registerEvent(&ContainerPlugin::onAttempt, *this);
            registerEvent(&ContainerPlugin::onOpen, *this);
            registerEvent(&ContainerPlugin::onClose, *this);
        }

        void onAttempt(endstone::InventoryOpenAttemptEvent &event)
        {
            if (!event.getPlayer()->hasPermission("example.container.open")) {
                event.cancel();
            }
        }

        void onOpen(endstone::InventoryOpenEvent &event)
        {
            if (const auto &inventory = event.getInventory()) {
                getLogger().info("{} opened {} slots", event.getPlayer()->getName(), inventory->getSize());
            }
        }

        void onClose(endstone::InventoryCloseEvent &event)
        {
            getLogger().info("{} closed a container", event.getPlayer()->getName());
        }
    };
    ```

## Work with the event data

All three events inherit from `InventoryEvent`. Register each concrete event you need.

| Python | C++ | Meaning |
| --- | --- | --- |
| `player` | `getPlayer()` | The viewer. Two players can have different sessions at the same block. |
| `inventory_type` | `getInventoryType()` | The interface category. Several blocks share `InventoryType.CONTAINER`. |
| `block` | `getBlock()` | The original block position, when applicable. Its contents or block type may have changed. |
| `actor` | `getActor()` | The owning actor, if the server provided one and it still exists. |
| `inventory` | `getInventory()` | A live inventory for a supported block, or the viewer's personal ender chest. |

`block`, `actor` and `inventory` can each be absent. Check them independently. An entity container can
have an actor but no inventory. A chest destroyed while open can still have a block position at close.
Disconnect cleanup can discard a session without a close notification.

Read `inventory.size` or `getSize()` before choosing a slot. Indices start at zero. A single chest
has 27 slots and a paired chest has 54. Use `get_item(i)` / `getItem(i)` to read and
`set_item(i, stack)` / `setItem(i, stack)` to write. Clear a slot with `clear(i)`. In Python,
an empty slot returns `None` and an out-of-range index raises `IndexError`.

Use inventories on the server thread. Copy the values you need during the callback. A retained
block inventory can raise `RuntimeError` in Python or `std::runtime_error` in C++ after removal,
replacement, unloading or a change in capacity. Obtain a fresh inventory on the next open.

See the [event reference](../reference/python/event.md) and [inventory reference](../reference/python/inventory.md).
