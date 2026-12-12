---
name: release
description: Cuts an Endstone release from a vX.Y branch - checks the version surfaces and CI, deploys the candidate to UAT, curates and stamps the CHANGELOG, tags and pushes, watches the build and checks PyPI, GHCR, Docker Hub and the GitHub release. Use when asked to release, cut a release, publish X.Y.Z or ship a patch.
disable-model-invocation: true
---

# Release

Read `rules/git.md`, `rules/changelog.md` and `rules/build.md` first.

## Environments

- A candidate moves through QA, UAT and PROD in that order. QA is the `test` skill, run locally and on the test host's QA range. PROD is what a release publishes: the PyPI wheels, the GHCR and Docker Hub images and the GitHub release.
- `test.endstone.dev:19132` is the front door of every hosted environment. It is endgate, which routes each join to a backend by the host the client typed, through its `[forced-hosts]`.
- UAT servers on the test host use ports 21132-22131, and the front door sends `uat.endstone.dev` to 21132. `test` gives the QA servers' ports.
- Each hosted backend is a Pterodactyl server whose egg runs `pip install -U` on every start: from `SERVER_WHLFILE` when set, else `ENDSTONE_VERSION` from PyPI, else the latest release.
- Every backend behind endgate sets `enabled = true` under `[proxies.endgate]` in `endstone.toml`, with `forwarding-key-file` naming a copy of endgate's `keys/forwarding_key.pem`. Ports 20132-22131 are reachable only through endgate.
- Restart UAT only to deploy a new candidate. Leave endgate, the other environments' servers, and the host's panel, daemon and TLS proxy alone.
- Point real-client `/test` runs at QA servers only.

## Steps

A BDS bump release, one that changes the supported version, passes every gate below except step 7's UAT wait: `test` in step 4 and the metadata check in step 3 still apply.

1. Find the target: run `git tag --sort=-version:refname | head -n5` and `git rev-parse --abbrev-ref HEAD`. The branch is `vX.Y`. The target is the previous patch plus one unless the user named another; bump the minor or major only when the user said so.
2. Check the version surfaces: `project(endstone VERSION ...)` in `include/CMakeLists.txt` equals the target, and the BDS version surfaces in `upgrade-bds` stage 3 step 1 equal the supported version. The wheel takes its version from the tag. If an edit is needed and the target is unconfirmed, stop and ask the user.
3. When the release changes the supported version, check that bedrock-server-data serves `release/1.<__minecraft_version__>/metadata.json`. The `endstone` CLI and the Docker image download BDS only from there, so end users can install the release only once it exists.
4. Ask the user to run the full `tests/suite` through `test` (QA) on HEAD on Windows and Linux. The release waits here until it has run and passed: a deferred run blocks the UAT deploy and the tag push.
5. Pre-flight, stopping on any failure:
   - `git status --porcelain` is empty.
   - `git rev-list --left-right --count @{u}...HEAD` prints `0 0`.
   - The latest `build.yml` and `ci.yml` runs for HEAD are `success`: `gh run list --branch <branch> --workflow=build.yml --limit 3`, then the same for `ci.yml`. One failed `manylinux_x86_64` or `win_amd64` wheel job fails the PyPI publish after the tag push and leaves an orphan tag. A push that changed no code paths skips the `wheels` jobs, so check the last run that built them, or dispatch one with `gh workflow run build.yml --ref <branch>`.
   - `test` passed on Windows and Linux for HEAD.
6. Deploy the candidate to UAT:
   - Ask the user to run the wheel build now; the release waits for it.
   - Build the wheel from HEAD for the UAT container's Python as a manylinux x86_64 wheel, with a fresh version for each candidate (`SETUPTOOLS_SCM_PRETEND_VERSION`).
   - Check the UAT and endgate logs for connected players.
   - Upload the wheel into the UAT server's volume, set `SERVER_WHLFILE` to it, and restart only that server.
