from collections.abc import Callable, Iterable
from typing import TypeVar, overload

import lazy_loader as lazy

from endstone._python.event import Cancellable as _Cancellable
from endstone._python.event import Event as _Event
from endstone._python.event import EventPriority

_F = TypeVar("_F", bound=Callable[..., None])


@overload
def event_handler(__func: _F) -> _F: ...


@overload
def event_handler(
    *, priority: EventPriority = ..., ignore_cancelled: bool = ..., packet_ids: Iterable[int] | None = ...
) -> Callable[[_F], _F]: ...


def event_handler(
    func=None,
    *,
    priority: EventPriority = EventPriority.NORMAL,
    ignore_cancelled: bool = False,
    packet_ids: Iterable[int] | None = None,
):
    if packet_ids is not None:
        packet_ids = tuple(packet_ids)
        if any(type(packet_id) is not int or packet_id < 0 for packet_id in packet_ids):
            raise ValueError("packet_ids must contain non-negative integers")

    def decorator(f):
        f._is_event_handler = True
        f._priority = priority
        f._ignore_cancelled = ignore_cancelled
        f._packet_ids = packet_ids
        return f

    if func:
        return decorator(func)

    return decorator


class _CancellableMeta(type(_Event)):
    def __instancecheck__(cls, instance):
        if cls is Cancellable and isinstance(instance, _Cancellable):
            return True
        return super().__instancecheck__(instance)

    def __subclasscheck__(cls, subclass):
        if cls is Cancellable and issubclass(subclass, _Cancellable):
            return True
        return super().__subclasscheck__(subclass)


class Cancellable(metaclass=_CancellableMeta):
    """
    Represents an event that may be cancelled by a plugin or the server.
    """

    @property
    def is_cancelled(self) -> bool:
        """
        Gets or sets the cancellation state of this event.

        A cancelled event will not be executed in the server, but will still pass to other plugins.
        """
        return getattr(self, "_cancelled", False)

    @is_cancelled.setter
    def is_cancelled(self, arg1: bool) -> None:  # noqa
        setattr(self, "_cancelled", arg1)

    def cancel(self) -> None:
        """
        Cancel this event.

        A cancelled event will not be executed in the server, but will still pass to other plugins.
        """
        self.is_cancelled = True


__getattr__, __dir__, __all__ = lazy.attach(
    "endstone._python",
    submod_attrs={
        "event": [
            "ActorChangeBlockEvent",
            "ActorDamageEvent",
            "ActorDeathEvent",
            "ActorDismountEvent",
            "ActorEvent",
            "ActorExplodeEvent",
            "ActorKnockbackEvent",
            "ActorPickupItemEvent",
            "ActorRemoveEvent",
            "ActorSpawnEvent",
            "ActorTeleportEvent",
            "ActorToggleGlideEvent",
            "ActorToggleSwimEvent",
            "BlockBreakEvent",
            "BlockCookEvent",
            "BlockEvent",
            "BlockExplodeEvent",
            "BlockFormEvent",
            "BlockFromToEvent",
            "BlockGrowEvent",
            "BlockPistonEvent",
            "BlockPistonExtendEvent",
            "BlockPistonRetractEvent",
            "BlockPlaceEvent",
            "BroadcastMessageEvent",
            "ChunkEvent",
            "ChunkLoadEvent",
            "ChunkUnloadEvent",
            "DimensionEvent",
            "Event",
            "EventResult",
            "InventoryEvent",
            "InventoryInteractEvent",
            "LeavesDecayEvent",
            "LevelEvent",
            "MapInitializeEvent",
            "MobEvent",
            "PacketReceiveEvent",
            "PacketSendEvent",
            "PlayerBedEnterEvent",
            "PlayerBedLeaveEvent",
            "PlayerChatEvent",
            "PlayerCommandEvent",
            "PlayerDeathEvent",
            "PlayerDimensionChangeEvent",
            "PlayerDropItemEvent",
            "PlayerEditBookEvent",
            "PlayerEmoteEvent",
            "PlayerEvent",
            "PlayerExpChangeEvent",
            "PlayerGameModeChangeEvent",
            "PlayerInteractActorEvent",
            "PlayerInteractEvent",
            "PlayerItemConsumeEvent",
            "PlayerItemHeldEvent",
            "PlayerJoinEvent",
            "PlayerJumpEvent",
            "PlayerKickEvent",
            "PlayerLevelChangeEvent",
            "PlayerLoginEvent",
            "PlayerMoveEvent",
            "PlayerPickupArrowEvent",
            "PlayerPickupExperienceEvent",
            "PlayerPickupItemEvent",
            "PlayerPortalEvent",
            "PlayerQuitEvent",
            "PlayerRespawnEvent",
            "PlayerShearActorEvent",
            "PlayerSkinChangeEvent",
            "PlayerTeleportEvent",
            "PlayerToggleCrawlEvent",
            "PlayerToggleFlightEvent",
            "PlayerToggleSneakEvent",
            "PlayerToggleSprintEvent",
            "PluginDisableEvent",
            "PluginEnableEvent",
            "ScriptMessageEvent",
            "ServerCommandEvent",
            "ServerEvent",
            "ServerListPingEvent",
            "ServerLoadEvent",
            "ThunderChangeEvent",
            "UnknownCommandEvent",
            "WeatherChangeEvent",
            "WeatherEvent",
        ],
    },
)

__all__.extend(["Cancellable", "EventPriority", "event_handler"])
