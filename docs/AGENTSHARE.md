# `/home/agentshare` resource map

This documents the local shared resources available on this machine. Treat this directory as **read-only reference material** unless explicitly instructed otherwise.

- **Path:** `/home/agentshare` (hard-wired local path; not portable)
- **Access note:** some dirs are not readable by this user (`.cache`, `.ssh` showed "Permission denied" during scan).

## Top-level summary (relevant to Open-GTR2)

| Path | What it is | Relevance to Open-GTR2 |
|---|---|---|
| `isimotor/Open-rFactor/` | Clone of Open-rFactor (same repo as `../Open-rFactor`; `.git` ownership restricted to this user but files readable) | Reference/parent engine. Prefer `../Open-rFactor` in this workspace. |
| `isimotor/ISI-Documentation-Archive/` | ISI motor/docs archive (General/Graphics/Physics/Sounds) | High-value format/behavior reference for ISI engine family (GTR2/rFactor). |
| `isimotor/rfactortools/` | Python/C++ tools for rFactor/GSC/rF2 content (`rfactortools/`, `rfactordec.c`, `mas` tooling, tests) | Useful reference for ISI formats (MAS, VEH/HDV/etc.) and conversion logic. |
| `isimotor/rFactorSharedMemoryMap/` | rFactor 1 shared memory plugin | Reference for telemetry/memory-map interfaces. |
| `isimotor/rF2SharedMemoryMapPlugin/` | rF2 shared memory plugin | Reference for newer ISI shared-memory patterns. |
| `isimotor/CrewChiefV4/` | CrewChief app source | Reference for telemetry/game integration; not directly engine-port code. |
| `isimotor/ISIMOTOR2-AI-GUIDE/` | AI guide resource | AI behavior reference material. |
| `isimotor/Blender-GTR2-GMT-Importer/` | Blender GMT importer | GTR2/GMT asset format reference. |
| `gtr2.1/` | GTR2 decomp/recompile project (`gtr2-recompile`) with Ghidra-derived dump, B2B exact-rebuild workflow, knowledge base | **Reference only, high caution.** Contains reverse-engineered/original-binary-derived material and a different goal (exact GTR2.exe rebuild). Do NOT copy decompiled/original code into Open-GTR2; Open-GTR2 must remain clean-room like Open-rFactor. Useful for understanding GTR2 behavior/structures when used as evidence, but respect license/clean-room boundaries. |
| `gtr2-agent-tools/` | Windows agent tooling to run/drive/navigate GTR2 (PowerShell/Python) | Useful for automated evidence capture, menu navigation, runtime checks on a real GTR2 install. Windows-oriented. |
| `gtr2-agent-conv/` | ISIMotor-to-GTR2 conversion scripts (Python) | Useful for format conversion knowledge (GMT/MAS/etc.) and validation workflows; read before reimplementing conversions. |
| `gtr2-memory-operations-tool-wpf/` | WPF/.NET tool for reading/writing GTR2 process memory | Runtime research/debug aid (Windows). Not engine code. |
| `gog2portable/` | GOG installer -> portable ZIP converter (Python) | Environment/packaging utility; can help prepare portable GTR2 installs for testing. Handles proprietary game files - follow its license/rights notes. |
| `gtl/` | GT Legends notes (`GTL_AI_TEXTBOOK.md`, `GTLReflect.cpp`, `HOW_WE_DID_IT.md`) | ISI-family AI/modding reference; adjacent to GTR2. |
| `gtr2/` | Empty directory | Placeholder only (currently empty). |
| `ccgep_sample_scripts/` | CCGEP/GTR2 launch scripts (Windows cmd + Linux shell helpers) | Shows real launch/trace/VR workflows for GTR2; useful operational reference. |
| `simwiki-files/` | Local simwiki/manual/setup PDFs/text (GTR2 manual, setup guides, server hosting, modding tutorial, etc.) | High-value modding/setup/format behavior references. |
| `decomp-recomp/` | General decomp/recomp tooling and subprojects (N64-focused among others) | Not GTR2-specific; methodology/tooling reference only. |
| `gtr2.1`-adjacent scratch | `deleteme/` contains old scratch (e.g. old gog2portable copy) | Ignore unless specifically needed. |

## Key details by area

### `isimotor/` (ISI-engine ecosystem)

