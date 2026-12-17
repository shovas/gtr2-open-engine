# Agent Board (Open-GTR2)

The live claim/lock register for concurrent agent sessions in this checkout. The binding rules are in [`multi-agent-protocol.md`](multi-agent-protocol.md); read that first.

**How to use it**

- Append one section per role-session at the bottom; never rewrite or reorder old sections. Each section starts with `Status:` so the last sections are the live state.
- Edit **only your own section** (the sole exception: marking another's claim stale, with a dated note and evidence).
- Timestamps are `YYYY-MM-DD HH:MM:SS ±HHMM`. Claims are advisory; the dirty-tree check (`git status`) is the real signal.
- Update at claim, lock acquire/release, handoff and turn end. A 30-second accurate entry beats a stale elaborate one.
- Board commits are path-scoped and never include another agent's board edits.

## Template (copy, fill, append at the bottom)

```markdown
## <Role> session <YYYY-MM-DD HH:MM:SS ±HHMM>

- Role:
- Prompt classification: <explicit role / implied by request type / role-neutral (no switch)>
- Previous hat: <role closed out how (commits / parked files) — or "none (session start)">
- Sole-agent mode: <none / ACTIVE from <timestamp>>
- Task:
- Claimed files:
- Locks (TEST/RUNTIME/CONVERSION/RELEASE/EVIDENCE/none):
- Started:
- Status: ACTIVE / DONE (commits: <hashes>) / BLOCKED (needs: <exact decision>)
- Notes / handoff:
```

---

## Reviewer session 2026-12-16 23:01:54 −0500

- Role: Reviewer (planning/setup of the multi-agent cooperation protocol)
- Prompt classification: plan/assess + land process docs → Reviewer (direct user prompt; no implementation work taken)
- Previous hat: none (session start)
- Sole-agent mode: ACTIVE from 2026-12-16 23:01:54 −0500 (no other ACTIVE claim observed; board was empty, working tree clean)
- Task: design the multi-agent cooperation setup for Open-GTR2 and land `docs/multi-agent-protocol.md`, this board, pointers in `AGENTS.md`/`WISDOM.md`, and `knowledge/INDEX.md` entries
- Claimed files: `docs/multi-agent-protocol.md`, `docs/agent-board.md`, `AGENTS.md`, `WISDOM.md`, `knowledge/INDEX.md`
- Locks: none (no test, runtime, conversion, release or evidence-mirror job)
- Started: 2026-12-16 23:01:54 −0500
- Status: DONE (commits: 73edf55; this board update is the following board-only commit)
- Notes / handoff: claims released, no locks held. Nothing else is running. Automations: none exist and none were created (a planner/worker timer loop needs two live sessions; see protocol §14). Next session: read `AGENTS.md` → protocol → this board, then append your own section.
