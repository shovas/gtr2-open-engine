# GTR2.exe reverse engineering — crash catalog & binary map

**Policy (user, 2026-12-16):** every debugging/RE/disassembly session on a binary is documented
here thoroughly and cumulatively — addresses, method, evidence — so knowledge compounds toward a
near-complete understanding of the executable. Add each new finding; never discard old ones.

**Method notes:** `objdump -d GTR2.exe > /tmp/open-gtr2/gtr2_disasm.txt` (850k lines, scratch —
not committed; regenerate on demand). ImageBase `0x400000`, `.text` VMA `0x401000` file-off
`0x400` → link-time addr = RVA + `0x400000`; at runtime subtract the load base from the minidump
(e.g. base `0xB40000` → runtime = link − `0x400000` + base). Minidumps: the reference toolkit's
stdlib-only `gtr2-ui/minidump.py` (drive `MiniDump(path).report()` directly — its CLI wrapper needs
`ctypes.windll`). `WINEDEBUG=+seh` catches faults live; `-trace=100` writes `UserData/Log/trace.txt`
(**last-success log, NOT the crash site** — always decode the dump for the actual fault).

## Crash catalog (all decoded from game minidumps)

| Offset (RVA) | Symptom | Root cause | Fix / status |
|---|---|---|---|
| `+0x19D46C` | Crash at start-up, "has crashed" dialog | `GetAt(VIDEOMODE)` out-of-range: `mov edx,[eax+8]` with `eax=0`; index 72 vs 54-entry list (mode list depends on `DWM8And16BitMitigation` compat layer — see reference `crash-and-compat-layer.md`) | **Solved:** `VIDEOMODE=0` (bounded index search); never mix indexes saved under different layer settings |
| `+0x207C8A` | Access violation reading `0x228` (`ecx=0x21C`), on Race Weekend **summary page** (entry or tab click); black texture boxes on same page | Wine's builtin d3dx9 lacks `HLSL_IR_LOOP` → shader/texture prep fails → near-NULL object walk (`cmp edx,[ecx+0xc]`) | **Solved:** native MS `d3dx9_41.dll`+`d3dx9_31.dll` (game-local, `DllOverrides=native` 32-bit view) from `directx_Jun2010_redist.exe`; Proton #3343 documents the identical fix. Verified: 0 d3dx fixmes, no black boxes, crash gone |
| `+0x148FB1` | ~9 s after **RACE press** at session start; caught (dump written, game continues on monitor); view never enters the car | Sound-session global `0x00B6A2EC` NULL; `mov eax,[ecx]` `mov edx,[eax+8]` `call edx` with `ecx=0`. Whole sound cluster `0xB6A2E4..0xB6A2F8` = 0 in dump; guard flag `0x94F6A0`=0 lets the deref run (writer `0x4F3190`) | **Solved 2026-12-16 (audio env):** mmdevapi selects `alsa`, `alsa_try_open devnode: default` failed `-112 Host is down` (system `99-pipewire-default.conf` routes default → PipeWire, not running for this user; `/dev/snd` is `root:audio`, ACL only for `matt`). Miles `AIL_*` (mss32.dll imports) couldn't init → sound root never created. **Fix: `~/.asoundrc` ALSA null default** (written 16:32) — `AIL_open_digital_driver` succeeds, **zero dumps since**. Five dumps decoded in total: 13:50:41 + 14:08:34 = `+0x207C8A` (d3dx era, fixed by native d3dx9), 15:16:54 + 15:37:49 + 15:42:44 = `+0x148FB1` (sound era, all pre-fix; the fifth's report `GTR2_1.1000-20261216-154244.report.txt` written 2026-12-16 evening) |

## Sound subsystem map (from `+0x148FB1` disassembly)

- **Globals (link-time):** `0xB6A2E4` sound root (writer: `0x54850D`, teardown `0x547FB4`); `0xB6A2E8`;
  `0xB6A2EC` session object (created by `0x547FC0` from root via `vtable[0x60]`, **no NULL check on
  result**); `0xB6A2F0`, `0xB6A2F4`, `0xB6A2F8`. Guard byte `0x94F6A0` (setter `0x4F3190`, clears
  `0x94F69C`); `0x94467C` dword = session type (3 in dump; code branches on 2/5/8).
- **Functions:** root factory `0x40C5F0` (lazy singleton → static `0x6FC038`, ctor `0x40C4C0`);
  root-init `0x548500` (teardown → factory → store; returns 0 ok/1 fail); session-create `0x547FC0`;
  teardown `0x547F40` (nulls all five globals, `vtable[0]` calls with arg 1); the faulting fn
  starts `0x548F40` (sound.cpp per adjacent log-line pushes 0x2D3/0x2DF = Sound::Setup/Restart);
  session setup fn `0x549660` (log line 0x2BC=700) called from `0x43334F`; it calls `0x548500`
  → `0x548750` → `0x5495C0` → `0x547FC0` → `0x548070`.
- **Miles (mss32.dll) imports confirm audio stack:** `AIL_open_digital_driver@16`,
  `AIL_set_DirectSound_HWND@8`, `AIL_waveOutClose@4`, `AIL_start_stream@4`, etc.

## PE facts

- 32-bit, ImageBase `0x400000`, Sections: `.text` `0x401000`/`0x269E61`, `.rdata` `0x66B000`,
  `.data` `0x6E0000`/`0x1C000`, `.rsrc` `0xF43000`, `.reloc` `0xF72000`.
- 14 imports: RPCRT4, dbghelp, WS2_32, DINPUT8, **d3dx9_41**, **mss32**, KERNEL32, USER32, GDI32,
  ADVAPI32, SHELL32, Net.dll, **d3d9**, binkw32.
- Version 1.1.0.0 (GTR2 1.1000); ~12.2 MB.

## Config.ini ShaderLevel parse/log path (AO5, 2026-12-27)

Read-only static trace of the owned `GTR2.exe` (PE32, ImageBase `0x400000`; section map above):

- `strings -a -t x` places `SHADERLEVEL=%d` at file offset `0x26C374`, mapping through `.rdata`
  (`VMA 0x66B000`, file offset `0x26A400`) to link address `0x66CF74`. `SHADERLEVEL` is at
  file offset `0x26C66C` / link address `0x66D26C`.
- The key address is pushed at `0x41D840` before a call to `0x622B80`; on a successful return,
  the parsed integer from `[esp+0x0C]` is stored at object offset `+0x10C` (`0x41D855–0x41D85F`).
  This is consistent with a config-key lookup and value store, though the object type and caller
  role are not yet named.
- The format string is used at `0x41C621–0x41C630`: the value from `[esi+0x10C]` is pushed as
  `%d`'s argument, then formatted with `SHADERLEVEL=%d`. Neighboring instructions in this routine
  format other configuration fields as `key=value` strings and pass them through a common
  string-building helper. This is more consistent with serializing configuration text than with
  a runtime log statement. The formatter is not evidence that `trace.txt` should contain this
  marker, nor does it prove that the value was logged in AO5 run 402 or that the shader/material
  path used the expected level.
- A second reference to the key at `0x5FA988` calls `0x5D9A20`; this separate path is not yet
  identified and should not be conflated with the parser above.

## Driving School timing verdict path (B8, 2026-12-27)

Read-only source trace of the owned GTR2 1.1000 reference decompilation (`/home/agentshare/gtr2.1`;
no code or decompiler output copied here) narrowed the original scoring question:

- `M_DrivingSchool_LoadGhostFile` at `0x2D160` reads `LineTimeTolerance` into object offset
  `+0x24` and `GhostRelativeTime` into `+0x1A8` (source lines 84–90).
- `M_DrivingSchool_StartLesson` at `0x2DEA0` resets result field `+0x403` to zero, loads the
  ghost replay with a start-time argument derived from `+0x1A8` (source lines 42 and 95–101), and
  initializes the lesson. This is evidence that the offset also participates in replay setup.
- `M_DrivingSchool_ProcessFrame` at `0x2E2A0` computes a line-time difference into `+0x1E8`.
  When `+0x1A8 == 0`, it adds tolerance `+0x24`; otherwise it subtracts `+0x1A8`. It clamps a
  negative adjusted value to zero (lines 106–121). On the completion path, the adjusted value is
  compared first to zero (result field `+0x403 = 2`), then to tolerance (result `3`), otherwise
  result `4` (lines 217–278). A separate early outcome writes `7` (line 140).

This is direct static evidence that the original uses different timing arithmetic for zero and
nonzero `GhostRelativeTime`, and that the three timing branches use distinct result codes. It does
**not** by itself identify the sign convention of the line-time difference, map result codes to
visible Gold/Pass/Fail labels or persisted grades, or establish boundary behavior after float and
replay sampling. The code therefore narrows but does not replace the planned original-runtime
matrix. In particular, do not infer the visible grade from `2/3/4` or change the port classifier
from this trace alone. Next correlate the source branch to visible/stored outcomes using the
original runtime after a materially different, evidence-backed navigation route is found.

**Consumer search limit:** a source-tree search for `mbr_0x403` found writes in StartLesson and
ProcessFrame but no additional named-field reads in the available C source. This does not exclude
unnamed or aliased accesses and did not map internal result codes to persisted lesson grades. The
main loop at `0x336F0` calls ProcessFrame without using its return value. The bounded search is
recorded in `evidence/an2/ds_b8_original_score_static_trace_20261227.md`.

**Correction:** the prior evidence note called this a parse/store/log path; the formatter's
neighboring config-field writes make that label unsupported. The static trace establishes a
parse/store path and a config-text formatting path. Cross-checking the existing RE spec adds the
device path: `docs/specs/spec_pc_video.md` §9.12 says `SHADERLEVEL` becomes a device flag at
`sub_48DEA0` (`1→4`, `2→8`, `3→0x10`, other values→none), and the capabilities are capped
accordingly. It also documents one exception: in windowed mode a display mode synthesized because
it is missing from the mode list does not call the flag setter.

Run 404 changed only `SHADERLEVEL` to 1 in the writable test copy; the established local config
uses `WINDOWEDMODE=1` and measured-good `VIDEOMODE=0` (`docs/GTR2_WINE_SETUP.md` §5c). Since index
0 is a valid enumerated mode in this environment, the documented synthesized-mode exception does
not fit the run's known setup. **Inference from the config and static device path:** the device
should have applied the level-1/DX7 cap in run 404. This is stronger than the earlier “configured
only” reading, but still is not a runtime readback. `docs/specs/spec_shaders.md` §1.3 maps the
effective DX7 capability to a material's level 0, unless its shader is unavailable and the
documented fallback applies. The owned Porsche glass GMT's level-0 name is `L0CMAPT0`. Thus run
404 is source-predicted to select `L0CMAPT0` for `WC_TEAM_WINDOWS_GL_A8`; direct runtime readback
is still absent. The port also draws this material at L0, so the black-band difference is not
explained by a level-index mismatch alone. Keep shader implementation, stage binding, and visual
parity open; the missing trace marker is not evidence against the device setting.

### Field-offset cross-reference attempt (2026-12-27)

A read-only `objdump -d` search for operands using displacement `0x10C` returned 498 matches across
the executable. Examples include `0x41D855` (the config parse store), `0x492E96`, `0x4A11D0`, and
`0x4D87BC`; the repeated displacement appears with different base registers and in unrelated
regions. This generic offset search did not identify the config object's type or a ShaderLevel
consumer. The adjacent RE spec's device path provides a better discriminator; the broad offset
search itself remains rejected. No direct runtime readback of the level was obtained.

## `STLITA` executable string lead (AO5, 2026-12-27)

`strings -a -t x` finds `PTLITA` at file offset `0x2A8FF0` and `STLITA` at `0x2A8FF8`; using the
PE section map above, the latter is link address `0x6A9BF8`. The only raw little-endian pointer
reference found for that address is at file offset `0x1E5A0C`, corresponding to code address
`0x5E660B`. There, the routine compares bytes beginning at `[edi+4]` against `STLITA` and then
against `PTLITA`; if either comparison succeeds, it sets bit `0x10000` at `[edi]` and writes 5 and
6 to offsets `+0xEC` and `+0xF0`. Direct call sites to the enclosing routine include `0x5E6BB5`,
`0x5EA24C`, and `0x5FF88E`.

A bounded caller/context read with `objdump -d -Mintel` refines the comparison without naming the
runtime type. At `0x5E64E0` the routine forms the compared-string address with `lea [edi+4]`, so it
reads inline bytes at object offset `+4` rather than loading a string pointer from that field. Its
surrounding path walks records using a `0x1E4` stride from a base reached through `[edi+0x104]`.
The three callers do not establish one common semantic type: `0x5E6BB5` passes `ESI`, `0x5EA24C`
passes a pointer loaded from `[esi+eax+4]`, and `0x5FF88E` passes a stack-local pointer. These
observations do not prove the record is a GMT material, scene instance, or animation controller.

