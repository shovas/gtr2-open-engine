# The GTR2 fidelity gap list — the master "what is still unfaithful" record

## What it is
`evidence/y1_fidelity_gaps.md` (~18 KB, machine-local under `${TMPDIR:-/tmp}/open-gtr2/evidence/`,
**mirrored to `$HOME/open-gtr2-backups/evidence-2026-12-15/`** with the SHA-256 manifest — AG1) is
the full spec↔code sweep behind mission workstream **Y1**: 12 specification files carrying
material/texture/UV rules read against the implementation (`gmt.c`, `matreg.c`, `spin_textures.c`,
`track_textures.c`, `shaders.c`, `image.c`, the Vulkan backend), each row with its spec citation,
code site, fixability, test method and priority. It is the closest thing this project has to a
master list of remaining unfaithfulness.

## The shape of the list
- **A1–A13** — a rule the spec states that the code does not implement.
- **B1–B12** — code behavior with no spec backing (some deliberate port choices, some guesses).
- **C** — code markers/notes worth tracking.
- **Dispositions section** (AD3/AD4, 2026-12-15) — every remaining row's fix/record/not-ours verdict.
- **AD4 inventory section** — the two never-inventoried port-TODO schedules
  (`spec_modeles_voiture.md:1197`, `spec_pages_osc.md:853` T1–T9) with per-item dispositions.

## Status: every row dispositioned; Y1 CLOSED 2026-12-15
- **Fixed and re-verified:** A1 (stage mip-filter flags — live in installed content, gate smokes
  green), A2 (the `w68` mip cap — see `gtr2-texture-pipeline.md`), B1 (track texture search order —
  see the same topic), B3 (the uv_set rank rule — 8,368-material scan).
- **B2 (no GTR2 GMT spec; heuristic material parser) → milestone + AE1:** the clean-room layout
  analysis (`gtr2-gmt-format.md`) then the decoded implementation, **verified 2026-12-15**
  (gate 3/3 + census diff 569/569 re-decoded).
- **Measured-zero:** A3 (no installed stage carries flag `0x100` — mechanism documented, impl
  deferred until content needs it).
- **Recorded / external:** A4 (lose-the-GMT rule — needs the user's call), A6 + B11 (stated in
  `CAPABILITIES.md`), A9 (texanim modes 1–4 only; mode 6 unported), A12 (spec-side conflict —
  `bucket_of` is de-facto, no change without game evidence), B12 (ChromaKey conditional), the
  rest as recorded in the Dispositions section; pixel-level parity stays external (no capture
  host).

## How to use it
- "Is X still wrong?" → read the list's row + its Dispositions entry first; cite the row, not a
  memory of it.
- The list lives in evidence (deliberately uncommitted, discipline §9) — the **mirror** is the
  durable copy; this topic is the index into it.
- New fidelity findings append rows here rather than scattering across docs.

## Cross-references
- Mission **Y1** (closed) and **AE1** (closed) in `docs/MISSION.md`; `gtr2-gmt-format.md` (B2's
  topic), `gtr2-texture-pipeline.md` (A1/A2/B1's topic); INDEX's "GTR2 GMT material tail" row
  (keywords: gap list, fidelity gaps, y1_fidelity_gaps).
