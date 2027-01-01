---
paths:
  - "CHANGELOG.md"
---

# CHANGELOG

## Format

- `CHANGELOG.md` follows [Keep a Changelog 1.1.0](https://keepachangelog.com/en/1.1.0/) and is written for server admins and plugin developers.
- Add new entries under `## [Unreleased]` at the top. Each released version has a `## [X.Y.Z] - YYYY-MM-DD` heading, latest first, and a reference-style compare link at the bottom of the file, as `[0.11.16]: https://github.com/EndstoneMC/endstone/compare/v0.11.15...v0.11.16`.
- Group entries under `### Added`, `### Changed`, `### Deprecated`, `### Removed`, `### Fixed` and `### Security`, leaving out empty groups.
- Keep each `## [X.Y.Z]` heading unique and non-empty: the `release` job in `.github/workflows/build.yml` extracts that section with `sed` as the GitHub release notes, and fails with "No [$VERSION] section found in CHANGELOG.md. Stamp the changelog before tagging." when it is missing.

## What earns an entry

- Add an entry only when a server admin or plugin developer can observe the change: API additions and changes, behaviour changes, bug fixes plugin authors notice, supported-BDS bumps, deprecations and security fixes. A refactor, internal class, symbol work, `src/bedrock` port, CI, build or toolchain change, comment edit, test or config-only change gets one only when it forces plugin developers to change something.
- Record a BDS bump as exactly one `### Added` line, `Added support for BDS version X.Y.Z.`, whatever shims the bump deleted.
- Fold extras that ride along with a fix into that fix's single line.
- Record a fix only when its bug shipped in a released version and the fix shows on the release branch; a fix for a bug from a BDS bump in the same release, or a back-port for an API only `develop` has, meets neither.
- Leave `CHANGELOG.md` out of a pull request: once a batch of pull requests merges, add their entries in one `docs(changelog):` commit on the branch they merged into.

## Wording

- Write one short sentence per entry stating what changed; the why and how go on the Linear issue.
- Start an `### Added` entry with `Added` and a `### Fixed` entry with `Fixed`. A `### Changed` or `### Security` entry states the new behaviour in the present tense: "The server now limits how fast a client may send packets."
- When a fix closes an issue, append `(#NNN)`, as `(#579)`, or `(#460, #461)` for two.
- Prefix a breaking change, as `rules/git.md` defines it, with `**BREAKING**:` under Changed or Removed.
- Write Python API references in snake_case property syntax, as `Player.send_message`, and call a block entity a "block actor".
- Add no caveat that reads as a restriction, such as "Only X.Y.Z clients can join" or a transport warning that Bedrock logs but does not enforce.

## After the tag

- Fix a typo found after the tag in a follow-up commit, then run `gh release edit vX.Y.Z --notes-file <file>` with the corrected section.