**Limit:** the compared field, object type, callers' roles, and relationship to start-light
animation are unidentified. The neighboring names `PTLITA`/`STLITA` do not establish animation
semantics, timing, or material behavior. This is a bounded owned-binary lead for AO5, not a format
conclusion. No bytes or decompiled output were copied into the repository.

### Owned track asset association check (2026-12-27)

A read-only scan of 15,492 selected scene, animation, and GMT members from the owned GTR2
`GameData` archives found 51 plaintext token hits, with no decompression errors. `STLITA` occurs in
`STLITE*.GMT` members and `PTLITA` in `PTLIT*.GMT` members across the track archives. In Brno,
`STLITE.GMT` (7,720 bytes) parses as one mesh bound to one material named `STLITA`, with level
names `L0DIFFUSET0`, `L1DIFFUSET0`, and `L2DIFFUSET0`; its texture string is `stlit.tga`. Brno's
`PTLIT01.GMT` and `PTLIT02.GMT` each parse as one mesh bound to a `PTLITA` material with the same
three level names and `ptlit.tga`. By contrast, Brno's `OBJ_STARTLIGHTS.GMT` (65,348 bytes) has no
plaintext token and parses as one mesh/material named `OBJ_STARTLIGHTS`. The initial negative
result was scoped to this latter member, not the separate light GMTs.

The loose Brno scene file `Locations/Brno/3Brno.trk` provides the explicit instance-to-file link:
`Instance=STLITE` uses `MeshFile=STLITE.gmt`, and separate `PTLIT01` / `PTLIT02` instances use
their same-named GMTs (lines 3652–3680). A separate `OBJ_STARTLIGHTS` instance points to
`OBJ_STARTLIGHTS.gmt`. All four are under `VisGroups=(32)`; the meaning of that value is not
established here.

The exact token match now connects the executable comparison vocabulary to real owned material
names and scene instances, and separates these materials from the composite `OBJ_STARTLIGHTS` mesh.
The routine's inline `+4` comparison and varied caller contexts leave the runtime type and field
role open; no animation state/timing has been observed. Do not infer the start-light animation
format from material names alone; continue with observable runtime evidence. No game assets or
decompiled output were copied into the repository.

### Port-side signal routing check (2026-12-27)

Read-only source trace found a concrete candidate for an AO5 difference. `game/track_scn.c`
assigns each parsed scene instance's `q->light` from `signal_kind(top->name)`. The current
`game/track_ground.c:signal_kind()` recognizes `STARTLIGHT`/`STARTGLOW` as start signals and
`PITLIGHTOUT`/`PITGLOWOUT` as exit signals. Brno's scene instead names the relevant instances
`STLITE`, `OBJ_STARTLIGHTS`, `PTLIT01`, and `PTLIT02` (`3Brno.trk`, lines 3652–3680); none match
those four names. `track_build.c:adopt_prim()` routes state-controlled signal materials only when
`req->light` is nonzero. `track.c:apply_signals()` then selects their texture frame from the
race-state signal count.

This means Brno's four named instances do not enter that port-side state-controlled path under
their scene names. It is **not yet a visual defect finding**. The GTR2 2.10 material parser
does not populate the legacy animation-kind/sequence fields, so automatic-animation behavior
for these assets is not established by the legacy path. The next useful discriminator is a
runtime observation through red-countdown and green, after resolving the material-record
interpretation below. Do not map `STLITE`/`STLITA` into `signal_kind()` or change frame
semantics based on names alone.

**Initial legacy-reader walk (2026-12-27; retracted as GTR2 behavior evidence):** an in-memory
walk followed `game/gmt.c:read_materials()` and reported three stages plus animation-kind-6
sequences for STLITE/PTLIT. Source review found that this is not the active GTR2 2.10 path:
`parse_any()` detects the GTR2 signature and dispatches to `parse_gtr2_plain()` /
`gmt2_read_materials()`. Therefore the legacy table does not establish Brno GTR2 stage counts,
animation fields, or no-step behavior. Preserve the method correction and do not reuse that
table as a format or behavior conclusion; see
`evidence/an2/ao5_startlight_stage_readback_20261227.md`.

**Port runtime checks (tested 2026-12-27):** a bounded Brno race with `gmtsurvey` reported
`STLITA` and `PTLITA` as one-stage rows (per-stage type 7) and `OBJ_STARTLIGHTS` as one-stage
rows (per-stage type 1). `gmtsurvey` does not attach a row to its SCN instance or source GMT.
The separate `tracksurvey=Brno` diagnostic matched both 3Brno and 4Brno and confirmed that
`STLITE`, `OBJ_STARTLIGHTS`, `PTLIT01`, and `PTLIT02` are drawn in P/Q/W/R and load the expected
GMT members from Brno.gtr. This rules out missing scene assets. The runtime material census is generated through the
GTR2 2.10 parser; the earlier legacy-reader walk is not a valid comparator, and its
animation-kind field must not be conflated with the survey's per-stage `type`. No red/green
frame observation was made. Raw surveys and limits are in
`evidence/an2/ao5_startlight_stage_readback_20261227.md` and the sibling
`../open-gtr2-evidence/ao5_brno_*_20261227/` bundles.

## Keyboard control DIK codes — the `(0, N)` pairs are DECIMAL DirectInput codes (T6 — 2026-12-17)

`spec_commandes` (`sub_4A0310`'s defaults) records bindings like `Accelerate (0,30)` and
**`Brake (0,44)` — N is the DIK code in DECIMAL**: 30 = 0x1E = DIK_A, **44 = 0x2C = DIK_Z —
the brake key is Z, NOT X** (X is DIK 45 = 0x2D). The decimal/hex misreading cost T6's
original side a whole discarded batch: `orig_key x` reads `brk=0.000` in the shared map while
the harness's own engine-ensure `orig_key z` reads `brk=1.000` (the car coasts, never stops).
Empirical record: `evidence/am_brake/PROTOCOL.md` batches A/B; the existing engine-ensure in
`scripts/am_diff.sh` already used the right keys (`a` throttle, `z` brake, `t` ignition,
`s` starter). **Rule for future input injection into the original:** translate the PLR's
`(0, N)` decimal DIK — never guess the QWERTY letter from a hex reading of N.

## Crash-recovery machinery (strings, AO1 — 2026-12-16)

`strings -a GTR2.exe` (read-only) shows the original carries the same ISI recovery family the
port inherited: **`App_Checkbox_CrashRecovery`** + `Crash Recovery` (the options aid),
**`Control - Reset Car`** / `Reset Car` (the manual reset the port exposes as E — AL1 used it),
**`[TELEPORT]`**, **`Off Track`**, and `AllowSpinRecover`/`SpinRecovery` (the spin aid, also in
`DedicatedServer.ini`). The port's counterparts: `CrashRecovery` setting (`game/settings.c:360`,
default 3; bits read at `race.c:573`), `ai_reloc_note(..., "crash-track", ...)` (`ai.c:112`,
`race.c:624`), and the `reloc:` run lines. So a hole fall-through in the original should trigger
recovery machinery of the same family — whether its parameters/behavior match the port's
teleport-loop at (721.4, 83.4) is the open behavioral sub-question in
`knowledge/topics/gtr2-ground-hat.md` §AO1 (one original-side Donington session would answer it).

## Reference cross-links

- Reference toolkit's only documented offset: `+0x19D46C` (`docs/crash-and-compat-layer.md`) —
  our `+0x207C8A` and `+0x148FB1` were **new** findings not in their docs.
- Proton #3343: native `d3dx9_41`+`d3dx9_31` (no `HLSL_IR_LOOP` in Wine) — matches `+0x207C8A`.
- Decoded reports live in `evidence/al_refenv/GTR2_1.1000-*.report.txt` (per-run, ephemeral);
  the durable knowledge is this file.

## Timing-trigger pipeline & the retail Monza CollTarget counterexample (T9 — 2026-12-17)

The five named triggers (`XPITIN`, `XPITOUT`, `XFINISH`, `XSECTOR1`, `XSECTOR2`) are found by
name (`sub_48BD00` → `_stricmp`, kept out of the fixed list by address `sub_444640`, "whatever
their lines"), given to the search grid as type-7 entries, and tested with `sub_5DD5D0(instance,
1)` — the RE record is `docs/specs/spec_collisions_joueur.md` §25.3/§26/§27 (with the addresses).
Two spec statements were **over-generalized from CollTarget=True tracks** and one retail track is
a counterexample:

- §26: "In the SCN the five triggers carry `CollTarget=True`" — **false for retail
  `GameData/Locations/Monza/4Monza.trk`**: all five instances (lines 3337-3368) are
  `MeshFile=… CollTarget=False HATTarget=False` with `Response=VEHICLE,TIMING/SECTOR/PITSTOP`.
  Imola's five are `CollTarget=True` (4Imol.trk lines 3859-3888) — the track the §26/§27
  observations were made on. Monza's pack indexes the meshes (`XSECTOR1.GMT` etc. in
  `Monza.gtr`; JN variants exist for the junior layout).
- The TRK instance blocks carry **no `Pos=` line**: the trigger planes' world position is the
  GMT's own geometry. The AIW's grid `[GRID] Pos` (slot 0 ≈ 320.4,-363.4) sits at the AIW
  loop's end — **~80 m before the line** at Monza (the line lies past the AIW lap end 5782.6,
  as at Imola: line 4920.1 > lap 4912.5). A car placed there is past sector 2 in score terms;
  the lap scores only at line-after-sector-2 (the trigger order, port `ai_laps.c:74`), i.e.
  after a full lap — the original's HUD in `evidence/am_diff/original/run1.mp4` shows
  `LAP 01` and a continuous lap timer through 430 m past the first crossing (the run never
  completed a lap), consistent with this ordering; it does not by itself prove the original's
  timing fires at Monza (an original run completing a lap is the open follow-up).

Port consequence (fixed in `f1a8142` + `ecf23fe`, verified `m5_wet8`): two gates had to admit
the five — `scn_mesh_line`'s keep condition (a `Render=False CollTarget=False` mesh was dropped
entirely, so `trigger_close` found no request: `reqs_matched=0`) and `trigger_close`'s
`mesh_coll && resp` gate. With both fixed: trigger grid 0→52 triangles, `line at 1.3 /
sector 1 1924.8 / sector 2 3855.9` (cross-check: AIW sector keys − line offset), `trig_hit=3`,
laps count. Instrumentation kept: the `scan tested/br_skip/next_skip/trig_hit` counters ride the
`ai aiw:` note (`game/ai_laps.c` `lines_find`).

## PlayerFile::Restart crash with a real-class car (T17 bisect, 2026-12-17)

**Symptom:** the original's Race Weekend never starts the session when the profile's
`[DRIVER]` block names a real GT-class car (any of: the 03064 NGT Porsche, the 03070
Ferrari 360 — with either the car-file driver or the profile's own driver; CURNT Opponents
0 or 15; the session rows ticked as-is). The monitor sits with the static preview
(`-00:01.000`) forever; every run dies. With the profile's fallback **2003 SafetyCar**
(class `2009, NotAI`) the identical flow works (all passing T6/T7 runs).

**Crash:** `0xC0000005 ACCESS_VIOLATION at GTR2.exe+0x11D61F` (RVA — two dumps, load
bases 0xD00000/0x720000, identical bytes `8b 42 54 8b 00 85 c0 …` = `mov eax,[edx+0x54];
mov eax,[eax]` with **edx=0** → a NULL object's field at +0x54). Dumps:
`UserData/Log/Minidump/GTR2_1.1000-20261217-{181653,182702,183644}-*.dmp`; decoded with
`gtr2-agent-tools/scripts/gtr2_ui/minidump.py` (stdlib `MiniDump.report()`; the
`gtr2-crash-report.py` CLI needs Windows — use the module directly).

**Last successful calls** (`UserData/Log/trace.txt`, `-trace=100`): the session build runs
`season.cpp 964: No vehicles exist that satisfy filter passed to GenerateOpponents` (a
warning), `VehGraphics::Init(...SAFETYCAR.CAS)` — the session's vehicle set is the dummy
class's SafetyCar — then **the trace stops at `plrfile.cpp 3833: Entered
PlayerFile::Restart()`** — the same line as the known `[TRACK]`-triplet crash (T7's
protocol note), i.e. a second, independent trigger inside `PlayerFile::Restart`.

**Profile-state evidence:** `UserData/Shovas/Shovas.gal` (the setup gallery) has every
`AutoLoadEntry` pinned to `Classes="2009, NotAI"`; the profile carries
`24H_Hock.bch` (the GT3 series) + `SIM_OFFICIAL.bch`; the `[fix]` edits the `[DRIVER]`
pair (Vehicle File + Driver Name) but nothing updates the class/series/gallery state —
**the inconsistent profile (a GT car in the driver block vs the dummy-class state
everywhere) is what `PlayerFile::Restart` rejects.** A normal player never hits this
because the game's own CAR-tab selection updates all the state together (our CAR-tab nav
attempts — `evidence/telemetry/cartab_*` — flaked; no reusable flow yet).

**Bisect matrix (all with track=4Imol, the corner mode):**

| config | outcome |
|---|---|
| Porsche + car-file driver, CURNT=15 | crash (batches 1–5, identical monitor symptom) |
| Porsche + car-file driver, CURNT/FRACE=0 | crash (batch 6) |
| Ferrari 360 + its driver, CURNT=0 | crash (dump 18:27:02) |
| Porsche + driver=Shovas, CURNT=0 | crash (dump 18:36:44) |
| SafetyCar + Shovas (the `[fix]` reverted), CURNT=15 | works (all passing runs) |

Open: whether the crash is the gallery/class state, the series' opponent filter (the
`GenerateOpponents` warning precedes it), or a specific `plrfile.cpp:3833` check — the
next probe would be a profile whose driver block matches the dummy class while the car
stays a GT car (needs the game's own selection flow to build a consistent state).

**Consolidated with the selection facts in `knowledge/topics/gtr2-car-selection.md` (T21,
2026-12-18)** — the candidate-cause table there carries this question's status (OPEN).

## GTR2 glass shader name tokens (AO5, 2026-12-27)

**Method:** read-only Python byte search in the owned GTR2 1.1000 `GTR2.exe`; searched each
exact ASCII string and its UTF-16LE encoding, then searched the raw image for the string
address as a little-endian 32-bit absolute pointer. No disassembly or executable bytes were
copied into the repository. SHA-256 of the inspected file:
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`.

