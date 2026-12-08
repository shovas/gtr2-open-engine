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
- packs: `wheels/`, `steeringpack/`, `weather/`, `pitcrew/`, `themes/`
- `LICENSE`, `NOTICE`, `README.md`, `OPEN_RFACTOR.md`, `BUILD_INFO.txt`

No game assets are included.

## Known limits (current)
- GTR2 support is bootstrap/minimal: text `.trk` (CUBEASF) supported; binary/JCA-encrypted TRK not implemented (no GTR2Steam binary TRK sample found). Minimal GMT 2.10 material/shader fidelity.
- No original GTR2 UI/rFm flow (GTR2Steam has no UI.OSC/.rfm); use `--list` / `--track=... --veh=... --race --drive`.
- Native Windows validation not performed on the Linux dev host; Linux cross-build was Wine-smoke-validated.
