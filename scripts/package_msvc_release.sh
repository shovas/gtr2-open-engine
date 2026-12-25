#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

# Package the pure-MSVC probe build (MSVC 14.52 under Wine) as a Win64 release zip.
# The MSVC build produces the exe/DLLs; content packs and licenses come from the zig
# cross-build output (they are data, not code). No game assets are included.
set -eu
# AK7: raise the thread ceiling to the hard limit before anything spawns (discipline §13 item 7).
# shellcheck disable=SC3045  # not strict POSIX, by design: where sh lacks -u/-H the command fails
# and the `|| true` below continues with the inherited limit (best-effort guard, never fatal).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

SRC="dist/rfpc_msvc"      # exe + runtime DLLs (MSVC probe build)
PACKS="dist/rfpc"         # content packs/licenses (zig build output)
OUT_NAME="open-gtr2-win64-msvc"
MODE="release"
ALLOW_DIRTY=0
JOBS=$(lscpu -p=CPU,CORE,SOCKET 2>/dev/null | grep -v '^#' | awk -F, '{print $2"-"$3}' | sort -u | wc -l)
[ "$JOBS" -gt 0 ] 2>/dev/null || JOBS=$(nproc 2>/dev/null || echo 4)

usage() {
  cat <<EOF
Usage: $0 [--src DIR] [--packs DIR] [--out-name NAME] [--mode release|debug] [--allow-dirty]
Packages the MSVC probe build into dist/<name>/ and dist/<name>.zip (no game assets).
  --src DIR    exe + DLLs (default $SRC; e.g. the clean scripted build's dist)
  --packs DIR  content packs/licenses source (default $PACKS)
  --allow-dirty packages a dirty tree (BUILD_INFO then records dirty=true and its hash).
EOF
}

while [ $# -gt 0 ]; do
  case "$1" in
    --src) SRC="$2"; shift 2;;
    --packs) PACKS="$2"; shift 2;;
    --out-name) OUT_NAME="$2"; shift 2;;
    --mode) MODE="$2"; shift 2;;
    --allow-dirty) ALLOW_DIRTY=1; shift;;
    -h|--help) usage; exit 0;;
    *) echo "Unknown arg: $1" >&2; usage; exit 2;;
  esac
done

ROOT_DIR=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"
# Reproducible package: one timestamp for BUILD_INFO and for every zip entry, taken from the
# commit itself (override with SOURCE_DATE_EPOCH) - see docs/MISSION.md I7.
if [ -z "${SOURCE_DATE_EPOCH:-}" ]; then
  SOURCE_DATE_EPOCH=$(git log -1 --format=%ct 2>/dev/null || echo 0)
  export SOURCE_DATE_EPOCH
fi
BUILD_START_UTC=$(date -u -d "@$SOURCE_DATE_EPOCH" '+%Y-%m-%d %H:%M:%S %z' 2>/dev/null || date -u '+%Y-%m-%d %H:%M:%S %z')
export BUILD_START_UTC

[ -f "$SRC/rfpc.exe" ] || { echo "ERROR: $SRC/rfpc.exe not found." >&2; exit 2; }

DEST="dist/$OUT_NAME"
ZIP="dist/$OUT_NAME.zip"
rm -rf "$DEST" "$ZIP"
mkdir -p "$DEST"

