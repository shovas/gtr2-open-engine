#!/usr/bin/env sh
# SPDX-License-Identifier: MPL-2.0

set -eu
# AK7: raise the thread ceiling to the hard limit before anything spawns (discipline §13 item 7).
# shellcheck disable=SC3045  # not strict POSIX, by design: where sh lacks -u/-H the command fails
# and the `|| true` below continues with the inherited limit (best-effort guard, never fatal).
ulimit -u "$(ulimit -H -u)" 2>/dev/null || true

MODE=release
NICE_VAL=10
IONICE_VAL=3
JOBS=$(lscpu -p=CPU,CORE,SOCKET 2>/dev/null | grep -v '^#' | awk -F, '{print $2"-"$3}' | sort -u | wc -l)
[ "$JOBS" -gt 0 ] 2>/dev/null || JOBS=$(nproc 2>/dev/null || echo 4)
BUILD=0
CLEAN=0
ALLOW_DIRTY=0
OUT_NAME="open-gtr2-win64"

usage() {
  cat <<EOF
Usage: $0 [--mode release|debug] [--build] [--clean] [--jobs N] [--nice N] [--ionice N] [--out-name NAME] [--allow-dirty]
Packages the Win64 dist into dist/<name>/ and dist/<name>.zip (no game assets).
--build runs scripts/build_pc_linux.sh first (Linux cross-build).
--allow-dirty packages a dirty tree (BUILD_INFO then records dirty=true and its hash).
EOF
}

while [ $# -gt 0 ]; do
  case "$1" in
    --mode) MODE="$2"; shift 2;;
    --build) BUILD=1; shift;;
    --clean) CLEAN=1; shift;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_VAL="$2"; shift 2;;
    --ionice) IONICE_VAL="$2"; shift 2;;
    --out-name) OUT_NAME="$2"; shift 2;;
    --allow-dirty) ALLOW_DIRTY=1; shift;;
    -h|--help) usage; exit 0;;
    *) echo "Unknown arg: $1" >&2; usage; exit 2;;
  esac
done

ROOT_DIR=$(CDPATH='' cd -- "$(dirname -- "$0")/.." && pwd)
cd "$ROOT_DIR"
START=$(date +%s)
# Reproducible package: one timestamp for BUILD_INFO and for every zip entry, taken from the
# commit itself (override with SOURCE_DATE_EPOCH). Two packages of the same sources then match
# byte for byte - see docs/MISSION.md I7.
if [ -z "${SOURCE_DATE_EPOCH:-}" ]; then
  SOURCE_DATE_EPOCH=$(git log -1 --format=%ct 2>/dev/null || echo 0)
  export SOURCE_DATE_EPOCH
fi
BUILD_START_UTC=$(date -u -d "@$SOURCE_DATE_EPOCH" '+%Y-%m-%d %H:%M:%S %z' 2>/dev/null || date -u '+%Y-%m-%d %H:%M:%S %z')
export BUILD_START_UTC

if [ "$BUILD" -eq 1 ]; then
  echo "[package] building mode=$MODE jobs=$JOBS nice=$NICE_VAL ionice=$IONICE_VAL"
  if [ "$CLEAN" -eq 1 ]; then
  ./scripts/build_pc_linux.sh --mode "$MODE" --jobs "$JOBS" --nice "$NICE_VAL" --ionice "$IONICE_VAL" --clean
else
  ./scripts/build_pc_linux.sh --mode "$MODE" --jobs "$JOBS" --nice "$NICE_VAL" --ionice "$IONICE_VAL"
fi
fi

SRC="dist/rfpc"
[ -d "$SRC" ] || { echo "ERROR: $SRC not found. Run build first or pass --build." >&2; exit 2; }
[ -f "$SRC/rfpc.exe" ] || { echo "ERROR: $SRC/rfpc.exe not found." >&2; exit 2; }

DEST="dist/$OUT_NAME"
ZIP="dist/$OUT_NAME.zip"
rm -rf "$DEST" "$ZIP"
mkdir -p "$DEST"

# Core binaries/DLLs
cp "$SRC"/rfpc.exe "$DEST"/
for f in "$SRC"/*.dll; do [ -f "$f" ] && cp "$f" "$DEST"/; done
# Packs/content shipped by build
for d in licenses pitcrew steeringpack themes weather wheels; do
  [ -d "$SRC/$d" ] && cp -r "$SRC/$d" "$DEST/$d"
done
# Compiled shader cache (generic SPIR-V): a fresh run under Wine needs it because the
# dynamically loaded glslang yields no code there. Excludes track-derived caches (ground) and runtime state.
if [ -d "$SRC/run/cache/spirv" ]; then
  mkdir -p "$DEST/run/cache"
  cp -r "$SRC/run/cache/spirv" "$DEST/run/cache/spirv"
fi

# Docs/licenses
for f in LICENSE NOTICE README.md; do [ -f "$f" ] && cp "$f" "$DEST/$f"; done
cp docs/OPEN_RFACTOR.md "$DEST/OPEN_RFACTOR.md" 2>/dev/null || true
cp docs/WINDOWS_RELEASE.md "$DEST/WINDOWS_RELEASE.md" 2>/dev/null || true

# Default rfpc.ini (same template as build_pc.ps1, engine-only)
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

# Build metadata
ALLOW_DIRTY_ARG=""
[ "$ALLOW_DIRTY" -eq 1 ] && ALLOW_DIRTY_ARG="--allow-dirty"
./scripts/release_provenance.sh --out "$DEST/BUILD_INFO.txt" --name "$OUT_NAME" --mode "$MODE" \
  --builder "linux-cross-zig" --toolchain "zig cc cross-compile to Windows x64 (see the build log); glslang/SPIRV-Tools DLLs are zig-built and dynamically loaded" \
  --exe "$DEST/rfpc.exe" $ALLOW_DIRTY_ARG

# Zip (python fallback)
python3 - <<'PY' "$DEST" "$ZIP"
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

ELAPSED=$(( $(date +%s) - START ))
SIZE=$(du -sb "$DEST" 2>/dev/null | awk '{print $1}')
ZSIZE=$(du -sb "$ZIP" 2>/dev/null | awk '{print $1}')
echo "[package] dest=$DEST size_bytes=${SIZE:-?} zip=$ZIP zip_bytes=${ZSIZE:-?} elapsed_s=$ELAPSED"
