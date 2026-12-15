#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

# Verifies a release package before it is published: the zip and its checksum, the expected top-level
# folder, the files a runnable release needs, no stale probe binaries or runtime state, no game assets,
# and a BUILD_INFO that describes the sources really built (commit, dirty state, exe hash).
#
# Usage: $0 [--zip FILE] [--mode quick|normal|full] [--root GAME_ROOT] [--jobs N] [--nice N] [--ionice N]
#   --zip FILE   the package (default dist/open-gtr2-win64.zip; the MSVC one: dist/open-gtr2-win64-msvc.zip)
#   --root DIR   the game installation: --mode normal then runs a clean-extract Wine UI smoke on it
#                (scripts/smoke_gtr2_ui_wine.sh); without it, normal only checks the extracted files.
#   --mode quick  metadata and contents (default normal adds the clean-extract check/smoke)
#   --allow-head-diff  accept a BUILD_INFO whose commit is not HEAD (an older artifact being audited)
set -euo pipefail

MODE=normal
ZIP="dist/open-gtr2-win64.zip"
ROOT=""
NICE_N=10
IONICE_C=3
JOBS=$(nproc 2>/dev/null || echo 4)
ALLOW_HEAD_DIFF=0

# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"

usage() {
  sed -n '2,16p' "$0" | sed 's/^# \{0,1\}//'
  exit "${1:-2}"          # --help exits 0, a bad argument exits 2 (J7)
}
while [[ $# -gt 0 ]]; do
  case "$1" in
    --help|-h) usage 0;;
    --zip) ZIP="$2"; shift 2;;
    --mode) MODE="$2"; shift 2;;
    --root) ROOT="$2"; shift 2;;
    --jobs) JOBS="$2"; shift 2;;
    --nice) NICE_N="$2"; shift 2;;
    --ionice) IONICE_C="$2"; shift 2;;
    --allow-head-diff) ALLOW_HEAD_DIFF=1; shift;;
    *) echo "unknown arg: $1" >&2; usage;;
  esac
done
case "$MODE" in quick|normal|full) ;; *) echo "invalid --mode: $MODE" >&2; exit 2;; esac

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
cd "$REPO_DIR"
[[ -f "$ZIP" ]] || { echo "ERROR: $ZIP not found" >&2; exit 2; }
ZIP_ABS=$(cd "$(dirname "$ZIP")" && pwd)/$(basename "$ZIP")
OUT_NAME=$(basename "$ZIP" .zip)
SUMS="$(dirname "$ZIP_ABS")/$OUT_NAME.SHA256SUMS.txt"
WORK=$(open_gtr2_tmpdir verify-release)
trap 'rm -rf "$WORK"' EXIT

echo "verify: $ZIP mode=$MODE jobs=$JOBS nice=$NICE_N ionice=$IONICE_C"
fail=0
bad() { echo "FAIL: $*"; fail=1; }
ok() { echo "ok: $*"; }

# 1. The checksum file beside the zip, checked the way a user would.
if [[ -f "$SUMS" ]]; then
  if (cd "$(dirname "$ZIP_ABS")" && sha256sum -c "$(basename "$SUMS")" >/dev/null); then ok "checksum $SUMS"; else bad "checksum does not verify: $SUMS"; fi
else
  bad "no checksum file $SUMS"
fi

# 2. Contents: one top-level folder named after the package, the files a runnable release needs.
rc=0
python3 - "$ZIP_ABS" "$OUT_NAME" "$WORK/list.txt" <<'PY' || rc=$?
import sys, zipfile
z = zipfile.ZipFile(sys.argv[1]); want = sys.argv[2]
names = z.namelist()
with open(sys.argv[3], 'w') as f:
    f.write('\n'.join(names) + '\n')
tops = sorted({n.split('/')[0] for n in names})
if tops != [want]:
    print(f"FAIL: top-level entries {tops}, expected [{want}]")
    sys.exit(1)
need = ["rfpc.exe", "BUILD_INFO.txt", "rfpc.ini", "LICENSE", "NOTICE", "README.md", "SDL3.dll"]
missing = [n for n in need if f"{want}/{n}" not in names]
if missing:
    print(f"FAIL: missing {missing}")
    sys.exit(1)
if not any(n.startswith(f"{want}/run/cache/spirv/") for n in names):
    print("FAIL: no run/cache/spirv shader cache")
    sys.exit(1)
print(f"ok: {len(names)} entries, top-level {want}, required files present")
PY
[[ $rc -eq 0 ]] || fail=1

