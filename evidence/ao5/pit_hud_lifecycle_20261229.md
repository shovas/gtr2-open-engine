# AO5 native pit HUD lifecycle preflight — stopped before launch

Date: 2026-12-29

## Verdict

**No runtime capture was started.** The card's exact-input prerequisite is not satisfied by
the retained T19 evidence: the recorded T19 route references a `forcepit` input and an AI
control command whose documented disposition conflicts with the final source behavior, while
the retained `autotest.txt` copy omits `forcepit`. Reconstructing an input file from those
pieces would be a new, unverified route rather than a replay of the accepted T19 route.

## Evidence checked

- `evidence/journey/t5_preregister.md` describes `forcepit` as arming `pittest`, `aipit`, and
  `aihit` only when the `journey` reaches race session kind 7. It describes the player test
  sequence as fuel/tyre setup at green +12 s and pit placement at green +20 s.
- `evidence/journey/t19_preregister.md` says the verification input was the T15 config plus
  `cmd=Toggle AI Control@27`, and records the player lifecycle `service` at about 41.5 s,
  `leaving` at about 53.4 s, and `none` at about 57.4 s. Its final-tree confirmation records
  service at about 41.7 s, leaving at 53.7 s, and none from about 59.7 s onward.
- The retained copy `${TMPDIR:-/tmp}/open-gtr2/evidence/journey/run_m4_1/autotest.txt` contains exactly:

  ```text
  track=4Imol
  veh=03064_NGT_PORSCHE_GT3.car
  journey
  sesmins=0.5
  laps=1
  opponents=6
  carlog
  ```

  It has no `forcepit` token. `evidence/journey/t5_run1.md` calls this run a forcepit
  journey, so the retained file is not sufficient to recover the exact trigger input.
- `evidence/journey/t15_preregister.md` says the earlier plan to use
  `cmd=Toggle AI Control@27` was dropped as fragile because the command clock is global from
  the first getting-in. T19's retained summary nevertheless cites that command. The current
  source also contains a one-shot control handoff in `game/main_autotest.c:444-495` when
  pittest starts. This may be a later intended route, but the retained record does not
  establish whether the extra `cmd=` was kept or removed in the final T19 config.
- `game/main_autotest_read.c:748-762` confirms that the literal `forcepit` token arms the
  journey's pit test and that the journey stage makes those tests run in the race. Without
  that token, the player pittest is not armed by this route.
- `game/race.c:1448-49` maps player pit states `PIT_REQUESTED/APPROACH/SERVICE/LEAVING` to
  HUD states 1/2/3/4. `game/hud.c:2233-44` draws the native PITMENU for states `>=2` and
  PITBOARD for state 1. Existing `evidence/an2/hud_verify_ao5_20261223.md` has state-1 and
  state-2 port captures, but no state-3/4 frames. It explicitly cautions that both placements
  are approximate and no original pit visual was captured. No original-parity conclusion is
  warranted by the available evidence.

## Build and resource preflight

- `dist/rfpc/BUILD_INFO` names source commit `bca3cc7af32781f3b7a6573bd10be131a343501a`.
  Current HEAD was `a66e849` during this review. The intervening game-source changes are
  limited to the stock Rainfall UI (`game/apps_input.c`, `game/apps_widgets.c`, `game/nav.c`,
  `game/settings.c`, `game/settings.h`); the pit lifecycle, HUD and autotest source files
  relevant to this capture are unchanged from the staged executable. The binary is therefore
  relevant to the T19 pit/HUD path, but is not a build of all current HEAD source.
- `scripts/check_limits.sh` returned OK with tight shared-mount headroom: `/tmp` 87% used,
  7.9 GiB free; `/tmp/open-gtr2` 32.7 GiB, above its 32 GiB soft threshold. A six-frame
  capture would be small (existing 1280x1024 TGA screenshots are 5,242,898 bytes each, about
  30 MiB total; PNG conversions plus logs estimate about 40 MiB). Scratch capacity was not the
  blocker, though the soft-limit review remains due before a later capture.
- No `docs/locks/runtime.lock` existed and no `rfpc.exe`/`GTR2.exe` process was visible. The
  standard `scripts/runtime_with_lock.sh` creates and cleans the lock atomically. These checks
  do not override the exact-input stop.
- Renderer evidence available locally names NVIDIA GeForce GTX 1060 6 GB, driver 580.196.11;
  no game was launched to verify the active rendering path for this proposed capture.

## Reconsideration condition

Reopen this capture only when the exact final T19 `autotest.txt` (including the literal
`forcepit` token) and whether `cmd=Toggle AI Control@27` was present are recovered from a
retained run copy or an authoritative run log. Then first verify that the build contains the
T19 pit/HUD/test sources and set HUD assets/profile for the capture. If that exact input
cannot be recovered, a new pittest capture must be explicitly treated as a newly specified
port-only route, with its own preregistration—not described as replaying T19.

## Commands used (read-only)

- `cat memory/INDEX.md`; read applicable HUD/runtime notes and `knowledge/INDEX.md`.
- Read `docs/MISSION.md`, T5/T15/T19 records, HUD verification evidence, and the source ranges
  cited above.
- `cat "${TMPDIR:-/tmp}/open-gtr2/evidence/journey/run_m4_1/autotest.txt"`
- `git show -s --format='%h %s' HEAD`; `git diff --name-only bca3cc7..HEAD -- game`
- `scripts/check_limits.sh`
- `ps` process listing and inspection of `docs/locks` (no launch or lock creation).

No raw runtime bundle was produced because the run was stopped before launch.
