# How one declaration lays out on Windows and Linux

Cases in this file:
- Widths and bit-fields
- Tail padding and alignment
- Empty members

Each case compares MSVC on Windows, through clang-cl, with Itanium and libc++ on Linux. Read it when Windows and Linux sizes differ, a Linux number was copied from Windows, a member shrank, grew or became a bit-field, or a class has an empty member.

## Widths and bit-fields

### With capstone

1. Read each member's width from the binary's own loads and stores: `movzx` of a byte, a `mov word`, adjacent `movzx byte` stores in a cereal copy, the width a constructor zeroes.
2. Read bit-fields from the bit tests and masks in getters and setters (`test byte [reg+off], mask`; a 16-bit word holding several bools). When BDS removes a bit-field, every later bit in that run moves down one (mask bit 18 becoming 17, bit 7 becoming 6) while the run's byte offset may stay. When BDS turns a run of bools into bit-fields, the struct shrinks. Compare the masks across builds, not only the offsets.

### In IDA

1. A bit-field that left the wire can still gate behaviour: a packet bit-field BDS no longer serialises can still decide which optionals are engaged, read through gated accessor thunks. Keep the member.

### With the symbols

1. On Windows, a typed PDB settles bit-field widths, empty-member placement and every offset (`llvm-pdbutil pretty`, [size-and-offsets.md](size-and-offsets.md), A class's size, With the symbols). Besides the masks above, it is the only bit-field source.

### With the headers

1. Port a width-ambiguous scalar by its width on the platform that wrote it. `unsigned long` is 64-bit on Linux and in bedrock-headers (LP64, the Android `.so`) and 32-bit on Windows (LLP64), so an `unsigned long` copied from the headers puts Windows members 4 bytes off: port it as `rules/bedrock.md`, Porting a declaration, says.
2. Template default arguments set widths too: `brstd::bitset` defaults its word type to `unsigned int`, not `size_t`, so copy defaults verbatim and keep explicit ones.
3. The headers strip `[[no_unique_address]]`, carry client-only members, and give some members a width that differs from the Linux server's, an enum's underlying type among them ([../enum.md](../enum.md), An enum's underlying type): take members, widths and empty-member placement from the binary.

### Confirm

1. Each member's width in the layout dump (Tail padding and alignment, Confirm 1) equals the width of the binary's loads and stores on that platform.

## Tail padding and alignment

### With capstone

1. A derived member read at `[reg+dsize]`, below the `sizeof` of a base that ends on a small member such as a bool, proves that it sits in the base's tail padding on Linux.
2. Flags that differ between two runs of the same build are read from padding or from an uninitialised payload: a member was inserted before the flag, or one in front was removed. Run twice and diff, then hexdump the object on both builds and model the inserted field. Both run BDS: ask the user to run them now or to defer them.

### With the headers

1. Itanium allocates the first derived member at a non-POD base's `dsize` (a base with a virtual, a user-declared constructor or a private member), reusing its tail padding; MSVC at its `sizeof`. Linux members then sit lower and the Linux `sizeof` can be 8 smaller while the Windows asserts pass.
2. A packet payload of alignment 4 or less starts at `Packet`'s `dsize` on Linux, inside its tail padding, and at `sizeof(Packet)` on Windows, so Linux `sizeof` is smaller or equal, by the payload's size; an 8-aligned first member starts at `sizeof(Packet)` on both. Mirror BDS's class shape, a payload sub-object where BDS has one rather than an `#ifdef __linux__` filler, let the compiler lay it out, and take each platform's size from its own binary. Packet payload models are in [../packet/payload.md](../packet/payload.md), Endstone's packet model.
3. Alignment rounding absorbs small changes, so `sizeof` and the asserts stay unchanged while members narrow, vanish, swap or are added. A small member added into the padding before an 8-aligned member changes neither `sizeof` nor any later offset; two trailing members of different sizes can swap. A new member can grow one platform only, when it fits the other platform's padding. Re-derive order and widths from the binary, through constructor and destructor store diffs, cereal copy widths and protocol-docs wire types. Add a member hidden in padding when Endstone reads at or after its offset.
4. An offset computed as `sizeof(T) - sizeof(last member)` is wrong when `T` is over-aligned and has tail padding, as a libc++ `std::function` member (48 bytes, 16-aligned; [../std-types.md](../std-types.md), A vocabulary type's size on each platform) makes a class on Linux. Read the offset from the layout dump or the binary.

### Confirm

1. Print the layout the compiler gives the declaration instead of reasoning about padding: `clang++ --target=x86_64-pc-linux-gnu -Xclang -fdump-record-layouts` on a self-contained repro prints `dsize` and every offset. Run the Windows target too (`--target=x86_64-pc-windows-msvc`), and every candidate model in the same run. Measure libc++ layouts in the manylinux CI image (`rules/build.md`, The wheel), since a Windows host lacks the libc++ headers.
2. Prove each platform's model with its own assert or layout dump ([size-asserts.md](size-asserts.md)).

## Empty members

### With the headers

1. clang-cl follows MSVC and ignores plain `[[no_unique_address]]` with a warning, so a class with an empty member, a stateless hasher or comparator, comes out larger on Windows than BDS's: its size assert fails or later members sit too far, and a lock built that way spun the server thread. `NO_UNIQUE_ADDRESS` in `src/bedrock/platform/brstd/associative_adapter.h` expands to `[[msvc::no_unique_address]]` under `_MSC_VER` and `[[no_unique_address]]` elsewhere; where to put it is in `rules/bedrock.md`, Laying out members.
2. Check whether the build being ported marks `brstd::associative_adapter`'s empty value container and comparator `[[no_unique_address]]`: without it each costs a padded 8 bytes, so every owner misreads when ported from a build on the other side. An owner's destructor offsets show which side a build is on: its `flat_map` member measures 48 bytes with the marking and 56 without, a `flat_set` member 24 against 40.

### Confirm

1. The Windows size assert, or a freestanding repro dumped for both targets (Tail padding and alignment, Confirm 1), shows whether the empty member collapsed.
