# Recovering a database that fails to open

## The first open of a fresh database fails

- When the first `idalib_open` of a fresh multi-GB `.i64` reports failure, the worker is still unpacking it: wait until `.id0` stops growing and CPU drops, then reopen.

## idalib reports "Database is empty"

- When the folder holds unpacked `.id0`, `.id1`, `.id2` and `.nam` with no `.i64`, and `idat.log` lacks `[make_idb] saved; exiting.`, the `idat` build failed: rebuild it ([build-database.md](build-database.md)).

## idalib reports "Failed to open database"

With live `.id0`, `.id1`, `.id2`, `.nam` and `.til` beside the `.i64`, the database is dirty after an unclean exit. Keep the idalib workers running and recover the files:

1. Move the five files into a backup subfolder and reopen: the database unpacks again from the packed `.i64`.
2. When the move reports "in use", a worker holds them. Name the holder with the Restart Manager API from PowerShell (`RmStartSession`, `RmRegisterResources`, `RmGetList` through `Add-Type`), which gives the PID per file and tells a live worker from a zombie.
3. Move all five files together: `.id2` and `.til` are often unheld, and moving those alone breaks the live worker. Put back any file a failed move left behind.
4. When the holding worker must stay, copy the packed `.i64`, which stays unlocked, into a sibling scratch folder, open the copy, and delete it afterwards: a duplicate `.i64` left in a build folder passes for the real one.

Each MCP frontend sees the workers it started; from another frontend, open a scratch copy.

## The idalib tools are missing

- Drive idalib from a Python script: the ida-pro-mcp venv's python with `-I`, `IDADIR` set to the IDA install, and `idapro.open_database` on a scratch copy. Run it from an empty folder, since a local `dis.py` or other stdlib-named file breaks `import idapro`.
