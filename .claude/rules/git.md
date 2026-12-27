# Git

## Commit subjects

- Write `type(scope): imperative summary` in lower case, with the final period left off. A fix subject says what works now: `fix(<scope>): <what works now>`.
- Use the types `fix`, `feat`, `docs`, `refactor`, `perf`, `test`, `build`, `ci`, `chore`, `style` and `revert`. Omit the scope for a repo-wide change.
- Use scope `changelog` for `docs(changelog):` edits, `plugin` for `test(plugin):` changes to `tests/suite`, `build(deps)` for dependency bumps, and `chore(bedrock)` or `chore(python)` for stub and BDS-target regeneration.
- Subject a BDS bump `feat: add support for BDS X.Y.Z`, a new Conan recipe `build: add <name> conan recipe` (`add-dependency` gives its staging and body), and a release commit `Release X.Y.Z`, the one subject without a type.
- End the subject of a Paper-parity change with `as in Paper` or `as Paper does`, and of a `src/bedrock` fix that mirrors vanilla with `as in BDS`.
- Put `!` after the scope for a breaking change, as in `refactor(inventory)!:`.
- Title a revert `revert(scope): ...` and name the reverted commit hash in its body.
- For a PR from outside the maintainers, append its number, `(#NNN)`.

## Commit bodies

- Give a fix, a revert and a new recipe a body; every other commit is its subject alone, and a commit that needs prose is split or renamed.
- Give every non-trivial fix a plain-prose body that tells a human reader what was wrong and what changed, and only that.
- End every fix body with a `Paper:` paragraph that names the Paper class and method read, then says "matches" or "differs because <Bedrock evidence>"; a build or performance change writes `Paper: not applicable`.
- In the body of a fix that changes BDS behaviour or reimplements a BDS body, cite the build, the platform and the function as `CLAUDE.md` "Gotchas" allows, and say in prose which instruction or call settles it.
- Give a commit that adds or changes a bot behaviour in `tests/suite` a body with the client citations `rules/testing.md` "The live suite" asks for.
- Add no `Co-Authored-By` line for Claude; once pushed, it stays in history.

## Committing and pushing

- Commit, push or tag only when the user asked in this conversation; then make one readable commit per fix or change as soon as it is committable.
- In iterative work, commit locally and push only when the user says to push.
- After every push, follow CI to the end. Read a failed matrix job's log with `gh api repos/EndstoneMC/endstone/actions/jobs/<job_id>/logs 2>&1 | tail -100`.

## Branches and merges

- `main` is the latest released tag; a push to it that logs "Bypassed rule violations" is expected. Cut releases from `vX.Y`, never from `main`.
- `develop` is the integration branch for the next minor. `vX.Y` is the maintenance branch of released minor X.Y and merges forward into `develop`.
- Name topic branches `feat/<x>`, `fix/<x>` or `refactor/<x>`.
- Add new commits to a pushed branch; rewriting pushed history breaks every clone and back-port built on it.
- Land a fix for a bug the released `vX.Y` also has on `vX.Y`, unless it needs new API or an ABI change; it reaches `develop` when `vX.Y` merges forward. Land a fix for code only `develop` has on `develop`.
- When a fix has landed on `develop` and `vX.Y` needs it too, back-port it with `git cherry-pick -x`, so its body ends `(cherry picked from commit <hash>)`.
- Land a BDS bump on the released `vX.Y` it ships on: squash-merge `feat/<NN.NN>-support` into it for a new line, and commit a hotfix directly. The bump's later symbol and header work lands on that `vX.Y` too.
- Back-port only a fix with a visible effect on the release branch. Check first that the commits it builds on exist there, and leave it on `develop` when the port needs an ABI change or a different mechanism.
- After each release from `vX.Y`, a bump's release included, merge `vX.Y` forward with git's default subject, `Merge branch 'vX.Y' into develop`, then commit `docs(changelog): drop entries already shipped in X.Y`. `rules/symbols.md` gives that merge's symbol-config step.

## Release lines

- A released minor line takes no new API: a new virtual in `include/endstone/` breaks every compiled C++ plugin. When a fix needs new API, tell the user and leave the fix on `develop`.
- API added since the last release of the current line can be renamed or removed outright.
- A change is breaking only when plugin authors must act on it; a header-only refactor that keeps plugin source compiling, such as a dependency swap, forward-declaration churn or out-lining, is non-breaking.

## Pull requests

- Keep a pull request to the scope its title names. A behaviour change to an existing event is its own PR with its own justification: `feat(event): add XEvent` touches only the new event, leaving `BlockFace`, `Player`'s virtuals and when existing events fire as they are.
- Reorder, reformat and rename in PRs of their own. A feature PR inserts into shared registration lists and leaves every existing entry in place: a moved entry conflicts with every parallel branch, and swapped event declarations break `import endstone`.
- A PR merges alone, in any order, against its target, `vX.Y` or `develop`, and carries only its own work. Put shared groundwork in a prerequisite PR, or in a declared stack with the correct `base` set on GitHub.