| Token | ASCII hits | UTF-16LE hits | Result |
|---|---:|---:|---|
| `L1CMAPADDALPHAREFLECTT0` | 1 at file offset `0x2AA350` | 0 | Token present in `.rdata` |
| `L2CMAPSPECMAPADDGRAYSCALEREFLECTT0` | 0 | 0 | Exact token not found |

The `.rdata` section starts at file offset `0x26A400`, VMA `0x66B000`. The section delta maps the
L1 string to link-time VA `0x6AAF50` and RVA `0x2AAF50` (ImageBase `0x400000`); the preceding
`P123` is at VA `0x6AAF48`. The earlier note's `0x6AA950`/`0x6AA94C` values were arithmetic errors
off by `0x600`. At file offset `0x2AA348`, `P123` precedes the L1 name in a contiguous sequence
of `P###` identifiers interleaved with L1 shader names (`P124` /
`L1CMAPLERPALPHAREFLECTT0`, `P123` / `L1CMAPADDALPHAREFLECTT0`, `P122` /
`L1CMAPT0XT1`, etc.).

Corrected raw-pointer search found references to the pair at file offsets `0x1F8398` and
`0x1F839D` (text VAs `0x5F8F98` and `0x5F8F9D`). At `0x5F8F97`, code loads the L1 string VA
into ESI and P123 VA into EAX, then calls `0x5F8590`. The helper calls `0x63D0C9` with EAX and
EDI; on a zero return, it copies the NUL-terminated string at ESI to the address in EDI and
returns true. This supports a P123-to-L1-name mapping routine. The three earlier alleged P123
refs (`0x1F2052`, `0x1F209E`, `0x1F2177`) actually load VA `0x6AA34C`, the unrelated diagnostic
`No pending query for %s`; they were a false lead from the same address arithmetic error.

**Boundary:** this establishes a code-level token/name mapping, not that the Porsche material
path calls it, which renderer path wins, or the shader's formula. The absent exact L2 name and
the documented §1.3 fallback rule do not prove the original active level. See the AO5 material
report for the port's runtime selection and comparison boundary. **Correction from an archive
review (2026-12-27):** absence of the exact L2 token in the executable's raw string table does
not mean the shader is unavailable; the owned root `gfx.gtr` contains the material's L2 GFX
definition and its PS20 shader asset. That archive establishes packaged shader behavior, but does
not identify the original run-300 active level or draw state. See
`evidence/an2/ao5_gfx_archive_shader_20261227.md`. No executable bytes or decompiled output were
copied.

The mapping routine has a caller at text VA `0x615EA0`: it obtains a string from an object field
at offset `+4` through `0x5E55E0` (argument `3`), copies it to a stack buffer, passes that buffer
to `0x5F8BE0`, and then compares the converted string against `L2USEVERTEXPIXEL` (VA `0x6AB254`).
Its branch handles record types `0x404` and `0x408` through a virtual handler. Other visible
calls to `0x5F8BE0` occur at `0x615F73` and `0x616014` after string extraction with argument `1`.
This identifies a shader-related graphics-record parser, but does not identify the specific
record as the Porsche material or prove the renderer's chosen level.

The method entry `0x615EA0` has one raw pointer reference at file offset `0x2AB2D0`, within
`.rdata` words that form a dense sequence of code addresses. This is consistent with a vtable
entry. A bounded search around the table found no nearby MSVC `.?AV`/`.?AU` type-name string;
the owning class remains unknown. Do not assign a material class from this table alone.

## PLR session start-time key string search (B2, 2026-12-27)

