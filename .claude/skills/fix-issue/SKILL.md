---
name: fix-issue
description: Diagnoses and fixes a bug a user reports against Endstone, outside a BDS bump, such as a server crash, an event or API that differs from vanilla BDS or Paper, an event that never fires, or a Python binding that raises, then lands the fix and answers the reporter. Use when asked to "fix issue N", "look at this crash report", "X doesn't work like vanilla", "event Y doesn't fire" or "Z crashes the server" about a user's report.
---

# Fix issue

Read the rule file for the bug's class from the table below; `rules/git.md` and `rules/comments.md` load by themselves.

## Bug classes

| Symptom in the report | Class | Read |
| --- | --- | --- |
| An event stays silent, fires on some paths only, or fires at the wrong time | event timing | `rules/hooks.md`, `rules/api.md` |
| Cancelling left the action visible, the item vanished, or a side effect still happened | cancel contract and client resync | `rules/api.md`, `rules/hooks.md` |
| An API returns garbage, or an event went silent after a BDS bump | layout, vtable or enum drift | `abi`, `rules/bedrock.md` |
| An API returns a plausible but wrong value, or data is lost after a read-modify-write | reimplemented body differs from BDS, or a lossy round trip | `rules/bedrock.md` |
| Works on one platform only | platform-only ABI | `abi` |
| Fails only from Python | bindings | `rules/python.md` |
| Breaks only after `/reload` or a plugin disable; a wrapper outlives its BDS object | plugin and wrapper lifetime | `rules/core.md` |
| A client can crash or hang the server | untrusted input | `rules/network.md` |
| Crashes or races off the server thread | threads | `rules/threading.md` |

- Layout, vtable and enum drift is the largest class by count. A reconstruction compiles even when it differs from BDS: a wrong offset reads a neighbouring field, a missing virtual dispatches to the wrong function, and a shifted enumerator silences a feature.
- Tells of drift: a missing virtual sends a command such as `/status` into its neighbour. The enum tells are in `abi` `references/enum.md` "Enumerator values and order".
- An event that moved or stopped after a bump can mean BDS inlined the hooked function: `PlayerMoveEvent` fires from the `PlayerAuthInputPacket` handler because BDS inlines the movement-correction system.
- An event that fires on one path only needs the function every path funnels through: `Player::stopSleepInBed` covers morning, a broken bed and the leave button for `PlayerBedLeaveEvent`. The placement rules are in `rules/hooks.md`.

## Steps

1. Triage. For a crash, follow `abi` "Read the crash first" and its symptom table, then invoke `signatures` or `ida` to name the faulting frame at the reported build. For a behaviour report, find its class in the table.
2. When the reproduction needs a build or a live server, ask the user to run it now or defer it. Reproduce at the reported release as `abi` "Read the crash first" says, with the reporter's `server.properties` changes applied to `bedrock_server`.
3. Drive server-only behaviour from the console as `test` "Drive a repro from the console" says; for player-driven behaviour, invoke `test` "Join and test".
4. If it fails to reproduce, leave the code as it is. Ask the reporter for their OS or container, `/plugins` output, the log around one occurrence, whether plain BDS behaves the same, and any add-ons in the world.
5. Read the evidence before naming a cause: the crash dump, the BDS function decompiled at the reported build (`ida`, or `capstone` when the build lacks a database) and Paper's implementation, fetched rather than recalled. `ida` "Evidence and citing a find" says what counts as evidence.
6. For a declaration that differs from BDS, invoke `abi`.
7. Fix the root cause, then grep the file and its siblings for the same mistake.
8. Add the regression test (`rules/testing.md`); it lands in the same commit as the fix.
9. Invoke `test`: the build and unit tests for every fix, and the live server on Windows and Linux for BDS-backed behaviour when a layout changed. When the user defers it, list the fix as untested.
10. Add the `CHANGELOG.md` line ending `(#N)` (`rules/changelog.md`). Commit and back-port per `rules/git.md` only when the user asked.
11. When the user asks for a reply, draft it, show the user, and after approval run `gh issue comment <N> --body-file <file>`. Write a few short plain-prose paragraphs for a server admin: what was traced and compared, the mechanism in the reporter's terms, and what happens next. Leave out function names, addresses, decompiled code, headings, bold, bullets, em-dash pivots and mirrored clauses, and promise no fix or date.
12. When the issue is unfixable, because it fails to reproduce, its cause lies outside Endstone or it targets an old Endstone release, ask the user to confirm. Then comment what was tried, ask for a new issue on the latest release with the crash report, the Endstone and BDS versions and a minimal repro, and run `gh issue close <N> --reason "not planned"`.
13. Report the cause with its evidence, cited as `ida` "Evidence and citing a find" says, the fix, the tests run, and what stays unverified.