7. Wait for UAT sign-off, except for a BDS bump: at least 48 hours over 2 play sessions for a minor release, 24 hours for a patch. On a UAT failure, stop: write it up as a failing test in `tests/suite` and fix it with `fix-issue`. After sign-off, or after the deploy for a BDS bump, clear `SERVER_WHLFILE`. To roll back, clear it and pin `ENDSTONE_VERSION` to the previous release.
8. Curate `[Unreleased]` per `rules/changelog.md` against `git log --format='%h %s' v<prev>..HEAD`, reading `CHANGELOG.md` lines 1-30 for what is already there. Delete any lowercase `[unreleased]:` duplicate of the reference link. Stop and ask the user to approve the body.
9. Stamp `CHANGELOG.md` with exactly two edits:
   - Below `## [Unreleased]`, insert `## [X.Y.Z] - <UTC date>` (`date -u +%Y-%m-%d`) and move every bullet into it, leaving `## [Unreleased]` in place and empty. Renaming the heading instead loses the next release's section and leaves the `[Unreleased]:` link pointing at a missing anchor.
   - In the link block at the end of the file, repoint `[Unreleased]: https://github.com/EndstoneMC/endstone/compare/vX.Y.Z...HEAD` and insert `[X.Y.Z]: https://github.com/EndstoneMC/endstone/compare/v<prev>...vX.Y.Z` below it.
10. Check the `## [X.Y.Z]` section as `rules/changelog.md` "Format" says.
11. Stop and ask the user to confirm the tag push. Then run `git commit -am "Release X.Y.Z"`, `git tag -a vX.Y.Z -m "Release X.Y.Z"` and `git push --follow-tags origin <branch>`. If the branch pushed and the tag stayed behind, run `git push origin vX.Y.Z`.
12. If the push is rejected, the branch moved after pre-flight, and its new commits skipped QA and UAT. Run `git tag -d vX.Y.Z`, `git fetch origin` and `git reset --keep origin/<branch>`, which drops the unpushed release commit, then restart at step 4. When `git diff --stat 'origin/<branch>@{1}' origin/<branch>` lists only documentation such as `CHANGELOG.md`, the restart skips steps 6 and 7. Step 8 can reuse the approved section from `git show 'HEAD@{1}:CHANGELOG.md'`.
13. Find the tag commit's run with `gh run list --workflow=build.yml --json databaseId,headBranch,headSha,status,conclusion --limit 10`, and watch it in the background with `gh run watch <id>`. Check the jobs with `gh run view <run_id> --json jobs --jq '.jobs[] | {name, conclusion}'`. When the list lacks a run for the tag commit, the trigger failed to fire: find the cause before declaring success.
14. If a job failed, rerun that job alone (one wheel job, `release` or `docker`) and leave the tag as it is: `release` picks up the other jobs' kept artifacts on retry, and `docker` is independent of `release`, so the PyPI publish proceeds regardless.
    - If every wheel built and the PyPI publish failed, rerun `release`.
    - If `release` failed at "Extract release notes from CHANGELOG.md", PyPI already has the wheels, and a rerun checks out the tagged `CHANGELOG.md` again. Push a follow-up commit that fixes the `## [X.Y.Z]` section, then create the GitHub release by hand: download the bundle zips with `gh run download <run_id> --pattern 'endstone-*.zip' --dir <scratch>`, write the fixed section and the line `**Full Changelog**: https://github.com/EndstoneMC/endstone/compare/v<prev>...vX.Y.Z` to `<scratch>/notes.md`, and run `gh release create vX.Y.Z <zips> --title vX.Y.Z --notes-file <scratch>/notes.md`.
15. Check PROD:
    - `gh release view vX.Y.Z` shows the release with a body and the bundle zips.
    - `pip index versions endstone` lists X.Y.Z.
    - `gh api orgs/EndstoneMC/packages/container/endstone/versions --jq '.[0].metadata.container.tags'` shows the GHCR tags.
    - `curl -s "https://hub.docker.com/v2/repositories/endstone/endstone/tags?page_size=5" | jq '.results[].name'` shows the Docker Hub tags.
16. Fast-forward `main`: run `git fetch origin main`, then `git rev-list --left-right --count origin/main...origin/<branch>`. On `0 N`, ask the user to confirm, then run `git push origin origin/<branch>:main`. On `M N` with M above 0, stop and ask.
17. Merge the branch forward into `develop` as `rules/git.md` "Branches and merges" says.
18. Report the version, each job's result and each PROD check.

## When the wrong commit was tagged

1. Ask the user to confirm.
2. If the wheels reached PyPI, yank X.Y.Z on pypi.org, delete its GitHub release with `gh release delete vX.Y.Z`, and release the next patch from step 1: PyPI accepts each file name once, and `release` publishes with `skip-existing: true`, so a re-tagged X.Y.Z would keep the yanked wheels.
3. Otherwise delete the tag locally (`git tag -d vX.Y.Z`) and on origin (`git push --delete origin vX.Y.Z`), and the GitHub release if one exists. Tag the `Release X.Y.Z` commit with `git tag -a vX.Y.Z -m "Release X.Y.Z" <commit>`, push it with `git push origin vX.Y.Z`, and continue at step 13.