Read-only check of the owned GTR2 1.1000 executable (same SHA-256 recorded above,
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`): searched raw bytes for
the exact ASCII strings `RaceStartingTime`, `Practice1StartingTime`, `QualifyingStartingTime`,
`WarmupStartingTime`, and `StartingTime`. None occurs. The only exact `RaceStart`-related hits in
this bounded search were `RaceStart=%d` at file offset `0x27160C` and `RaceStart` at `0x271A40`.
The `.rdata` mapping is file offset `0x26A400` to VMA `0x66B000`, so these strings map to VAs
`0x67120C` and `0x671640`. Searching the image's bytes before `.rdata` for either little-endian
32-bit VA found no direct raw pointer reference.

This does **not** show the PLR option is unsupported: a generic section/key parser or indirect
registration can consume names without these exact literals. The two `RaceStart` strings have no
direct pointer reference in the searched text bytes, so their existence alone does not identify a
reader. The reader and its serialization remain unresolved by this binary search. The actionable
setting contract instead comes from the existing RE specification: `RaceStartingTime` is a
per-mode value, saved for `QUICK` and `MULTI`, and `GPRIX` copies `QUICK` before copying its
selected mode into `CURNT` (`docs/specs/spec_reglages.md` §§1, 13; `docs/specs/spec_seances.md`
§7.3). The attempts tried `FRACE RaceStartingTime`, an unprefixed key, and the spec-derived
`QUICK RaceStartingTime`; all three were removed by startup save. The installed profile's use of
`FRACE` for `Weather` and the spec's `GPRIX` mapping are still unreconciled, so no exact serialized
reader contract is claimed. No executable bytes or decompiled output were copied.

### Local PE inventory follow-up (2026-12-27)

Ran a read-only ASCII byte search over every `.exe` and `.dll` under the owned
`../isimotor/GTR2Steam` install for `RaceStartingTime`, `Practice1StartingTime`,
`QualifyingStartingTime`, and `WarmupStartingTime`. No file matched. The inventory
included `GTR2.exe`, `GTR2Dedicated.exe`, `GTR2Config.exe`, the reporter and
time-trial installer, plus the installed DLLs. This extends the negative result
beyond `GTR2.exe`; it does not cover UTF-16 strings, packed archives, computed
keys, or parser registrations, and does not prove the option is unsupported.
Do not use this absence to justify another direct PLR edit. The runtime
time-of-day readback or a traced generic key registration remains necessary.

A follow-up scanned the same 17 PE files for UTF-16LE and UTF-16BE encodings of
the four exact session start-time key names. No encoded match was found. This
closes the straightforward ASCII/UTF-16 literal search over installed PE files;
it still does not cover packed archives, computed names, generic registration,
or runtime-only transformations. A separate search of 703 installed `.plr`, `.ini`,
`.txt`, and `.cfg` files also found no exact key names; this rules out only those
straightforward on-disk text locations.

### Rejected `RaceStart` lead (2026-12-27)

A targeted search of the local reference RE tree found a `RaceStart` token parsed at routine
`0x00082C80`, in the `C_CommandLineParser` path alongside lobby/live-reporting and formation-skip
tokens. That context identifies it as a launch/session token path, not the per-mode PLR setting
reader described by the settings/session specs. The owned executable's raw `RaceStart` strings
also had no direct pointer reference in the earlier bounded search. Therefore this token does not
resolve the PLR serialization mismatch and is not a reason to try another PLR edit. Reference
source examined: `/home/agentshare/gtr2.1/src/race_career/0x00082c80_M_PointerReferenceCounter_class_EMotionFX__StandardMaterialLayer__LoadGameSettings.c`.

#### Owned executable string context (2026-12-27)

Read-only inspection of NUL-delimited printable strings around the two existing
`RaceStart` hits shows nearby `DedicatedServer.ini` and `SeasonRaces` text at
file offsets around `0x2715A0`, followed by `SkipFormation=%d`,
`RaceStart=%d` at `0x27160C`, and `SessionRaceLaps=%d`. The second string
sequence at `0x271A20` contains `DifficultyMode`, `SkipFormation`, `RaceStart`,
`LiveUpdatePeriod`, `LiveUpdates`, and lobby/reporting names. This local string
context is consistent with dedicated-server/session configuration and weakens
the idea that `RaceStart` is the missing player PLR time-of-day key. It is not
a proven xref or reader attribution; no PLR key contract follows from it.

## Main-window procedure and mouse-message boundary (B8, 2026-12-27)

**Question:** does the live GTR2 main window expose a known client-message route that is distinct
from the already-failed physical mouse-event path?

**Binary and method:** read-only examination of the owned GTR2 1.1000 `GTR2.exe`, SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`. `objdump -h` gives
`.text` VMA `0x401000`, file offset `0x400`; therefore file offset = link VA − `0x401000` + `0x400`.
The window-class registration path at link VA `0x6181B0` (file offset `0x2185B0`) builds a
`WNDCLASS` whose window-procedure pointer is `0x617B90` (file offset `0x217F90`) and calls the
imported `RegisterClassA`; it then calls `CreateWindowExA`. A held-open Wine runtime observation
found the `GTR2`-titled `CUBERealtime` window owned by `GTR2.exe` (Win32 PID 208, thread 212; HWND
`0x1005A`, client 1280×1024), associating this registered class with the target window. A follow-up `EnumChildWindows` observation on the same held-open top-level window returned no children.

**Observed procedure behavior:** the function at `0x617B90` compares its message argument with
`0x1A0A`. That one value returns zero; all other messages are passed with their original HWND,
message, WPARAM and LPARAM to imported `DefWindowProcA`. Thus this procedure has no visible custom
`WM_MOUSE*` branch. This is direct GTR2 binary evidence, unlike the RF1-derived PC input specs.

**Boundary and consequence:** the handler may rely on default window behavior or another polling
path; this disassembly alone does not establish how GTR2's menu obtains mouse-button transitions,
does not identify the semantics of private message `0x1A0A`, and does not prove that posting
`WM_LBUTTONDOWN`/`WM_LBUTTONUP` directly is equivalent to physical input. The GTR2 import table
contains `GetMessageA`, `DispatchMessageA`, `PeekMessageA`, and `GetKeyboardState`, but no imported
`GetAsyncKeyState`, `GetKeyState`, or `GetCursorPos`; this bounded import check does not rule out
indirect calls or internal polling. No input was sent. Do not attempt direct posting until the
mouse-state acquisition path is established. The next useful read-only discriminator is to trace
the actual GTR2 call path that updates the menu manager's mouse state from the window/message loop.

### Message-loop and DirectInput setup follow-up

The class-creation routine at `0x618130` calls `PeekMessageA` for the stored main-window HWND with
zero filters and `wRemoveMsg=0` (peek without removal). When a message is available, it calls
`GetMessageA` for that HWND, then `TranslateMessage` and `DispatchMessageA`; it does not inspect
the message contents in the examined block. The `CUBERealtime` procedure described above therefore
receives the dispatched message and forwards non-`0x1A0A` messages to `DefWindowProcA`.

The sole `DirectInput8Create` call-site found in the first bounded pass is at `0x469104`. Nearby
setup code reaches helper `0x461110`, which asks the DirectInput interface to enumerate device
type `0x13` (keyboard); another helper path `0x4617C0` enumerates type `0x14` (joystick). These
constants follow the DirectInput 8 device-type definitions. This shows keyboard/joystick setup in
the inspected paths, but does not establish mouse setup or the source of menu mouse transitions.
The imported API table has no direct `GetCursorPos`, `GetKeyState`, or `GetAsyncKeyState` entry.
Do not infer that DirectInput is or is not the menu mouse source from this partial setup trace.

**Remaining open:** map the input-manager frame-read call sites to their concrete source—queued
window message state, a DirectInput mouse device, or another mechanism—before deciding whether
direct messages can affect the menu. The evidence does not yet justify any new input event.

### Mouse-state source search (bounded, 2026-12-27)

The PE import table has one direct `GetKeyboardState` call site at link VA `0x460AA3`; this is a
keyboard-state read and does not establish mouse acquisition. `SetCursorPos` is imported and has
two call sites in the bounded disassembly, but neither is a cursor-position read. No
`GetCursorPos`, `GetKeyState`, or `GetAsyncKeyState` import was found. The identified DirectInput
initialization paths enumerate keyboard (`0x13`) and joystick (`0x14`) device types; no mouse
enumeration was found in those paths. This narrows the known routes but is not exhaustive proof
that GTR2 never obtains mouse state another way. The exact menu-frame update path remains open;
the custom window procedure alone is insufficient to authorize direct message injection.

**Consumer check:** the routine beginning at `0x460A70` initializes a keyboard layout, calls
`GetKeyboardState` at `0x460AA3`, then calls `MapVirtualKeyExA` and `ToAsciiEx` using its key-code
argument and keyboard layout. This establishes that this call site translates a key to a character;
it is not evidence of mouse-button polling or menu mouse-state collection.

### Additional imported-API census (2026-12-27)

A read-only `objdump -p` scan of the complete `GTR2.exe` import table, filtered for raw-input,
cursor, mouse, keyboard-state, DirectInput polling, and message-loop API names, returned only
`DirectInput8Create`, `GetMessageA`, `DispatchMessageA`, and `PeekMessageA` among the matched
names. In particular, no direct imports matched `GetRawInputData`, `RegisterRawInputDevices`,
`GetDeviceState`, `GetDeviceData`, `GetCursorPos`, `GetAsyncKeyState`, or `GetKeyState`. This is
new negative import evidence, not proof against dynamically resolved APIs, COM/vtable calls, or
internal polling. It did not identify a new input target or authorize another probe. The next
useful discriminator remains a call-path trace from the menu/input-manager frame read to its
actual source.

**Caller-context follow-up:** the initializer around `0x469104` calls `DirectInput8Create`, then
calls the previously identified keyboard setup helper at `0x461110` and the previously identified
joystick helper at `0x4617C0` for its three stored device objects. This caller view adds no separate
mouse-device setup and does not change the bounded conclusion above; internal or indirect acquisition
remains possible.

**Frame-read follow-up:** the three input-object updates at `0x462FD6`, `0x463611`, and `0x463C4D`
call the shared reader at `0x461950` on object fields `+0xD8C`, `+0x1190`, and `+0x1594`, matching
the three objects passed to the `0x4617C0` joystick initializer. At `0x461950`, the object stored
at `[this+0x80]` is invoked through vtable offset `+0x24` with a `0x50`-byte state buffer; this is
the DirectInput device `GetDeviceState` slot. Thus the traced frame polling is joystick-device
state. It does not prove that another internal mouse path is absent, and it does not identify a
menu mouse-state source. Do not treat this joystick read as authorization for a new menu probe.

### WineDbg GDB-proxy canary (2026-12-27)

With the existing rootless Wine 11.23 bundle and project prefix, `wine winedbg --gdb notepad.exe`
launched Wine's built-in Notepad, initialized a GNU GDB 17.2 remote target, stopped at
`ntdll.dll`'s `process_breakpoint()`, and detached after `quit` with exit status 0. This proves
proxy startup on a benign target, not attach to GTR2 or breakpoint accuracy for its menu path.
GDB reported missing shared-library symbols for 21 libraries and Wine logged a missing
`winemenubuilder.exe` launch (error 2); the handshake still succeeded. No game or menu input was
involved. The command, process/lifecycle observations, and exact limits are in the durable report
`../open-gtr2-evidence/b8_winedbg_canary_20261227/README.md`. Next: use verified module bases and
export/vtable addresses for a short GTR2 trace only if debugger control proves reliable; otherwise
record the exact unsupported boundary and continue with another genuinely runnable mission task.

### WineDbg GTR2 window-procedure mouse-message trace (2026-12-27)

The owned GTR2 1.1000 executable was launched under the existing Wine 11.23 prefix through the
WineDbg GDB proxy. `info files` reported a preferred `.text` start at `0x00401000` and a relocated
start at `0x00de1000`; subtracting the section RVA `0x1000` gave this run's image base `0x00de0000`.
The known registered procedure link VA `0x617B90` therefore mapped to runtime `0x00FF7B90`, where
GDB installed a breakpoint. This verifies this run's address translation and breakpoint placement.

An initial unfiltered stop at the procedure was reached through Wine `user32!call_window_proc`.
At function entry, the stack's first dword was the return address; the next dwords were HWND
`0x1006e`, message `0x24` (`WM_GETMINMAXINFO`), and `wParam=0`. That is a startup non-input message,
not a mouse event.

A second short run installed a conditional breakpoint at the same link-derived procedure for
message values `0x200`–`0x20d` (`WM_MOUSEMOVE` through `WM_MOUSEHWHEEL`). The launcher reached a
screen OCR-verified with `SINGLE PLAYER` and `RACE WEEKEND`. On that screen, one XTest pointer move
to the visually blank client point `(640,700)` and one left-button down/up pair were sent. GDB
recorded no conditional hit or message stack. The post-input screenshot still visibly shows the
same main menu; Tesseract retained `RACE WEEKEND` but omitted `SINGLE PLAYER` on that frame. Thus
this trial pins a negative boundary for this Wine/XTest route: it did not dispatch a mouse-range
message to the verified registered GTR2 procedure during the observed interval.

This does not prove that GTR2 has no other mouse-state producer or consumer. This trial did not
break on all USER32 exports, inspect a new DirectInput mouse object, or compare device-state buffers;
the earlier import census and joystick-only frame reader retain their bounded scope. The GDB
harness then attempted `kill` while remote execution was still running and timed out; it force-ended
the debugger. Follow-up found no GTR2 process and the runtime lock was clear. Do not repeat this
input sequence or infer a new activation target from it. Per the mission plan, stop B8 input
experiments until distinct evidence changes the route hypothesis. Full capture, screenshots, and
commands are in `../open-gtr2-evidence/b8_winedbg_canary_20261227/gtr2_wndproc_mouse_route_20261227.md`.

### Menu-manager mouse producer trace reassessment (2026-12-28)

For task AN2-DS-MOUSE-PRODUCER-TRACE, the prior static slices were re-read against the
owned GTR2 1.1000 executable (SHA-256 above). Targeted `objdump -d` review of
`0x00461000–0x00470000` and the recorded callers confirms the available chain is
limited to DirectInput initialization at `0x469104`, keyboard enumeration helper
`0x461110`, joystick enumeration helper `0x4617C0`, and frame reader `0x461950`.
The three traced state reads (`0x462FD6`, `0x463611`, `0x463C4D`) consume the
joystick objects, not a mouse object. The window-message side ends at the
`CUBERealtime` procedure `0x617B90`, whose only custom branch is message `0x1A0A`;
the dispatcher examined at `0x618130` does not inspect input messages.

This review does not identify the menu-manager field/callsite that consumes mouse
coordinates or button edges, so its producer cannot yet be followed backwards.
The static evidence therefore reaches a boundary rather than a producer: it
identifies joystick polling and default window dispatch but neither a DirectInput
mouse object nor an alternate UI-event producer. This is not proof that indirect,
dynamically resolved, or internal acquisition is absent. No input was sent and no
new activation route is established. A future discriminator must first identify a
concrete menu-manager mouse-state consumer and trace its producer; without that
callsite, no controlled probe is justified.

### Menu-state consumer trace boundary (2026-12-28)

For task AN2-DS-MENU-STATE-CONSUMER, targeted `objdump -d` reads of the owned
GTR2 1.1000 image at `0x004617C0–0x00461990`, `0x00462FC0–0x00463010`, and
`0x00618130–0x00618220` were compared with the earlier callsite notes. The
`0x4617C0` helper passes DirectInput device type `0x14` to its enumeration call
and then initializes a device object; caller `0x462FD6` passes the corresponding
object at `[owner+0xD8C]` into shared reader `0x461950`. The reader invokes the
device vtable at `+0x24` with a `0x50`-byte state buffer. The examined `0x618130`
window loop peeks/gets and dispatches messages but contains no mouse-state
consumer. These ranges therefore identify joystick polling and message dispatch,
not a menu manager field that reads cursor coordinates or button edges.

The trace boundary is the missing consumer: the known disassembly references do
not provide a concrete menu-manager object/field or caller from which a mouse
producer can be traced. This does not rule out a consumer outside the examined
ranges, nor indirect/dynamic mouse acquisition. No route or controlled probe is
justified. Next discriminator remains identification of a concrete menu-manager
mouse-state consumer, followed by a dataflow trace to its producer.

## Fuel-burn formula trace boundary (2026-12-28)

**Source fact (port):** `game/physics_files.c:837` reads engine-file
`FuelConsumption` into `c->fuel_use`; `game/physics_load.c:1638` composes the
player multiplier from the game setting and track multiplier. The direct player
per-step subtraction is in `game/physics_engine_life.c:426–428`, using fuel-use,
throttle-chain output, absolute engine angular speed, boost/ram factors, timestep
and the multiplier. That expression has no direct ambient or track-temperature
operand. `engine_heat_after` uses ambient for thermal behavior separately; this
does not, by itself, prove that temperature has no indirect effect on fuel use.

**Original binary observation (read-only, 2026-12-28):** for the locally owned
GTR2 executable with SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`, `strings`
located `FuelConsumption` at file offset `0x2a1bd0`. `objdump -h` established the
PE32 section map; radare2 `aaa`/`axt` found a direct reference from
`fcn.005957c0` at `0x005958c6` to string VA `0x006a27d0`. Surrounding read-only
disassembly prepares a destination at `ESI+0x740` (`0x005958bf`), pushes the key,
and calls parser helper `0x00622ea0` (`0x005958d2`). The adjacent `FuelEstimate`
load targets `ESI+0x748`. A derived-data path at `0x00598557–0x0059856b` multiplies
those fields, but it is not identified as the per-step player fuel update. Candidate
uses/copies also occur at `0x00456d07` and `0x0058cfd9`; neither was enough to
establish the runtime tank decrement. The nearby embedded source marker is
`..\Source\vehload.cpp`.

**Interpretation and limit:** the original binary's engine-file parameter load is
now connected by a candidate field-layout path to a derived coefficient consumed
by a later tank-update sequence. The concrete pointer provenance between the
loader object and the setup routine's stack-local input remains unproven, as do
the semantics/temperature provenance of the other decrement operands. The
observed update arithmetic has no direct ambient/track-temperature operand, but
that does not prove indirect independence. No parity claim follows. Exact method,
addresses and the remaining pointer boundary: `evidence/am3/fuel_burn_runtime_trace_20261228.md`.

### AM3 fuel runtime field trace (2026-12-28)

For the same GTR2 1.1000 PE32 image and hash recorded in the formula-trace
section, bounded read-only `objdump` slices plus a two-pivot radare2 call-context
review found a candidate chain: loader field `ESI+0x740`; `fcn.0058c0b0` reads a
second-argument object at the same offset and derives `this+0x4328`; a sequence
beginning at `0x00588590` subtracts the product of `this+0x433c`, `this+0x4328`,
`this+0x3f04`, and the stack value at entry `ESP+0x4` from `this+0x431c`, writing the result
back at `0x005885cc`. The setup's static multiplier operands are at
`0x00953388`, `0x009525a0`, and `0x00b6ad80`. `FuelEstimate`'s adjacent field is
separately copied to `+0x432c` and is not substituted for the consumed `+0x4328`
coefficient.

This is a field-level static bridge, not a debugger readback: the loader's object
pointer and the setup routine's stack-local second-argument pointer were not
proven identical in this bounded pass. Do not assign meanings to `+0x433c`, `+0x3f04`, or the entry `ESP+0x4`
value from offset proximity alone. No direct temperature operand appears in the
arithmetic shown, but those intermediate inputs may have upstream dependencies.
After the start-time trial, the next discriminator is a read-only trace of the
original session-weather/ambient source; do not repeat a fuel comparison until
its input reproducibility is understood. Full boundary and reproduction
commands: `evidence/am3/fuel_burn_runtime_trace_20261228.md`.


### AM3 session-weather input boundary (updated 2026-12-29)

Runs 453 and 454 used the same saved Race start hour (15) on Imola/SafetyCar,
with `FRACE Weather=0` in recorded result metadata. Live ambient/track readings
were 10.4/17.1 °C and 19.4/28.4 °C respectively, although both monitor states
were Dry/sun. This is tested evidence of 9.0 °C same-time ambient variation,
not evidence for its source or randomness. The 03:00 run 452 read 16.0/25.0–25.1
°C; its valid fuel interval and run454's interval therefore differ by only
3.4 °C ambient, below the registered 5 °C comparison gate. Run453 was incomplete
and contributes no fuel interval. Preserve the effective-weather source as
unresolved until a bounded trace establishes the original session input path.
The local weather specs are rFactor 1.255 references; community wiki statements
about GTR2 weather.txt regeneration are hypotheses only. Detailed run evidence:
`evidence/am3/fuel_burn_start_time_ui_20261228.md`.

Read-only follow-up against the owned PE (SHA-256 unchanged from the AM3 fuel
traces) used `strings`, `objdump -d` slices and a radare2 xref lookup. `Game::Init`
at VA `0x004333d0` calls `0x005a5990` at `0x0043348b`. This callee compares
global `0x00950b98` to zero; the zero branch calls `0x005a52d0`, pushes the
`%s%sweather.txt` template at `0x006a5168` (file offset `0x002a4568`) with two
global path values, formats the path, then calls `0x005a22a0`. In the same PE,
`Game::Restart` at `0x00433570` calls `0x005a7a30` at `0x004335e2` when its
restart flag is zero. The callee checks the same selector and, on zero, formats
`%sweather.txt` at `0x006a5188` and calls `0x005a21f0`. These are direct
instruction/call/path-template observations. The labels
`M_Weather_ReadWeatherFile`, `M_Weather_GenerateWeatherData`,
`M_Weather_WriteWeatherFile`, `M_Weather_InitSessionWeather`, and
`M_Weather_LoadWeatherConfig` are from the local Ghidra-derived reference
`../agentshare/gtr2.1/src/` and were checked against those binary addresses; no
decompiled code was copied. The loader's analysis record looks up a `Weather`
block and parses `AmbientTemp`/`TrackTemp` values and series.

This supports a generated-then-file-backed sequence for the **internal
selector value zero** only. It does not map selector `0x00950b98` to the
recorded PLR/result value `FRACE Weather=0`, resolve the dynamic path prefixes,
identify file bytes consumed by runs 217/435/453/454, or show whether generation
has random inputs. Run 217's temperature shift is observed, but its bundle has
no weather seed or file-read evidence; the previous “seeded file was read”
attribution is superseded. Run 435 directly records input and after-load files,
with the latter rewritten dry and dry-like telemetry/monitor; that cannot
distinguish no read from read then replace/override. Imola's writable-copy
`4Imol.gdb` hash is
`49e3e70df317d7c5dc264774f9f40572219cfc33c3993e59f20fbd7e6ab091f8`; it
contains `RaceStart=11:30`, `RaceDate=August 30`, `Average rain=0.1`, and no
`Average Day Temp`. The current weather file is post-run state, not per-run
input. Exact method, run-evidence table and next one-session read/write
discriminator: `evidence/am3/fuel_weather_source_reproducibility_20261229.md`.

### AM3 saved-weather selector link boundary (2026-12-29)

A three-pivot, read-only trace of the same owned GTR2 1.1000 PE confirmed the
weather options control's live-value pointer: `0x0049c18a–0x0049c1a0`
computes `0x00950b98 + 36 * *(uint32_t *)0x00952894` and stores it at UI
object offset `+0x364`; `0x0049c220–0x0049c250` reads through it, while
`0x0048f5f6–0x0048f630` can write selector value zero through it. The UI
strings at `0x00672e08`, `0x00672e40`, `0x00679770`, and `0x00679768`
label indices 0–3 **Changeable, Dry, Raining, Monsoon**. Profile registration
at `0x005147c8–0x00514808` constructs a 0–3 `Weather` descriptor for each
mode with `0x24` stride; prefix helper `0x00509900` selects `FRACE ` VA
`0x006940e8` for mode index 3. The generation and session-load branches
read selector root `0x00950b98` at `0x005a599e` and `0x005a7aaa`.

This confirms the UI index semantics and the exact registered `FRACE Weather`
name, but not the PLR descriptor's assignment into the selector/current-game
slot. The bounded direct-xref list has reads and address-taking but no direct
constant-address write; indirect copying is possible. Equal descriptor and
selector strides are insufficient to equate storage. The original's saved
`FRACE Weather=0` accompanied generated-file/read behavior and file-matching
temperatures in the later Qualify2 trace. A subsequent one-byte saved-FRACE
contrast kept QUICK=1 and CURNT=0 at input, then observed CURNT=1, no target
weather-file event, and Dry 20/20 °C in Qualify2. Together with the FRACE0
baseline, this strongly supports a behavioral FRACE 0/1 mapping, while the
descriptor-to-live-selector copy instruction remains unidentified. The port's
former QUICK/Sunny choice for GTR2 Grand Prix was therefore corrected in
`game/settings.c` and `game/race_weather.c`; paired port Practice1 controls
now demonstrate generated-file/readback versus fixed dry. Original and port
temperature distributions have not been matched. Do not reopen the bounded
PE pivot without a new independent assignment-chain lead. Exact PE slices
and original contrast: `evidence/am3/weather_selector_link_20261229.md`,
`evidence/am3/weather_mode_contrast_20261229.md`; port result:
`evidence/ao4/gtr2_weather_mode_binding_20261229.md`.

### GTR2 stock Rainfall slider boundary (2026-12-29)

Follow-up bounded owned-PE trace: vtable `0x0067891c` slot `+0x5c` points to
`0x004a3420`, which reads active mode index `0x00952894` and mode-strided
weather field `0x00950b98 + 36*mode` at `0x004a3437–0x004a343f`. It writes
slider object `+0x130` to 0 for weather mode value 1 at `0x004a344b`, or 11
for value 0 at `0x004a345b`. Other values use f32 `0x00950dd8` through
`0x004a3467–0x004a3478`. Vtable `+0xb0` points to `0x004a3480`, whose
`0x004a3499–0x004a34e6` branches display 0 as NONE (string data
`0x0066dbec`) and 11 as CHANGEABLE (`0x0067b274`). `llvm-objdump` against
the owned PE independently confirmed these instructions. This proves the
active weather mode → slider display direction. Three targeted caller/write
pivots did not establish the reverse drag → setting/PLR transfer; the first
unresolved edge is the generic slider input/commit callback consuming object
`+0x130`. Controlled original screenshots showed the predicted endpoints, but
PLR copies were byte-identical after drag and BACK. See
`evidence/ao4/original_rainfall_slider_20261229.md` and
`evidence/ao4/original_wetness_setter_trace_20261229.md`. Do not infer a
persisted weather selection from visual movement alone.

A second three-edge input trace followed wetness vtable `+0xbc` to
`0x00497160` (returns widget `+0x130`) and wetness vtable `+0xa0` to generic
input method `0x004d32e0`. That method calls `+0xbc` at `0x004d32e6–0x004d32f1`,
holds the value pointer in EDI, computes the pointer fraction across
`+0x124/+0x128` at `0x004d331f–0x004d3363`, rounds on the integer path, and
writes only `[edi]` at `0x004d3370`; independent `llvm-objdump` confirmed the
call/store. A candidate `+0xa0` caller at `0x004df020` is **not** established
as this slider's dispatch because its argument/return convention does not
match `0x004d32e0`'s plain return. The separate generic `+0x9c` visual
refresh calls this widget's `+0xb0` method. A later watch run established that this method also calls weather setters; the earlier formatter-only inference was incomplete. Thus the mouse-event caller
and any later Continue commit are unresolved, and no direct weather-global or
PLR store appears in the bounded handler. See
`evidence/ao4/original_wetness_input_commit_20261229.md`; a separately
budgeted WineDbg breakpoint on relocated `0x004d32e0` and write watches on
the active weather fields is the next discriminator.

A later WineDbg retry reached the actual drag dispatch: with image base
`0x00bb0000`, breakpoint runtime `0x00c832e0` hit during the first held-drag
step on a receiver with relocated wetness vtable `0x00e2891c` and widget
`+0x130=0`. Stack return `0x00c8497a` maps to PE `0x004d497a`, immediately
after `0x004d4975 call 0x004d2610`; independent PE disassembly shows
`0x004d2663–0x004d266e` tail-dispatching through virtual `+0xa0`. This closes
the earlier mouse-event caller edge for that drag. At the stop active mode
index 3 selected field `0x01100c04=1` and Rain Amount `0x01100dd8=0`.
Both GDB hardware watches installed, but a case-sensitive harness check
stopped before resuming, so there is no watched-write or PLR-save result.
See `evidence/ao4/original_wetness_watch_retry_20261229.md`. That attempt stopped before resuming, but a final controlled run below resolved the field-write and save boundary.

**Final watched drag and Continue (2026-12-29):** with image base
`0x002c0000`, the wetness handler hit at runtime `0x003932e0`. Hardware
watches on active mode-3 selector `0x00810c04` and Rain Amount `0x00810dd8`
observed selector `1→2→0` and Rain Amount
`0→0.2→0.3→0.5→0.6→0.8→0.9→1.0` during one left-to-right held drag.
The mode write PC `0x003dc962` maps to PE `0x0051c962`, immediately after
`0x0051c960 mov [eax],edx`; the rain write PC `0x002ca79a` maps to PE
`0x0040a79a`, after `0x0040a797 fstp [ecx+0x14]`. Independent owned-PE
disassembly confirmed both stores and `0x004a3499–0x004a3587`: widget
value 0 branches to mode setter 1/NONE, values 1..10 call mode setter 2
and rain setter with value/10, and value 11 branches to mode setter
0/CHANGEABLE. **Correction:** `0x004a3480` is not merely a display formatter;
its branches perform these setting writes. At 11 it does not itself call the
rain setter, so the final Rain Amount 1.0 came from traversing value 10.
The PLR stayed byte-identical immediately after drag; after one Continue to
the Qualify2 monitor, `FRACE Weather` changed 1→0 and `Rain Amount`
0.00000→1.00000, alongside `CURNT Weather` 0→1 and `Run Qualify2` 0→1.
`QUICK Weather` remained 1. This establishes a delayed Continue save for
the stock Grand Prix path, not original generator/physics parity. Exact
raw transcript/screenshots/profile diff and restoration are in
`evidence/ao4/original_wetness_watch_final_20261229.md` and its external
SHA-256 bundle. The port now implements this Grand Prix binding; held-menu
checks verified the middle and CHANGEABLE saved pairs. Generic-tab
cancellation after reentry and rain-intensity physics remain unverified; see
`evidence/ao4/gtr2_stock_rainfall_binding_20261229.md`.

The owned GTR2 1.1000 PE32 image above (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`)
corroborates a distinct `APP_SLIDER_WETNESS` object: at VA `0x00497130`
the constructor loads the f32 11.0 constant at `0x0066df70` (bytes
`00 00 30 41`) and passes 0 and 11 to base constructor `0x0048da50`;
base routine `0x004dd100` stores the endpoints at object offsets `+0x124`
and `+0x128`. Its value-pointer method at `0x00497160` returns object
`+0x130`, registered at vtable `0x0067891c` slot `+0xbc`. These are not
the prior `Options_WeatherConditionsSpinBox` pointer to
`0x00950b98+36*gameMode`. Separately, `0x00514808–0x0051482e` registers
unprefixed `Rain Amount` at object `+0x1314`, default 0.5 and range 0..1,
with string VA `0x0069a604`. These PE bytes/addresses corroborate object
construction and descriptor registration; the original slider-to-`Rain Amount`
or slider-to-`FRACE Weather` transfer is **unresolved**. Do not equate its
0–11 object range to a PLR value without a controlled UI readback.

