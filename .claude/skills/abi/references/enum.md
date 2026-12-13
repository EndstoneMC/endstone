# Enums

The width and values of a BDS enum that Endstone declares or compares against. protocol-docs and its wire types are defined in [packet/wire.md](packet/wire.md).

## An enum's underlying type

The width sets the layout of every struct that holds the enum, and a width change shows only in the enum's own declaration. A wrong underlying type shifts every member after the enum field, or makes a getter return a constant.

### With capstone

1. Before opening a binary, read the field's wire type in protocol-docs. cereal writes a 1-byte enum as `uint8` and a 4-byte one as `uvarint32`, so a field's `"type"` gives the underlying type of the enum named in its `"enum"`; a 2-byte enum shows as `int16` or `uint16`. Validate the rule on two enums Endstone already declares, then trust it. A new member documented `"type": "uint8"` with an `"enum"` Endstone declares wider shows that the enum narrowed, which a size check misses.
   - An older dump can print a signed enum as unsigned ([packet/wire.md](packet/wire.md), What changed on the wire). Take the signedness from the binary or the symbols and the width from the dump.
2. Search the binary for the `cereal::internal::TypeSchema<EnumName>` string: it names the member's type independently of the dump, where the field name only suggests it.
3. Read the store width at the member in a constructor, `mov byte` against `mov dword` ([layout/size-and-offsets.md](layout/size-and-offsets.md) reads stores).

### With the symbols

1. On Windows, the PDB holds the bodies and underlying types of dedicated-server-only enums: the enumerators sit next to the mangled type name in the type records. The Linux `.debug` carries no Minecraft types, so a Linux enum comes from the binary and the headers (the `ida` skill, What each artifact gives and when it arrives).

### With the headers

1. Declare the underlying type BDS uses, found by any technique in this case.
2. The headers come from the Android client's DWARF, and an enum's width there can differ from the Linux server's. The binary decides.
3. When an enum Endstone declares inside a class is gone from the new build, BDS has moved it to a top-level type, possibly with a new width. Re-declare it where BDS has it; the move changes the keys on both platforms ([parameters/changes.md](parameters/changes.md)).

### Confirm

- The protocol-docs wire type and the `TypeSchema` string agree, and every struct holding the enum keeps its size asserts.

## Enumerator values and order

### With capstone

1. Before opening a binary, diff `enums/<Name>.json` (`values` of `{name, value}`) across protocol-docs branches for a wire enum; the diff is in [packet/wire.md](packet/wire.md).
2. An enumerator inserted at 0 shows in code as `test eax,eax` becoming `cmp eax,1`, with every stored constant one higher. Compare the constants the enum's users store and test across the two builds.
   - A value inserted at 0 shifts every existing value, and a state check Endstone makes silently stops passing. Check each enum Endstone compares against for a new zero value.
   - A mid-list insertion or removal that Endstone leaves unmirrored silences a feature or an Endstone event, and a `>=` comparison against a shifted enumerator stops passing. An enumerator can also carry another's bits. Check every enumerator's value as well as the count.
   - Commands compile at an old behaviour version when `CurrentCmdVersion::Latest` (`src/bedrock/server/commands/command_version.h`) lags the release. Set it from the binary's value.

### With the symbols

1. On Windows, take the enumerator values from the PDB's type records, as for the width. Take the bodies of server-only enums from the binary or the PDB; protocol-docs holds wire enums only.

### With the headers

1. Keep enumerators in BDS's order, as [rules/bedrock.md](../../../rules/bedrock.md), Porting a declaration, says; an appended one puts every later value off by one on the wire.
2. Take values from the declaration or the code that stores them. BDS's name tables, such as `CommandRegistry::symbolToString`'s, follow their own order ([rules/bedrock.md](../../../rules/bedrock.md), Reimplementing a body).

### Confirm

- The stored constants agree across every user of the enum, and the PDB record or the header agrees once it arrives.
