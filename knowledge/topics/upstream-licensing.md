# Upstream licensing: Open-rFactor 0.8.1 is MPL-2.0, our 0.8.0 baseline stays GPL

_Audited 2026-12-11. Evidence-based project analysis, not legal advice._

**Decision (2026-12-11): Option B — rebase onto 0.8.1 so the codebase becomes MPL-2.0 — plus CC BY-SA 4.0
for documentation/knowledge/art.** Tracked as `docs/MISSION.md` workstream P (P1 measurement done, P2 asset
tracking fixed in `21567f4`, P3 merge → P4 relicense → P5 gates → P6 closeout). **P3–P5 completed 2026-12-11** (workstream P): the tree is MPL-2.0 and the 0.8.1 rebase is complete — the mid-transition caveat no longer applies.

## Summary

- Upstream `retromodding90/Open-rFactor` **0.8.1 (`ec971ca`, tag `v0.8.1`)** relicensed the engine to
  **MPL-2.0** — but **0.8.0 and earlier "stay" GPL-3.0-or-later + NOTICE section 7** (upstream's own words,
  quoted below). Our imported baseline is **0.8.0 (`152bfc8`)**, so **everything we inherited stays
  GPL-3.0-or-later**; the MPL-2.0 offer does not reach our copies.
- **License map of our tree (measured 2026-12-11):** 833 tracked files = **773 inherited from 0.8.0**
  (728 byte-identical, **45 modified by us**) + **60 our own** + 48 upstream files we removed.
  **93 % of the repository is Open-rFactor-derived** — "we didn't copy anything" is not available as a
  position (the clean-room rule is about the *game's* code, not Open-rFactor).
- **The exe decides the question for code:** `rfpc.exe` links the engine (`cmake/sources.cmake`), so the
  binary is a GPL-3.0-or-later work. Any "our own license" for code linked into it must be
  GPL-compatible; Creative Commons is not recommended for software code (CC's own guidance) and is only
  apt for docs/knowledge/art.
- **Audit finding (compatible, but mislabelled):** `game/jca_tables_gpl2.c` is linked into the exe and
  its header claims plain "GPLv2". The actual origin, wtcced 0.3.5 by Luigi Auriemma, is
  **GPL-2.0-or-later** ("either version 2 of the License, or (at your option) any later version" —
  `wtcced.c`/`utils.c` headers), and the Blowfish P/S tables come from Bruce Schneier's reference code
  via di-mgt.com.au, whose note in `wtcced/blowfish.c` says **"This code may be freely distributed."**
  → no GPL-2-only conflict; the header (and optionally the filename) should say GPL-2.0-or-later.
- **Options:** A) keep the code GPL-3.0-or-later and put CC on docs (recommended, no code relicensing);
  B) rebase onto 0.8.1 to make the codebase MPL-2.0 (major: upstream changed 787 files and split code
  into new files, plus our GTR2 divergence and every gate re-run); C) dual-license only our 60 own files
  "GPL-3.0-or-later OR MPL-2.0" (the exe stays GPL either way). **Decided: Option B (2026-12-11) - see the decision note below.**

## Upstream 0.8.1 facts (quotes)

- `LICENSE` = full Mozilla Public License Version 2.0 (16 726 B).
- `NOTICE`: *"… subject to the terms of the Mozilla Public License, version 2.0 (MPL-2.0, the file
  LICENSE), **from version 0.8.1 on**. Each of its files says so by its line
  `SPDX-License-Identifier: MPL-2.0` … Right after that line, each file carries its copyright notice,
  `Copyright (c) 2026 retromodding90 and the Open-rFactor contributors`; the licence's section 3.4
  forbids removing or altering it in the sources, so **a file taken from Open-rFactor keeps it** …"*
- *"**The versions up to and including 0.8.0 were released under the GNU General Public License,
  version 3 or (at your option) any later version, with the additional terms of their NOTICE, and stay
  so.** The author of the engine's files, retromodding90, changed the licence of the versions that
  follow."*
- Name rule (from the new NOTICE): a modified version does not present itself as a version of
  Open-rFactor; it may say what it was made from ("modified from Open-rFactor, by retromodding90",
  with the URL); `game/project.h`'s `PROJECT_MODIFIED` is the mechanism — **ours is `"Open-GTR2"`**
  (applied 2026-12-11, commit `53526b8`; log line verified by smoke).
