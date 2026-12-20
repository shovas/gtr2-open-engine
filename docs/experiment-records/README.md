# Research experiment records

Use one JSON file per bounded experiment when competing explanations and a
planned discriminator can prevent repeated or inconclusive work. Keep methods
and Worker instructions in Markdown; use the JSON record for the question,
resource ceiling, measured observations, confidence, decision, and conditions
for reconsideration. Link evidence and work units rather than duplicating them.
Name a file `EXP-<YYYYMMDD>-<short-topic>.json`; one agent owns each file at a
time, and Git history preserves revisions.

Records are optional. Do not create one for every exploratory thought, and do
not invent a retrospective resource ceiling. Use project-relative evidence
paths where possible; machine-local evidence belongs under
`${TMPDIR:-/tmp}/open-gtr2/evidence/` and acceptance-critical evidence must be
copied to a durable project location in the same task.

List records with `rg --files docs/experiment-records | sort`.

## Record fields

- `schema_version`, `id`, `title`, `status`, and `outcome` identify the record.
- `question`, `hypotheses`, `predictions`, and `discriminator` define what is
  uncertain and how alternatives can be distinguished.
- `resource_ceiling` records case/layout limits, variants, elapsed-time or
  attempt budgets, runtime use, and relevant project-wide `--jobs` allocation.
- `observations`, `confidence`, `limitations`, and `decision` preserve measured
  results and their actual evidential scope.
- `reconsider_if` states what new evidence would justify another attempt.
- `links` point to exact reports, commits, Planner guidance, and work units.
  Preserve the linked evidence's actual status: an experiment record cannot
  resolve an open handoff or imply independent review that did not occur.

Use `planned`, `running`, `complete`, or `stopped` for status and
`supported`, `refuted`, `mixed`, `inconclusive`, or `not_run` for outcome.
Experiment records do not replace board claims, locks, guidance lifecycle,
formal work-unit review, or the authorization rules in `AGENTS.md`.
