# Open-GTR2

Open-GTR2 is a planned open-source port of [Open-rFactor](https://github.com/retromodding90/Open-rFactor) targeting **GTR 2 - FIA GT Racing Game** (ISI/SimBin, 2006) instead of rFactor 1.

This repository is in bootstrap state. The immediate goal is to reuse Open-rFactor's clean-room engine architecture while adapting game-format, content, and behavior assumptions to GTR2.

## Status

- [x] Repository initialized
- [x] Open-rFactor reference documented
- [x] Local `/home/agentshare` resource map documented
- [ ] Define Open-GTR2 scope/MVP (which GTR2 behaviors/content to target first)
- [ ] Stand up a buildable PC baseline (fork/adapt Open-rFactor layout)
- [ ] Identify GTR2-specific deltas vs rFactor 1 (formats, UI flow, physics/content data, packaging)

## Project principles (inherited from Open-rFactor)

- **Clean-room, evidence-based porting.** Behavior comes from observable game behavior, file formats, telemetry, and legally owned copies — not copied original source code.
- **Read-only source game installs.** The port should read an existing user-owned GTR2 installation; never modify or redistribute original game assets.
- **Determinism over "feel".** When behavior differs from the original, fix toward the original with evidence; prefer reproducible checks.
- **Feature toggles are explicit.** Open-rFactor gates port additions in `game/port.h`; keep that discipline for GTR2-specific additions.

## Reference material

- [docs/OPEN_RFACTOR.md](docs/OPEN_RFACTOR.md) — thorough documentation of the local `../Open-rFactor` codebase (architecture, build, commands, layout, constraints).
- [docs/AGENTSHARE.md](docs/AGENTSHARE.md) — map of `/home/agentshare` resources relevant to GTR2/Open-GTR2 work.
- [docs/ISIMOTOR.md](docs/ISIMOTOR.md) — map of local `../isimotor` ISI-motor asset library (game installs, tools, docs; external-mount symlink).
- Local Open-rFactor checkout: `../Open-rFactor` (git: `https://github.com/retromodding90/Open-rFactor`, `main`).

## Repository layout (current)

| Path | Purpose |
|---|---|
| `README.md` | Project overview and status |
| `AGENTS.md` | High-signal instructions for coding agents working in this repo |
| `docs/OPEN_RFACTOR.md` | Open-rFactor reference notes |
| `docs/AGENTSHARE.md` | `/home/agentshare` resource map |
| `docs/ISIMOTOR.md` | `../isimotor` ISI-motor asset library map |

## Legal / safety notes

- Do **not** copy proprietary GTR2/rFactor assets, binaries, or decompiled original source into this repository.
- GTR2 and rFactor content must come from a user's own legally obtained installation.
- When using reverse-engineering/reference material from `/home/agentshare`, respect each project's license and keep clean-room boundaries clear (see `docs/AGENTSHARE.md`).
