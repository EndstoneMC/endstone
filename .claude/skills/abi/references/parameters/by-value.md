# A class passed or returned by value

Finding a declaration that changed, and hooking the right function, are in [changes.md](changes.md).

- A class is trivial for calls when its copy constructor, move constructor and destructor are each trivial or deleted, and at least one copy or move constructor is not deleted. The call then copies only its bytes.
- An invisible reference is the address of a temporary the caller makes and passes in the argument's place.
- sret is the hidden pointer to the caller's buffer for a returned object.

## A class passed by value: register or invisible reference

### With capstone

1. Read one BDS call site per platform, with capstone or in IDA, for every by-value parameter and for the return type.
   - On Linux, a value loaded into the argument's register is a trivial class of 16 bytes or less, and bytes copied straight into the outgoing stack area are a trivial class over 16 bytes. A stack address in the argument's register is an invisible reference.
   - On Windows, a value loaded into the register is a class of 1, 2, 4 or 8 bytes with a trivial copy constructor. Every other class arrives as a stack address; a call to the copy constructor into that temporary shows a non-trivial copy, a `movups`/`movaps` copy a trivial one.
2. Read the register the callee takes the argument through: on Windows `basic_storage<ServerPlayerCurrentMovementComponent>::try_emplace` reads its `EntityId` through r8, after `this` in rcx and the returned iterator's buffer in rdx (inferred), so BDS passes `EntityId` by invisible reference.

### With the headers

1. Declare the special members exactly as the header does, user-provided or defaulted, in class or out of line: they decide the convention.
   - On Linux, a user-provided copy constructor, move constructor or destructor sends the class by invisible reference.
   - On Windows, a class of 1, 2, 4 or 8 bytes with a trivial copy constructor travels in a register whatever its destructor and move constructor. Any other class travels as the address of a caller-made copy.
   - Copy assignment changes passing on neither platform.
   - Special members defaulted in class, or omitted, keep the class trivial for calls when every base and member is; it then travels in registers up to 8 bytes on Windows and 16 on Linux.
2. `Bedrock::typeid_t`: the first call of the string-pair overload of `CommandRegistry::_addEnumValuesInternal` crashes on both platforms, BDS dereferencing a 2-byte id as a pointer, when Endstone's model is trivially copyable. BDS's `typeid_t` has a user-provided copy constructor and travels by invisible reference. Declare the copy constructor and copy assignment BDS has, plus a value constructor so `{0}` ids build. Every by-value `typeid_t` parameter, `CommandParameterData`'s constructor included, follows the same convention.
3. `EntityId`: entt's virtual `try_emplace(EntityId, bool, const void *)` disagrees between BDS's pools and pools Endstone creates when Endstone's `EntityId` copy constructor is defaulted, since BDS's is user-provided. Declare it user-provided and `constexpr`, since entt 3.16 uses `EntityId` in constant expressions: `constexpr EntityId(const EntityId &other)` at `src/bedrock/entity/entity_id.h:49`.
4. `EntityContext` and `StrictEntityContext`: with implicit or in-class defaulted special members, a call to `ILevel::fetchStrictEntity`, which returns a `StrictEntityContext`, or to `IBlockSource::fetchCollisionShapes`, which takes `std::optional<const EntityContext>` by value, would use the wrong convention on Linux: an sret for the return, an invisible reference for the optional. The headers declare user-provided copy and move constructors, assignments and a destructor. Declare them out of line, defaulted where the bodies are trivial (`src/bedrock/entity/gamerefs_entity/entity_context.cpp`, `src/bedrock/entity/strict/strict_entity_context.cpp`); that also fixes `StackResultStorageEntity`, `StrictActorIDEntityContextPair` and `PassengerComponent`.
5. `CommandSoftEnumRegistry`, an 8-byte class the `ServerScoreboard` constructor takes by value, has a user-provided destructor and an implicit trivial copy constructor. Linux passes it by invisible reference and the caller destroys it; Windows passes the 8 bytes in a register and the callee destroys it. Declare that destructor on both platforms, defaulted in the `.cpp` (`src/bedrock/server/commands/command_soft_enum_registry.h:24` and `.cpp:17`), never as a platform-only fake copy constructor.
6. Check what each member of the model does to triviality: a third-party wrapper can make Endstone's class non-trivial where BDS's is trivial.
   - A model holding a `gsl::not_null<T *>` member gets a non-trivial implicit move constructor: in GSL 4.2.2 (`ms-gsl/4.2.2` in `conanfile.py`) `not_null`'s forwarding constructor is the one chosen to move it, so Itanium passes the class by invisible reference while Windows, which looks only at the copy constructor, passes it in a register. BDS passes `EntityModifier<T>` by value in a register; a model holding the registry as `gsl::not_null<EntityRegistry *>` crashes Linux on the first sneak, swim or crawl action, the hooked original reading a stack address as the `EntityRegistry`. Declare the model's copy constructor `= default`, which suppresses the implicit move.
