# Capabilities

Lower-level, technically possible actions/workflows this repository currently supports. Items marked "planned" are not implemented yet.

## Documentation / onboarding

- Read `docs/OPEN_RFACTOR.md` to locate Open-rFactor subsystems (physics, AI, UI, rendering, netcode, packs) and their source-of-truth files.
- Read `docs/AGENTSHARE.md` / `docs/ISIMOTOR.md` to locate local GTR2/ISI reference material under `/home/agentshare` and `../isimotor`.
- Use `AGENTS.md` as the agent-facing operating guide for repo conventions and verified commands.
- Run `./scripts/bootstrap.sh` to configure local git hooks.
- Run `python3 scripts/check_docs.py --mode quick|normal|full` to validate required files, markdown links, and key consistency (default normal; supports `--jobs/--nice/--ionice`; reports elapsed/max RSS).

## Reference inspection (local)

- Inspect the Open-rFactor source at `../Open-rFactor` (read-only reference) to understand engine behavior and build wiring.
- Inspect `/home/agentshare` resources (read-only) for GTR2 format evidence, tooling, and prior research.

## Planned capabilities

- Build a PC Open-GTR2 binary from source (Windows toolchain, CMake/zig/ninja/Vulkan SDK as per Open-rFactor).
- Point the engine at a user-owned GTR2 installation (read-only) and load GTR2 content.
- Run deterministic simulation/smoke checks adapted from Open-rFactor tooling.
- Convert/validate GTR2 assets or configs using repo tooling (with logging, benchmarking, `--jobs/--nice/--ionice`).