Stock `../isimotor/GTR2Steam/UIData/gtr2ui.mnu` puts `APP_SLIDER_WETNESS`
labelled RAINFALL on `SUMMARY_GRANDPRIX` at line 14870, also on
`SUMMARY_ENDURANCE`, `SUMMARY_GHOST` and `TRACKINFO_MPCLIENT`; its sole
`APP_SPINBOX_RACECOND_WEATHER` is on `SUMMARY_MPCLIENT` at line 47196.
The port's generic slider path stores `APP_SLIDER_WETNESS` only as a port
option and its weather runtime never reads that key. The tested FRACE0/1
port session split therefore verifies saved-value selection, not the stock
player control. Next discriminator: one original Race Weekend summary
Rainfall-slider movement with visible thumb and byte-exact PLR before/after,
then exact input restoration. No new game run was part of this static review.

### GTR2 Rain Amount mode-2 runtime boundary (2026-12-29)

Read-only `llvm-objdump`/`objdump` inspection of the same owned PE32 image
(SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`)
followed three targeted pivots from the watched f32 Rain Amount field
`0x00950dd8`. Direct `.text` references are at `0x00411066`,
`0x004a3469` (UI), `0x0057d0a1`, `0x0059f1e8`, `0x005a7032`, and
`0x005a7b16`. The first, third, fourth, and fifth are bounded selector/amount
checks, not identified surface-weather consumers.

At `0x005a7ae8–0x005a7b30`, selector `0x00950b98=2` normally reads
`0x00950dd8` and computes approximately `0.7 + 0.3*Rain Amount` from
double operands `0x0066cb48` and `0x0066cad8`, storing a f32 temporary.
The branch diverts to an approximately 0.85 constant at `0x00677544` when
`0x00952894` is 4 or 8; the global's meaning is unresolved. On a successful
allocation path, `0x005a7b68–0x005a7b85` stores this temporary in a node at
`+8` and calls `0x005a0e20` with it. That converter's upper branch
`0x005a0e91–0x005a0ea3` yields first component 1 and second component
`(conditions-0.7)/0.3`; `0x005a6f51–0x005a6f58` later calls it on node
`+8` too. Independent bounded disassembly confirmed the allocation branch's
instruction alignment. The zero-allocation branch looks crash-prone, but its
reachability was not studied and no runtime crash is inferred.

**Boundary:** the node's ownership, Race Weekend path entry and eventual
surface-wetness/rainfall effect are unknown. The formula is a condition-input
candidate, not a physical parity contract for the port. A controlled
original selector-2 Rain Amount 0.2/0.8 session pair with downstream
conditions/wetness readback is the next discriminator. Method, raw-bundle
hash, exact branch and stop conditions: `evidence/ao4/rain_amount_runtime_trace_20261229.md`.

### GTR2 amount-dependent condition curve boundary (2026-12-29)

A separate three-pivot read-only continuation of the same PE followed the
successful selector-2 node path. `0x005a7b79–0x005a7b96` passes node `+8` to
converter `0x005a0e20`, then copies converted object `+0x28` to `+0x2c/+0x30`.
At `0x005a7bcb`, it calls `0x005a6f30`; that loop reconverts node `+8` and
repeatedly invokes `0x005a1870`. This routine selects/interpolates node `+8`
by time at `0x005a1871–0x005a18d6`, calls the converter at `0x005a18e2`,
stores a derived scalar at object `+0x34` at `0x005a18ea`, and updates
`+0x2c/+0x30` from the converted target through `0x005a1a12`. The subsequent
`0x005a0c00` call derives a same-object table at `+0x70..+0xac`, using getters
at `0x005a0be0/0x005a0bf0` for `+0x2c/+0x30`. Exact timing, units and
downstream consumers are unknown. This is an amount-dependent time-stepped
object/curve path, conditional on selector 2 and the earlier non-4/8 branch;
it does not prove surface wetness, visible rain or tyre-grip effects.

The first unresolved edge is from object `+0x2c/+0x30` or `+0x70..+0xac` to
a physical/output consumer, and Grand Prix path identity at restart also
requires runtime confirmation. A controlled original Rain Amount 0.2/0.8
pair could inspect selector, mode index and weather-object values at relocated
PE `0x005a18e7`, then correlate independent surface readback. No game run or
port code change occurred. See `evidence/ao4/rain_amount_consumer_trace_20261229.md`
and its SHA-256 external raw bundle.

A separate offline shared-map/retained-run audit found no validated numeric
original rain or track-wetness channel. All four `surf_*` CSV columns stayed
zero throughout retained original Wet controls 419/421 and dry controls
420/422; `gripFract` is contact sliding, not a direct wetness scalar. The
internal curve breakpoint cannot establish physical parity without a
downstream producer or controlled response. See
`evidence/ao4/rain_numeric_readback_audit_20261229.md`.

### AN2 replay file-block read boundary (2026-12-29)

For the same owned GTR2 1.1000 PE32 image (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`),
radare2 `aaa; axt` located the playback loading message at `0x0052f186`
within `0x0052f140`; the message is at VA `0x0069ba54`, file offset
`0x0029ae54`. Bounded `objdump -d -M intel` inspection found generic file
open call `0x00623db0` at `0x0052f1c8` and call `0x0052f130` at
`0x0052f2df`. That path gave no replay-specific frame offset or seek distance.

