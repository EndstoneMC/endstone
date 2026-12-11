---
paths:
  - "src/endstone/**"
---

# Threading

## The server thread

- BDS's server thread is named `MC_SERVER` and runs Endstone's scheduler.
- In `init()` (`src/endstone/runtime/main.cpp`), name the main thread `Main` and call `EndstoneServer::setMainThread` before `hook::install()`.
- Keep thread identity in a function-local static: a namespace-scope `std::thread::id` is re-zeroed by static initialisation after the library constructor has recorded it.
- The Endstone API is callable only from the server thread. When a caller breaks that contract, fix the caller.
- A server-thread-only mutator throws through `Preconditions::checkState(getServer().isPrimaryThread(), ...)`. Allow any thread only where Paper does, as for `createBossBar`.
- A hook that touches BDS registries or the level checks `isPrimaryThread()` and logs an error otherwise. Install vtable hooks from `ServerInstanceLifecycleListener::onServerThreadStarted`.
- Touch BDS pools and globals only after `ServerInstance::initializeServer`: a prefetch or write in the first seconds of startup hits them uninitialised.

## Sends and packets

- Route player-facing sends (messages, packets, forms, sounds, titles, maps, particles) through `deferToServerThread`: build the packet and validate arguments on the caller's thread, and hop only the send.
- Run `PacketSendEvent`, `PacketReceiveEvent`, packet patching and every packet handler on the server thread; only decrypt, decompress and split may leave it. Wake a network worker at most once per batch: BDS runs one shared network worker-pool thread and decrypts each connection serially. Dispatch `PacketSendEvent` inline at send time.

## Firing an event

- Fire synchronous events on the server thread and asynchronous events off it; `callEvent` logs an error and drops a mismatch. Gate the liquid block hooks' events on `!isInstaticking()`, or `BlockFormEvent` floods the log while chunks instatick.
- The handler map sits under a `std::shared_mutex`, `event_handlers_mtx_`; `callEvent` copies the handler list under a shared lock and runs listeners with no lock held. Run nothing that takes the GIL while holding a handler-map lock, and release removed handlers after unlocking and before releasing plugin references.

## Scheduler

- The scheduler runs from the sim tick, the hooked `Level::tick`, with `current_tick_` seeded from the persisted level tick. Same-tick tasks run in order of next run, then creation time, then task id.
- Take the next task off the queue into a local `shared_ptr` before running it. Release a task's callable once the scheduler is done with it: cancelled, a one-shot that ran, or the last async worker finished.

## Taking a lock

- Hold the scheduler lock and a task's lock one at a time: collect the targets under one lock, release it, then act on them.
- Guard a list mutated from several threads with a mutex, copy it out under the lock, and call listeners and updates after release, as boss bars do.
- Call plugin code such as listeners, and destroy plugin-held objects, only after a core lock such as the command map's mutex is released. Collect the targets and move doomed objects into locals declared before the `lock_guard`, because a Python-derived object's deleter takes the GIL.
