#!/usr/bin/env bash

# Serial Planner -> Worker loop. Session IDs and local logs stay outside Git.
set -Eeuo pipefail
umask 077

SCRIPT_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_DIR="$(cd -- "$SCRIPT_DIR/.." && pwd)"
cd "$PROJECT_DIR"

RUN_ONCE=0
usage() {
	cat <<'EOF'
Usage: scripts/planner_worker_loop.sh [--once]

Runs one planner handoff followed by one worker pass, then repeats. --once runs
one pair and exits. Configure session IDs in
${XDG_CONFIG_HOME:-$HOME/.config}/open-gtr2/planner-worker-loop.env.
EOF
}
while (($#)); do
	case "$1" in
		--once) RUN_ONCE=1 ;;
		-h|--help) usage; exit 0 ;;
		*) printf 'Unknown argument: %s\n' "$1" >&2; usage >&2; exit 2 ;;
	esac
	shift
done

CONFIG_FILE="${XDG_CONFIG_HOME:-$HOME/.config}/open-gtr2/planner-worker-loop.env"
if [[ -r "$CONFIG_FILE" ]]; then
	# This user-owned config file is kept outside the repository.
	# shellcheck disable=SC1090
	source "$CONFIG_FILE"
fi
: "${OPENGTR2_PLANNER_SESSION:?Set OPENGTR2_PLANNER_SESSION in $CONFIG_FILE or the environment}"
: "${OPENGTR2_WORKER_SESSION:?Set OPENGTR2_WORKER_SESSION in $CONFIG_FILE or the environment}"
CODEX_BIN="${OPENGTR2_CODEX_BIN:-codex}"
SLEEP_SECONDS="${OPENGTR2_LOOP_SLEEP_SECONDS:-5}"
MAX_IDLE_PASSES="${OPENGTR2_MAX_IDLE_PASSES:-3}"
[[ "$SLEEP_SECONDS" =~ ^[0-9]+$ ]] || { printf 'Sleep interval must be an integer number of seconds.\n' >&2; exit 2; }
[[ "$MAX_IDLE_PASSES" =~ ^[1-9][0-9]*$ ]] || { printf 'Maximum idle passes must be a positive integer.\n' >&2; exit 2; }

command -v "$CODEX_BIN" >/dev/null 2>&1 || { printf 'Codex executable not found: %s\n' "$CODEX_BIN" >&2; exit 127; }
command -v flock >/dev/null 2>&1 || { printf 'flock is required.\n' >&2; exit 127; }
legacy_loop_conflicts="$(OPENGTR2_LOOP_PROJECT="$PROJECT_DIR" python3 - <<'PY'
import os
from pathlib import Path
import subprocess

repo_root = Path(os.environ["OPENGTR2_LOOP_PROJECT"]).resolve()
current_uid = os.geteuid()
rows = subprocess.run(
    ["ps", "-eo", "pid=,ppid=,uid=,comm=,args="], check=True, text=True, capture_output=True
).stdout.splitlines()
processes = {}
children = {}
for row in rows:
    fields = row.strip().split(maxsplit=4)
    if len(fields) != 5:
        continue
    pid, ppid, uid_text, comm, command = fields
    processes[pid] = (ppid, int(uid_text), comm, command)
    children.setdefault(ppid, []).append(pid)

for pid, (ppid, uid, comm, command) in processes.items():
    argv = command.split()
    if comm not in {"sh", "bash"} or len(argv) < 2 or os.path.basename(argv[1]) != "do-planner-worker-loop.sh":
        continue
    subtree = [pid]
    for parent in subtree:
        subtree.extend(children.get(parent, []))
    observed_cwds = []
    for child_pid in subtree:
        try:
            observed_cwds.append(Path(os.readlink(f"/proc/{child_pid}/cwd")).resolve())
        except (OSError, RuntimeError):
            pass
    if repo_root in observed_cwds:
        detail = "same checkout verified"
    elif uid == current_uid:
        detail = "owned here; checkout could not be ruled out"
    elif not observed_cwds:
        detail = "foreign owner; checkout could not be inspected"
    else:
        continue
    owner = "owned here" if uid == current_uid else f"foreign uid {uid}"
    print(f"{pid} ({owner}; {detail})")