A second pivot used the local replay analysis index to locate
`M_ReplayLoader_ReadFileBlocks` at VA `0x00529880`. Direct disassembly
corroborated two length-prefixed strings (`0x00529901–0x0052993d`), scalar
reads (`0x00529951–0x0052998b`), a counted object loop calling
`0x005268e0` (`0x005299c0`), a byte and possible strings
(`0x005299ee–0x00529a1d`), three four-byte reads
(`0x00529a4f–0x00529a6f`), then a call to `0x00526b40`
(`0x00529a80`). The local analysis labels the last callee as a stream-block
operation; its size/skip contract was not checked. This read order is
consistent with the three owned file headers and suggests a next-block
entry at car-entry end `E+13` when the post-entry byte is zero. It does not
prove the first frame/index boundary or that this helper is normal playback's
path. The two-pivot budget ended here. Exact method and file cross-check:
`evidence/an2/gtr2_vcr_loader_boundary_20261229.md`.

### AN2 replay stream-block width and caller edge (2026-12-29)

For the same owned PE, bounded `objdump` inspection of
`0x00526b40–0x00526c49` found virtual stream calls for widths 64, 8, 64,
64, then nine four-byte fields and three final four-byte fields: **248
logical bytes** total. The stream constructor at `0x00623620` sets vtable
`0x006ae434`, whose `+0x1c` slot points to read dispatcher `0x006237d0`.
No variable skip appears in `0x00526b40`; compressed-file positioning and
short-read handling remain outside this slice.

Radare2 `aaa; axt @ 0x529880` identified direct call from `0x0052fcf8` in
`0x0052fc40`. Disassembly of that caller shows a constructed `__new.tmp`
path (string VA `0x0069b90c`) passed to `0x00529880`, then conditional call
`0x0052f750`. This establishes the helper's fixed read width in that path,
not normal direct `.Vcr` playback. Combining it conditionally with the
three-file header map yields candidate block end `E+261`, 840 for Imola and
1352 for Monza HOT LAP, with substantial bytes remaining in each file.
Neither point is verified as a frame or index start. The next read/seek and
normal-playback caller are the remaining discriminators. Exact commands,
limits and cross-check: `evidence/an2/gtr2_vcr_block_contract_20261229.md`.

### AN2 post-block negative result (2026-12-29)

Bounded disassembly of original `0x00529880` after its call to
`0x00526b40` at `0x00529a80` shows close/destruction through
`0x00623bf0` at `0x00529a94` and return at `0x00529a99`; there is no
following read/seek within this helper. A read-only two-file candidate
scan at car-entry end `E+261 ±16` found at most 3 RF1-shaped frames in
Imola and 2 in Monza HOT LAP, with none sustained past 20. This does not
locate the GTR2 frame or index start. The next useful binary trace would
have to establish the **normal direct playback** loader chain and an
independent read/seek contract; repeating blind offset scans is ruled out.
Exact method and limits: `evidence/an2/gtr2_vcr_post_block_20261229.md`.

### AN2 normal playback Vcr branch boundary (2026-12-30)

