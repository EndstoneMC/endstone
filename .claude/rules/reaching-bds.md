---
paths:
  - "src/endstone/runtime/**"
  - "src/bedrock/**"
  - "scripts/configs/**"
---

# Reaching BDS

## Choosing where to hook

- Catch an action at the first layer that has it:
  1. A BDS gameplay event: grep `src/bedrock/world/events/*_events.h`, catch it in `script_*_gameplay_handler.cpp` and fire the `endstone::` event through `callEvent`.
  2. A function hook on the one function every path funnels through (`Player::stopSleepInBed`).
  3. An `EndstonePacketHandler::handle` specialization, for pure client intent: a packet hook misses commands, dispensers, redstone and scripts, and fires before BDS rules the action legal.
- Find the funnel:
  1. Name Paper's moment ("after X is validated, before Y is applied") from where Paper calls the event.
  2. Locate the BDS routine that applies Y by something it provably touches: a sound, particle, stat, loot or spawn call, `setBlock`, `remove` or `add`, a unique format string.
  3. Walk `xrefs_to` callers up until every path funnels through one function that both platforms keep out of line, with validation above and the mutation below.
  4. Confirm the non-player paths reach it.
- Reach a BDS function by the first of these that works, and say on the Linear issue why the ones above it fail:
  1. a BDS gameplay event;
  2. an already resolved anchor, a member read of a reconstructed struct, or the caller Endstone already hooks;
  3. a faithful reimplementation of a readable non-virtual body in `src/bedrock` (`rules/bedrock.md`);
  4. the one function upstream of every symbol a feature needs;
  5. a new symbol config entry or a vtable hook, each re-cut on both platforms every bump; an over-generic pattern can bind the wrong function with no warning.
- A read-only accessor, a convenience wrapper over an existing reconstruction, or a value an existing hook already sees stops at options 1 to 4.
- Back a performance hook with a measured server-thread cost, and delete it when a cheaper mechanism covers it.
- Hook a gameplay-handler virtual through `vhook::create<Ordinal>`. Hook every other function through a symbol config entry; when no stable pattern can be cut, use a vtable hook and say why on the Linear issue. A wrong ordinal calls another function with no error, while a stale pattern fails at the dumper.