PY
)"
if [[ -n "$legacy_loop_conflicts" ]]; then
	printf 'Legacy loop(s) conflict with or cannot be ruled out from this checkout:\n%s\n' "$legacy_loop_conflicts" >&2
	printf 'No process was signalled. Stop each loop from its owning account before starting the tracked loop.\n' >&2
	exit 2
fi
GIT_COMMON_DIR="$(git rev-parse --path-format=absolute --git-common-dir)"
exec 9>"$GIT_COMMON_DIR/planner-worker-loop.lock"
flock -n 9 || { printf 'Another tracked loop owns this checkout lock.\n' >&2; exit 2; }

STATE_DIR="${XDG_STATE_HOME:-$HOME/.local/state}/open-gtr2/planner-worker-loop"
mkdir -p "$STATE_DIR"
chmod 700 "$STATE_DIR"
IDLE_FILE="$STATE_DIR/consecutive-idle-passes"
LAST_WORKER_FILE="$STATE_DIR/last-worker-report.log"
idle_passes=0
if [[ -r "$IDLE_FILE" ]]; then read -r idle_passes < "$IDLE_FILE" || idle_passes=0; fi
[[ "$idle_passes" =~ ^[0-9]+$ ]] || idle_passes=0

commit_summary() {
	local start_rev="$1" end_rev="$2"
	if [[ "$start_rev" == "$end_rev" ]]; then printf 'No commits in this role pass.\n'
	else git log --format='%h %s' "$start_rev..$end_rev"; fi
}
task_snapshot() { python3 scripts/progress_report.py --scope tasks; }
run_role() {
	local session_id="$1" prompt_text="$2" report_file="$3"
	printf 'Role output: %s\n' "$report_file"
	"$CODEX_BIN" --no-daemon exec resume "$session_id" "$prompt_text" 2>&1 | tee "$report_file"
}

PLANNER_PROMPT='/goal Review the previous worker report and current repository evidence. Read docs/MISSION.md, progress/ledger.json, relevant knowledge, and cited originals before choosing work. Use this fallback order: (1) continue the current in_progress task at its next unmet acceptance condition; (2) select the first mission task whose prerequisites are met; (3) if the queue has no runnable task, inspect active mission workstreams and the capability inventory against the project goal, then create one bounded, dependency-free engine/gameplay task with measurable acceptance, evidence destination, and dependencies, updating MISSION and ledger together; (4) only if no defensible local task exists, record the exact blocker and evidence. Do not create queue-recheck commits, repeat ruled-out probes, weaken gates, or call unfinished actionable work blocked. Respond to the worker report by distinguishing completed evidence, code changes, failures, and no-op passes. Do not execute implementation tasks. Commit meaningful plan changes. End with LOOP_DECISION=CONTINUE or LOOP_DECISION=STOP: <reason>; STOP requires the exact blocker recorded in the mission.'
WORKER_PROMPT='/goal Read the planner report, docs/MISSION.md, progress/ledger.json, and relevant source/evidence. Execute one bounded work unit toward the current plan, then continue to the next dependency-free step if it completes. Fallback order: (1) current in_progress task; (2) first planned task with satisfied prerequisites; (3) if neither exists, add one small, dependency-free task that advances the project goal and capability inventory, then execute its first acceptance-bearing step now. A status-only answer or merely noting that a task remains open is a failed pass. If blocked, perform the first useful discriminator, record exact command/output and next condition, and investigate another viable path before stopping. Record durable evidence, update MISSION/ledger as warranted, and commit meaningful file changes. Do not push, tag, change VERSION, or run full-mode checks without fresh explicit authorization.'