In owned GTR2 1.1000 PE32 (SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`),
a targeted `r2` caller lookup and bounded PE disassembly found the
`Game::Init` call to `0x0052f140` at `0x0043341e`. Its mode-2 branch logs
“Loading VCR File for playback,” opens a pointer from `[manager+8]+0x2c24b4`
at `0x0052f1c8`, obtains a second path via `0x00529210`, and opens a second
stream at `0x0052f269`. The `0x0052f27d–0x0052f2c1` loop copies returned
chunks of at most `0x400` bytes into that stream; `0x0052f2df` passes its
path to `0x0052f130`/`0x0052eef0`. The first path's UI-selected origin and
stream-layer decompression semantics are unproved.

The zero-argument branch from `0x0052eef0` can reach reader `0x0052be30`
at `0x0052f0d7` after a virtual stream call; the other branch makes an
unresolved virtual `+8` call at `0x0052efdd–0x0052efe0`. The reader calls
`0x00527000` and can return before any visible string read. If it passes,
virtual slot `+0x1c` reads two four-byte lengths and strings at
`0x0052be77–0x0052be98` and `0x0052bf2e–0x0052bf4f`. Assuming the gate
leaves the cursor at decompressed offset 53, these align with `.TRK`/`.AIW`
strings in both owned Imola and Monza HOT LAP files. That is a conditional
file cross-check, not a first-frame or selected-stream proof. Stop at the
path-assignment and early gate/position edges; do not reuse the negative
`__new.tmp`/RF1-shape offset scans as a reader map. Exact bounded methods,
raw disassembly destination and limits: `evidence/an2/gtr2_vcr_normal_playback_chain_20261230.md`.

### AN2 selected replay path and gate (2026-12-30)

The original replay-button success path at `0x004a5300–0x004a53e3`
obtains a nonempty last-list-element string through `0x004d4b00`, formats/probes a `.Vcr` path,
then passes that same path buffer to `0x005273d0` at `0x004a53ad` and sets
manager `0x00b697cc` mode to `2`. The setter loads `[manager+8]`, adds
`0x2c24b4`, and tail-jumps to `0x006259d0`, which copies the path into an
allocated string field. The mode-2 load routine reads this same field at
`0x0052f198–0x0052f1a1`. This is an exact PE-backed button-success-path
assignment. The local `0x004d4b00` decompilation calls a last-list-element
helper; whether this is the player-selected row is unresolved. Live
selection of either owned file was not observed.

Reader gate `0x00527000` first calls stream virtual slot `+0x2c`, then
reads four-byte magic and version fields through slot `+0x1c`. For its
non-mode-1 branch it accepts `IRSR` and one of f32 `1.02`, `1.03`, `1.04`,
`1.05`; failure returns zero and causes `0x0052be30` to return before its
first string. The identified stream vtable `0x006ae434` maps `+0x2c` to
`0x00623a40`, which reconciles a stored desired cursor `[stream+0x54]`
with its backend or an in-memory cursor. The desired cursor value, its
effective position after the call, and the opening stream's logical layout
were not observed. Thus the owned-file `IRSR` at decompressed offset `45`,
f32 `1.05` at `49`, and two strings from `53` remain a conditional
alignment, not a proved seek or first-frame boundary. A narrowly observed
logical cursor before/after the `+0x2c` call on the zero-argument playback
branch is the next discriminator. Two-pivot evidence and limits:
`evidence/an2/gtr2_vcr_selected_stream_gate_20261230.md`.

The follow-up bounded PE check rejected vtable `0x006ae434` slot `+0x28`
(`0x00623990`) as a cursor tell. At `0x00623990–0x006239f0`, it takes a
caller-supplied pointer, branches on `[stream+0x14]`, delegates to
`0x006422e9`/`0x005ca9a0` or a mode-5 string path, and returns a success
boolean rather than a position. The one immediate backend pivot
`0x005ca9a0–0x005ca9b8` measures a null-terminated string before calling
`0x005ca880`. Backend mutation remains unexamined. No logical cursor units
or effective pre/post `+0x2c` position follow from this slot; see
`evidence/an2/gtr2_vcr_tell_slot_20261230.md`.


### AN2 owned replay path and mode-1 stream observation (2026-12-30)

One guarded original WineDbg run selected the owned Imola replay. The owned PE SHA-256 was `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`. Preferred `.text` `0x00401000` loaded at runtime `0x00311000` (delta `-0x000f0000`). In order, breakpoints found: selected-path setter `0x004a53ad` (runtime `0x003b53ad`) received `ReplayData\Imola.Vcr`; source open `0x0052f1c8` (runtime `0x0043f1c8`) received the same path with manager mode 2; copy destination `0x0052f2df` (runtime `0x0043f2df`) received `ReplayData\__vcr.tmp`; reader entry `0x0052f0d7` (runtime `0x0043f0d7`) and gate `0x00527010` (runtime `0x00437010`) both received stream `0x02730714`. At the gate, vtable was relocated `0x005be434`, backend pointer `0x032644d8`, stream mode `[stream+0x14]=1`, and stored desired position `[stream+0x54]=45`. Mode 1 is the stream backend discriminator, separate from the reader's magic/version selector. The stored position is not an observed effective cursor. Gate result, first frame and playback remain unknown.

The postrun writable-copy `__vcr.tmp` was 147,372 bytes, matching the gzip-decoded owned replay length; it differed only at offset 38 (`0x04` in decoded owned, `0x00` in postrun temp). Its mtime was within this run, but no pre-run temp hash exists; precise provenance and the meaning of byte 38 remain unproved. Raw manifests, methods and limits: `evidence/an2/gtr2_vcr_debugger_menu_readiness_20261230.md`. Next inspect only mode-1 arms of stream `+0x2c`/`+0x1c` and bounded backend calls.


### AN2 mode-1 backend seek/read contract (2026-12-30)

In the same owned PE, read-only disassembly of stream `+0x2c` at `0x00623a73–0x00623a8c` shows mode 1 passes `[stream+0x54]` with origin 0 and `[stream+4]` backend to `0x005cb230`, then compares the returned backend position to the desired position. Stream `+0x1c` at `0x006237f9–0x00623809` passes the same backend to `0x005caf90` for a counted read. `0x005cb230–0x005cb36d` has direct-file seek and logical skip/refill arms depending on `[backend+0x58]`; both return `[backend+0x14]` on success. The direct-file read arm at `0x005cb104–0x005cb15e` advances `[backend+0x14]` by bytes read. The live `[backend+0x58]`, seek result and read bytes were not sampled, and the deeper refill/decode helper was outside the two-pivot limit. Thus decoded owned `IRSR` at offset 45 and version 1.05 at 49 in both Imola and Monza HOT LAP predict two gate reads only conditionally on successful seek/read and no reposition. Exact addresses, commands, hashes and caveats: `evidence/an2/gtr2_vcr_mode1_stream_contract_20261230.md`.

### AN2 live selected replay gate readback (2026-12-30)

A later one-launch WineDbg trace resolved the preceding conditional seek/read edge for the selected owned Imola file. Its PE `.text` relocated from `0x00401000` to `0x003c1000` (delta `-0x00040000`); the previous run's delta was not reused. The selected path setter `0x004a53ad`, mode-2 source open `0x0052f1c8`, copy destination `0x0052f2df`, reader entry `0x0052f0d7` and gate `0x00527010` again linked `ReplayData/Imola.Vcr` to `ReplayData/__vcr.tmp` and one reader/gate stream (`0x027e0714`). At the gate, stream mode was 1, stored desired position 45, backend `0x035de6e8`, backend `[+0x58]=1` and logical `[+0x14]=45` before the virtual seek.

PE `0x00527012` calls virtual `+0x2c`; the immediate return stop at `0x00527014` observed `EAX=1` and backend logical position 45. The first virtual `+0x1c` read returns at `0x00527041`; it observed `EAX=4`, bytes `49 52 53 52` at `ESP+8`, and backend position 49. The second returns at `0x00527051`; it observed `EAX=4`, bytes `66 66 86 3f` at `ESP+0x14`, backend position 53 and reader selector `[EDI+0x2c2474]=0`. These bytes equal decoded owned Imola offsets 45–53 (`IRSR`, f32 about 1.05). Counts were checked before interpreting the buffers because `0x0052701a–0x00527038` preinitializes their stack locals. The backend position already being 45 before the seek means this is an observed successful call, not evidence the seek moved it. The nonzero backend flag chooses the direct-file arm in the static contract; no underlying file API return was sampled.

At `0x00527051`, selector 0 takes `jne 0x005270ad`, the alternate `IRSR`/version comparison. The gate return and reader continuation were not broken on, so no gate-pass, car-entry, frame/index or playback conclusion follows. Exact commands, raw breakpoint output, hashes, cleanup and 76-file private manifest: `evidence/an2/gtr2_vcr_live_gate_readback_20261230.md`. The smallest new edge is the gate return or first conditional reader continuation on this exact selected stream; do not repeat the rejected `__new.tmp` and RF1-shaped offset scans.

### AN2 replay selector-0 gate and first port divergence (2026-12-30)

Pinned-PE read-only `objdump` of `0x00527051–0x0052712d` resolves the selector-0 alternate branch. `[0x006ead7c]` points to `0x0069b800` (`IRSR` plus NUL); mismatched magic returns x87 zero at `0x00527126`. Four comparison constants at `0x006ead80/84/88/8c` have f32 bits `0x3f828f5c`, `0x3f83d70a`, `0x3f851eb8`, `0x3f866666` (1.02–1.05); equality returns the read float at `0x00527128`, other values return zero. Direct caller `0x0052be49–0x0052be77` continues to its first length/string read only for a nonzero gate float. Selector 1 is a separate `GTTF`/1.0 arm and was not live-observed. The selected owned Imola's live `IRSR`/1.05 predicts a nonzero result, but neither return nor continuation was sampled. The selector-0 first and second strings use `0x0052be77–0x0052be98` and `0x0052bf2e–0x0052bf4f`; the port's RF1 third-string read instead rejects the owned B word. Methods and exact limits: `evidence/an2/gtr2_vcr_selector0_port_crosswalk_20261230.md`. The next bounded source edge begins at `0x0052bf6a` to identify B-region reads; no frame or reader-patch claim follows.

### AN2 replay pre-entry reader widths (2026-12-30)

On the selector-0 f32-1.05 path, bounded PE `0x0052bf6a–0x0052c0c2` uses stream `+0x1c` reads of widths 1, 1, 4, 1, 4, 4 after the second track string. The first four values are copied to `[EDI+0x2c2410/+0x2c2414/+0x2c2418/+0x2c241c]`; the fifth is passed to `0x0051c950` with singleton `ECX=0x00950b84`; the last is compared as a signed count at `0x0052c0b0` and controls first car-entry dispatch `0x0052c0c2 call 0x005268e0`. Three owned files place that dispatch at 15 bytes after B (Imola 94, both Monza 96), with positive counts 3/6/6. `0x0052ba00` clears object lists and makes no direct stream read/seek call in the inspected slice. The B+7 helper effect, scalar names and entry tail remain unknown; the 1.04 branch has a different width/skip path, so do not generalize this 1.05 contract. Commands, bytes and limits: `evidence/an2/gtr2_vcr_preentry_reader_edge_20261230.md`. This is static read order, not a live gate or playback observation.

### AN2 replay car-entry read envelope (2026-12-30)

Direct entry reader `0x005268e0–0x005269af` issues only stream `+0x1c` counted reads: packed byte at `0x005268f6` (low 7 bits `[entry+0]`, high bit `[entry+0xcc]`), one-byte L1 and L1 bytes into `[entry+1]`, one-byte L2 and L2 bytes into `[entry+0x21]`, 64 bytes into `[entry+0x41]`, 64 into `[entry+0x81]`, then four bytes each into `[entry+0xc4]` and `[entry+0xc8]`. Total requested width is `139+L1+L2`; two owned first-to-second entry distances match exactly (Imola 157, Monza HOT LAP 160). The first 32 bytes of the first 64-byte block hold the observed `.CAR` basename; the remaining 32+64+8 bytes form the unresolved 104-byte tail. The reader does not check read return counts before returning `AL=1`; do not copy that unchecked behavior into the port. The exact PE command and corpus offsets are in `evidence/an2/gtr2_vcr_entry_envelope_20261230.md`. This does not prove the conditional live reader continuation, tail semantics or frames.

### AN2 replay post-entry reader edge (2026-12-30)

After the entry loop, selector-0 1.05 reader `0x0052c110` requests one byte. All three owned files have E+0=0, so the optional item loop and its `0x00526640` helper (per item 4+1+string length bytes) are skipped. Calls at `0x0052c16c/0x0052c17e/0x0052c190` read four bytes each to `[EDI+0x2c2420/+0x2c2424/+0x2c2428]`, aligning E+1..E+12. Selector 0 then skips the selector-1-only `0x00526b40` fixed-block path at `0x0052c192`; this directly resolves why the earlier `__new.tmp` helper cannot establish selected owned-file frame layout. A positive signed first field controls a record loop at `0x0052c21a–0x0052c23d`; first direct dispatch is `0x00526730` at E+13 for the zero-item owned files. The record helper/width, field meanings and gate-live return remain unknown. Exact addresses, owned values and scope: `evidence/an2/gtr2_vcr_postentry_reader_edge_20261230.md`.

### AN2 first repeated record header (2026-12-30)

Reader `0x00526730–0x00526761` first calls stream helper `0x00623b60`, storing its EAX in `[record+4]`; mode 1 tails to backend `0x005cb380`, whose precise side effects and cursor units were not followed. It then issues two stream `+0x1c` counted reads, width 4 at `0x0052674c` into `[record+0]` and width 2 at `0x0052675b` into `[record+8]`; it returns true without checking counts. If the cursor helper does not move, the owned E+13 first record asks for bytes through E+18 and leaves E+19 as the next conditional boundary. The Imola pair interprets as f32 17.018/u16 2; Monza HOT LAP as f32 20.385/u16 16. Direct caller `0x0052c250–0x0052c271` uses `[record+8]` as an element loop count and calls `0x00527890` per element. This is stronger structural evidence for a timed record, but timing/frame semantics and element widths are not yet verified. Commands and two-file bytes: `evidence/an2/gtr2_vcr_first_record_contract_20261230.md`.

### AN2 first replay element skip contract (2026-12-30)

Mode-1 backend `0x005cb380–0x005cb389` calls prior `0x005cb230` seek with relative origin 1/delta 0, predicting a nonmoving cursor on success for the live direct-file backend (`+0x58=1`); its return was not live-sampled. Element helper `0x00527890–0x00527901` reads one four-byte control word, then calls stream vtable `+0x38`. It computes skip `((word>>8)&0x3ff)+1` when top three bits equal `0x20000000` and bits `0x00fc0000` are zero; otherwise skip is `((word>>8)&0x3ff)`. Mode-1 slot `+0x38` at `0x00623ea0–0x00623eb3` delegates to backend seek with relative origin 1, which advances the direct-file logical position by skip on success. At exact owned first-element E+19 positions, Imola word `0x21003468` predicts 53-byte skip and next byte 655; Monza HOT LAP word `0xce1c1001` predicts 16-byte skip and next byte 1130. These are one-element conditional positions, not full frame or playback verification. Commands/limits: `evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md`.

### AN2 two-file first-record walk (2026-12-30)

Applying only that source-backed skip rule to the first declared 2/16 elements reached exact next candidate headers: Imola E+13 header f32 17.018/u16 2 → byte 660 (E+81) with f32 30.407/u16 3; Monza HOT LAP f32 20.385/u16 16 → byte 1430 (E+339) with f32 20.408/u16 18. An independent read-only review reproduced every position, including Imola's special 53-byte skip and Monza's sixteen 16-byte skips. The check stopped at successor headers; no full-file count/end, payload meaning or runtime playback conclusion follows. Method, table and assumptions: `evidence/an2/gtr2_vcr_one_record_walk_20261230.md`.

A separate declared-count walk applied the same source-backed reader shape to all 1,985/7,260 records of owned Imola/Monza HOT LAP and counted exactly 5,815/142,974 elements, matching E+1/E+5 fields and ending exactly at each decoded file length (147,372/3,116,603). In-bounds and finite-header guards passed under 0.143 s. This makes the record/element count and framing roles strongly supported for these two selector-0 1.05 files, while original gate return, payload interpretation and port playback remain untested. Bounded method: `evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`.

### AN2 class-6 replay element priority and reader storage edge (2026-12-30)

Two pinned owned full-file walks counted control class 6 at 5,139/5,815
(Imola) and 135,608/142,974 (Monza HOT LAP), chiefly subtypes 6 and 7 with
base skip 16. Class 0 occurred zero times. This is a word-field frequency,
not a payload or vehicle-pose interpretation. Independent recomputation
confirmed counts and exact EOF. The port ignores class 6 and its inherited
scanner's unconditional fifth byte conflicts with the original conditional
skip; see `evidence/an2/gtr2_vcr_element_class_crosswalk_20261230.md`.

The same owned PE (`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`)
was inspected with `objdump -d -M intel --start-address=0x0052c230 --stop-address=0x0052c340 ../isimotor/GTR2Steam/GTR2.exe`.
At `0x0052c230` it prepares `edi+0x20` for `0x00531110` and saves the returned
pointer at `0x0052c238`; `0x0052c23d` calls record reader `0x00526730` with
that pointer. At `0x0052c244–0x0052c24b` it passes the pointer and
`edi+0x75c` as `this` to `0x004dee30`. **Insertion into a record list is an
inference**, because this callee was not inspected. At `0x0052c250–0x0052c271`
it loops on `[record+8]` and calls element read/skip helper `0x00527890` at
`0x0052c265`; `0x0052c273–0x0052c282` advances the loop against the prior
E+1 field at `[edi+0x2c2420]`. This caller has no class-6 branch or payload
read. Next bounded edge: characterize `0x004dee30` storage, then one playback
consumer, before implementing class-6 decoding.

### AN2 replay record container and class-6 candidate consumer (2026-12-30)

The bounded follow-up on the same pinned PE inspected `0x004dee30–0x004defa0`
and two consumer slices (`0x00528d00–0x00528f50`, `0x00521b90–0x00521db0`).
At `0x004dee3e–0x004dee54`, the producer allocates a 16-byte node and passes
the record pointer to uninspected `0x004bfad0`; `0x004dee5d–0x004dee8b`
updates head/tail, linked-node fields and count `+0xc`. Thus `edi+0x75c` is a
linked container, but the exact node record-pointer field awaits its constructor.
Scoped reference candidates were `0x00528d3a`, `0x00528de5`, `0x0052a760`,
`0x0052ba55`, `0x0052c245`, `0x0052c4a2`; only the first two and known producer
were followed.

The candidate at `0x00528de5–0x00528df0` obtains an element from the same
`+0x75c` container through `0x004bfa20`. It loads candidate pointer `[esi+4]`
at `0x00528e16`, calls stream method `[eax+0x34]` indirectly at `0x00528e2b`,
calls record reader `0x00526730` at `0x00528e37`, and per-element helper
`0x00527800` at `0x00528e60`. `0x00528e81–0x00528e8b` tests class 1; the
non-class-1 route can call generic copy helper `0x00521b90` at `0x00528f0e`.
That helper computes `8+((word>>8)&0x3ff)` at `0x00521b96–0x00521ba0`,
copies through `0x0063c190` at `0x00521bac`, and copies object field `+0x34c`
at `0x00521bb4–0x00521bba`. The generic +8 is an object-copy width, not an
on-disk payload length. No class-6 subtype dispatch or 16-byte field meaning
was reached; incoming mode-2 playback reachability is not proved. The direct
unresolved edge is `0x00527800`'s read/assembly contract. Exact commands,
negative results and limits: `evidence/an2/gtr2_vcr_class6_consumer_edge_20261230.md`.

### AN2 original replay element read assembly (2026-12-30)

On the same pinned PE, `objdump -d -M intel --start-address=0x00527800 --stop-address=0x00527890 ../isimotor/GTR2Steam/GTR2.exe` shows a checked four-byte control read to output `+0` at `0x0052780a–0x0052781f`. The paired class/subtype tests at `0x00527822–0x00527839` request one extra byte only for class 1/subtype 0 at `0x0052783b–0x00527849`; this one-byte read's return count is **unchecked**. `0x0052784b–0x00527862` adds that byte times a double at rdata `0x0069b828` (`0.00016700000560376793`) to the caller's base float; all other classes use the base at `0x00527864`. `0x00527869` stores the time-like value at output `+4`. `0x0052786c–0x0052788d` requests exactly `(word>>8)&0x3ff` bytes into output `+8` and checks the returned count. Original class-6/sub6-or-7 size-16 samples therefore request 16 bytes with no extra byte, but this helper **does not decode those bytes**. First source-backed examples are Imola word `0xc9181001` at decoded 676 (data 680..696) and Monza HOT LAP `0xce1c1001` at 1110 (data 1114..1130). All counts/end checks passed; no data values or pose semantics were sampled. Exact limits and source cross-check: `evidence/an2/gtr2_vcr_element_read_assembly_20261230.md`. The next semantic edge is a downstream consumer of output `+8`; stop broad replay probing until a new bounded consumer discriminator is justified.

### Original replay capture/output route (2026-12-30; unverified address leads)

The controlled-capture preflight inspected address-indexed local GTR2 1.1 RE
material near `0x000f3820`, `0x000f35a0`, `0x0002c610`, `0x0012f410` and
`0x00033570`. These leads show calls reaching a replay-manager operation,
including a session-finish path and a Driving-School-conditional race-end
path, but do not expose an unambiguous normal-Race `.Vcr` write path or output
directory. **They are not corroborated against the owned PE and are not
original runtime observations.** Do not interpret address naming as proof of
serialization or assume that pause-menu Save/Quit triggers replay output. The
first unresolved edge is normal original Race Weekend completion → recorder
finalization → concrete generated-file path. The next bounded discriminator
is one session-end output observation under a reversible writable-copy
transaction, not more speculative RE. No decompiled function text or
generated symbol names are reproduced. See
[`evidence/an2/gtr2_vcr_controlled_capture_preflight_20261230.md`](../../evidence/an2/gtr2_vcr_controlled_capture_preflight_20261230.md).

### GTR2 Time Trial GTTF first reader boundary (2026-12-30)

Pinned owned-PE static review (`GTR2.exe` SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`)
followed the selector-1 arm at `0x00527000–0x0052712d` and its direct caller
at `0x0052be30` only through the first post-path byte. Selector value 1 gates
four-byte tag/version requests against `GTTF` and f32 1.0; a nonzero exact
gate result in the caller reaches two length-prefixed strings (u32 length,
then that many bytes for each), followed by a one-byte request at
`0x0052bf6a`. Two owned `.GTT` files align with those reads: Anderstorp
lengths 15/15 at offsets 53/72 and first following byte 0 at 91; Spa lengths
8/8 at 53/65 and following byte 0 at 77. No runtime, payload interpretation,
or port change. The one-byte field meaning, selector producer, and whether
`SUMMARY_GHOST` reaches this path remain unknown. Do not route `.GTT` through
the RF1 `.Vcr` reader based on common path strings. Exact method and file
hashes: [`evidence/an2/gtr2_gtt_loader_edge_20261230.md`](../../evidence/an2/gtr2_gtt_loader_edge_20261230.md).

