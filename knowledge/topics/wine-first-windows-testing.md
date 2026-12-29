# Wine-first Windows development & testing (policy, vocabulary, environment, blocker audit)

## What

The project's standing rule (user guidance, 2026-12-16): **the absence of a native Windows
environment must not become a general-purpose blocker.** Four requirements are distinct and must not
be conflated:

1. **Windows-targeted development** — writing code for Windows (ordinary development).
2. **Windows-compatible execution** — running Windows binaries (Wine provides this).
3. **GPU-accelerated execution** — hardware rendering (Wine + the host GPU provide this).
4. **Native Windows certification** — behavior attributable to the real OS/drivers/release.

Wine is a legitimate development, execution, debugging and **functional testing** environment. Do
not confuse a Windows executable/API/compiler/DLL with a requirement for the Windows *operating
system*. The six acceptance gates and the user's 2026-12-13 deferrals (U1–U3, R8) are **preserved
unchanged** — this policy creates *local* tasks for the portions that can proceed, it does not
reopen the deferred external actions.

## Classification vocabulary (use these exact labels)

| Label | Meaning |
|---|---|
| **LOCAL** | accomplishable directly on Linux |
| **WINE** | accomplishable in the existing Wine environment |
| **WINE-EXTEND** | accomplishable by extending/building a Wine environment |
| **PARTIAL** | substantial local development + verification; final native verification outstanding |
| **NATIVE** | specifically requires the real Windows OS or Windows-specific hardware behavior |
| **OTHER** | blocked by permissions, missing assets, unavailable hardware, user restrictions, external services |

**NATIVE requires concrete technical evidence** — a failed attempt with one Wine configuration does
not establish that Windows is required. A recorded blocker is not a fixed defect (administrative
closure ≠ technical resolution). Avoid the unqualified phrase "requires Windows" unless the evidence
supports it.

## Blocker policy (before declaring anything needs Windows)

1. Identify the exact operation that fails. 2. Its required APIs, dependencies, architecture,
hardware. 3. Whether Wine implements them. 4. Inspect existing local successes and prior art.
5. Run a **bounded minimal reproduction**. 6. Try justified alternative environments. 7. Determine
what can still be developed/tested locally. 8. Record the **smallest remaining irreducible external
dependency**.

Status phrases to use: *Verified under Wine* · *Implemented; native Windows verification
outstanding* · *Current Wine configuration failure* · *Missing local dependency* · *GPU access
unavailable* · *Wine-specific incompatibility demonstrated* · *Actual Windows environment required*.
Time-box Wine investigations; pivot to other engine work when the project benefit is small.

## Environment inventory (this host, verified 2026-12-16)

- **Wine:** self-built **wine-11.23** at `$HOME/wine/bin/wine` (no sudo, no system install).
- **Prefixes** (all under `${TMPDIR:-/tmp}/open-gtr2/`, TMPDIR conventions apply):
  `wineprefix-gtr2` (642 M — GTR2 content + the serial gate), `wineprefix-gtr2-cases` (1.9 G — V6
  per-slot prefixes for sweeps), `wineprefix-aa2-host`/`-client` (625 M each — the two-instance
  check), `msvc-wine` (MSVC toolchain under Wine).
- **MSVC compilation under Wine:** VS2010 `cl/link` + SDK7.1 headers/libs — a full Win64 x64
  engine build already succeeds (`build_pc_msvc_full.sh`); this is the standing proof that
  Microsoft's actual toolchain runs here.
- **GPU:** NVIDIA GTX 1060 6 GB, driver 580.196.11, **Vulkan 1.4.312 with the NVIDIA device
  present alongside a llvmpipe ICD** (`vulkaninfo --summary`) — Open-GTR2's Vulkan path already
  runs under Xvfb; *which* device it picks must be verified per-run (see AL2).
- **Displays:** Xvfb (software GL) for all automation; `:X0` exists but belongs to another
  session — **never touch other users' displays**. Leftover project Xvfb displays are ours to
  reap (`pgrep -u $UID -a Xvfb`).
- **Rootless extras already proven on this host:** `dnf download --disablerepo='cuda*'` +
  `rpm2cpio` extraction (the `fetch_fuzzclang.sh` pattern — used for clang, sanitizers, and
  **xdotool 3.20211022.1 + libxdo** on 2026-12-16), `tesseract 4.1.1` (OCR of GUI captures).
