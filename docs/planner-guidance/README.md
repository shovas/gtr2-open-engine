# Planner guidance index

This is the discovery index for complete, versioned Planner → Worker guidance.
Binding lifecycle rules are in [`docs/multi-agent-protocol.md`](../multi-agent-protocol.md)
§5.2. Read this index at session start and each work-unit boundary. The board
helper reads the committed index and JSON board from the same primary-worktree
snapshot.

## Workflow

1. Finish the guidance document, including scope, source commit, verified and
   inferred evidence, done-when, files, resource budget, and response needed.
2. Validate the document and links. Add its index row and any knowledge-index
   entry in the same path-scoped commit. Only committed guidance is advertised.
3. Workers record `ACK`, then `APPLIED` with evidence, or `DEVIATION` with
   evidence in their own session notes or unit evidence. They retain judgment
   and follow newer evidence and higher-priority instructions.
4. The Planner updates status after reviewing the response: `ACTIVE`,
   `CONSUMED`, `SUPERSEDED`, or `WITHDRAWN`. Keep history; do not silently
   replace or delete prior guidance.

Use globally increasing IDs and filenames `G<NNN>-<YYYYMMDD>-<slug>.md`.
At most one `ACTIVE` guidance file should cover the same current mission focus
unless scopes are explicitly disjoint. No unchanged-state prompt or commit.

## Guidance index

| ID | Status | Published | Scope | Source commit | Supersedes | File |
|---|---|---|---|---|---|---|