7. After making a reconstructed type non-trivial for calls, re-check the by-value uses of every struct that embeds it; they become non-trivial too.
8. Track by-value parameter types that change between builds. `Bedrock::NotNullNonOwnerPtr<WorldClock>`, 24 bytes, non-trivial, by invisible reference, became `gsl::not_null<WorldClock *>`, 8 bytes, trivial, in a register, in the `onWorldClock*` listener virtuals and `WorldClockRestartEvent`. `std::optional<WebKey>` (`WebKey` is 40 bytes on Windows and 32 on Linux, non-trivial) is an invisible-reference temporary on both platforms.

### Confirm

1. The registers at the call match on both platforms, read with capstone or in IDA.
2. Whether the crash is gone is a test run: ask the user to run `test` now or defer it.

## Who destroys a by-value argument

### With the headers

1. MSVC destroys a by-value argument in the callee, Itanium in the caller.
2. Declare the hook's parameter and its call to the original both by value, exactly as BDS does, and forward it with `std::move`; a mismatch between them destroys the object twice or never on Windows. The Windows `BedrockLog::LogDetails::_log` hook takes `std::string message_text` by value (`src/endstone/runtime/bedrock_hooks/bedrock_event_logger.cpp:31-32`).

## Where a returned class goes

### With capstone

1. On Windows, a non-static member function returns every class type through a hidden buffer, even an 8-byte POD such as `ActorUniqueID` (`NearestAttackableTargetGoal::_findTarget`): `this` in rcx, the buffer in rdx, arguments from r8. A free or static function returns a 1, 2, 4 or 8-byte class in rax when the class is aggregate-like: implicit or defaulted constructors, public data members, base-free and virtual-free, with a trivial copy assignment and destructor. Any other class goes through a buffer in rcx.
2. On Linux, SysV returns a class that is trivial for calls and 16 bytes or less in rax and rdx, or xmm0 and xmm1 for floating-point halves. A larger or non-trivial one goes through sret in rdi, which moves `this` to rsi and a member's arguments to rdx onward.
3. Recognise a by-value return from the bytes alone: stores through the incoming buffer register (rdx for a Windows member, rcx for a Windows free function, rdi on SysV) before any call, and that register returned in rax.
   - The placeholder `unknown234` that zeroes engaged flags at +0 and +0x20 is a returned nested optional (`getPartyInfo_UNTRUSTED`).
   - A `shared_ptr` returner opens by zeroing the sret slot with `xorps`/`movups`.
4. Confirm a candidate by its sret register shape: sret in rdi and `this` in rsi on Linux, the buffer in rdx on Windows. Recipes that use it: `ActorFactory::createSpawnedActor`, `ServerInstance::initializeServer`, `MainChunkSource::getRandomChunk` and `MapDataManager::_publishMapData`.

### With the headers

1. Declare the real return type so the compiler emits BDS's convention, and keep a detour's form identical to the replaced function: a member stays a member, a free function stays free, the return type stays. A Windows hook declared to return `std::uint64_t` where BDS returns `ActorUniqueID` shifts every argument by one register.
   - Take return shapes from the headers; the binary alone misleads. `Common::getGameVersionString`, `CommandContext::getCommand` and `Block::getRuntimeId` return a const reference, and `Random::clone` returns a polymorphic `Random` by value through sret, where a binary-only port reads `void clone(const Random &)`. For a member function, an out-parameter in the first argument and an sret share rdx on MSVC and differ on SysV (rsi against rdi), so such a guess can work on Windows and fail on Linux (inferred).
   - `Player::getMovementSettings` returns a const reference to `PlayerMovementSettings`, which reads like a value return in the binary.
2. A return-kind change is a declaration change even when only the return differs.
   - `Actor::getInteraction` went from a `bool` with an out-parameter, to `InteractionResult`, to `Interaction` returned through sret with the out-parameter gone, then gained a `HandSlot`.
   - `ServerInstance::initializeServer` went from `bool` to a 32-byte result returned through memory on both platforms; when Endstone only forwards it, model it opaque and trivially copyable.
   - `ItemDescriptor::BaseDescriptor::getFullName` went from a const `std::string` reference to a `std::string` by value.
   - A by-value return of an object that owns a callback needs a real move constructor ([std-types.md](../std-types.md), the `brstd` case).
3. Prefer a hook point that keeps BDS's by-value return types out of Endstone: Endstone subclasses `CompressedNetworkPeer` as `EndstoneCompressedNetworkPeer` instead of hooking `Core::Compression::Zlib::compress`, which would hand a `Bedrock::Result<std::string>` back through sret.

## An object BDS fills

### With the headers

1. Pass the object Endstone keeps; BDS writes back into it. When `registerOverload<T>` pushes a copy into `signature->overloads` and passes the local to `registerOverloadInternal(Signature &, Overload &)`, the write-back lands on the local. `emplace_back`, then pass the stored element.
2. Give a by-value struct BDS fills through sret BDS's exact size. When it grows a tail, BDS writes past Endstone's buffer and the fault surfaces elsewhere as `double free or corruption`. The stores in BDS's frame spell the real field order and offsets. Calling the function into an oversized poisoned buffer shows the last byte written; that runs BDS, so ask the user to run it now or defer it.
