# Planner-worker loop

The tracked launcher is [`scripts/planner_worker_loop.sh`](../scripts/planner_worker_loop.sh). It coordinates two persistent Codex sessions in one checkout. The planner owns task selection and review; the worker owns implementation, experiments, and evidence. It requires Bash, Git, Python 3, `ps`, `flock`, and a usable Codex CLI with both configured sessions.

## Configure and run

Keep the local session IDs out of Git. Create `${XDG_CONFIG_HOME:-$HOME/.config}/open-gtr2/planner-worker-loop.env` with mode `0600`:

```sh
OPENGTR2_PLANNER_SESSION=<planner session UUID>
OPENGTR2_WORKER_SESSION=<worker session UUID>
```

Then run from the repository:

```sh
scripts/planner_worker_loop.sh
```

Use `scripts/planner_worker_loop.sh --once` for one planner/worker pair. The script takes a nonblocking lock in the Git common directory so multiple copies of this tracked launcher cannot work on the same repository at once. Copies of older, untracked launchers do not honor that lock and should be stopped before starting this one.

Role output and the last worker handoff are stored under `${XDG_STATE_HOME:-$HOME/.local/state}/open-gtr2/planner-worker-loop/`, with directory permissions restricted to the current user. The next planner receives the previous worker's output and Git/task snapshot; the worker receives the planner's report, revision, and task snapshot.

## Progress protocol

Each pass follows this order:

1. **Planner:** review the previous worker report and repository evidence, then keep or refine the plan.
2. **Worker:** execute one acceptance-bearing unit, record durable results, and commit meaningful changes.
3. **Handoff check:** compare Git revision and working-tree state. A status-only pass increments the persisted idle counter; it does not count as progress.
4. **Fallback:** the next planner tries the current task, then dependency-ready mission tasks, then a bounded task derived from the active workstreams and capability inventory. If no defensible local task exists, it must record the exact blocker and emit `LOOP_DECISION=STOP: ...`.

After two idle worker passes, the planner is explicitly told to change the approach rather than reassign the same task unchanged. After the configured maximum (default three) idle passes, the launcher stops and prints the log directory. It does not spin forever on queue-recheck commits. This protocol makes stagnation visible and requires a next action; it cannot guarantee that every experiment succeeds or that an external prerequisite becomes available.

The launcher checks each legacy loop and its descendants for the checkout they are using. A legacy loop in another checkout does not block startup; a same-checkout loop or one whose checkout cannot be inspected does. The message identifies the PID and whether it is owned here or foreign. The launcher never signals any detected process. Stop a conflicting loop from its owning account before starting the tracked loop; legacy copies do not use the tracked launcher's lock or handoff protocol. The loop does not weaken mission gates and does not push, tag, change `VERSION`, or run full-mode checks. Those actions still require the authorization defined in `AGENTS.md` and `docs/MISSION.md`.