- `ISI-Documentation-Archive/README.md` present; subdirs: `General Documentation/`, `Graphics/`, `Physics/`, `Sounds/`.
- `rfactortools/` is a mature toolset (README/FAQ/NEWS, tests, Python package, `rfactordec`/crypto helpers). Good reference for MAS and vehicle/track packaging.
- `Open-rFactor/` is another Open-rFactor checkout (git metadata not accessible to this user here, but tree is readable). Use `../Open-rFactor` as the canonical workspace reference.

### `gtr2.1/` (GTR2 exact rebuild research; caution)

- Purpose (from its `AGENTS.md`/`README`): independently rebuild exact, complete `GTR2.exe` from source (Win32/x86, D3D9, VS2010 cl16) via B2B route; uses Ghidra MCP program `GTR2` (base 0), generated headers, and proof manifests.
- Important constraints from that project: do not hand-edit generated output; addresses are base-0; work is evidence/proof-driven for binary identity.
- **Open-GTR2 relevance:** behavioral/structural evidence only. **Do not import its decompiled code/output** into Open-GTR2. Open-rFactor/Open-GTR2 clean-room policy forbids copying original code.

### `gtr2-agent-tools/` (runtime automation)

- Agent-driven Windows toolkit for launching/navigating/driving GTR2, with tests and docs (`CLAUDE.md`/`AGENTS.md`/`README.md`).
- Uses real GTR2.exe, vJoy (optional), screenshots/menu navigation. Good for reproducible evidence capture.
- Has own dependencies/licenses; Windows-specific.
- **High-value entries for the current mission** (read before reinventing): `docs/launcher-and-config.md` —
  the observed **clean-slate first-run path** (writes `Config.ini`, exits RC=0 in seconds, spawns
  `GTR2Config`; after its OK the game runs windowed), the `Documents\GTR2` config rules, the
  resolution/`VIDEOMODE` tooling and its verification-launch method — **this is the map behind mission
  task AL1**; `docs/ui-navigation.md` + `scripts/gtr2-clean-slate.ps1`/`gtr2-launch.ps1` — menu automation
  and launcher patterns (AN); `gtr2-compare-laps.py`, `gtr2-ai-benchmark.py`, `gtr2-accel-challenge.py`,
  `docs/lap-session-monitoring.md` — lap/benchmark comparison building blocks (AM); `docs/crash-and-compat-layer.md`
  + `telemetry-anomalies.md` — compatibility and telemetry knowledge (AP/AO). All Windows-oriented: the
  *knowledge* transfers to Wine, the PowerShell does not.

### `gtr2-agent-conv/` (format conversion research)

- Python tools for ISIMotor-lineage -> GTR2 conversions (`gmt`, `mas`, `anm`, text, batch convert/validate, etc.).
- Rich docs under `docs/` (format findings, reverse-engineering playbook, runtime validation). Consult before writing new converters.
- Treat game corpora as read-only; uses sandboxed verification.

### `gtr2-memory-operations-tool-wpf/`

- .NET/WPF memory read/write tool for GTR2 process (Windows). Useful for runtime structure discovery/validation; not portable runtime dependency.

### `gog2portable/`

- Python converter from GOG offline installers to portable ZIPs; strong test/docs culture. Relevant for building reproducible local GTR2 test installs (respect rights).

### `simwiki-files/`

Contains manuals/guides likely useful for GTR2 behavior/content expectations:
- `gtr2-manual.txt`, `GTR2_Server_Hosting.txt`
- setup guides (`Car Setup Guide for GTR2...`, `GTR_Engineers_Handbook.*`, `GTR2+and+Universal+Set+Up+Giuide.17.pdf`)
- `ISIMOTOR2 AI GUIDE.pdf`
- modding tutorial dir `ModdingTutorialRictusGrin/`

## Usage guidance for Open-GTR2 agents

- Prefer local, verifiable sources: `../Open-rFactor` for engine implementation patterns; ISI docs/simwiki/gtr2-agent-conv findings for format evidence.
- Keep clean-room separation: never copy code/assets from GTR2 binaries, decomp outputs (`gtr2.1`), or proprietary game installs.
- When a fact comes from `/home/agentshare`, cite the specific file/path in commit/notes/docs.
- Assume `/home/agentshare` paths are machine-local and not stable across environments; avoid hard-wiring them into tooling.
