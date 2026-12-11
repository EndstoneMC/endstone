# Finding a data global

A data entry is one of three kinds; the key format and the meaning of each field are in `rules/symbols.md`:

- a global read through a rip-relative load: `rip_relative = true`, `rip_offset` at the disp32, the key a plain `Class::member` string read with `BEDROCK_VAR`;
- a global reached with `extra` rebasing the resolved address;
- a byte-patch site inside a function.

## With capstone

1. A global read by a uniquely anchored function: find the anchor function ([function.md](function.md)), then the rip-relative load or store of the global inside it. Every rip reference to a global computes the same address, so the first matching reference locates it.
2. A zero-initialised global built at run time by a unity static initializer (`_GLOBAL__sub_I_unity_*`): anchor on a string or constant the initializer also builds, and find the rip-relative store or load near it (`BlockState::StateListNode::mHead` through `"conditional_bit"`, whose xrefs sit in the initializers that link each `BlockState` into the list).
   - An initializer writes the wanted global and a run of neighbouring statics with the same `mov [rip+d],reg` shape, so a signature cut from an initializer store can land on a neighbour (`"potion.moveSpeed"` led to `MobEffect::MOVEMENT_SPEED`, 0x190 below `MobEffect::mMobEffects`): finish on the read side (In IDA 2).
   - When the class's ids are run-time-initialised `HashedString` globals copied from the registry, the id string reaches registration as a stack temporary alone: use a vtable scan (`abi` `references/vtable/find-and-diff.md`) or follow the inline FNV id hashes through registration ([function.md](function.md), With capstone 3).
3. Prove a `.bss` global's address by its reference population, since `.bss` is `SHT_NOBITS` with no file content: scan `.text` for every rip reference to the address (`capstone`, Strings and references), group the hits by containing function, and compare the count and per-function distribution across builds. Skip string anchors for these: the static-init blobs that reference such globals change content between builds.
   - Histogram the displacement over `.text` to show that many matches all load one global (Linux `BlockState::StateListNode::mHead`).

## In IDA

1. Cut a data-global signature from an instruction that references the global. idalib resolves no pretty names of globals, so start from the VA in `src/bedrock/symbols/windows.h`, or find an unknown VA with `list_globals(filter:"*instanceMutable*")`, and run `xrefs_to(global_VA, limit:6)`. The referencing instructions are rip-relative (`48 8B 0D`, `48 8B 1D`, `48 8D 3D`, `48 89 0D`): `make_signature` one of them with `rip_offset = 3`, or run `find_xref_signatures(<address>)`, since globals have few xrefs. Keep the signature unique ([cut.md](cut.md), Choose the form).
2. An array global: anchor on the inlined bounds-checked indexed read, `cmp <id>,<N-1>; ja; lea <reg>,[base]; mov <reg>,[<reg>+<id>*8]; test`, in place of an initializer store. Its index proves the address is the array base; its bound immediate survives recompilation, so drift fails loudly as a miss; and the read usually matches in both builds as a masked signature ([cut.md](cut.md), With capstone).
   - Tell the base from a neighbouring static by xref shape: the base has hundreds of indexed loads; a named static has a handful of `cmp reg,[rip+d]` compares and `mov qword [rip+d],0` teardown stores.
   - Name in the recipe the function the signature was cut from: the same bounds-checked read sits in many functions.
