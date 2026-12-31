#!/usr/bin/env bash
set -u
export LC_ALL=C
workdir=$1
parent_ns=$2
mountpoint=$workdir/mount
mkdir -m 700 "$mountpoint" || exit 10
mounted=0
cleanup() {
    rc=$?
    trap - EXIT
    if (( mounted )); then
        if umount "$mountpoint"; then echo 'CLEANUP_UNMOUNT=ok'; else echo 'CLEANUP_UNMOUNT=failed'; rc=99; fi
    fi
    exit "$rc"
}
trap cleanup EXIT
namespace=$(readlink /proc/self/ns/mnt) || exit 11
printf 'NAMESPACE=%s\n' "$namespace"
if [ -z "$namespace" ] || [ -z "$parent_ns" ] || [ "$namespace" = "$parent_ns" ]; then
    echo 'VERDICT=namespace-not-isolated'
    exit 12
fi
if ! mount -t tmpfs -o size=16M,nosuid,nodev,noexec tmpfs "$mountpoint"; then
    echo 'VERDICT=mount-denied'
    exit 20
fi
mounted=1
echo 'MOUNT_CREATED=1'
info=$(findmnt -rn -o TARGET,FSTYPE,OPTIONS --mountpoint "$mountpoint") || exit 21
printf 'MOUNT_INFO=%s\n' "$info"
case "$info" in "$mountpoint tmpfs "*) ;; *) echo 'VERDICT=wrong-mount'; exit 22;; esac
for option in nosuid nodev noexec; do
    case ",$info," in *",$option,"*|*" $option,"*) ;; *) echo "VERDICT=missing-$option"; exit 23;; esac
done
bytes=$(df -B1 -P "$mountpoint" | awk 'NR==2 {print $2}')
if [ "$bytes" != 16777216 ]; then echo "VERDICT=wrong-size:$bytes"; exit 24; fi
mkdir "$mountpoint/one" "$mountpoint/two" || exit 25
if ! dd if=/dev/zero of="$mountpoint/one/a" bs=1048576 count=9 conv=fsync status=none; then
    echo 'VERDICT=first-write-failed'; exit 26
fi
err=$(dd if=/dev/zero of="$mountpoint/two/b" bs=1048576 count=8 conv=fsync status=none 2>&1)
rc=$?
if [ "$rc" -eq 0 ]; then echo 'VERDICT=aggregate-limit-not-enforced'; exit 27; fi
case "$err" in *'No space left on device'*) ;; *) echo "VERDICT=other-write-failure:$err"; exit 28;; esac
first=$(stat -c %s "$mountpoint/one/a") || exit 29
second=$(stat -c %s "$mountpoint/two/b") || exit 30
printf 'FILE_BYTES=%s,%s\n' "$first" "$second"
if [ "$first" != 9437184 ] || [ "$second" != 7340032 ]; then echo 'VERDICT=unexpected-byte-count'; exit 31; fi
df -B1 -P "$mountpoint" || exit 32
echo 'VERDICT=aggregate-enospc-observed'
