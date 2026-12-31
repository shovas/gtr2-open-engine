# AN2 Player Request Pit input and cancellation — 2026-12-31

## Scope and verdict

One guarded **port-only** direct Race run checked whether the mapped player Request Pit key reaches the request/cancel transition. The active copied profile/controller binding was verified; exactly two focused S pulses produced one requested and one unrequested message, with the pit-object log moving from stop state 1 back to 0. This verifies the request/cancel input path for this copied profile and run.

The three full-size screenshots do **not** establish visible PITBOARD state 1 or its return to the state-0 baseline. Independent visual reading of the full captures found no plainly discernible PITBOARD panel, and the low pixel differences are not a state oracle. The copied PLR had `Allow HUD in cockpit="0"`; no input or run variant was used to change it. Therefore the card's required visual HUD acceptance is **unverified**. This run also does not exercise a manually driven pit-lane service, original GTR2, or visual parity.

## Exact route and binding

Pinned autotest input, byte-for-byte:

```text
log
track=4Imol
veh=03064_NGT_PORSCHE_GT3.car
opponents=0
race
drive
```

It contains no `testday`, `testpriv`, `pittest`, `pitcall`, `pitdrive`, `pitexit`, `forcepit`, `hudtest`, AI takeover, or scripted `cmd=` word. `game/main.c:1711–1721` sets Grand Prix for `race` and then overrides it with Practice if `testday` is present; the latter was therefore omitted. `game/main.c:1767–1788` advances the loaded Race and invokes `race_start_drive()` for `drive`.

The pinned `Shovas.PLR` selects Basic Controls 1 and has no explicit Current Control File, so `game/controls.c:1134–1138` selects default `Controller.ini`. Its exact `Control - Pit Request="(0, 31)"` is the only control assigned to `(0,31)`; `docs/specs/spec_commandes.md` §1.5 maps DIK 31 to keyboard S. At runtime the log confirms `controls: profile Shovas: run/UserData/Shovas/Controller.ini read over Basic Controls 1` and all 135 commands read. The route has `opponents=0`; the Race log reports type 7, 0 AI.

## Runtime result

Build / launch pins:

- Launch HEAD: `160959f3731c2f158d56baa9c6ca4f08060c115f` (clean tree); build source: `1dfd558f7643cc553e0bdb45130fd3dd6f1bff9d`.
- Port executable SHA-256: `ce00ba9c765c37d1de77b360e977abe9396d8687b6b91dbad732e8aeb4731a98`; BUILD_INFO SHA-256: `735550459416f448d174b07c73099a718a3b685f1d62cdf0a702d687eb47cec8`.
- Menu SHA-256: `7824e7f9ad44e90505fafe81f5dd5eacd9426f0c3246a5f259066f64f0973e17`; root GTR2.exe, input, profile, controller, options, track, car and HDC pins are in the private `pins.txt`.
- Actual runtime renderer log: Vulkan 1.4, NVIDIA GeForce GTX 1060; driver readback 580.196.11.
- Exact prelaunch PREPARE manifest SHA-256: `3f170c27d60b2098546e6d05390e617e1b412dc407c3cca671f9d4b93c757e88`.

The loaded Race logged `session: Race begins (type 7, 0 AI)` and `green: Race at 10.35 s`. Before each pulse, the controller read back the focused numeric X11 window ID as the unique visible `rfpc.exe` window. The two pulses were each measured at 112 ms, and both keyup calls returned rc 0:

| Pulse | Input event time | Message / state log | Full capture time | PNG SHA-256 |
|---|---|---|---|---|
| Baseline, before S | 04:04:45.850493329 −0500 | no Request/Unrequested message yet | 04:04:45.850493329 −0500 | `573195356c0640eb93d282cff2a6d1841fbdfdaba86a097347bc3015ce120513` |
| Request S down/up | 04:04:45.917320970 / 04:04:46.073528340 −0500 | `pitobj: t=12.73 stop=1 ... ai=0 in_pits=0`; `msg: Pitstop Requested (t 12.73 s)` | 04:04:48.851687405 −0500 | `ea4f3fd9174b4da3365c6bb828f5835331467f0bb00b8d9cc70c32c4004532e2` |
| Cancel S down/up | 04:04:48.914567222 / 04:04:49.069297702 −0500 | `pitobj: t=15.67 stop=0 ... ai=0 in_pits=0`; `msg: Pitstop Unrequested (t 15.67 s)` | 04:04:51.850136422 −0500 | `f3e7e8ce6d1d0511df4697ce91839bc7a489dd49367ce3142a7be1d54ddd247f` |