- **Absent but rootless-fetchable:** DXVK (GitHub release zip), winetricks (script), pwsh.
- **Software rendering remains correct** for parser/GUI/logic/smoke tests; hardware rendering
  matters for performance, fidelity and hardware-dependent behavior — always **record the graphics
  backend and driver with the evidence** (verify with `nvidia-smi` sampling during a run,
  `vulkaninfo`, DXVK logs — `glxinfo` is not installed).

## Environment operations: Doctor / Setup / Run (guidance §4, 2026-12-16)

Three commands, each idempotent and each extending existing scripts rather than replacing them:

- **Doctor** — `scripts/wine_doctor.sh [--mode quick|normal]`: read-only validation of the whole
  recipe (scratch/limits, wine+prefix arch, GTR2.exe/DXVK/native-d3dx9/Config VIDEOMODE=0/
  writable UserData/ALSA-null/DLL-overrides, GPU+Vulkan, display/xdotool/tesseract, stale
  processes). Exits non-zero if any critical check fails.
- **Setup** — `scripts/gtr2_env_setup.sh [--record]`: initialize-or-repair (every step no-ops
  when already satisfied): rootless xdotool, native `d3dx9_41/31` fetch (Microsoft
  `directx_Jun2010_redist.exe`, sha256-pinned) + game-local deploy + `native` overrides,
  **VC++2010 SP1 x86 runtime** (the game-shipped `vcredist_x86.exe /q` — `Net.dll` imports
  `mfc100.dll`, MFC is not a Wine builtin, and without it `GTR2.exe` never starts:
  `import_dll Library mfc100.dll ... status c0000135`; caught by the virgin-prefix test; the
  redist is a **GUI app even with `/q`** — it needs an X display or it aborts installing nothing),
  `~/.asoundrc` ALSA null, and the `Shovas.PLR` byte-preserving profile edits (keyboard
  bindings + `Start Mode=0`; requires the game closed — it rewrites the PLR on exit).
  `--record` writes the environment manifest (wine/prefix/GPU/DXVK/d3dx9/overrides/versions)
  to `evidence/gtr2_env/ENVIRONMENT.txt`.
- **Run** — `scripts/original_gtr2_launch.sh` (fetches/deploys DXVK + fixes Config.ini as part
  of launching) and `scripts/am_diff.sh` (the AM1 comparison runner).

A fresh environment is validated by: `gtr2_env_setup.sh` → `wine_doctor.sh` → a launcher run
giving `VERDICT=MENU`. Keep the known-working environment while testing alternatives; a script
that only works because of undocumented earlier manual steps is not complete — put the step in
`gtr2_env_setup.sh`.

## Blocker audit — corrected classifications (2026-12-16)

| Item | Old record | Corrected | Where it lands |
|---|---|---|---|
| Gate 4: native GUI click-through (U1) | external | **PARTIAL** — the 24-step click-through already runs and reaches a race under Wine; only the *native certification* is outstanding (gate + deferral preserved) | AI1 (local coverage), gate stays |
| Windows PC build / CI parity (U3) | external | **WINE-EXTEND** — MSVC-under-Wine builds the engine today; `ci_pc.py`'s logic is portable orchestration | AR (local tasks) |
| Native `smoke_windows.ps1` run on a Windows host deferred | user decision | **NATIVE** for the deferred host certification; portable logic is already validated with PowerShell 7.4.6 on Linux in archived N4 evidence | U2 / MISSION_ARCHIVE N4 |
| `perf_bench.py` / `perf_model.py` "need Windows+GPU (not-ours)" (AD3/AI6) | not-ours | **WINE-EXTEND — superseded**: perf_bench is subprocess + files + generated logs + an optional `cmd /c start /affinity`; a small adapter (launcher, path conversion, prefix, `taskset`) makes it runnable; perf_model's math is portable but its calibrated hardware assumptions must not be applied blindly to this machine. Feasibility ≠ reliability: the no-mandatory-gate decision stands | AR (one bounded case) |
| Telemetry tooling "Windows+GPU" (AD3) | not-ours | **WINE-EXTEND** — shared-memory telemetry is user-mode Win32 (`CreateFileMapping`), which Wine implements; worth a probe (feeds AP) | AP/AR |
| MSVC runtime shader compilation (AO3) | cache workaround | **LOCAL** — an ABI/DLL-boundary question, answerable with a minimal standalone probe (load the same glslang DLLs, call the same exports, compile a representative shader) | AO3 |
| Pixel-level parity "needs a capture host" (Y1/AO5) | external | **WINE** — screenshots under Wine are routine here (the UI smoke does it every run) | AO5 |
| Native Vulkan/first-frame/fatal-handler (N5 d/e, archive) | external | **WINE** — the port's Vulkan already initializes under Xvfb; verify the device (AL2) | AL2 |
| `tools/netdht` Windows-only (`winsock2.h`) | not-ours | **WINE-EXTEND** (cross-build/run) — low value, record only | recorded |
| FFB/wheel hardware, kernel-mode drivers, Windows-only defects, final release acceptance | external | **NATIVE** — genuine (hardware/OS-attributable); a Windows VM may satisfy some later | gate 4 / U-set preserved |
| GitHub Actions / settings (Q7, R8) | user restriction | **OTHER** (external service + user decision) — not a Windows blocker | never attempted |
| Two-PC / two-Internet multiplayer trials | external | **OTHER** (second machine/network, not Windows) | AA external set |

