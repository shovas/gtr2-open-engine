# Original GTR2 replay capture route preflight (2026-12-30)

Read-only preflight for mission card 51. No game was launched, no writable
fixture was staged, and no code or mission/ledger file was changed. The
question was whether existing evidence justifies one bounded original
session-end recording observation. It does not yet justify a controlled
stationary-versus-moving pair or any class-6 payload interpretation.

## Current resources and original test-copy inputs

`./scripts/check_limits.sh --mode quick` at 2026-12-30 17:14:48 -05:00
reported `check_limits: OK with tight headroom`: shared `/tmp` 86% used,
8.5 GiB free of 63.9 GiB; project scratch 30.2 GiB against the 32/64 GiB
soft/hard policy. This is a current reading, not a reservation for a future
run. Recheck immediately before launch and stop if it fails or headroom
declines materially.

Read-only inspection of the writable test copy found:

| Item | Observation |
|---|---|
| `UserData/Shovas/Shovas.PLR` | SHA-256 `7d89f6da805b0b602c605a79db15d0af1c7cd2cb9448edd44aee5d9ab30fae2a` (matches the retained route preflight); strings show `Record Replays="1"`, `Record Hotlaps="1"`, `Replay Fidelity="3"`, `Replays Dated="0"`. These are stored bytes, not a fresh in-game setting readback. |
| `ReplayData/` | mode `0555`; current writable-copy `Imola.Vcr` and other fixtures differ from the owned originals. A future game write needs an explicitly reversible writable-directory transaction. |
| `Config.ini` | No explicit `ReplayDir` setting was found in the current file. Do not infer the recorder's exact output location from this absence. |

The owned original files are read-only inputs. Any future run must stage or
write only inside the writable test copy; preserve and hash every displaced
file plus directory metadata, and restore by exact bytes/mode/metadata on
every exit. Copy any newly generated `.Vcr` to a private external evidence
bundle before restoring the test copy. Do not put replay bytes in the repo.

## Route evidence and original-side source boundary

The AL1 mission record (`docs/MISSION.md`, AL1 entry) proves a working
original Race Weekend path through Imola, DRIVE, keyboard input, and a
functioning race. Its pause-menu capture names Save, Quit, Replay and
Autopilot On. The record does **not** show Save/Quit being used to produce a
`.Vcr`, or a controlled stationary/moving replay pair. A separate original
race/results record (`evidence/an2/raceresults_finished_20261221.md`) proves
the established short-race route: 4Imol, solo 6-lap race, pause-menu
Autopilot On, `K` time acceleration, finish, then leave the post-race monitor.
Local GTR2-agent-tools notes report a 3-lap solo autopilot race taking about
35 s wall, but this does not prove recording output.

The installed `UIData/gtr2ui.mnu` defines the Replay Studio file list
(`APP_UNIQUE_SELBOX_REPLAYFILELIST`, lines 49016–49021), a replay-recording
toggle (`APP_TOGGLEBUTTON_REPLAY`, lines 49032–49037), and a PLAY action
(lines 49073–49084). It exposes no literal Save Replay action on that page.
The pause-menu `Save` named by AL1 is not identified here as replay output.
The menu definitions establish available controls, not execution of their
actions or a saved file.

The port's `game/replay.c:900–932` starts recording from its `Record Replays`
setting, and `game/race_replay.c:1401–1404` calls its end handler on session
end. `docs/PORTING.md:13867–13883` documents the inherited recorder rule,
including session-end saves and the 5 s minimum. These are port/spec facts,
not evidence that the original GTR2 binary writes at the same event or path.

Two targeted address-level checks of the local original-GTR2 RE material did
not close that gap. The local decompilation has a replay-manager operation at
`0x0012f410`, reached through a wrapper at `0x0002c610`; a race-end path at
`0x000f3820` reaches that wrapper inside a Driving-School conditional.
Another lead at `0x000f35a0` reaches a session-finish operation in a
Driving-School branch, and a restart path at `0x00033570` also reaches the
manager operation. The reviewed manager slice has state checks but no
unambiguous `.Vcr` file-open/write path. Its generated label is not sufficient
to claim serialization. These addresses are **not independently verified
against the owned PE** and do not show whether normal Race Weekend completion,
pause-menu Quit, or another transition creates the file. They also do not
reveal the effective output directory when `ReplayDir` is absent. No
decompiled code or generated symbol names are reproduced here.

**First unresolved edge:** normal original Race Weekend session end →
recorder finalization and a concrete generated `.Vcr` path. The visible
AL1 menu `Quit` route is not a verified `.Vcr` save trigger. This edge can be
tested directly by a bounded one-session output observation; it need not be
proven statically first.

## Recommended next discriminator (one run only)

One original session-end recording observation is defensible because the
test-copy profile stores `Record Replays=1` and the project has a successful
short Race Weekend completion route. It is an output-path/trigger test only,
not the proposed pair and not a semantic class-6 experiment.

1. Start from the pinned writable test copy and current profile; use the
   already evidenced short 4Imol Race Weekend/autopilot route, with no
   `am_diff.sh` wholesale execution and no change to the original install.
2. Before launch, hash the full target replay directory, all existing files,
   profile, executable, UI/menu and launcher outputs, and save the exact
   directory/file modes and metadata to durable private evidence. Review the
   route/controller and ensure the profile's effective setting and one
   session's stop boundary can be identified. Make only the test-copy replay
   directory writable for the transaction.
3. Run one short race session, require a visible/logged race start and normal
   completion/post-race boundary, then inspect the replay directory snapshot
   for a new/changed `.Vcr` or working file. Record exact path, timestamps,
   size and hashes; if a `.Vcr` exists, copy it outside the test copy, check
   gzip integrity and apply the already built structural probe with its
   decompression cap. Do not interpret classes or assert motion fidelity.
4. Stop on first missing session marker, absent/unexpected output, cap or
   cleanup error. Restore all displaced test-copy bytes and metadata and
   directory mode, then independently verify hashes, process/window/lock
   cleanup and the private manifest. No retry.

**Measurable acceptance:** one normal original Race Weekend session-end
observation yields a specific new/changed `.Vcr` path in the writable copy,
with a recorded output hash and bounded structural validation, and the
pre-existing test-copy directory is restored byte-for-byte and to its prior
metadata/mode; or the run records the first exact boundary (no session end,
no output, or unrecognized output path) and restores everything. A successful
single file does not prove the paired-control design, class-6 semantics or
port interchange.

**Bound:** one original launch, ≤180 s wall, one short race session, ≤5
screenshots and ≤100 MiB private bundle; no retry, debugger, build, port
change, original-install write, package, full suite, VERSION or push. Fresh
runtime-lock, renderer, scratch/headroom, backup and cleanup checks are
mandatory. Stop if resources or output restoration cannot be safely bounded.

**Pair follow-up prerequisites:** only after this output route succeeds,
separately establish a repeatable stationary and moving control within
matched sessions, unique output naming/rotation, and an independent pose or
control timeline. Align parsed records by time/slot and use both captures to
test candidate class-6 variation. Exact differences alone are not evidence
of class-6 motion semantics; no decode should be inferred without a sourced
consumer or controlled pose correlation.

Address leads came from the local GTR2 1.1 reverse-engineering corpus's
address-indexed material for `0x000f3820`, `0x000f35a0`, `0x0002c610`,
`0x0012f410` and `0x00033570`; they are hypotheses to validate against the
owned PE before any future binary claim. The original decompilation itself is
not copied into this repository.
