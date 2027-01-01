# Card99cr guardian-death synthetic control: PRE-EXECUTION STOP

**STOP before execution:** no independently enforceable ≤30-second wall bound
was established for filesystem `fsync`/write stalls. Select deadlines constrain
only the waits that reach them; a signal timer or watchdog does not prove a
process can exit an uninterruptible kernel wait, and an extra watchdog changes
the predeclared process architecture. Do not run this prototype under the
current hard-budget acceptance. Reconsider after an independently reviewed,
explicitly scoped enforceable bound and process/ownership design, or an
authorized plan revision that states the exact observable timing guarantee.

No test process, guardian or dummy has been launched. The prepared
`tools/guardian_death_negative_control.py` is a synthetic one-shot fixture,
not a Wine runner or helper census. It must not be run before an independent
review of its exact code and an operator's resource/identity preflight.

The fixture requires an existing owner-only scratch root, derives a securely
random 0700 child stage, fsyncs the parent, exclusively creates and fsyncs a
0600 `RECOVERY_REQUIRED.json`, then fsyncs the stage before forking. Stage
and marker device/inode/UID/mode and marker content are checked before
signalling and during each synthetic acknowledgment rejection. The stage and
marker are never deleted by this fixture. A capped, fsynced JSON-lines file
records raw transitions in that stage. The scratch stage is not durable
beyond the normal scratch retention policy: copy acceptance-critical evidence
to a separately secured durable bundle with a manifest in the same task,
while retaining the original marker and stage for recovery.

The parent forks one guardian; only that guardian forks one dummy. Each arms a
default `SIGALRM` expiry as its first child-side setup, unblocks SIGALRM and
SIGTERM, and the dummy calls `setsid` before a tokened handshake. The parent
checks the guardian is its child, the dummy is that guardian's child and its
own session leader, checks UID/PID/start time around `pidfd_open` and checks
that each pidfd is not exit-readable. A bounded point-in-time `/proc` children
check rejects unexpected children; it is not a universal process census. Only
pidfds, never bare PIDs or process groups, are used for the planned guardian
SIGKILL and dummy SIGTERM. Guardian exit is reaped by its parent; the detached
grandchild's pidfd readability establishes only an exit observation, **not**
that the outer process reaped it. A stopped/ambiguous path sends no new signal;
the marker/stage remain and the synthetic children have independent expiries.
An OS scheduling stall or a blocked filesystem operation is not bounded by a
Python-level deadline. The reviewer must consider these limits, signal masks,
fd inheritance, identity race handling and early-failure recovery.

After observing the guardian's SIGKILL and the still-live pinned dummy, the
fixture applies a synthetic reject-only acknowledgment predicate to absent,
stale-token and mismatched-stage values. It checks the marker after each.
These are in-process data cases, not an authenticated external acknowledgment
protocol. The dummy is then signalled by its pinned pidfd and its pidfd is
waited readable. No marker is removed even on PASS. Unknown/exited dummy,
unavailable pidfd, handshake failure, identity change, extra observed child,
output cap, deadline or fsync failure yields STOP; it does not establish Wine
cleanup, real Wine helper discovery, a hard aggregate quota, outer-controller
death recovery, or permission for Card94.

For review only, the proposed **single** command from the repository root is
shown below. It remains stopped and is not an instruction to execute:

```sh
. scripts/lib_scratch.sh
TASK_SCRATCH_ROOT=$(open_gtr2_scratch)
python3 tools/guardian_death_negative_control.py --scratch-root "$TASK_SCRATCH_ROOT"
```

The operator must first confirm that the selected root and scratch limits are
valid and that the exact reviewed file has not changed. Record the file hash,
review, elapsed time, output and the printed private stage. On an early STOP,
retain that stage and marker; if identity is unclear do not signal any process
by name or bare PID. A parent unable to prove a dummy's exit must record the
exact handoff and wait for its bounded self-expiry rather than claim cleanup.
The raw bundle must be sealed and its hash verified outside scratch before
marking any result complete. This document records a pre-execution stop and an unrun prototype; it is not an
execution verdict. Independent source review found the pidfd and marker
controls plausible but confirmed the unbounded filesystem-wait concern; it did
not run the fixture or certify all early-failure paths.
