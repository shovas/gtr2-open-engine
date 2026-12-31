# Sized tmpfs feasibility — 2026-12-31

A single independently reviewed **no-Wine, no-game** attempt tested an unprivileged user and private mount namespace with a 16 MiB tmpfs (`nosuid,nodev,noexec`). Resources were checked beforehand: the shared scratch mount had 8.1 GiB free and the project scratch root was 29.0 GiB, below the 32 GiB soft threshold. The fixture used two distinct subdirectories and a 27-second controller deadline. No game install was accessed.

The controller and fixture are retained beside this record: `sized_tmpfs_feasibility_20261231/controller.py` SHA-256 `0799d54fede978e18bfe28a39b6d9345343f842f419cc8f9c2799dff65afb07b`; `fixture.sh` SHA-256 `e642fa0b6e83368596dbad285a2893319a79ff5b9e95cb988461fe7d31e81566`. The controller was invoked once with `python3 <private-workdir>/controller.py`; it spawned `unshare --user --map-root-user --mount --propagation private` and checked that the child mount namespace differed before mounting. Paths below are redacted as `<work>` for portability; this is a transcribed tool result, not a separately captured raw log. The independent reviewer could not verify the result from a retained raw artifact.

```text
NAMESPACE=mnt:[4026535857]
MOUNT_CREATED=1
MOUNT_INFO=<work>/mount tmpfs rw,nosuid,nodev,noexec,relatime,seclabel,size=16384k,...
FILE_BYTES=9437184,7340032
tmpfs total=16777216 used=16777216 available=0
VERDICT=aggregate-enospc-observed
CLEANUP_UNMOUNT=ok
CONTROLLER_RC=0 TIMEOUT=False OUTPUT_OVERFLOW=False
CONTROLLER_NAMESPACE=mnt:[4026535857] PARENT_NAMESPACE=mnt:[4026531841] REMAINING=[] UNKNOWN=[] CENSUS_OVERFLOW=False HOST_MOUNTED=False MOUNTINFO_UNKNOWN=False
CONTROLLER_CLEANUP=verified
```

The fixture checked that the second write failed with ENOSPC. Its 9 MiB and 7 MiB files jointly filled the 16 MiB mount. Unmount acknowledgment and the controller's point-in-time same-UID process/namespace and parent mount checks were clean; its recovery marker was removed. This demonstrates a sized aggregate bound **only for writes to that synthetic mount**. It does not bound other writable paths, inherited descriptors, logs, Wine prefixes or helpers; the census cannot prove no escaped/racing helper or cleanup under guardian death. Card94's full output containment, helper identity and cleanup review remain unmet, and this result authorizes no Wine or game launch.
