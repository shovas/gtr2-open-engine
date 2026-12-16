# Roster sweeps: how every car/track gets raced, and what the verdicts mean (W/Z5/Z6/Z7)

## The mechanism (both smokes)
- **Case selection:** `--tracks T1,T2,…` filters the mode's case pool (unknown name = error);
  `--cars <csv|all>` rebuilds it as tracks × content files. GTR2's `all` enumerates every `.car`
  under the root's GameData (**the exact file name is kept** — 14 files are uppercase `.CAR` and
  the game's lookup is case-sensitive); RF1's `all` enumerates every `.veh` (Z5) — its tracks are
  `.gdb` (no `.trk` at all) and the gdb names are case-inconsistent (`TOBAN_LONG.gdb` for
  `Toban_Long`), so track validation uses `-iname`.
- **Persistent verdicts:** each case's verdict lands in the results dir; `--skip-done` resumes a
  sweep without re-running verdicts already recorded (W). The summarizer is **INTERRUPTED-aware**
  (a killed run's partial stdout files are *not* results — §13's rule).
- **`--jobs` is clamped** to the measured thread budget (`check_limits.sh`: safe jobs =
  (NPROC − 150) ÷ 100 per racing case); the gate protocol itself is `--jobs 1`.
- **Per-slot prefixes + one X display per slot (V6)** make `--jobs >1` safe; RF1 was ported to
  the same style (`bcd2c62` lineage), so both games' sweeps run sequential-in-the-chain with
  `slot0`/`slot1` only (≈1.4 G covers both).

## The two-run rule (how FAILs get dispositioned)
A FAIL re-runs once on the same protocol. Then:
- **Reproduces 2/2** → a real, classified finding (content note, series class, inherited gap…).
- **Flips to PASS** → a one-off racing incident (load, AI randomness), recorded, no action.
Nothing is called green without the confirm; nothing stays unexplained.

## The verdicts (as closed)
- **GTR2 cars: 145/145 PASS** on the reference track (W1/W2, after re-runs).
- **GTR2 tracks: 34/34 raced** (V4; 30/34 first-pass, four failures triaged as inherited content
  gaps) — plus the full **second-track sweep 4Zhuhai: 145 verdicts → 144 PASS / 1 FAIL** (Z7):
  03099's relocations reproduced 2/2 over gate = **V4's Zhuhai ground-hole class**, later
  hole-checked (AC5): the shipped `HAT_Dedicated` has no triangle at 7 of 8 crash points —
  inherited gap, not a port defect.
- **RF1 cars: 272 verdicts** (Z6) — final **271/272 race**: the six "series-bound" FAILs were
  **corrected by AC3**: they never needed a series context, they were *never in the catalogue*
  (upstream's `stocklist_names.c` from a different 1.255 copy; `entry_left_out` dropped them under
  `Mods folder only`) — regenerated, `catalog: 272`, they race **6/6**; **RhezRC_06** reproduces a
  `player-crash=4` content note on Toban (2/2, dispositioned); four one-off player-crashes
  (**RhezRC_05/08, JS_20, EspGTLM**) flipped to PASS on the confirm run.
- Diagnostic for a short catalogue: `tools/stocklist.py check <root>` (one command).

## Evidence (machine-local, mirrored — AG1)
`evidence/roster/` (145 GTR2 verdicts + persist/clamp/summarizer tests), `evidence/z6_rf1_roster/`
(272 RF1 verdicts), `evidence/z7_second_track/` (145 Zhuhai), `z6_triage.txt`,
`confirm_run.log`, `w12_w14.log` (the gate-protocol re-runs) — all under
`$HOME/open-gtr2-backups/evidence-2026-12-15/` as of 2026-12-15.

## Cross-references
- `autotest-log-forensics.md` (the log dictionary, `drive`, probes), `gtr2-ground-hat.md` (the
  hole classes), INDEX row "Autotest & log forensics" (roster keywords) and the new
  "Roster sweeps" row; mission W/Z5/Z6/Z7/AC3.