## Known GTR2-on-modern-Windows solutions to research BEFORE novel approaches (AL1's reading list)

- `https://github.com/ValveSoftware/Proton/issues/3343` · `https://bugs.winehq.org/show_bug.cgi?id=56326`
- `https://www.playonlinux.com/en/app-783-GTR_2.html` · `https://www.pcgamingwiki.com/wiki/GTR_2_-_FIA_GT_Racing_Game`
- Watch for: **Proton 7**, historical **Lutris Wine** versions, **D3DX9 runtime DLLs
  (`d3dx9_31`, `d3dx9_41`)** installed via documented mechanisms (Winetricks + legally obtained
  Microsoft runtimes), and **shader-related race-start failures** (they map to our AO3 shader work).
- **Compatibility notes (user, 2026-12-16) — GTR2 on Windows 10/11+:** (1) *DirectX End-User
  Runtimes (June 2010)* are reported mandatory there — the fix for missing `d3dx9_43.dll` errors;
  the DirectX End-User Runtime Web Installer is the alternative for a missing `d3dx9_41.dll`.
  (2) *Visual C++ 2010 (VC++ 10.0) SP1 **x86** redistributable* — the x64 one is wrong (GTR2 is
  32-bit). **Verified against our Wine run (2026-12-16, corrected after the virgin-prefix test):**
  `GTR2.exe` statically imports `d3dx9_41.dll` + `d3d9.dll` (14 imports total) and Wine 11.23
  ships builtins for `d3dx9_41`/`d3dx9_43`/`msvcr100` — **but both notes still bite under Wine:**
  Wine's `d3dx9_41` builtin lacks `HLSL_IR_LOOP` (native MS `d3dx9_41`+`d3dx9_31` required —
  Proton #3343 below), and **`mfc100.dll` (MFC) has no Wine builtin at all**: on a fresh prefix
  `Net.dll` fails to import it and `GTR2.exe` never starts (`status c0000135`) — the working
  prefix had it installed during the Dec-8 game setup, which masked the requirement until the
  2026-12-16 virgin-prefix test. **Fix now in the recipe:** `gtr2_env_setup.sh` step 2b runs the
  game-shipped `vcredist_x86.exe /q` (VC++2010 SP1 x86 — the note vindicated) when `mfc100.dll`
  is absent; `wine_doctor.sh` checks for it. So the earlier "neither installer is needed" reading
  was wrong for the VC++2010 half — note-verification must distinguish "the exe's own imports"
  from "DLLs its satellite DLLs import".
- **Proton #3343 resolved the d3dx question (2026-12-16):** whizse's comment — GTR2 "requires some
  native Direct3D dlls, specifically **d3dx9_41.dll and d3dx9_31.dll** … as Wine/Proton doesn't
  implement **HLSL_IR_LOOP**. Without this override the game will freeze and throw a fatal error at
  the start of any race." Our own two minidumps matched the failure class: **`ACCESS_VIOLATION` at
  `GTR2.exe+0x207C8A`** (near-NULL deref, `ecx=0x21C`, reading `0x228` — a failed-object walk),
  reproduced on the Race Weekend summary page (13:50:41 during tab clicks, 14:08:34 on page entry),
  with black texture boxes on the same page (Wine d3dx `Unhandled filter 0x4`). The offset is
  **not** in the reference's `crash-and-compat-layer.md` (they only know `+0x19D46C`). Fix applied:
  native MS `d3dx9_41.dll`+`d3dx9_31.dll` extracted rootless from Microsoft's
  `directx_Jun2010_redist.exe` (winetricks' source URL + sha256, 7z extraction, prefix system32,
  `DllOverrides=native` in the 32-bit view) — i.e. the user's June-2010 note, vindicated for Wine
  too. Decoded reports: `evidence/al_refenv/GTR2_1.1000-*.report.txt` (reference's stdlib
  `gtr2_ui/minidump.py`, driven directly — its CLI wrapper needs `ctypes.windll`).
