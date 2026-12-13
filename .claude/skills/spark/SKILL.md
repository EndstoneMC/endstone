---
name: spark
description: Decodes a spark profile from spark.lucko.me offline, finds the hottest frames on the server thread and names their BDS frames from the symbol table or the binary. Use when asked to read, decode or explain a spark profile, a lag spike or a server-thread hotspot.
---

# Spark

1. Work in a scratch directory outside the repository, and run every Python that reads the profile with `-I`.
2. Download the profile: `curl -sSfL https://spark-usercontent.lucko.me/<id> -o <scratch>/spark.bin`.
3. Generate bindings from `proto/spark/spark.proto` and `proto/spark/spark_sampler.proto` of `github.com/EndstoneMC/spark`:

   ```shell
   uv run --no-project --with grpcio-tools python -I -m grpc_tools.protoc -I<proto-root> --python_out=<scratch>/gen <proto-root>/spark/spark.proto <proto-root>/spark/spark_sampler.proto
   ```

4. Write `<scratch>/decode.py`: insert `<scratch>/gen` into `sys.path`, parse the file as `spark.SamplerData`, and clear `platform_statistics.world.worlds` before printing the metadata.
5. Run it: `uv run --no-project --with protobuf python -I <scratch>/decode.py`.
6. Select the `MC_SERVER` thread. `ThreadNode.children` is a flat array and `children_refs` holds indexes into it. `times[k]` is wall time, so milliseconds per tick is `times[k] / window_stats[k].ticks`.
7. Run `uv run --script scripts/fetch_bds.py --platform <windows|linux>`, which fetches the build the symbol tables were cut for (`ida` "Fetching a build"), and hash the binary it prints. Compare the hash with the profile's `extra_platform_metadata["BDS executable SHA-256"]`, a JSON-encoded string.
8. If they match, name each `bedrock_server::0x...` frame through the decimal offsets in `src/bedrock/symbols/<platform>.h`. Otherwise fetch the profile's version with `--version 1.<platform_metadata.minecraft_version>`, and when its hash matches, invoke `signatures` and `ida` to name the frame from that binary. When neither binary matches, label each name a guess from vtable, RTTI or string evidence. A sampling profile's own symbol names are guesses.
9. Read same-label sibling frames as separate hot program counters inside one function. The export drops the PC, so name the function only.
10. When `EndstoneScheduler::mainThreadHeartbeat` takes most of the tick, look for an Endstone-side lookup that misses and re-arms every tick, such as a wrong `ActorUniqueID` hash that keeps a `loaded` gate from latching, or a hook on the wrong function reading the hidden return pointer.
11. Report the hottest frames with their names, tick cost and call paths, marking each guessed name.