# 3. Nothing that must not ship: other exes, runtime state (run/ outside its cache), game assets.
rc=0
python3 - "$ZIP_ABS" "$OUT_NAME" <<'PY' || rc=$?
import sys, zipfile, fnmatch
z = zipfile.ZipFile(sys.argv[1]); top = sys.argv[2] + '/'
names = [n for n in z.namelist() if not n.endswith('/')]
bad = []
for n in names:
    if n.count('/') == 1 and n.lower().endswith('.exe') and not n.endswith('/rfpc.exe'):
        bad.append(f"extra exe {n}")
    rel = n[len(top):] if n.startswith(top) else n
    if rel.startswith('run/') and not rel.startswith('run/cache/spirv/'):
        bad.append(f"runtime state {rel}")
    if fnmatch.fnmatch(rel.lower(), '*.plr'):
        bad.append(f"runtime state {rel}")
    for ext in ('.gtr', '.scn', '.hdv', '.veh', '.cas', '.gdb', '.mas', '.plr', '.bik', '.dds'):
        if rel.lower().endswith(ext):
            bad.append(f"game asset {rel}")
for b in bad[:20]:
    print("FAIL: " + b)
if bad:
    sys.exit(1)
print("ok: no extra exes, no runtime state outside the shader cache, no game assets")
PY
[[ $rc -eq 0 ]] || fail=1

# 4. BUILD_INFO describes the sources really built: the commit, a clean tree, the exe hash.
INFO="$WORK/BUILD_INFO.txt"
unzip -p "$ZIP_ABS" "$OUT_NAME/BUILD_INFO.txt" > "$INFO" 2>/dev/null || true
if [[ ! -s "$INFO" ]]; then
  bad "no BUILD_INFO.txt in the package"
else
  head=$(git rev-parse HEAD)
  info_head=$(sed -n 's/^source_commit=//p' "$INFO")
  dirty=$(sed -n 's/^dirty=//p' "$INFO")
  exe_sha=$(sed -n 's/^exe_sha256=//p' "$INFO")
  exe_commit=$(sed -n 's/^exe_build_commit=//p' "$INFO")
  if [[ "$dirty" != "false" ]]; then bad "BUILD_INFO dirty=$dirty (a release must be clean): $(sed -n 's/^dirty_paths_sha256=/dirty paths hash /p' "$INFO")"; else ok "BUILD_INFO dirty=false"; fi
  if [[ "$info_head" == "$head" ]]; then ok "BUILD_INFO commit $head is HEAD"
  elif [[ $ALLOW_HEAD_DIFF -eq 1 ]]; then echo "note: BUILD_INFO commit $info_head is not HEAD ($head), accepted by --allow-head-diff"
  else bad "BUILD_INFO commit $info_head is not HEAD ($head)"; fi
  unzip -p "$ZIP_ABS" "$OUT_NAME/rfpc.exe" > "$WORK/rfpc.exe"
  got=$(sha256sum "$WORK/rfpc.exe" | cut -d' ' -f1)
  if [[ -n "$exe_sha" && "$got" == "$exe_sha" ]]; then ok "exe hash $got"; else bad "exe hash $got != BUILD_INFO $exe_sha"; fi
  if [[ -n "$exe_commit" ]]; then
    case "$info_head" in "$exe_commit"*) ok "exe was built from $exe_commit" ;;
      *) bad "exe was built from $exe_commit, BUILD_INFO claims $info_head" ;; esac
  fi
fi

# 5. normal/full: a clean extraction, then optionally the Wine UI smoke on the game root.
if [[ "$MODE" != quick ]]; then
  unzip -q "$ZIP_ABS" -d "$WORK/x"
  EXDIR="$WORK/x/$OUT_NAME"
  if [[ -x "$EXDIR/rfpc.exe" || -f "$EXDIR/rfpc.exe" ]]; then ok "extracts to $OUT_NAME/"; else bad "rfpc.exe missing after extraction"; fi
  if [[ -n "$ROOT" ]]; then
    if "$SCRIPT_DIR/smoke_gtr2_ui_wine.sh" --mode quick --dist "$EXDIR" --root "$ROOT" --timeout 40 --jobs "$JOBS" --nice "$NICE_N" --ionice "$IONICE_C" 2>&1 | tail -3; then
      ok "clean-extract Wine UI smoke"
    else
      bad "clean-extract Wine UI smoke"
    fi
  else
    echo "note: --root not given: no Wine smoke of the extracted package"
  fi
fi

if [[ $fail -ne 0 ]]; then
  echo "verify: FAIL $ZIP"
  exit 1
fi
echo "verify: PASS $ZIP"