- Success bar for AL1: a **repeatable original-GTR2 launch into a functioning race session** — not
  merely reaching the configuration screen.

## Reassessment questions (ask periodically — user guidance 2026-12-16)

What can a GTR2 player do now that they could not before? What behaves more faithfully than before?
What is the most significant remaining obstacle to replacing original GTR2? Is the current task still
the highest-value use of time? Are we solving underlying problems or merely documenting and working
around them? When an investigation stops yielding progress: record the evidence and pivot.

## Cross-references

- `docs/MISSION.md` (the stage plan AL–AQ + milestones M1–M7), `docs/AGENT_EXECUTION_DISCIPLINE.md`
  (§13 resource/waiting rules still apply), `../AGENTS.md` (the Wine-first policy summary),
  `topics/wine-setup.md` (prefix/display mechanics), `topics/msvc-probe-build.md` (MSVC under Wine),
  `topics/tmp-cleanup-and-limits.md` (TMPDIR + storage rules), `/home/agentshare/gtr2-agent-tools`
  (the reference environment's operational map — `docs/launcher-and-config.md` first).


## AL2 renderer-path evidence (2026-12-27)

- On this Wine 11.23/Xvfb host, Open-GTR2 selects NVIDIA GTX 1060 / driver 580.196.11 when pinned to the installed `nvidia_icd.x86_64.json`; its matched 1280x720 dry 4Imol cockpit span (scene clock 1–2 s, 60 frames) measured 28.6 FPS / 34.95 ms per frame (GPU 16.47 ms). The llvmpipe Vulkan cell identified Mesa 26.1.1 and measured the same span at 3.1 FPS / 318.48 ms (GPU 312.69 ms), about 9.1× slower by frame time and 19× by GPU time. A separate 150 s llvmpipe run remained alive but did not reach its later 3–8 s span; it motivated the matched early interval. Both are Wine/Linux measurements, not Windows performance certification.
- The original GTR2 DXVK 3.2.1 x32 main-menu sample used the same GTX 1060 and showed 36.5 FPS (24.0–67.4 ms HUD range); this is not comparable to the port race workload.
- Explicitly selecting Wine builtin D3D9 (`WINEDLLOVERRIDES=d3d9=b`) made the original load WineD3D with llvmpipe, but it reported `VideoMemorySize is 0 but must be >0` and spawned GTR2Config instead of entering gameplay. The WineD3D path therefore has no original frame-cost measurement here. WineD3D also reported no DRI3 device on the current Xvfb, so the hardware-GL cell is unavailable without a separate non-interfering GPU-backed X server.
- Evidence, exact incomplete-cell boundaries, screenshots and raw logs: `../open-gtr2-evidence/al2_renderer_matrix_20261227/renderer_matrix_20261227.md`. The first NVIDIA-pin failure used the wrong manifest filename and is a harness setup error, not an engine failure. The port backend comparison is one run per backend, not a variance estimate.

## AR3 `perf_bench` Wine adapter (2026-12-27)

- `tools/perf_bench_wine.py` wraps the existing `tools/perf_bench.py` entry point and result parser. It supplies a configurable Wine launcher, `winepath -w` conversion for the executable/run/install-root paths, explicit prefix/display/Vulkan ICD, optional repeats, Linux niceness/I/O priority, aggregate mean/SD/min/max, and a Linux `taskset` translation for the upstream Windows affinity mask. Native Windows execution remains in the upstream script and was not changed. The adapter does not run `perf_model.py`, whose calibrated target-hardware assumptions do not describe this host.
- One bounded Open-GTR2 dry 4Imol/Viper cockpit case on the NVIDIA GTX 1060 Vulkan path, with three repeats of 60 frames each, measured 35.683/35.019/35.201 ms per frame (mean 35.301, sample SD 0.343, CV 0.97%, range 35.019–35.683; 28.33 FPS from mean frame time). The optional affinity mapping was not exercised. This establishes that the adapter and existing benchmark work under Wine and reports repeat variability for this case; it is not native Windows certification, a broad performance characterization, or a recurring gate. Keep AI6's no-mandatory-gate decision.
- Evidence and command: `../open-gtr2-evidence/perf_bench_wine_ar3_20261227/adapter_run.md`; adjacent files retain each repeat's log, JSON, table and the aggregate JSON/text.
