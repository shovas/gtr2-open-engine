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

## Known limits (current)
- GTR2 support is bootstrap/minimal: text `.trk` (CUBEASF) supported; binary/JCA-encrypted TRK not implemented (no GTR2Steam binary TRK sample found). Minimal GMT 2.10 material/shader fidelity.
- No original GTR2 UI/rFm flow (GTR2Steam has no UI.OSC/.rfm); use `--list` / `--track=... --veh=... --race --drive`.
- Tracks with no `.tdf` (e.g. Donington) use a default road-like terrain for the ground; their materials do not get their real terrain properties (grip/sound/effects).
- The MSVC probe uses `bink_none` (no MSVC-built FFmpeg) and a dynamic glslang; no MSVC-built SPIRV-Tools.
- Native Windows 10/11 validation not performed on the Linux dev host; both the Linux cross-build and the MSVC probe build were Wine-smoke-validated only. A Windows host is needed for GUI click-through.
- A physics harness build (`tools/simtest/build.sh`) currently hits a zig/clang 21.1.0 frontend crash on `mbody.c` in harness mode (pre-existing, unrelated to recent changes).
