---
paths:
  - "src/bedrock/**/*.cpp"
  - "src/endstone/core/network/**"
  - "src/endstone/runtime/bedrock_hooks/network_system.cpp"
  - "src/endstone/runtime/bedrock_hooks/server_instance.cpp"
---

# Reimplementing BDS Function Bodies

- Reimplement a BDS function only from its decompile, 1:1 in a `.cpp` beside its header: same steps, order, checks and error codes; then delete the symbol entries it replaces on both platforms.
- Match order of operations, integer widths and masks, the branch taken, initialisation and overflow guards.
- Copy an aliased id or key to a local before a loop that frees its storage.
- Match BDS's call path, not just its result: use the real container method (`find()`, not a linear scan) and the real callee, not a near-equivalent.
- Reproduce BDS limits (book limits, item meta) by following the decompiled control flow.
- When BDS returns void, compare state before and after the call to derive the Bukkit-style boolean.
- Reimplemented non-virtual bodies run for real; the virtual overrides stubbed with `unreachable()` are served by the real vtable.
- Re-check lists and tables copied from BDS on every bump; they go stale without a compile error.
- Never copy a BDS name table or its bound into a reimplementation; `CommandRegistry::symbolToString` reads static tables whose non-terminal bound grows between releases.
- Keep a body that builds a packet on the stack as a symbol, unless the packet is only handed to a sender; then build it with `MinecraftPackets::createPacket` and fill its payload, since the factory makes the same vtable and default payload and adds only the receive-side `handler_`.
- Never take `HardNonTerminal` values from BDS's `symbolToString` name table; its order is not the enum's.
- An argument-promoted LTO clone of a pure leaf predicate can be reimplemented 1:1 as the header declares it, which removes the symbol; verify by disassembling the compiled object next to the BDS body and with a Unicorn differential against the BDS body.
- Before briefing a no-new-symbols reimplementation, list the body's callees and inlined member reads on forward-declared, symbol-less types; they pull those types into scope.