- MPL-2.0 §3.3 (Larger Work, read from the shipped LICENSE): a combination may be distributed under
  your terms provided the Covered Software also complies with the MPL; when the combination includes
  Secondary Licensed works and the Covered Software is not "Incompatible With Secondary Licenses",
  the Covered Software may additionally be distributed under those Secondary Licences — upstream
  summarises: *"its files may be used in a work under the GNU licences as the MPL's section 3.3
  allows"* (one-way MPL → GPL).
- Measured in the 0.8.1 tree: **0 files** in `game/` carry `SPDX-License-Identifier: GPL-3.0-or-later`,
  **477** carry `MPL-2.0` (our tree: 283 carry `GPL-3.0-or-later`).
- Also new in 0.8.1 (relevant to any future sync): `THIRD_PARTY_NOTICES.md` rewritten for MPL (+ "Impact
  Wrench" CC BY 4.0, 100STYLE dataset CC BY 4.0, CMU mocap terms, `docs/THIRD_PARTY_CONTENT.md`),
  `.gitattributes` binary rules, workflow edits (`build-check.yml` +15, `build-pc.yml` +1),
  `docs/PORTING.md` +2844, new `docs/specs/exe_map.md`, new `tools/pitcrew/*`, `tools/spin_preview.py`
  removed (0.8.0 had it, 0.8.1 does not; it is one of upstream's private-repository tools and is absent here too),
  and code split into new files (`game/mbody_unrolled.c` 4347 lines, `game/spin_load.c`,
  `game/simmath_trig.c`, `game/ai_tick.c`, `game/track_draw.c`,
  `platforms/pc/src/vulkan/vk_prog_glsl.c`).

## Our license map (measured 2026-12-11)

| Group | Count | License |
|---|---|---|
| Inherited from 0.8.0, byte-identical | 728 | GPL-3.0-or-later + §7 |
| Inherited, modified by us | 45 | GPL-3.0-or-later + §7 (our edits are derivatives of GPL files) |
| Our own (18 `scripts/`, 18 `knowledge/`, 7 `docs/`, 4 `packs/licenses/`, 3 `tools/` (jca python), 3 `game/` (jca*), 1 `platforms/` (`plat_pc_fatal.c`), 1 `.githooks/`, 8 top-level docs) | 60 | Ours to choose; code must be GPL-compatible to stay in the exe |
| Upstream files we removed | 48 | n/a |

Method: `git ls-files` vs `git ls-tree -r --name-only 152bfc8` + `cmp` per common path; working files
under `${TMPDIR:-/tmp}/open-gtr2/license-audit/`.

## Obligations already met (2026-12-11)

- `LICENSE` (GPL-3.0 text with the §7 preamble), `NOTICE` rewritten to state the imported baseline and
  how the terms are met, `PROJECT_MODIFIED "Open-GTR2"` in the log, third-party map
  `THIRD_PARTY_NOTICES.md`, zero game assets tracked, single anonymized author identity.

## The A/B/C decision list (all completed under Option B — see the decision note below)

1. Correct `game/jca_tables_gpl2.c`'s header (wtcced = GPL-2.0-or-later; tables = Schneier's reference
   "freely distributed"); optionally rename the file (it lives in `cmake/sources.cmake:39-40`).
2. Add `SPDX-License-Identifier: GPL-3.0-or-later` to `game/jca.c` and `game/jca.h` (our files, currently
   no SPDX line).
3. Add an explicit license map to `NOTICE`/`README.md` (code / docs / assets / third-party) and note
   upstream's 0.8.1 MPL relicense and why this repository remains GPL (its baseline predates it).
4. Choose the CC flavor for docs/knowledge (CC-BY-SA-4.0 recommended) and record it.
5. Option B only if MPL-for-code is a hard requirement — treat as a project-sized task.

**Decided: Option B (2026-12-11) — the rebase onto 0.8.1 was executed (workstream P) and the four
items above were done under it, with these corrections to what they assumed:**

- The tree is now **MPL-2.0** (654 files carrying `SPDX-License-Identifier: MPL-2.0`), so item 3's
  "why this repository remains GPL" no longer applies; `README.md`'s legal section and `NOTICE` state
  the map (code MPL-2.0, docs/knowledge CC BY-SA 4.0, files that say otherwise keep their own terms).
- Item 1 done, with the provenance verified against the wtcced sources themselves: the S-tables are
  `wtcc_bf.h`'s `wtcc_bf_key[3][4096]` (first 1024 words of each), the version keys are `wtcced.c`'s
  `ver01/23/45/67_key` byte for byte, and the P-array is both `wtcc_bf.h`'s `bfp[]` and pi's hex
  digits (computed with Machin's formula: evidence `p4_jca_pi_verification.txt`). wtcced's headers read
  "version 2 ... or (at your option) any later version", so the file and the jca tools are
  **GPL-2.0-or-later** (not the plain "GPLv2" the old header claimed, and not GPL-3.0). The file keeps
  its name: renaming it would move it in `cmake/sources.cmake` for no gain.
- Item 2 done as `SPDX-License-Identifier: MPL-2.0` on `game/jca.c` and `game/jca.h` — they are this
  project's own reader (the wtcced-derived data stays separate in `jca_tables_gpl2.c`), and MPL is what
  P4 set for our own code files.
- Item 4 done: CC BY-SA 4.0, recorded in `NOTICE` and `README.md`.
- New this pass: `THIRD_PARTY_NOTICES.md` had **no JCA row at all** — it has one now (GPL-2.0-or-later
  beside the engine's MPL files, which MPL 3.3 allows).

## Sources / retrieval context

- `/home/agentshare/isimotor/Open-rFactor/` — clone of the public upstream; `pull --rebase` moved it
  `152bfc8` → `ec971ca` on 2026-12-11 13:59 (perms were 600/400 after the update, fixed by the user
  2026-12-11). Remote: `https://github.com/retromodding90/Open-rFactor`.
- Public clone on this host: `${TMPDIR:-/tmp}/open-gtr2/reference/Open-rFactor` (HEAD `ec971ca`,
  tag `v0.8.1`).
- wtcced 0.3.5: `${TMPDIR:-/tmp}/open-gtr2/wtcced/` (from `http://aluigi.altervista.org/papers/wtcced.zip`,
  fetched 2026-12-11): `wtcced.c`/`utils.c` GPL-2-or-later headers, `blowfish.c` di-mgt/Schneier note,
  P-array in `wtcc_bf.h`.
- Our tree: `cmake/sources.cmake:39-40` (jca linked), `game/fsutil.c:318-321` (callers), measurements in
  `${TMPDIR:-/tmp}/open-gtr2/license-audit/`.

## Uncertainties

- Whether wtcced's `wtcc_bf.h` itself carries a licence header — **answered 2026-12-15: it carries none** (the
  file begins directly with `static const UWORD32 bfp[]`; checked at `/tmp/open-gtr2/wtcced/wtcc_bf.h`). The
  corrected provenance statement should still cite both the di-mgt "freely distributed" note and wtcced's
  GPL-2.0-or-later headers elsewhere in the tool.
- GPL-2.0-or-later code inside a GPL-3.0-or-later binary is lawful by the "or later" election; a
  professional opinion is advisable before any commercial use. **(Stays external — recorded.)**

## AQ1 resolution — JCA tables excluded from default builds (2026-12-24)

- **Corpus check (tested, 2026-12-23):** scanning all **3,985 files** in `GTR2Steam` found **0 files**
  carrying `JCA_MAGIC` (`0xFFFFB10F`). JCA encryption belongs to Race 07 / GTR Evolution (2007+), not
  retail GTR2; the single engine caller is `game/fsutil.c:318`.
- **Build boundary (tested, 2026-12-24):**
  - CMake (`88ac4eb`, `platforms/pc/CMakeLists.txt`, `cmake/sources.cmake`, `game/fsutil.c`):
    `option(RFV_ENABLE_JCA ... OFF)` excludes `game/jca.c` and `game/jca_tables_gpl2.c` by default.
  - MSVC (`scripts/build_pc_msvc_full.sh`): mirrors the same default (`RFV_ENABLE_JCA=0`), skipping
    `game/jca.c` and `game/jca_tables_gpl2.c` and recording `jca_enabled=0` in `BUILD_INFO`.
- **Distribution consequence:** default Zig and MSVC `rfpc.exe` binaries compile/link **zero**
  GPL-2.0-or-later JCA code and remain pure **MPL-2.0** (with dynamically loaded LGPL-2.1 FFmpeg DLLs
  in the Zig build and permissible runtime DLLs per `THIRD_PARTY_NOTICES.md`). Opting in via
  `-DRFV_ENABLE_JCA=ON` (or `RFV_ENABLE_JCA=1`) is explicitly documented as a combined
  GPL-2.0-or-later build under MPL-2.0 §3.3.
- **Standalone tools:** `tools/third_party/jca/` stays clearly labelled GPL-2.0-or-later as separate
  developer scripts, never linked into `rfpc.exe`.
