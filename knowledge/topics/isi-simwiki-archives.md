# The two ISI documentation archives (first bounded index — 2026-12-14)

`PLAN.md:19` ("deep index ISI docs archive / simwiki PDFs / conversion tool internals") gets bounded
passes; this is the first. Both archives are **reference-only, third-party-credited material** — read
for evidence, never copied into this repository (clean-room; see `knowledge/SOURCES.md` for their
rows). Retrieval context: exact paths below, all under the machine-local `/home/agentshare/`.

## 1. ISI-Documentation-Archive — `/home/agentshare/isimotor/ISI-Documentation-Archive/`

A community-collected archive of ISI-engine (rFactor/Automobilista-family) documentation, credited to
its original creators in its `README.md` (read that first for provenance). Layout:

| Path | What it holds | Use for |
|---|---|---|
| `README.md` | provenance + scope (Automobilista-primary, rFactor-secondary) | credit/scope check before citing |
| `General Documentation/Upgrades.ini file.md`, `Gen3_Upgrades.ini` | the upgrades INI's format | garage/upgrades work |
| `Graphics/Vehicle Graphics/Gen File.md` | **the GEN format documented** (plus `MustangGT.gen` + `MustangGT_cockpitinfo.ini` as samples) | Y1's GMT/car-graphics fidelity — how a `.gen` declares meshes/LODs |
| `Physics/Vehicle Physics/HDV File.md` | **the HDV documented** (Bristow/Race Sim Central comments inline) | physics/vehicle config evidence |
| `Physics/Vehicle Physics/Engine File (INI, ENG).md` | **the engine INI documented** | engine/torque behaviour evidence |
| `Physics/Vehicle Physics/Documentation By Niels Heusinkveld/` | `487244464-Tires-in-race-simulations-pdf.pdf`, `Engine_Throttle_Torque_Turbodocx.pdf` | tyre/engine modelling background |
| `Physics/Vehicle Physics/Spreadsheets/` | `Engine Braking Torque Calculator.xls`, `TW Rfactor Fuel consumption 22b.xls` | quantitative cross-checks |
| `Sounds/ISI_SoundDoc_Update2.pdf`, `SFX File.md`, `MUSTANGCOYOTE.sfx` | the SFX format + a sample | audio work |

## 2. simwiki-files — `/home/agentshare/simwiki-files/`

GTR2/ISI manuals and guides (simwiki dumps), plus third-party mod archives:

| File | What it is |
|---|---|
| `gtr2-manual.txt` (48 KB) | the GTR2 manual as OCR'd text — menu/settings reference (OCR is rough: "GE ie CE OSER" quality; verify quotes against a second source) |
| `GTR_Engineers_Handbook.pdf` / `.html` (8 MB) | the GTR/engineer handbook — setup & engineering reference |
| `ISIMOTOR2 AI GUIDE.pdf` | AI-file (AIW) guidance |
| `Car Setup Guide for GTR2 - Setup Your Car in 21 Steps by LmS.pdf/.xls`, `GTR2+and+Universal+Set+Up+Giuide.17.pdf` | setup guides |
| `RFE_Manual_Eng.pdf`, `RFE Tire Development.pdf`, `RFE Weather Development.pdf` | Race 07-family manuals (same engine family) |
| `CONVERTING RFACTOR TRACKS TO GTL-1.pdf`, `WetTracks_rFTut.pdf` | track-conversion tutorials (text-side .trk/GMT workflows) |
| `3dsimed/`, `ModdingTutorialRictusGrin/`, `srpl-sstr-shaderpacks/` | modelling/modding tutorial material |
| `SHO *.zip`, `aiadaptation*.zip` | **third-party mods** — see `docs/THIRD_PARTY_CONTENT.md`; local use only, never committed |
| `Openweather_terms_and_conditions_of_sale.pdf` | unrelated commercial doc (ignore) |

## How to use these

- **Evidence, not source:** cite the path + section when a behaviour claim leans on them (the
  `knowledge/SOURCES.md` way). Nothing is copied into the repo — these are third-party documents with
  their own credits/licences.
- **Most useful for Y1:** `Graphics/Vehicle Graphics/Gen File.md` and the two physics `*.md` docs —
  they are the format references behind the GMT/material and HDV/engine audits.
- **OCR caveat:** `gtr2-manual.txt` is machine OCR; treat quoted wording as approximate.

## Next passes (PLAN:19 stays open)

Candidates for the next batch: the deeper contents of `gtr2-agent-conv/` (conversion internals, summary
only so far), `gtr2-agent-tools/` (evidence-capture workflows), and reading the Engineers Handbook's
section list. Reindex `knowledge/INDEX.md` when a batch lands (keep ≤16 KiB).
