# Card82 corrected input-to-pose PREPARE: shared-scratch stop

## Scope and result

Card82 planned a new bounded zero-AI port run after Card81's verified display-name guard mismatch. Its intended route was a focused 100 ms left-Alt Shift Up (`Alt_L`, Controller `(0,56)`) and telemetry gear 0→1 readback before any A pulse, followed by Card81's guarded acceleration, rolling-steer and stop sequence. **No Card82 PREPARE was sealed and no Card82 game/runtime launch or input occurred.** The preparation stopped at the repository's shared-filesystem guard after the private stage was copied.

## Preparation evidence

At clean repository HEAD `d534da3f4395c70daf8c7cb94d81d1045b6151e8`, read-only checks confirmed the current display-name comparison, the pinned Shift Up binding and the current copied profile/controller. A private stage of 879,804,060 bytes (2,411 regular files and 30 symlinks) was created after `open_gtr2_check_free` passed. Its staged-file manifest SHA-256 was `320a735078480d065bc7f4b9bce51855ef8631a70f5da248ffc8b1e2865e4ac3`; its symlink-map SHA-256 was `bc140327f0d982305a0832cc8c928d083d6315c190718c6d748a406cf05028d6`. Stage file hashes and symlink targets verified. Pinned test-copy/profile/reader checks passed (23 equivalence and seed inputs); all 5 runtime-tool pins passed; the binding check passed including Shift Up/A/Z/comma/period.

The required post-stage `scripts/check_limits.sh --mode quick` failed: `${TMPDIR:-/tmp}` was at **90% used** with **6.3 GiB free**, marked `CRITICAL: the shared mount is nearly full - clean your own stale files` and `FAIL - do not launch heavy jobs`; `${TMPDIR:-/tmp}/open-gtr2` state was 31.1 GiB against the 32 GiB soft limit. Exact retained output is in private bundle `../open-gtr2-evidence/an2-player-input-pose-corrected.q8f8dtb_/PREPARE.limits_check.txt` (SHA-256 `eea6de037b9791571423e29f7c64649354d397688dbe922099fe678c2de6d367`). The source-equivalence check was not a substitute for the failed resource gate, so no run was attempted.

Only the unlaunched stage created for this preparation was removed. After cleanup, `df` showed 7,606,890,496 bytes free and 89% used. The runtime lock and X :77 lock were absent, :77 was unreachable, and the repository remained clean at the same HEAD. The private working bundle remains at `../open-gtr2-evidence/an2-player-input-pose-corrected.q8f8dtb_`; it is **unsealed** because the required post-stage limit check failed and its referenced stage was removed. No Card82 final PREPARE SHA or run manifest exists. Do not treat its copied Card81 PREPARE readback as a Card82 seal.

## What is and is not established

This is a resource-preflight stop only. It says nothing about whether the `Alt_L` pulse reaches the game's Shift Up binding, whether gear changes 0→1, or whether throttle/steer/brake telemetry responds. Card81's prior one-run result remains separate: its map was filled, but it stopped before input on the incorrect `4Imol` versus GDB TrackName comparison. No new runtime or input observation was collected here.

## Reconsideration

Reopen Card82 preparation only when the shared scratch filesystem is below the `check_limits` refusal threshold and the post-stage check passes. Restage into a fresh secure random directory, rerun and seal all PREPARE checks, then obtain independent controller review and the coordinator's GO before any launch. Preserve the one-launch/no-retry Card82 limit.

## Bounded scratch recovery (coordinator)

The six inactive, owned AO4 private runtime copies named in the mission were copied with metadata to `../open-gtr2-evidence/ao4-scratch-archive.hovw0dyc/`. Source and destination inventories matched across 5,880 file/directory/symlink entries, including SHA-256 of every regular file, each symlink target, mode and size. The archive is 1,385,007,599 bytes including its `archive_manifest.tsv`; that manifest's SHA-256 is `0cb3f8ad4a398ad72fd3ee279aab386bff4569f616a5d8a1f9255de07bb655f3`. Only after equivalence and a no-runtime-lock recheck were the six source copies removed. No referenced tracked path named those exact private copies. A subsequent `scripts/check_limits.sh --mode quick` passed with the shared scratch mount at 86% used, about 8.4 GiB free, and project scratch state at 29.0 GiB. This clears the preparation resource prerequisite only; Card82 still needs a fresh, independently reviewed PREPARE and an actual single-run result.
