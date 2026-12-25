# AP1 Tier-1 Evidence — Optional File-Backed `plat_telem_map()` (`OPENGTR2_TELEMAP_FILE`) (2026-12-24)

**Status:** **DONE (verified across all 3 modes under Wine + native Linux `mmap()`).**
**Plan reference:** `docs/MISSION.md` (2026-12-24b queue item 1), `docs/WORKER_UNBLOCK_BLUEPRINTS.md` (Blueprint 6 / B10).

## Regression Found & Fixed from `32e4df7`

Audit of `32e4df7` (`platforms/pc/src/platform/plat_pc.c`) caught three defects:
1. **Broken Wine `$rFactorShared$` named mapping:** `32e4df7` created a separate unnamed file mapping (`s_telem_filemap`), returned its view to `game/rfmap.c`, and discarded `(void)MapViewOfFile(s_telem, ...)`. Because `rfmap.c` only writes to the returned pointer, `$rFactorShared$` remained all zeros, breaking `tools/telemread.exe` and Win32 Wine readers.
2. **Unconditional `<port_dir>/rfmap.bin`:** ignored `OPENGTR2_TELEMAP_FILE`.
3. **Per-frame `MapViewOfFile` VA leak (2× per frame):** `race_test_rfmap_frame()` calls `plat_telem_map()` every frame; neither view nor handle was cached or closed at exit.

## Implementation (`platforms/pc/src/platform/plat_pc.c`)

- **Single named section:** When `OPENGTR2_TELEMAP_FILE` is set to a non-empty path (accepting either Win32 `Z:\...` or POSIX `/...` paths under Wine), `telem_open_backing_file()` opens/creates the file with `FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE`, sizes it via `SetFilePointerEx` + `SetEndOfFile` to exact `bytes` (`39,647`), and passes that file handle directly to `CreateFileMappingA(g_telem_file, NULL, PAGE_READWRITE, hi, lo, name)`.
- **Clean fallback:** If `OPENGTR2_TELEMAP_FILE` is unset/empty or file open/sizing/mapping fails, any partial handle is closed and `plat_telem_map()` falls back to `CreateFileMappingA(INVALID_HANDLE_VALUE, ..., name)`.
- **Zero-leak lifetime:** `g_telem_view` is mapped once and cached across frames; `telem_map_close()` runs in `plat_exit()` to unmap the view and close section + file handles.

## Live Verification (GTR2 `4Imol`, `03064_NGT_PORSCHE_GT3.car`, `rfmap`, `quitafter=14`, Wine + GTX 1060 Vulkan)

Raw outputs: `${TMPDIR:-/tmp}/open-gtr2/evidence/ap1_verify_20261224/`.

| Case | `OPENGTR2_TELEMAP_FILE` | Stray `<port_dir>/rfmap.bin` | Wine `telemread.exe` (`$rFactorShared$`) | Native Linux `mmap()` |
|---|---|---|---|---|
| **valid** | `${TMPDIR:-/tmp}/open-gtr2/evidence/ap1_verify_20261224/rfmap_live.bin` | `none` | **PASS** — `sizeof=39647` (exact v2), 200 rows, `et=1.283..14.000`, `Imola, 2004 FIA GT Championship Round 8`, `03064_NGT_PORSCHE_GT3` | **PASS** — `file_size=39647`, 120 samples, **68 unique live `currentET` values (`0.500..14.000`)**, same track & vehicle |
| **invalid** | `/nonexistent_ap1_xyz_dir/rfmap.bin` | `none` | **PASS** — clean fallback to named map, `sizeof=39647`, 200 rows, `et=1.000..14.000` | N/A (fallback) |
| **unset** | unset | `none` | **PASS** — standard named map, `sizeof=39647`, 200 rows, `et=1.183..14.033` | N/A |
