# `../isimotor` reference (local ISI-motor asset library)

Thorough map of the local `../isimotor` directory used for GTR2/Open-GTR2 research.

- **Workspace path:** `../isimotor` (from this repo: `$HOME/isimotor`)
- **Symlink target:** `/sb4tbusb/agent-assets/isimotor` (external mounted storage; machine-local, not portable)
- **Observed size/shape:** 60+ top-level entries, ~1.7 GB apparent in top-level listing (includes large zips and full game installs); mostly root-owned/read-only content.
- **Related path:** `/home/agentshare/isimotor` is a smaller curated subset (docs/tools clones) on the same machine; not the same directory.

## What this is

A local library of ISIMotor-family game installs, modding tools, docs, conversion/research projects, and scratch artifacts. It is the main local corpus for format/behavior evidence when working on GTR2/rFactor/ISI-lineage conversions.

**Treat as read-only.** Do not copy proprietary game assets/binaries into this repo. Do not use decomp/original-binary-derived material as clean-room implementation source.

## Top-level categories

### 1) Target / reference game installs (ISI lineage)

| Dir | Likely identity | Notes |
|---|---|---|
| `GTR2Steam/` | GTR2 (Steam) | Primary GTR2 target reference. Contains `GTR2.exe`, `GTR2Config.exe`, `GTR2Dedicated.exe`, `GameData/`, `UIData/`, `UserData/`, `Plugins/`, `ReplayData/`, `MoTeC`-adjacent files absent here but present in GTR1; has `net.dll`/`net_dedicated.dll`. No `Version.txt` file observed. |
| `GTR1Vanilla/` | GTR (vanilla) | Includes `GTR.exe`, `GTRDedicated.exe`, `MoTeC/`, `Teams/`, `Tracks/`, `UserData/`. |
| `GTLSteam/` | GT Legends (Steam) | Includes `GTL.exe`, `GTLConfig.exe`, `GTLDedicated.exe`, `AIStrat.gtl`, `GameData/`. |
| `RF1Vanilla/` | rFactor 1 (vanilla) | Includes `rFactor.exe`, `rF Config.exe`, `GameData/`, `Plugins/`, `MovieFiles/`. |
| `Race07Complete/` | Race 07 Complete | SimBin/ISI lineage; large install. |
| `Race07Vanilla/` | Race 07 vanilla | Base Race 07 reference. |
| `GameStockCar/` | Stock Car / GSC | ISI lineage (`GSC.exe`, config/dedicated). |
| `StockCarExtreme/` | Stock Car Extreme | ISI lineage. |
| `BMWM3Challenge/` | BMW M3 Challenge | ISI lineage demo/release (`BMW.exe`). |
| `CopaPetrobrasdeMarcas/` | Copa Petrobras de Marcas | ISI lineage (`Marcas.exe`). |
| `Automobilista/` | Automobilista | ISI/rFactor-derived (`AMS.exe`). |
| `F1C/`, `F12000/`, `F12001/`, `F12002/`, `F1CS2000/` | F1 Challenge / EA F1 series | Earlier ISI-era lineage installs. |
| `NT2003/`, `NT2004/` | NASCAR Thunder 2003/2004 | ISI-era related lineage. |
| `NascarSimRacing/` | NASCAR SimRacing | ISI-era. |
| `SportsCarGtUsa/` | Sports Car GT | ISI-era. |
| `SimuladorTopRace2009/`, `TC2000/`, `SuperleagueFormula2009/`, `LexusIsfTrackTime/`, `VolvoTheGame/`, `RaceRoomTheGame/`, `RaceRoomTheGame2/` | Later/adjacent SimBin/ISI-family titles | Useful for cross-title format comparison. |
| `RaceRoom_The_Game_1.zip`, `RaceRoom_The_Game_2.zip` | RaceRoom archives | Large zip archives (kept alongside extracted dirs). |

### 2) Open-rFactor / port references

| Dir | What it is | Notes |
|---|---|---|
| `open-rFactor/` | rFactor install-like folder containing Open-rFactor/readme artifacts (`rFactor.exe`, `rF Config.exe`, `README.md`, `Plugins/`, Miles sound DLLs) | Appears to be a game-install-shaped Open-rFactor/rFactor runtime folder; inspect before assuming it is source. |
| `rfactortools/` | rfactortools source/tooling | Python/C++ tools for rFactor/GSC/rF2 formats (MAS, crypto, conversions). Has `README.md`, tests, `SConstruct`, `setup.py`. |
| `rFactorSharedMemoryMap/` | rFactor 1 shared memory plugin | Telemetry/shared-memory reference. |
| `rF2SharedMemoryMapPlugin/` | rF2 shared memory plugin | Telemetry/shared-memory reference. |
| `rF2_onlineTools/` | rF2 online tools | Utility/reference. |

### 3) GTR2-specific tools / conversion / runtime research

