# Features

Brief, end-user-oriented overview of what this project provides today.

## Current (bootstrap)

- **Open-GTR2 project scaffold**: a dedicated repository for building an Open-rFactor-derived port aimed at GTR2.
- **Open-rFactor reference documentation**: a local, practical map of the `../Open-rFactor` engine codebase (what it is, how it is built, where key systems live).
- **Local GTR2/ISI resource maps**: documented indexes of `/home/agentshare` and `../isimotor` materials (game installs, tools, format references, decomp/research projects, runtime aids) relevant to porting work.
- **Repo bootstrap/check tooling**: `scripts/bootstrap.sh` configures local git hooks; `scripts/check_docs.py` validates required docs/links/consistency with `--mode quick|normal|full`.

## Planned (not implemented yet)

- A buildable Open-GTR2 PC baseline adapted from Open-rFactor.
- GTR2 installation detection/loading (read-only) and GTR2 content compatibility.
- GTR2-specific format/behavior adaptations validated against evidence from a legally owned GTR2 copy.