The `pitobj` `stop` field is `stop_state()` (`game/race_pits.c:209–218, 375–411`), which maps `PIT_REQUESTED` to 1 and the no-request state to 0. `game/race_pits.c:1745–1758` reads the control edge and transitions NONE→REQUESTED→NONE, emitting the two messages; `game/race.c:1448–1449` maps these states to RaceHud pit states 1 and 0. `game/hud.c:2233–2239` draws PITBOARD at state 1 when its texture is available. The asset log says PITBOARD 256×512 was loaded. Despite these source/log facts, the captured images do not visibly prove the PITBOARD transition: state and input/message results are stronger than visual readback in this run.

All three captures are 1280×1024. Pairwise absolute pixel differences were only 1,578–2,354 pixels (0.12–0.18%); this does not identify PITBOARD or validate state from pixels. No `pittest` or AI-owned input occurred. There was no second launch.

## Profile mutation and cleanup

The private source profile used to seed this run was hash `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` and remained at that hash after the run. The copied before/after PLR hashes are respectively `350d40d967f7b26aad8748950deeba86d021f9247d40caa61301668337dc3235` and `122bf3223990109a84e99d5a98544619b36b7dcded30402062d60fb014fbd467`. The copied controller stayed byte-identical at SHA-256 `8d561d1f4210465550f32ee89f63406841ba4a96c117e96f5c7286905e04e013`.

The saved copied PLR has a noteworthy raw diff, preserved exactly in the two hash-pinned profile files in the private bundle. All three Allowed Vehicles keys had the same exact value before the run and the same exact truncated value after it:

```diff
-CURNT Allowed Vehicles="|FULL|2004|G2_2004|24H_2004|BMW|BMW_M3|SPA_2004|2003|NG3_2003|24H_2003|BMW_Z3|SPA_2003|CC002|G2_2003|VETTE|AM|CC003|VERTIGO|CC001|NG3_2004|BB|ELISE|MORGAN|MOSLER|GT3CUP|PORSCHE|996GT2|CC004|SEAT|VIPER_CC|GT_2003|VIPER_GT|Barcelona|MAGNY_2003|Enna|BRNO_2003|DONI_2003|Anderstorp|OSCHERS_2003|SIM_2003|Estoril|MONZA_2003|GT_2004|Imola|Dubai|Zhuhai|MONZA_2004|VALENCIA|MAGNY_2004|HOCKENHEIM|BRNO_2004|DONI_2004|OSCHERS_2004|F550|FERRARI|ITALIAN|CC005|F575|2ndCar|MURC|LISTER|MC12|993GT2|SALEEN|NG_2003|F360|NG_2004|350Z|996GT3-RS|996GT3RSR|SP2_2004|TVR|2009|NotAI"
CURNT Allowed Vehicles="|FULL|2004|G2_2004|24H_2004|BMW|BMW_M3|SPA_2004|2003|NG3_2003|24H_2003|BMW_Z3|SPA_2003|CC002|G2_2003|VETTE|AM|CC003|VERTIGO|CC001|NG3_2004|BB|ELISE|MORGAN|MOSLER|GT3CUP|PORSCHE|996GT2|CC004|SEAT|VIPER_CC|GT_2003|VIPER_GT|Barcelona|MAGNY_2003|Enna|BRNO_20"
```

The same replacement applies to `PRACT Allowed Vehicles` and `QUICK Allowed Vehicles`.

- `Allow HUD in cockpit="0"` remained unchanged.
- `HUD="1"` changed to `HUD="5"`; `HUD MFD="3"` was added.
- Each of `CURNT Allowed Vehicles`, `PRACT Allowed Vehicles`, and `QUICK Allowed Vehicles` shrank from 585 to 279 bytes (payload lengths 560→254). The post-run values end at `...|Enna|BRNO_20`, rather than the complete before-run list ending in `...|SP2_2004|TVR|2009|NotAI`.

This is a possible profile-data-loss issue; this run does not diagnose its cause. The unchanged seed/source PLR and full copied before/after profiles remain available for a separate offline comparison.

Cleanup reported rc 0 and empty `cleanup_issue`; the owned game group/window and Xvfb were stopped, runtime lock removed, and :77 closed. The private post-run manifest verified all 60 listed files; `RUN.SHA256SUMS` SHA-256 is `aa9d0bfad131c3eedb9dc4247616b9c7997787aba575a07e6223ae376663401d`. Raw input, logs, focus readbacks, screenshots, profile/controller copies, cleanup records and manifests are in `../open-gtr2-evidence/an2_player_pit_request_20261231.Wkobc4/`.

## Limits and next evidence

The port input path and requested/unrequested state transition are observed once under this test-only direct Race route. The required visible state-1 PITBOARD then state-0 baseline is not established because the copied profile disallows cockpit HUD. No service was requested long enough to progress toward lane entry, and neither original-GTR2 parity nor normal player journey is addressed. The copied-profile Allowed Vehicles shrink is an unresolved possible write defect and should be examined offline from retained before/after files before planning any further runtime.
