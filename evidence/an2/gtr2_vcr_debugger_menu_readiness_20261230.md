# Original owned Imola replay path and stream-mode trace (2026-12-30)

One guarded original GTR2 WineDbg run used a writable test copy with the read-only owned Imola replay staged at `ReplayData/Imola.Vcr` (source SHA-256 `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3`). Offline menu OCR accepted three retained main-menu images and rejected two debugger splash images. This run reached the main menu at 45.89 s, the Replay Studio page at 50.65 s, and a visibly selected yellow Imola row with enabled PLAY at 54.02 s. A fresh screenshot-bound independent review approved the single PLAY click at 76.97 s. No post-PLAY screenshot was requested by this trace.

The owned PE SHA-256 was `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`. WineDbg `info files` placed preferred `.text` at `0x00401000` and runtime `.text` at `0x00311000`, so the breakpoint delta was `-0x000f0000`. Five sequential breakpoint hits completed by 78.41 s:

| PE VA | Runtime VA | Observation |
| --- | --- | --- |
| `0x004a53ad` | `0x003b53ad` | Selected-path setter argument `ReplayData\Imola.Vcr`. |
| `0x0052f1c8` | `0x0043f1c8` | Source-open argument is the same full relative path; manager mode field is 2. The staged test-copy file hash still matched the owned source. |
| `0x0052f2df` | `0x0043f2df` | Copy destination argument `ReplayData\__vcr.tmp`. |
| `0x0052f0d7` | `0x0043f0d7` | Reader-entry stream argument `0x02730714`. |
| `0x00527010` | `0x00437010` | Gate stream is the same `0x02730714`; vtable is the expected relocated `0x005be434`, backend pointer `0x032644d8`, stream mode `[+0x14] = 1`, stored desired position `[+0x54] = 45`. |

The raw `path_mode_verdict.json` records these values. The stream mode 1 is **not** the reader's separate magic/version branch selector. The stored desired position is **not** an observed effective logical cursor. The run does not prove the gate result, first frame, time advance, copied-stream layout at read time, or original-file playback fidelity.

After the run, the writable test copy's pre-existing `ReplayData/__vcr.tmp` had a modification time inside this run and length 147,372 bytes. A private snapshot is under the external bundle's `postrun/`. Gzip-decompressing the owned Imola source also yields 147,372 bytes; the two byte arrays differ only at offset 38 (owned decoded `0x04`, postrun temp `0x00`). Because no pre-run temp hash was retained, this is a postrun structural observation with strong timing and path context, not a fully controlled before/after attribution. The private `postrun/POSTRUN_SHA256SUMS` manifest has SHA-256 `0482b09c82e94892e738b42e59e831c3053ce28130a4d1f30b2598e7591a5b49`; no proprietary bytes are tracked.

The run exited successfully after 78.90 s with three root screenshots. The exact GTR2 process was terminated; the writable Imola fixture and profile were restored. An independent postcheck matched all nine pinned input hashes and metadata, ReplayData mode `0555`/mtime, no GTR2 process/window and no runtime lock. The external raw bundle is `../open-gtr2-evidence/an2_vcr_debugger_menu_readiness_20261230.uo363W/`; its 80-file `RUN_SHA256SUMS` SHA-256 is `5fdf6f092b5cf92f3d7201bd75280c18cfb8a55a4df8a4ea3e22803e781c8a8b` and verifies from that directory. The postrun copy is a separate supplement, not in the original 80-file run manifest.

Next discriminator: inspect only the mode-1 stream backend's seek/read/position contract and the selected destination's logical offset at the gate. The observed desired 45 and postrun raw `IRSR` at 45 make that offset plausible, but do not justify a GTR2 reader implementation or a first-frame claim.
