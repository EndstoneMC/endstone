# Linear

## Projects and versions

- Track work in Linear team END. Name a project `<Product> X.Y.Z`, the product's name and the release it ships, and complete it when that release ships; each patch of a maintained line gets its own project.
- Write `X.Y` for a line in labels and text, `X.Y.Z` for a release, and `vX.Y` only for git branches and tags.

## Issues

- One issue is one commit. When an issue needs a second commit, split it before that commit lands: make it a parent with one sub-issue per commit, which only groups them.
- Write a decision, investigation or checklist as a `- [ ]` line on the issue whose commit it shapes, never as an issue of its own.
- Title an issue in a few imperative words that say what changes, with no version prefix, no `type(scope)` and no mention of matching Paper or BDS.
- Write the title and body for a maintainer who knows C++ deeply but has no context on this change, reads little and forgets: from the issue alone they learn why it exists and what it changes. Keep it at the level of architecture: API shape, ownership, lifetime, threading, behaviour and the design trade-off. Explain a project-specific idea in a clause the first time, and outside the collapsed sections leave out file paths, internal function and symbol names, counts and any plan or number outside the issue; a `Why:` or `Change:` that needs more than two short sentences is two issues.
- Write the body in this order, for a human reader:
  1. `Commit: <subject>`, the subject as `rules/git.md` writes it.
  2. `Why:` the problem today, or what a plugin author or server owner cannot do, in plain words: what goes wrong, for whom; for a step toward a parent's goal, how it serves that goal.
  3. `Change:` what the design or the API becomes.
  4. `Done when:` the check that proves the commit: a GTest case, a check in the test suite, or the Paper or BDS behaviour it must match.
  5. `Author: <name> (#PR)` when the commit's author is not its committer.
  6. Open decisions as `- [ ]` lines; tick a settled one and end it with who settled it and the date, as `(user, YYYY-MM-DD)`.
  7. The reasoning and evidence the commit rests on, when there is any, in a collapsed section opened by `>>> Evidence` and closed by `>>>`.
  8. The source commits, one `hash subject` per line, in a collapsed section opened by `>>> Source` and closed by `>>>`.
- In the evidence of a fix, name the Paper class and method read, then say "matches" or "differs because <Bedrock evidence>", or write `Paper: not applicable` for a build or performance change; for a fix that changes BDS behaviour or reimplements a BDS body, also cite the build, the platform and the function as `CLAUDE.md` "Gotchas" allows, and say which instruction or call settles it.
- Write a parent's body as its `Why:` and `Change:` for the whole goal, its sub-issues in commit order as bare issue links, which Linear shows with their titles, and its open decisions.
- Put order and dependencies in blocked-by relations, and milestone, labels, status, priority and project in their fields; the body repeats none of them.
- Assign an issue to the user only while it waits on an action of theirs, such as rebasing a contributor's pull request.
- Open an issue for a GitHub issue or pull request only when it asks for a change Endstone will make, and link it with a link attachment titled `GitHub #N`. Keep Linear's GitHub issue sync off: it publishes the issue body, evidence included.
- Keep an issue from a GitHub issue or pull request in Backlog until its analysis is in its evidence: the cause or the design, checked against Paper or BDS, and the commit it implies.
- Move an issue to In Progress when its commit is being written, and while it is there end its body with `Next:` the first step on resuming the work; move it to Ready for testing once the commit is made and builds, to Done when it lands on the branch its project ships from, and to Canceled with a one-sentence comment saying why.

## Labels

- `breaking`: plugin authors must act on the commit, as `rules/git.md` "Release lines" defines it.
- `Needs decision`: the issue has a `- [ ]` line only the user can settle, such as a design choice, the scope, a rule change, the release line or accepting a contribution. Remove the label when the last such line is ticked.

## Backports

- Open a backport issue only for a fix that `rules/git.md` "Branches and merges" lets you back-port; a fix that would need new API or a different mechanism on the older line ships in the next minor and gets no issue on that line.
- A fix that also goes to an older line gets its own issue `Backport to X.Y: <original title>` in that line's `<Product> X.Y.Z` project, blocked by the original issue and labelled `Backport` › `X.Y`, a label group with one label per maintained line that only backport issues carry; its commit is `git cherry-pick -x` of the original commit onto `vX.Y`.
- Mark it Done when the commit lands on `vX.Y`, and Canceled when that line declines it.
