# Windows 10 x64 Release (Open-GTR2)

## Target
- Windows 10/11 64-bit (x64). The built binary is a Windows PE x64 GUI (`rfpc.exe`).

## Path A — Native Windows build (recommended for validated release)

Prereqs (see `platforms/pc/build_pc.ps1` / `docs/OPEN_RFACTOR.md`):
- Python + `pip install ziglang==0.16.0 ninja`
- CMake 3.25+
- Vulkan SDK (headers; default `C:\VulkanSDK\1.4.363.1`, or set `VULKAN_SDK`)
- Optional: Rust (`cargo`) + launcher sources for `Open-rFactor.exe` (engine-only build works without it)

Build (PowerShell, repo root):
```powershell
powershell -File platforms\pc\build_pc.ps1 -Config Release -Public
```
Output: `dist\rfpc\rfpc.exe` (+ DLLs, packs, licenses). `rfpc.ini` is created by the build script if missing.

Smoke test (native Windows):
```powershell
.\dist\rfpc\rfpc.exe --root C:\path\to\RF1 --loglevel 2
.\dist\rfpc\rfpc.exe --root C:\path\to\GTR2 --track=3Donington --veh=03004_GT_VIPER.car --race --drive --loglevel 2
```
Check `run/log.txt` for `session: Race begins` and `perf drive`. Keep game installs read-only.

## Path B — Linux cross-build (produces Win64 binary; Wine-validated here)

Prereqs: cmake, ninja, python3, `ziglang==0.16.0`, nasm, Vulkan SDK headers dir (see `scripts/build_pc_linux.sh`).

Build + package:
```sh
./scripts/build_pc_linux.sh --mode release --jobs $(nproc)
./scripts/package_win64_release.sh --mode release
```
Output: `dist/open-gtr2-win64/` and `dist/open-gtr2-win64.zip` (no game assets).

Smoke test (Wine):
```sh
./scripts/smoke_gtr2_wine.sh --mode quick
```

## Release contents
- `rfpc.exe` + required runtime DLLs
- `rfpc.ini` template
- packs: `wheels/`, `steeringpack/`, `weather/`, `pitcrew/`, `themes/`, `licenses/`
- `LICENSE`, `NOTICE`, `README.md`, `OPEN_RFACTOR.md`, `BUILD_INFO.txt`

No game assets are included.

## Path C — pure-MSVC probe build (MSVC 14.52 under Wine; local)

Prereqs: MSVC 14.52 Hostx64/x64, VS2010 + SDK 7.1 headers/libs, x64 import libs, Wine. See
`scripts/build_pc_msvc_full.sh` and `knowledge/topics/msvc-probe-build.md`.

Build + package:
```sh
./scripts/build_pc_msvc_full.sh --mode normal --jobs 4   # fresh TMP dir each run; prints its dist
./scripts/package_msvc_release.sh                        # dist/open-gtr2-win64-msvc.zip + .SHA256SUMS.txt
```
Smoke (Wine, uses `dist/rfpc_msvc`):
```sh
./scripts/smoke_rf1_wine.sh  --mode quick --dist dist/rfpc_msvc
./scripts/smoke_gtr2_wine.sh --mode quick --dist dist/rfpc_msvc
```
Check `run/log.txt` for `session: Race begins`, `perf drive`, no player `why=crash-track`, no `why=nan-pose`.

## Native Windows 10/11 GUI validation record (external/manual)

No Windows host is available in the Linux dev environment. When run on a real Windows machine, record:

```
Artifact:    dist/open-gtr2-win64-msvc.zip   (verify: sha256sum -c dist/open-gtr2-win64-msvc.SHA256SUMS.txt)
Date/time:   YYYY-MM-DD HH:MM
Host:        Windows 10|11 x64, build ....  GPU/driver: ....
Steps:       extract zip; run rfpc.exe; select GTR2 install (read-only); Race Weekend ->
             3Donington / 03004_GT_VIPER.car -> enter race
Result:      PASS|FAIL
Evidence:    screenshot/video path, run/log.txt path
Notes:       (crash? relocation loop? missing content? input/render issues?)
```

## When it does not start: reading run/log.txt

Everything the port learns about the machine goes to `run/log.txt` beside `rfpc.exe` (the last
three runs are kept as `log_1.txt` … `log_3.txt`). The first native run (2026-12-11) died at the
shader stack, and the log then said only `glslang.dll not found beside rfpc.exe` — which cannot
tell a missing file from a missing dependency. It now says which. **Outcome (recorded 2026-12-15):
no second native run has been made** — the diagnosis improved, the confirmation is gate 4 / U1
(external: no Windows host is provided), so the troubleshooting below stays the record of what the
run produced, not of a fix confirmed on a real machine:

