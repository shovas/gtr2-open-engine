#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0

set -euo pipefail
# Extract a minimal mapped set of x64 SDK 7.1 import libs from the official Microsoft ISO.
# Source ISO: GRMSDKX_EN_DVD.iso (Windows SDK 7.1 x64).
# No sudo required. Uses 7z + llvm-readobj/llvm-nm.
ISO_URL="https://download.microsoft.com/download/F/1/0/F10113F5-B750-4969-A255-274341AC6BCE/GRMSDKX_EN_DVD.iso"
# Scratch locations: TMPDIR-aware, empty/unset -> /tmp (scripts/lib_scratch.sh).
# shellcheck source=scripts/lib_scratch.sh
. "$(dirname "${BASH_SOURCE[0]}")/lib_scratch.sh"
SCRATCH="$(open_gtr2_scratch)" || exit 1
# WORK keeps the downloaded ISO between runs (a cache, so state, not a mktemp dir).
WORK="${1:-$SCRATCH/sdk7-work}"
OUT="${2:-$SCRATCH/sdk7-x64lib2}"
# TMPDIR is shared and hard-capped: the ISO plus its extraction is ~2 GiB.
open_gtr2_check_free 2147483648 "the SDK7 ISO download and extraction" || exit 2
# Clean the extraction intermediates as we go (~1 GiB of cabs) - only the ISO, which is
# kept so a re-run does not download it again, and $OUT are wanted afterwards.
trap 'rm -rf "$WORK/cabs" "$WORK/all" "$WORK/amd64"' EXIT
LLVM_NM="${LLVM_NM:-$HOME/opt/llvm-mingw-20241015-ucrt-ubuntu-20.04-x86_64/bin/llvm-nm}"
LLVM_READOBJ="${LLVM_READOBJ:-$HOME/opt/llvm-mingw-20241015-ucrt-ubuntu-20.04-x86_64/bin/llvm-readobj}"
mkdir -p "$WORK" "$OUT"
ISO="$WORK/GRMSDKX_EN_DVD.iso"
if [[ ! -f "$ISO" ]]; then
  echo "[sdk7] downloading ISO..."
  curl -L -o "$ISO" "$ISO_URL"
fi
rm -rf "$WORK/cabs" "$WORK/all" "$WORK/amd64"
mkdir -p "$WORK/cabs" "$WORK/all" "$WORK/amd64"
7z e -y -o"$WORK/cabs" "$ISO" 'Setup/WinSDKBuild_amd64/WinSDKBuild_amd64.msi' 'Setup/WinSDKBuild_amd64/cab*.cab' >/dev/null
for c in "$WORK"/cabs/cab*.cab; do 7z e -y -o"$WORK/all" "$c" >/dev/null; done
python3 - "$WORK/all" "$WORK/amd64" "$OUT" "$LLVM_READOBJ" "$LLVM_NM" <<'PY'
import os,subprocess,shutil,sys
src,amd64,out,readobj,nm=sys.argv[1:6]
want={'Kernel32.Lib':['ExitProcess'],'User32.Lib':['MessageBoxA','CreateWindowExA'],'Gdi32.Lib':['GetStockObject'],'Shell32.Lib':['ShellExecuteA'],'Ole32.Lib':['CoCreateInstance'],'OleAut32.Lib':['SysAllocString'],'Advapi32.Lib':['RegOpenKeyExA'],'Rpcrt4.Lib':['UuidCreate']}
os.makedirs(out,exist_ok=True)
for fn in os.listdir(src):
    p=os.path.join(src,fn)
    try:
        r=subprocess.run([readobj,'--file-headers',p],capture_output=True,text=True,timeout=5)
    except: continue
    if 'IMAGE_FILE_MACHINE_AMD64' in r.stdout:
        shutil.copy2(p,os.path.join(amd64,fn))
for fn in sorted(os.listdir(amd64)):
    p=os.path.join(amd64,fn)
    try:
        r=subprocess.run([nm,'-g',p],capture_output=True,text=True,timeout=10)
    except: continue
    t=r.stdout
    for name,syms in list(want.items()):
        if name in os.listdir(out): continue
        for sym in syms:
            for line in t.splitlines():
                parts=line.strip().split()
                if len(parts)>=3 and parts[-1]==sym and parts[-2]=='T':
                    shutil.copy2(p,os.path.join(out,name))
                    print('FOUND',name,'<-',fn)
                    break
            else: continue
            break
print('mapped',len(os.listdir(out)))
PY
echo "[sdk7] libs in $OUT"