3. A global behind a wrapper: `extra` steps from the loaded field to the object the key names. `MinecraftWorkerPool::ASYNC` uses `extra = -16`, because the load reads the raw `WorkerPool*` at +0x10 of the `Bedrock::NonOwnerPointer<WorkerPool>` and the key names the `NonOwnerPointer`.
4. A byte-patch site inside a function: reach the function through its caller, find the one compare that matters and point `extra` at the byte. The cache caps are the model. `ChunkBlenderFactory::getOrCreateChunkBlender::cache_cap` (`extra = 6`) is reached from `OverworldGeneratorMultinoise::chunkPosNeedsBlending`'s generator vtable slot after `canLaunchTasks`, and `DBChunkStorage::_hasChunk::cache_cap` (`extra = 9`) from the `DBChunkStorage.cpp:323` blending lambda. Each is the one cache-size compare after the cache insert and before the wipe (Windows 10000 = `0x2710` and 30000 = `0x7530` with `jb`; Linux 9999 and 29999 with `jbe`), and `extra` lands on the third byte of the imm32. The `not divisible by 8` warning is expected here, and the key is any unique name.
5. Command parse rules and type ids.
   - Take a hard enum's parse from the enum's own function through `registerOverloadInternal`: its `ParseRuleFor<T>::instance` is `{null, 0}` on Windows and a return-0 stub on Linux.
   - Locate a basic-type `CommandRegistry::ParseRuleFor<T>::instance` as a data entry. `parse<std::string>` alone is public, the selector and position parses are ICF-folded on Windows ([inlined-and-folded.md](inlined-and-folded.md), In IDA 6), and `registerOverloadInternal` pointer-compares `parse_rule` with `ParseRuleFor<std::unique_ptr<Command>>::instance`, so the instance identity matters, not the folded function.
   - Anchor each on its initializer. On Windows that is one leaf stub per type, `lea rax,[parse]; mov [rip+instance],rax; mov dword [rip+instance+8],<Symbol>; ret`, whose immediate (such as `10004Ah`) identifies the parameter type; on Linux one static initializer storing at `+16`. The stubs keep their order across builds. The `CommandSelector<Actor>` and `CommandSelector<Player>` instances share symbol `0x100008`, so include the neighbouring store.
   - Read a `Bedrock::type_id<Ctx, T>` id at run time, and build a `CommandParameterData` with that id: the ids are lazy function-local statics from a counter starting at 0, handed out in the order the context's first consumer asks, which changes between builds. The `Bedrock::type_id<CommandRegistry, std::string>` id is reachable through `registerOverloadInternal`'s Enum-branch `cmp ax, word [rip+id]`; read the other ids at run time, since they load in identical inlined blocks.
6. A class static that became a guarded function-local static: find the new static through its out-of-line accessor (`Enchant::mEnchants` became `EnchantmentRegistry::instanceMutable::me`, found through the `getEnchant` accessor called from `EnchantCommand::execute`, `"commands.enchant.notFound"`, whose begin load resolves the static). Read the new static after BDS has constructed it: an entry on the old static skips the initialisation guard and crashes on first use (`find` on a zeroed MSVC `unordered_map`).
7. Before writing a value derived from a symbol entry into a mutable BDS global, re-read the global.

## With the symbols

- A data global has a PDB data public or a `.symtab` OBJECT symbol at the resolved address: check it. `EnchantmentRegistry::instanceMutable::me` is a PDB public of 88 bytes and a Linux `.symtab` object of 64. Globals with no public stay on their signature (`ida` `references/symbol-files.md`, Names with no public).
- Confirm a static-initialised entry such as `ParseRuleFor<T>::instance` in a named Linux database through the named `CommandRegistry::parse<T>` its initializer loads, or against an older named Windows database.

## Confirm

- Verify a global by section membership plus the reference population (With capstone 3): the dominant referencer carries the recipe's marker string, and the referencer count and per-function distribution stay stable across builds. Globals have no `.pdata`, prologue, strings or alignment guarantee.
- On a hotfix, a global's delta of 0 while code shifted is correct (`capstone` `references/compare-builds.md`, RVA-delta bands).
- For an array, compare the resolved address with the base a consumer reads.
- For a byte-patch site, check that the compare is the one such immediate in the function and that the address lies inside the function's extent. The hook's expected-byte guard checks the byte at run time: `src/endstone/runtime/hook.cpp` checks that the byte is `0x00` and writes `0x10`, raising the caps to about one million.