| Dir | What it is | Notes |
|---|---|---|
| `project/` | ISIMotor-lineage -> GTR2 conversion scripts (agent-driven) | Same class as `/home/agentshare/gtr2-agent-conv`: `mas_tool.py`, `gmt_tool.py`, `rf1_to_gtr2.py`, `batch_convert.py`, docs/tests/knowledge. Read-only corpus rule in its AGENTS. |
| `gtr2-agent-tools/` | Agent tools for running/navigating/driving GTR2 on Windows | Same project family as `/home/agentshare/gtr2-agent-tools`; has `AGENTS.md`, `CAPABILITIES.md`, tests/scripts/docs. |
| `gtr2-tools/` | Bundled GTR2 tool collections | Contains `ccgepmonitor-main/`, `GiM.Tool.v0.08.GTR2/`, `gtr2-memory-operations-tool-wpf/`, `GTR2.Tools.Bundle.Vol.1/`, `Modding.Tools.and.Tutorials.v2.1/`, `MoTeC.Tools.v1.0/`, `XD-Tool.v2.1.16/`. |
| `ccgepmonitor/` | CCGEP Monitor | `CCGEPMonitor/`, `VS2019/`, `README.md` ("Crew Chief GTR2 Enhancements Plugin Monitor"). |
| `guitarmaen-aiw-cam-editor-gtr2-qt/` | AIW/CAM editor for GTR2 (Qt) | Track AIW/camera editing reference/tool. |
| `gtl-tools/` | GTL tools | Small Python helper (`gtl_files.py`). |
| `MAS2Extract/` | MAS extraction tool | Archive extraction utility. |
| `Race07Decryptor/` | Race 07 decryptor | Format/decryption utility. |
| `Plugins-deltabest.dll/`, `Plugins-rFactorSharedMemoryMap.dll/` | Plugin folders/binaries | Plugin artifacts for rFactor/GTR2 ecosystem. |

### 4) Docs / modding resources

| Dir | What it is | Notes |
|---|---|---|
| `ISI-Documentation-Archive/` | ISI docs archive | Subdirs: `General Documentation/`, `Graphics/`, `Physics/`, `Sounds/` (also in `/home/agentshare/isimotor/ISI-Documentation-Archive`). |
| `rf2-developers-guide/` | rF2 developer guide | rF2 modding/dev reference. |
| `rf2-modding-resources/` | rF2 modding resources | PDFs/HTML/zips (car modding, AIW creation, pTool, helmet templates, batch tester sheets). |
| `modding-tools-and-tutorials/` | Modding tools/tutorials bundle | Contains "Modding Tools and Tutorials v2.1". |
| `hat-files/` | HAT file notes | Small notes (`chatgpt-hat-file-format-info.txt`, forum text). |
| `race07-info/` | Race 07 info | Reference notes. |

### 5) Utility / extraction mirrors

| Dir | What it is | Notes |
|---|---|---|
| `quickbms/`-adjacent: `quickbms-mirror/` | QuickBMS mirror | Tool mirror. |
| `quickbms_scripts/` | QuickBMS scripts collection | Very large (many scripts). Useful for archive/format probing; check per-script provenance/license before reuse. |
| `aluigi-mirror-261124/` | Mirror of aluigi.org material | Upstream utility/archive mirror. |
| `Speednuts_mas_extract/` | MAS extractor | MAS tooling. |

### 6) Scratch / working / legacy areas

| Dir | What it is | Caution |
|---|---|---|
| `project/` | Active-ish conversion research workspace (has AGENTS/CHANGES/tests/docs) | Contains scripts/docs; read AGENTS before using. |
| `legacy/` | Prior-attempt scripts (corpus probes, GUI smokes, phase tests) | `project/AGENTS.md` says: dead paths/missing imports; reference only, do not copy outputs back into git. |
| `old-tmp-files/` | Old temp files | Scratch only. |
| `hand_selected/` | Manually selected outputs/samples | Scratch/curation area. |
| `tiw-agent-linux-folder/` | Agent/linux scratch folder | Environment-specific scratch. |
| `tools.unsorted/` | Unsorted tools | Empty at top level when observed. |

## High-value paths for Open-GTR2

1. `GTR2Steam/` — canonical local GTR2 install reference (content/layout/behavior evidence).
2. `RF1Vanilla/` + `open-rFactor/` + `rfactortools/` — rFactor/Open-rFactor-side references.
3. `ISI-Documentation-Archive/` — ISI format/engine docs (graphics/physics/sounds/general).
4. `project/` and `/home/agentshare/gtr2-agent-conv/` — existing conversion knowledge/tools (GMT/MAS/AIW/etc.).
5. `gtr2-agent-tools/` — reproducible runtime evidence capture on Windows.
6. `rf2-modding-resources/` / `modding-tools-and-tutorials/` / `hat-files/` — modding format clues.

## Cautions

- **Proprietary content:** game install dirs contain copyrighted game assets/binaries. Never copy into this repo.
- **Clean-room boundary:** `gtr2.1` (in `/home/agentshare`, not here) and any decomp outputs elsewhere must not be used as code-copy sources. Use only as behavioral evidence where appropriate.
- **Read-only / root-owned:** most entries are root-owned and read-only; do not mutate.
- **External mount:** `../isimotor` points to `/sb4tbusb/agent-assets/isimotor`; path may be unavailable on other machines. Do not hardcode in reusable tooling.
- **Duplicates/supersets:** some projects exist in both `/home/agentshare` and `../isimotor` (e.g. gtr2-agent-tools, rfactortools, ISI-Documentation-Archive). Confirm which copy is authoritative before editing.
