# Multiplayer in this checkout: state, tools, and what is verified

## What this is

`docs/MULTIPLAYER.md` (inherited with the Open-rFactor baseline import; R7 annotated its tool
references) is **upstream's plan and its record** for the port's multiplayer. The netcode lives in the
shared engine (`game/net_ready.c`, `game/netgate.c`, …), so Open-GTR2 carries every line of it — but
**no gate, smoke or check in this repository has ever run a multiplayer session**. This topic is the
honest state line: what the record says, what CI covers, what could be tried here, and what stays
external. Mission tasks AA2–AA4 work from it.

## The step record (all upstream's, quoted from `docs/MULTIPLAYER.md`'s table)

| Step | What | State in the record |
|---|---|---|
| 1 | The game's rule (`docs/specs/spec_multijoueur.md`) and the plan | done (1 December 2026) |
| 2 | A race on the LAN / by direct IP: two `rfpc` on one PC then two PCs; session under the server; chat; upgrade codes | done 1 December 2026 (five parts); "the trial on two PCs is the author's tester's" |
| 3 | Missing mods downloaded when joining; passwords | done 1 December 2026; two-PC trial external |
| 4 | Internet list by BitTorrent DHT alone; hole punching; rendezvous; IPv6; Windows' firewall | done 1 December 2026; Internet-lines trial external |
| 5 | Host migration, reconnection, dedicated server + remote administration, cars in sync (protocol 15/16) | done 3 December 2026; "the trial on two or three PCs is the author's tester's" |
| 6 | PS Vita and Android in the same races | **open** (upstream's platforms) |
| Later | Cheating: plausibility checks + re-simulation (done on PC, 3 December 2026); incremental mod updates (done); mods by BitTorrent | BitTorrent **open** |

"Done" here means **upstream recorded building it** — it is not a claim about this checkout.

## What CI covers (protocol level, not a session)

- **`tools/netfuzz/`** fuzzes the network protocol: `build-check.yml` runs it under libFuzzer (120 s)
  and standalone (60 s); locally `ci_preflight.sh --mode normal` runs the standalone + ASan builds
  (V5); **since Z2 the libFuzzer runs too** — `scripts/fetch_fuzzclang.sh` provides a rootless clang and `ci_preflight --mode normal` reports every step green (Q7's hosted run stays cancelled).
- Nothing in CI starts two game instances or joins a session.

## What has never run here

- A **two-instance race** (the record's first trial, step 2): never executed in this repository —
  every gate is single-player (race/drive/UI smokes).
- `tools/natsim.py`, `tools/netsim.py`, `tools/netgap.py`, `tools/netdht/`: present and readable,
  **never exercised in this checkout's evidence** (they are upstream's trial tools).

## Tools available on this host

| Tool | Purpose (per `docs/MULTIPLAYER.md`, "How every step is tried") |
|---|---|
| `tools/netsim.py` | UDP relay with loss/latency profiles — sits between two endpoints |
| `tools/natsim.py` | a home router simulated on loopback, for the Internet list's tests (step 4) |
| `tools/netgap.py` | compares two or more run logs' gaps (protocol timing) |
| `tools/netdht/` | DHT lab (`dhtlab.c` + `build.py`) for the rendezvous/DHT steps |
| `tools/netfuzz/` | protocol fuzzer (the CI step) |

## Testable here vs external

- **Testable on this host (mission AA2/AA3):** two `rfpc` instances racing together — each with **its
  own X display and its own wine prefix** (V6's rules; §13's never-broad-kill rule), direct IP or
  loopback, `session: Race begins` in **both** logs as the pass line; `natsim`/`netsim` on loopback
  for characterization; `netgap` on the resulting logs.
- **External, never attempt as local work:** two physical PCs and two Internet lines (the record's
  trials are the author's tester's), Vita/Android (step 6, upstream), mods-by-BitTorrent (open),
  anything needing GitHub (R8).

## The verified-vs-untested line (feeds `CAPABILITIES.md`)

**Built and fuzzed:** yes (netfuzz in CI). **Session-verified in this repository:** no — no
multiplayer support is claimed as verified until AA2's two-instance PoC runs and is recorded.

## Retrieval context

- Plan + record: `docs/MULTIPLAYER.md` — "Step 2: what is built", "Step 4: what is built",
  "How every step is tried", "Cheating: …"; the game's rule: `docs/specs/spec_multijoueur.md`.
- CI wiring: `.github/workflows/build-check.yml` (the two `netfuzz` runs), local:
  `scripts/ci_preflight.sh` (standalone + ASan).
- Mission: `docs/MISSION.md` workstream AA (AA1–AA4).