while true; do
	stamp="$(date -u +%Y%m%dT%H%M%SZ)"
	iteration_start="$(git rev-parse HEAD)"
	tasks_before="$(task_snapshot)"
	planner_log="$STATE_DIR/${stamp}-planner.log"
	worker_log="$STATE_DIR/${stamp}-worker.log"

	printf '\n=== Planner pass %s ===\n' "$stamp"
	if [[ -r "$LAST_WORKER_FILE" ]]; then worker_report_ref="$LAST_WORKER_FILE"
	else worker_report_ref='No prior worker report exists; inspect current mission state.'; fi
	planner_input="$PLANNER_PROMPT

Previous worker report: $worker_report_ref
Consecutive worker passes without a tracked change: $idle_passes
Repository HEAD at planner start: $iteration_start
Task snapshot:
$tasks_before

If the idle count is at least 2, change the approach or select/create another task using the fallback order. Do not reassign the same task unchanged."
	run_role "$OPENGTR2_PLANNER_SESSION" "$planner_input" "$planner_log"
	planner_head="$(git rev-parse HEAD)"
	planner_changes="$(commit_summary "$iteration_start" "$planner_head")"
	tasks_after_planner="$(task_snapshot)"
	stop_line="$(grep -E 'LOOP_DECISION=STOP:' "$planner_log" | tail -n 1 || true)"
	if [[ -n "$stop_line" ]]; then
		printf 'Planner stopped the loop: %s\n' "${stop_line#LOOP_DECISION=STOP: }"
		printf 'Planner log: %s\n' "$planner_log"
		exit 0
	fi

	printf '\n=== Worker pass %s ===\n' "$stamp"
	worker_head_before="$(git rev-parse HEAD)"
	worker_status_before="$(git status --porcelain)"
	worker_input="$WORKER_PROMPT

Planner report: $planner_log
Planner HEAD: $planner_head
Planner commits this pass:
$planner_changes
Current task snapshot after planning:
$tasks_after_planner

If the planner made no commit, continue the existing actionable task or use the worker fallback order; do not return status-only."
	run_role "$OPENGTR2_WORKER_SESSION" "$worker_input" "$worker_log"

	worker_head="$(git rev-parse HEAD)"
	status_after="$(git status --porcelain)"
	worker_changes="$(commit_summary "$planner_head" "$worker_head")"
	if [[ "$worker_head" == "$worker_head_before" && "$status_after" == "$worker_status_before" ]]; then
		idle_passes=$((idle_passes + 1))
		printf '%s\n' "$idle_passes" > "$IDLE_FILE"
		printf 'No tracked or working-tree progress in worker pass (%s/%s).\n' "$idle_passes" "$MAX_IDLE_PASSES" >&2
	else
		idle_passes=0
		printf '0\n' > "$IDLE_FILE"
	fi
	{
		printf 'Worker log: %s\nPlanner HEAD: %s\nWorker HEAD: %s\n' "$worker_log" "$planner_head" "$worker_head"
		printf 'Worker commits:\n%s\nTree after worker:\n%s\n' "$worker_changes" "${status_after:-clean}"
		printf 'Task snapshot after worker:\n%s\nWorker output tail:\n' "$(task_snapshot)"
		tail -n 80 "$worker_log"
	} > "$LAST_WORKER_FILE"

	if ((idle_passes >= MAX_IDLE_PASSES)); then
		printf 'Stopping after %s consecutive no-progress worker passes. Logs: %s\n' "$idle_passes" "$STATE_DIR" >&2
		exit 3
	fi
	if ((RUN_ONCE)); then
		printf 'One planner/worker pass completed. Next planner report: %s\n' "$LAST_WORKER_FILE"
		exit 0
	fi
	printf '\nSleeping %s seconds...\n' "$SLEEP_SECONDS"
	sleep "$SLEEP_SECONDS"
done
