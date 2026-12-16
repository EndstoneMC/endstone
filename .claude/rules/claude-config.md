---
paths:
  - "CLAUDE.md"
  - ".claude/**"
---

# Claude Code config

## Where a fact goes

- Put each fact in the first place whose trigger fires when the fact is needed:
  1. A script, CI check or hook can enforce it: put it there; the check is its only record.
  2. Every session needs it: `CLAUDE.md`, `rules/comments.md`, `rules/git.md` or `rules/linear.md`. `CLAUDE.md` holds only what is non-obvious, recurring and actionable.
  3. It applies while editing files under a path: the rule for that path.
  4. It is a step of a task: that task's skill.
  5. It is used where no repository file is open, such as inside IDA, during a bump or in a review: the knowledge skill that owns the subject, `capstone`, `ida`, `signatures` or `abi`; path rules load only when a matching file is touched.
- A fact lives in one file. Another file that needs it routes there in one line that says when to read the target: "Before adding a virtual, a member, a by-value parameter or a hook on a folded body, invoke `abi`."
- A step that needs technique invokes the knowledge skill that holds it, in one line; `upgrade-bds` invokes the other skills and holds only the order of work.
- A trap sits under the technique it breaks.
- A term is defined only in `CLAUDE.md` `## Terms`; every file uses one term per concept.
- A fact true on one BDS build only is written as the condition the reader checks, inside the case it belongs to.
- The config holds no agent definitions; skills name skills, never agents.

## Files and names

- Rules are `.claude/rules/<area>.md`, flat, named after the area the `CLAUDE.md` code map uses (`bedrock`, `hooks`, `core`) or a cross-cutting topic (`comments`, `git`, `threading`).
- A rule's only frontmatter field is `paths:`, with globs relative to the repository root (`src/**/*`, `**/*.{h,cpp}`).
- Name a task skill `<verb>-<noun>` (`upgrade-bds`, `fix-issue`) or a single noun the user chose (`test`, `release`, `spark`), and a knowledge skill with a plain noun (`abi`, `ida`).
- A skill's frontmatter starts on line 1 with `name` (lowercase letters, digits and hyphens, at most 64 characters) and `description`: third person, the key use first, with the phrases a user types, at most 500 characters. A user-only skill such as `release` sets `disable-model-invocation: true`.
- Reference files are `references/<topic>.md` in lower-case kebab, linked directly from SKILL.md, one level deep. A topic that needs more than one file gets a category folder, `references/<category>/<topic>.md`. A SKILL.md index lists categories, then topics, each with one line saying when to read it.
- Knowledge reference files use the fixed phases With capstone, In IDA, With the symbols, With the headers and Confirm, each present only when it has content: as `##` sections in a file with a single case, and as `###` sections under `## <case>` in a file with several cases.
- Scripts are `scripts/<verb>_<noun>.py` in the skill folder or the repository's `scripts/`, called by repository path with forward slashes. A step says to run a script.

## Budgets

- `CLAUDE.md` 80 lines; `comments.md` and `git.md` 70 lines together; `linear.md` 40 lines; a path rule 80 lines; a task SKILL.md 120 lines; a knowledge SKILL.md 100 lines; a reference file 150 lines, with a list of its sections at the top when over 100. Lines are counted with `wc -l`, frontmatter included.
- A file that outgrows its budget splits along the reader's question, each part named for its question.

## Writing

- Write every file for a human who reads it and acts at once; the same text loads into agents unchanged.
- Every word carries a fact, a step, a condition or a name. Keep only sentences a reader relies on; cut intensifiers, hedges, framing, summaries and closing remarks.
- Write positive instructions. Keep a negative only where the wrong action loses something for good or gives a worse result nothing downstream catches, written once with its consequence in one clause; aim for under one negative line in ten.
- Imperative for instructions, present tense for facts, the condition first, one instruction per bullet, and a consequence only as one clause that says what breaks when the action is done wrong. Use the plainest exact word, as "check against the symbols and fix what differs" for "reconcile".
- A rule gives no rationale for a project decision; the rationale goes on the Linear issue.
- History, records and process notes live in git and Linear: decision logs, dates, commit hashes, checklists, progress tables, audit IDs and how a change was made. Repository text states the present.
- An H1 title, H2 sections named for the reader's situation or step, flat bullets or numbered steps with at most one level of nesting, code spans for paths, commands and symbols, tables only for tabular content, no bold inside sentences, no emoji.

## Keeping it true

- When work teaches a durable lesson, such as a new bug class, a tell or a tool quirk, add it to the rule or skill that owns the subject. Per-version specifics, such as which overload was chosen or what replaced a removed function, go on the Linear issue and in the CHANGELOG.
- Each branch's config describes that branch's code; a forward merge carries rule changes.
- When a rule contradicts the script or code it describes, the code is the authority: fix the rule.
- Before committing a config change, run `/doctor prompt-audit .claude` and `/doctor prompt-audit CLAUDE.md`, which report contradictions and references to missing files or commands.