```
vulkan: glslang.dll: ERROR_MOD_NOT_FOUND 126: the file, or one of the DLLs it needs, is not there (GetLastError 126)
vulkan: glslang.dll: path D:/Temp/open-gtr2-win64/glslang.dll - the file is ABSENT (re-extract the package: the zip ships it)
vulkan: glslang.dll: 8 DLLs beside rfpc.exe: libgcc_s_seh-1.dll, …, SDL3.dll
```

| the log says | what it means | what to do |
|---|---|---|
| `the file is ABSENT` | the DLL never made it into the folder | re-extract the **whole** zip (it ships 9 DLLs) |
| `PRESENT` + `126` | a DLL *it* needs is missing — the third line lists what is there | the zip ships `libstdc++-6`, `libgcc_s_seh-1`, `libwinpthread-1`, `libSPIRV-Tools*`, `libglslang-default-resource-limits`; any of them absent → re-extract |
| `PRESENT` + `193` | not a 64-bit DLL (a 32-bit file, or mixed builds) | re-extract; never mix files from two packages |
| `PRESENT` + `5` | Windows refused to open it | unblock the files (file Properties → Unblock) or check folder permissions |

**The game still runs without `glslang.dll`.** The SPIR-V cache shipped in `run/cache/spirv` is
used when the DLL cannot load (the cache key's glslang-version field is skipped then), so a healthy
run shows `SPIR-V cache N read, 0 compiled` and draws. `glslang.dll` is only needed to compile
shaders the cache does not hold — a mod's HLSL. With the DLL present the comparison stays exact.

### One-command check (PowerShell, no rebuild needed)

```powershell
cd <extracted-package>
Get-ChildItem *.dll | Select-Object Name,Length          # all 9 must be there
Add-Type -Namespace W -Name L -MemberDefinition '
  [DllImport("kernel32",CharSet=CharSet.Unicode,SetLastError=true)]
  public static extern IntPtr LoadLibraryW(string p);'
$h = [W.L]::LoadLibraryW("$PWD\glslang.dll")
if ($h -eq [IntPtr]::Zero) { "load failed: $([Runtime.InteropServices.Marshal]::GetLastWin32Error())" }
else { "glslang.dll loaded OK" }
```

`126` = a dependency is missing (compare the DLL list with the table above), `193` = wrong
architecture, `5` = blocked/refused.

## Verify a package

```sh
python3 scripts/verify_release_artifact.sh --mode quick --zip dist/open-gtr2-win64.zip
python3 scripts/verify_release_artifact.sh --mode quick --zip dist/open-gtr2-win64-msvc.zip
sha256sum -c dist/*.SHA256SUMS.txt
```
`--mode normal --root <GTR2_ROOT>` additionally extracts the zip into a fresh directory and runs the GTR2 UI smoke on the clean extract. `--allow-head-diff` audits an older package whose BUILD_INFO commit is not the current HEAD (a release artifact itself must match HEAD).

## Known limits (current)
- GTR2 content: text `.trk` (CUBEASF) scenes are the validated GTR2Steam path; JCA container decryption is implemented and evidenced on a Race 07 sample, but no GTR2Steam binary-TRK sample was found to validate that path here. GMT 2.10 material fidelity: the material tail is **decoded** since AE1 (2026-12-15 — real shader names, multi-stage records, key bits; gate smokes green), but **pixel-level parity with the real game is unverified** (no capture host).
- GTR2's own menus, artwork and first-start/profile flow load from its UIData archives, and the full menu-driven race entry (Race Weekend -> event -> race) **now runs as a scripted Wine click-through** (`gtr2nav`, 24 steps: `race_begins=1 nav_nopage=0`; the UI smoke replays it). What is still missing is the **native Windows** run of that path — gate 4 / U1. Until it happens, CLI selection (`--list` / `--track=... --veh=... --race --drive`) remains the evidenced way to start a chosen session on a machine with no click-through evidence.
- Tracks with no `.tdf` (e.g. Donington) use a default road-like terrain for the ground; their materials do not get their real terrain properties (grip/sound/effects).
- Video playback is **per package**: `open-gtr2-win64.zip` plays Bink videos (bundled FFmpeg `av*-61.dll`; verified under Wine 2026-12-15 — GTR2's menu background `main.bik` decodes at 800x140, 25 fps), while `open-gtr2-win64-msvc.zip` plays none (`bink_none` — no MSVC-built FFmpeg). The shader stack is mixed: the C engine is MSVC-built in the MSVC package, while the glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded.
- Native Windows 10/11 validation not performed on the Linux dev host; both the Linux cross-build and the MSVC build were Wine-smoke-validated only. A Windows host is needed for GUI click-through (record template above).