# The exe and every runtime DLL beside it (never other exes: no stale probe binaries).
cp "$SRC/rfpc.exe" "$DEST"/
for f in "$SRC"/*.dll; do [ -f "$f" ] && cp "$f" "$DEST"/; done

# Content packs and their licenses (data from the zig build when the MSVC dist has none).
for d in licenses pitcrew steeringpack themes weather wheels; do
  if [ -d "$SRC/$d" ]; then cp -r "$SRC/$d" "$DEST/$d"
  elif [ -d "$PACKS/$d" ]; then cp -r "$PACKS/$d" "$DEST/$d"
  fi
done

# Compiled shader cache: generic SPIR-V (not GPU/track specific) avoids first-run compile stutter.
# Runtime glslang compilation also works on cold empty cache since AO3/M6 (real glslang 16.7.0 headers).
# Excluded: run/cache/ground (track-derived HAT) and any other runtime state.
if [ -d "$SRC/run/cache/spirv" ]; then
  mkdir -p "$DEST/run/cache"
  cp -r "$SRC/run/cache/spirv" "$DEST/run/cache/spirv"
fi

# Docs/licenses.
for f in LICENSE NOTICE README.md; do [ -f "$f" ] && cp "$f" "$DEST/$f"; done
[ -f "$SRC/README.txt" ] && cp "$SRC/README.txt" "$DEST/README.txt"
cp docs/OPEN_RFACTOR.md "$DEST/OPEN_RFACTOR.md" 2>/dev/null || true
cp docs/WINDOWS_RELEASE.md "$DEST/WINDOWS_RELEASE.md" 2>/dev/null || true

# Default rfpc.ini (same template as package_win64_release.sh / build_pc.ps1).
cat > "$DEST/rfpc.ini" <<'INI'
; Open-GTR2 / Open-rFactor PC (Win64). Each key can also be given on the command line: --Key value.
[rfpc]
; The game installation, read only. Empty: folder above rfpc.exe containing UIData\UI.OSC (rFactor) or GTR2 root detection.
GameRoot=
; The PC version's own folder (log.txt, caches), relative to rfpc.exe.
RunDir=run
; Width/Height/Fullscreen/Display optional. Leave commented for desktop borderless window.
;Width=1920
;Height=1080
;Fullscreen=1
;Display=0
;VSync=0
;Validation=0
INI

# Build metadata.
ALLOW_DIRTY_ARG=""
[ "$ALLOW_DIRTY" -eq 1 ] && ALLOW_DIRTY_ARG="--allow-dirty"
./scripts/release_provenance.sh --out "$DEST/BUILD_INFO.txt" --name "$OUT_NAME" --mode "$MODE" \
  --builder "linux-cross-msvc-probe" --toolchain "MSVC 14.52 (msvc-wine) + VS2010/SDK7.1 headers and libs; static CRT (C engine); glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded" \
  --exe "$DEST/rfpc.exe" $ALLOW_DIRTY_ARG
if [ -f "$SRC/BUILD_INFO" ]; then
  grep -E '^(jca_enabled|ffmpeg_bink|glslang_header_sha256|glslang_dll_sha256)=' "$SRC/BUILD_INFO" >> "$DEST/BUILD_INFO.txt" || true
fi

# Zip.
python3 - "$DEST" "$ZIP" <<'PY'
import os, subprocess, sys, time, zipfile
root, out = sys.argv[1], sys.argv[2]
# Reproducible archive: every entry carries ONE timestamp, so two packages of the same sources
# are byte-identical. SOURCE_DATE_EPOCH wins, else the commit's own time, else 0.
epoch = os.environ.get("SOURCE_DATE_EPOCH")
if not epoch:
    try:
        epoch = subprocess.check_output(["git", "log", "-1", "--format=%ct"], text=True).strip()
    except Exception:
        epoch = "0"
t = time.gmtime(int(epoch))
date_time = (t.tm_year, t.tm_mon, t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec)
with zipfile.ZipFile(out, "w", compression=zipfile.ZIP_DEFLATED, compresslevel=6) as z:
    for dp, _, fns in sorted(os.walk(root)):
        for fn in sorted(fns):
            p = os.path.join(dp, fn)
            st = os.stat(p)
            zi = zipfile.ZipInfo(os.path.relpath(p, os.path.dirname(root)), date_time=date_time)
            zi.compress_type = zipfile.ZIP_DEFLATED
            zi.create_system = 3                 # Unix, fixed whatever the host is
            zi.external_attr = (st.st_mode & 0xFFFF) << 16
            with open(p, "rb") as fh:
                z.writestr(zi, fh.read(), compresslevel=6)
print(out)
PY

if command -v sha256sum >/dev/null 2>&1; then
  ( cd dist && sha256sum "$OUT_NAME.zip" > "$OUT_NAME.SHA256SUMS.txt" && sha256sum -c "$OUT_NAME.SHA256SUMS.txt" )
fi
echo "[package] dest=$DEST zip=$ZIP"