### GTR2 selector-1 producer boundary (2026-12-30)

On the same pinned owned PE, a fixed-target direct-call search found one
incoming site to reader `0x0052be30`, at `0x0052f0d7`. The reader's gate
checks the caller object field `+0x2c2474`; the call site passes its `+0x6f4`
stream member and does not show that field being assigned. Setter
`0x00526ff0` copies a 32-bit argument to object `+0x2c2474`. Two inspected
calls in the routine at `0x0052e980` pass value 1 to objects loaded from its
`+0x18` and `+0x1c` members. This proves a selector-1 write path but not
object identity with the reader owner or connection to `SUMMARY_GHOST` /
Time Trial. A third direct setter call at `0x005276f5` was outside the
two-site cap and remains uninspected. No session or GTT-body meaning follows.
See [`evidence/an2/gtr2_gtt_selector_producer_20261230.md`](../../evidence/an2/gtr2_gtt_selector_producer_20261230.md).

### GTR2 selector object alias boundary (2026-12-30)

Bounded owned-PE windows around `0x0052e980` and `0x0052f0d7` do not show
whether either child pointer initialized with selector 1 aliases the `this`
object whose selector is tested at the reader call. The first unresolved
edge is object identity/dataflow between the constructor's `+0x18/+0x1c`
members and the reader caller's `ESI`. The optional setter wrapper at
`0x005276f0` loads another object's `+4` member and writes value 2 to the
same selector field through `0x00526ff0`; this contrast gives no object or
mode name. No link to the original Time Trial UI / `SUMMARY_GHOST` was
established. See [`evidence/an2/gtr2_gtt_reader_alias_20261230.md`](../../evidence/an2/gtr2_gtt_reader_alias_20261230.md).

### GTR2 Time Trial file-list predicate boundary (2026-12-30)

On the same pinned PE, PE32 `.rdata` raw/RVA mapping ties three requested
literal file offsets to direct xrefs: `TimeTrial\` at raw `0x26c1b0` / VA
`0x66cdb0` is assigned by `0x41afbf` to an object member at `ESI+0x58`;
`TIMETRIALDIR=%s` at raw `0x26c510` / VA `0x66d110` formats that member at
`0x41c17a`; and `*.GTT` at raw `0x277f5c` / VA `0x678b5c` is passed at
`0x4975b9` to `0x625f30` with a dynamic root pointer, literal argument 1 and
zero. The list caller obtains candidates and invokes boolean helper
`0x529740` at `0x497620`, skipping an entry when its returned `AL` is false.
Within that direct helper, the return of `0x623db0` is an early gate at
`0x529783–0x529785`; zero branches to the false return. A later
`+0x18`-based field/value check must also pass, then a local string is
compared against the suffix after the final backslash in global string
pointer `0x94fc0c`; matching returns true. Even a true predicate result is
followed by a distinct caller gate: `0x497654–0x497660` measures the derived
display-like stem and an empty result skips the owner call at `0x497676`.
These facts do not show
whether the `TimeTrial\` member is the scan root, whether enumeration is
recursive, or whether the helper's state represents track, car, profile or
session. The runtime values and identity with the visible selector remain
unknown, so this does not explain the observed empty `FILES` list. The direct
predicate boundary and command/scope record are in
[`evidence/an2/gtr2_timetrial_filelist_predicate_20261230.md`](../../evidence/an2/gtr2_timetrial_filelist_predicate_20261230.md).

### GTR2 Time Trial list-root source boundary (2026-12-30)

A target-only direct-xref query for root global `0x00b697e4` found nine
references, all dword loads at `0x0049733c`, `0x004975a7`, `0x004975f1`,
`0x004a3638`, `0x004a37f3`, `0x004a386f`, `0x004a3a62`, `0x004b29f0`, and
`0x004b6641`; no direct store was found. Its RVA `0x007697e4` is inside the
PE `.data` virtual range but beyond raw-backed bytes, so the runtime
writer/initializer is the first unresolved value edge. No direct alias
connects it to the `TimeTrial\` member at `ESI+0x58`. In the list caller, a
null global is replaced with pointer `0x66bc50` and passed to the enumerator
with literal argument 1, pattern `*.GTT`, and trailing zero; the fallback
string's contents and argument roles remain unknown. This does not identify
the runtime scan root or explain the empty FILES list. See
[`evidence/an2/gtr2_timetrial_list_root_source_20261230.md`](../../evidence/an2/gtr2_timetrial_list_root_source_20261230.md).

### GTR2 Time Trial list runtime preflight (2026-12-30)

A read-only review found a bounded one-launch route plan using the existing
WineDbg GDB-proxy method. The preferred `.text` start must be `0x00401000`;
compute the fresh runtime delta for each run and allow a zero delta. Install
root/fallback/call breakpoints at `0x004975ac`, `0x004975b5`, and `0x004975c3`,
plus first-entry/loop-return sites `0x004975e7` and `0x0049768f`, before the
first TIME TRIALS click. The latter two sites follow the enumerator-next call
`0x004975e2` on first return and `0x0049768a` on loop return; EAX is copied to
ESI and immediately tested against zero at both sites. Only EAX=0 at the
first return before any nonzero entry/candidate proves no entry for that
observed invocation; a later zero after prior entries is normal exhaustion,
not an empty enumeration. Neither result identifies why the scan found none. Separately capture
candidate input/predicate return at `0x00497620`/`0x0049762b` and empty-stem
gate `0x00497660`; a missed predicate breakpoint is not evidence of zero
candidates. This preflight did not run the game and does not yet explain the
card59 empty list. Future route requires a fresh private full-backup bundle,
two challenge-bound image approvals, exact process/lock ownership, and capped
run-output evidence excluding rollback bytes. Details and exact stop logic:
[`evidence/an2/gtr2_timetrial_list_runtime_preflight_20261230.md`](../../evidence/an2/gtr2_timetrial_list_runtime_preflight_20261230.md).

### GTR2 Time Trial live list rejection boundary (2026-12-30)

One guarded original-GTR2 WineDbg run on the pinned PE SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`
measured preferred `.text` `0x00401000`, runtime `.text` `0x006a1000`, delta
`+0x002a0000`. All eight breakpoints were armed before the first TIME TRIALS
click. On one fresh TIMETRIAL-tab invocation, `0x004975ac` and `0x004975b5`
read the same nonzero root pointer passed at `0x004975c3`; the bounded string
was the relative `TimeTrial/Imola/` root, with no null fallback. At first
iterator return `0x004975e7`, EAX was nonzero. At candidate-buffer site
`0x00497620`, the bounded path matched one pinned owned Imola `.GTT` file.
At the boolean predicate return/test `0x0049762b`, AL was zero; the later
iterator return `0x0049768f` had EAX zero. The derived-stem site `0x00497660`
was not hit. Thus the observed list invocation enumerated one candidate,
rejected it at the predicate, then exhausted. The fresh selector image had
an empty FILES list and disabled LOAD. The specific failed condition inside
`0x00529740` remains unknown; this is not a general `.GTT` eligibility rule
or a GTTF-load observation. The previous no-launch preflight above is
superseded for this invocation, while its first-versus-later iterator rule
remains relevant. Exact method, event order, bounded string hashes and
rollback are in
[`evidence/an2/gtr2_timetrial_list_final_discriminator_20261230.md`](../../evidence/an2/gtr2_timetrial_list_final_discriminator_20261230.md).

### GTR2 Time Trial predicate false-path boundary (2026-12-30)

The same pinned PE's `0x00529740–0x00529874` predicate exposes three direct
false paths for card66's final AL=0 in the inspected slice. `0x0052977e–0x00529785` calls
`0x00623db0` on the candidate and branches to shared false return
`0x00529848` if helper AL=0. `0x00529790–0x005297a1` calls `0x00527000`
through owner `+0x18`, compares its floating return with zero, and takes
the same false path on ordered equality. `0x005297ca–0x00529831` takes a
global string at `0x0094fc0c` (null fallback `0x0066bc50`), compares its
final-backslash suffix with a locally formed string, and returns false on
mismatch. Card66 captured none of these intermediate values, so its AL=0
cannot identify the branch. The caller's later stem site `0x00497660` was
unhit, consistent with the early skip.

The bounded direct helper `0x00623db0–0x00623e7a` selects a mode from a
two-byte candidate prefix, invokes a virtual method and a 0x400-byte path
buffer formatter, then selects either `0x00623b90` or `0x005caf40`.
The retained relative candidate prefix differs from the special marker at
`0x0069b83c`, so its expected mode is 1, assuming unchanged input. In that
arm, `0x005caf40` is an immediate wrapper to `0x005cad10`; a zero returned
pointer makes helper AL=0 at `0x00623e74`. The wrapper's inner return and
the formatter/virtual side effects were outside the bounded inspection.
The 105,900-byte on-disk candidate and card66's outer trace cannot prove
that this transformed path opened successfully. Exact failing input remains
unknown; do not infer a track, car, profile or filename eligibility rule.
Method, exact commands, branch table and stop boundary:
[`evidence/an2/gtr2_timetrial_predicate_rejection_20261230.md`](../../evidence/an2/gtr2_timetrial_predicate_rejection_20261230.md).
