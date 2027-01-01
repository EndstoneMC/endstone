---
name: review-pr
description: Reviews one Endstone pull request or local commit range that adds or changes API, events, hooks, bindings or src/bedrock declarations, and writes a structured report. Use when asked to review PR N, check the open PRs, triage a contribution, or before merging a community PR.
---

# Review PR

Read the rules whose `paths` globs match the changed files (step 4); `rules/git.md` and `rules/comments.md` load by themselves.

## Steps

1. Review one PR, or one local commit range, per invocation.
2. Stay read-only unless the skill is invoked with `--comment`, and stay on the current branch. Read a PR with `gh pr view <N> --json title,author,isDraft,baseRefName,headRefOid,files,commits`, `git fetch origin pull/<N>/head`, `git diff <base>...FETCH_HEAD`, `git show` and `gh pr diff`, and a local range with `git diff <base>...<head>`. A PR's `<head>` below is `FETCH_HEAD`.
3. Establish the base before the content: run `git log <base>..<head>` and note a stale base and commits outside the title's scope. A stale base is a finding only when it conflicts.
4. Grep the `paths` frontmatter in `.claude/rules/` for globs matching the changed files, read those rules, and check each hunk against them. Read `rules/hooks.md`, `rules/bedrock.md` and `rules/symbols.md` yourself when the diff touches their paths (`rules/claude-config.md` "Where a fact goes" says when path rules load).
5. Check how the PR composes with the other open PRs: run `git merge-tree --write-tree <base> <head>` against the base and against each open PR from `gh pr list`, and compare file lists. A new file that appears in two PRs is a stacked branch presented as independent: it needs a prerequisite PR for the shared groundwork, or a declared stack with the correct `base` on GitHub (`rules/git.md`).
6. A clean `merge-tree` shows only that the text merges. Check what git resolves silently, and report each as a finding that names the other PR:
   - duplicate definitions: two PRs defining the same free function, global or out-of-line member fail to link with ODR or duplicate-symbol errors; identical declarations in a shared header are fine;
   - duplicate registrations: the same Python name, `[[signatures]]` entry in `scripts/configs/*.toml`, or hook;
   - semantic overlap: non-adjacent branches added to one `switch` or handler, giving an unreviewed ordering or double-fire;
   - a dependency only a sibling PR supplies: a hook whose `[[signatures]]` entry lives in another PR builds, then aborts at startup;
   - binding registration order: diff it against `develop`; a feature inserts into the shared registration lists and keeps every existing entry in place.
7. State a safe merge order.
8. Fetch Paper's and Bukkit's source for each new or changed API and compare it; check every parity claim against the fetched source. For a new event Bukkit lacks, say so. An event shipped read-only as `rules/api.md` "Adding an event" allows is an approved deviation and stays out of Blocking and Suggestions.
9. Review `src/bedrock` first: a large `src/bedrock` diff outranks the public header, the bindings and hygiene. Treat every declaration the PR adds or changes under `src/bedrock` as unverified until you checked it yourself, and check them all, one row per declaration.
10. For a PR that rewrites or extends existing reconstructions, re-verify every line it touched, changed lines included, and confirm every member it moved, retyped or reordered. Invoke `abi` to check a declaration and `signatures` to check a symbol entry.
11. Check new symbols (the anchor chosen and why), the trigger and cancel contract, bindings, stubs, that the pull request leaves `CHANGELOG.md` out (`rules/changelog.md`) and the commit format (`rules/git.md`).
12. Flag a change to `src/bedrock/symbols/*.h` that lacks a matching `scripts/configs/*.toml` change: the tables are generated. Accept a hand-written packet that `rules/network.md` "Building and sending packets" allows.
13. Write the report in the format below. With `--comment`, post it once with `gh pr review <N> --comment --body-file <file>`; otherwise print it.

## Report

- Review drafts too, and lead with the draft status. Title: `PR #N - <title> (@author)`.
- Then these lines:
  - Verdict: request changes, approve with suggestions, or approve.
  - Scope: what the PR does, and whether the title matches.
  - Base: stale or clean, plus stray commits.
  - New symbols: the anchor chosen and why.
  - Trigger: where it fires, against Paper's call site.
- Then these sections:
  - Blocking: each item names the rule broken, `file:line` and the rule file.
  - Suggestions: findings outside the rules.
  - Bedrock verification: a table of declaration, `ok | wrong | unverified`, and source.
  - Questions: unsourced claims.
  - Cross-PR: conflicts and merge order.
- Cite both sides of every finding: where it is (`path/to/file.h:42`) and why it is wrong (a Paper Javadoc URL, a rule, or BDS evidence cited as the last bullet says).
- Put each unsourced claim under Questions. Say when a claim rests on a build or runtime value you were unable to produce.
- Cite BDS evidence by address, RVA and mangled name, as CLAUDE.md "Gotchas" says for PRs. A report posted with `--comment` carries no decompiler output, header, PDB type or DWARF content.
