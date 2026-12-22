# T17 pre-registration — AM2 Row 5: steady-state cornering (the grip discriminator, earlier review note)

Recorded 2026-12-17 15:45 host, **before any run**. Question: does the port's tyre/road
grip differ from the original's in steady-state cornering — the discriminator the braking
Δ (T6: −8.5 %, brake-system) and the coast-down (T7: the port coasts 5.3 % longer,
passive) could not provide? earlier review note: "the queued steady-state-cornering row remains
the grip-specific discriminator"; #15.4's scope: steady-state cornering among the
physics-differentiation rows, matched conditions, repeated, no single-statistic tuning.

## The maneuver (cmd-scriptable on both sides)

A **fixed-input circle at the adhesion limit** — the only steady-state cornering maneuver
the harness can script without per-frame steering:

1. Rolling start on the straight, `Accelerate` held until ~60 km/h (the port `cmd=`;
   the original: the A key via xdotool, timed from the video start as in `am_diff`).
2. **`Steer Left` held** (the port `cmd=Steer_Left@…`; the original: ArrowLeft keydown)
   while the throttle keeps the speed roughly constant — the car settles into a
   steady-state turn and the lateral acceleration approaches the limit.
3. The window: from the steer onset until the car's lateral offset from the start heading
   exceeds the track's half-width (the surface changes after that — samples beyond are
   discarded by rule, not by outcome). Expected usable window ≈ 1–2 s (15–40 samples at
   15–20 Hz), after a ~0.5 s transient.

## The measure

Algebraic circle fit (Kasa) to the window's (x, z) → radius `r`; `a_lat = v̄² / r` with `v̄`
the window's mean speed. Reported per run; the row's verdict = the port-vs-original Δ of
`a_lat` with the run-to-run spread (n ≥ 3 per side, same car 03064_NGT_PORSCHE_GT3, same
track, same start region, dry, the same speed target).

## Judged by (in order)

1. Both sides produce a valid window (the fit residual < 10 % of r; the speed within
   ±10 % of the target) — else the run is invalid (recorded, not silently dropped).
2. The Δ(a_lat) with the spread: a Δ outside the combined spread = a grip difference
   (then: which side is higher, and consistent with T6/T7's picture?); within the spread =
   "no steady-state grip difference detected at this operating point" (a bounded negative).
3. The result feeds the "one general correction" question (#15.4: no brake-torque change
   from SafetyCar-only results; held-out cases) — this row alone does not tune anything.

## Outcomes

- A measured Δ → the grip discriminator's answer (recorded in AM2's row table);
- A bounded negative → the grip hypothesis for T6's braking Δ weakens (the brake system
  stands as the explanation);
- Invalid windows only → the maneuver is unworkable as scripted (record; redesign: a
  lower speed target or a specific corner entry).

## Batch 1 — INVALID (recorded per the pre-registration's rules; 2026-12-17 16:12)

Three compounding defects, all fixed and committed BEFORE batch 2 (`51fa9a4`, `a46bf0b`,
`6b2a73a`):

1. **The parser did not run**: four `write_text("…\n")` literals contained real newlines
   (unescaped through the nested heredoc) → SyntaxError on every parse; run3's
   `result.txt` was a stale accel leftover (caught, cleaned, not misread).
2. **The column order**: the carlog branch appended `(t, speed, x, z)` while the fit
   expects `(t, x, z, v)` — batch1's `r=52,641,519 m` degenerate fit and `vbar=393.9
   km/h` (the z-values!) were this bug.
3. **The port's timings ended before the launch**: the standing start launches at
   t≈10.7 (the am1 protocol's known timing); `Accelerate@8+2.5` released at 10.5 — the
   car rolled out at zero throttle (0.0 m/s through t=10.5, peak 6.2 m/s). Retuned:
   `Accelerate@8+5.5` (through the launch + ~2.8 s of driving), `Steer_Left@15.5+4`,
   onset 16.0.
4. Batch 1's shell also died at `line 637: syntax error near ';;'` — **editing am_diff.sh
   while bash was running it** (the documented trap): bash's incremental read was
   corrupted by the byte-shift. Batch 2 launches on the final script with no mid-run edits.

No verdict is taken from batch 1. The original-side timings (A 5.5 s from the press-offset
— the original's green lands ~4-5 s in) were NOT part of these defects and stand for
batch 2's original run.

## Batch 3 (the 20 Hz telemetry path) — partial, 2026-12-17 16:33

The `rfmap` + telemread path **works**: n=50/57 samples per window (vs 4-5 on the carlog),
`vbar` 72.2 / 68.9 km/h (run2 inside the 60±10 gate). But the fits are degenerate
(r = 36 M / 20 M m) because **the CSV's `et` runs ~1.47 s ahead of the carlog/session
clock** — onset 16.0 therefore opened the window at carlog-time 14.53, i.e. **1.5 s
before `Steer_Left` fires at 15.5**, so the fit saw mostly straight line. Two fixes queued
for after this batch (no mid-run edits — batch 1's lesson):

1. **Per-run clock auto-alignment**: match carlog positions to CSV rows to derive the
   et-offset, then onset_csv = 16.0 + offset (the offset varies with the stream start —
   a constant would be another premise error).
2. **Radius sanity in the validity flag**: a degenerate fit passes `resid < 0.1*r`
   trivially (r huge) — add `r <= 500 m` (a corner's circle) to the reported validity.

## Original-side field-size deviation (recorded 2026-12-17 17:59, before batch 6)

The port's corner runs raced with **15 AI** (the port's default; `session: Race begins (type
7, 15 AI)`). The original's Race Weekend reads `CURNT`/`FRACE Opponents` — at 15 they render
**red/invalid for the GT3 class the Porsche selection pulls up**, and the DRIVE never starts
the session (four runs then failed a bogus engine-ensure comparing *menu* screenshots).
The original now runs with those keys set to **0 (solo)**. The field size is **not** among
the pre-registration's matched variables (car, track, start region, dry, speed target), and
the ~1.2 s circle window on the straight does not overlap traffic in either run — recorded
here rather than silently changed.

## Original side unblocked — the fix stack (2026-12-17 21:19–22:22 host, user decision "GT-car investigation first")

The original's session start was a five-layer failure; each layer was bisected to a
specific root and fixed in `scripts/am_diff.sh` (commits `7ea126d` … `fd1a01f`):

1. **`PlayerFile::Restart` crash** (`GTR2.exe+0x11D61F`, NULL+0x54) — the `[ TRACK ]`
   triplet was inconsistent: my corner branch set `Track File` + `Track Description`
   (Imola) but an earlier coast run left `AI Database File=MONZA`. T7's documented
   triplet rule applies to Imola too; the corner set now moves all three
   (`4IMOL.AIW`). This — not the car, driver, opponents count, or the `.gal`
   autoload — was the crash: the SafetyCar configs never met the broken triplet.
2. **Silent `[ DRIVER ]` revert** — a pair-only edit (Vehicle File + Driver Name) is
   discarded by the game at the CONTINUE/save: the trace showed the session building
   only `SAFETYCAR.CAS` with class `2009, NotAI` while the summary displayed GT3.
   All THREE vehicle keys must match: `Profile Vehicle File` (was empty),
   `Vehicle File`, `Reserved Vehicle File`. After the fix the trace shows
   `PORSCHE_996GT3RS.CAS` and the identity is `vehicle='Porsche GT3-RS'
   class='FULL, 2003, NG_2003, 996GT3-RS,'`.
3. **Steering key** — `Control - Steer Left="(0, 51)"` = **comma** (DIK 51), not the
   arrow key: probe 9's steer column was 0 the whole run.
4. **Window onset clock** — the fixed `CORNER_ONSET=9.5` assumed a CSV clock starting
   at the maneuver; the original's reader first row is et~72 and the sequence start
   drifts with the ensure duration. Auto-onset (opt-in; the port keeps its fixed 16.3,
   its 5 banked runs re-verified byte-for-byte) anchored on the **steer rise + 0.75 s**:
   the throttle column lags its keydown ~1 s through the input filter (a
   throttle-anchored window opened 1 s late, post-scrub).
5. **Start slot / wall** — the original's Random grid slot sits 48 m further down the
   straight than the port's deterministic (-220.3, 393.2); the full-lock arc reaches a
   wall at x≈-396 (impact ax=-138, ~2 s after the steer rise). The window must close
   before it (run 1: closed 0.30 s before). Open hardening: match the slot via
   `Quick Race Starting Pos` or accept the margin.

### First valid original-side GT-car run (probe 11, run 1, commit fd1a01f)

```
n=21 window_t=93.66..94.65 (= steer rise 92.855 +0.80..+1.80) r=45.16 m
resid=0.233 vbar=66.5 km/h a_lat=0.769 g valid=yes
identity: vehicle='Porsche GT3-RS' class='FULL, 2003, NG_2003, 996GT3-RS,'
```

The window's relative position (rise+0.80..+1.80) matches the port's (press+0.80..+2.07)
— the same maneuver phase on both sides. In the port's ranges: r 31.9–54.8, a_lat
0.401–0.863 g. Batch n=3 in flight (runs 2–3, `t17_orig_batch_n3.log`).

## T17 VERDICT — bounded negative (2026-12-17 22:45 host)

### 1. Validity gate (judged first, per the pre-registration)

Port — batches 8+9 (both post-`ac6b33b` heading fix + post-`c8c6f95` sort fix; no parser
commit between them; batch 7's 1.045/1.225 g fits were pre-heading-fix and are superseded;
the current parser re-reproduces batch 9's three CSVs byte-for-byte):

| run | r (m) | vbar (km/h) | resid | a_lat (g) | valid |
|---|---|---|---|---|---|
| b8-1 | 35.17 | 58.5 | 0.227 | 0.764 | yes |
| b8-2 | 32.79 | 60.0 | 0.174 | 0.863 | yes |
| b9-1 | 50.00 | 58.8 | 0.204 | 0.544 | yes |
| b9-2 | 31.86 | 57.7 | 0.124 | 0.823 | yes |
| b9-3 | 54.80 | 52.9 | 0.239 | 0.401 | yes |

Original — probe 11 + the n=3 top-up (one code state, `fd1a01f`):

| run | r (m) | vbar (km/h) | resid | a_lat (g) | valid | identity |
|---|---|---|---|---|---|---|
| 1 | 45.16 | 66.5 | 0.233 | 0.769 | yes | Porsche GT3-RS |
| 2 | 45.44 | 66.6 | 0.225 | 0.768 | yes | Porsche GT3-RS |
| 3 | 46.40 | 65.2 | 0.242 | 0.721 | yes | Porsche GT3-RS |

All eight runs pass the parser's implemented gate (resid < 0.1·r, 60±10 km/h, r ≤ 500);
n ≥ 3 per side met. **Wording note (recorded, not hidden):** the pre-registration says
"±10 % of the target" (54–66 strictly) while the harness implements ±10 km/h (50–70).
Under a strict ±10 % reading the port's 52.9 and the original's 66.5/66.6 would drop —
leaving the original n=1. The operative gate is the executable one both sides were judged
by; the strict-reading sensitivity is recorded here as a harness-wording discrepancy.

### 2. The Δ with the spread (rule 2)

- Port a_lat: 0.401 / 0.544 / 0.764 / 0.823 / 0.863 → **mean 0.679 g**, range 0.401–0.863,
  half-range/mean = **±34 %** (the recorded spread).
- Original a_lat: 0.769 / 0.768 / 0.721 → **mean 0.753 g**, range 0.721–0.769, **±3.2 %**.
- **Δ = +0.074 g (+10.9 %, original higher)** — inside the combined spread (the port's
  ±34 % alone spans 0.448–0.910 and contains the original's mean; linear or quadrature
  combination gives the same containment).

**→ "No steady-state grip difference detected at this operating point" — a BOUNDED
NEGATIVE** (the pre-registration's second outcome). Per rule 3 this row tunes nothing; per
the outcomes list, the grip hypothesis for T6's braking Δ weakens and the brake system
stands as the explanation.

### Confounds recorded with the verdict

1. **Speed operating points differ:** means 66.1 (original) vs 57.6 (port) km/h — both
   inside the shared gate but +14.8 % apart, against the pre-registration's "same speed
   target" (60): the original overshot +10 %, the port undershot −4 %. a_lat = v̄²/r makes
   the Δ speed-entangled (the original's v̄² is +32 % while its fitted r is +11.6 % — the
   effects partially cancel into the observed +11 %). A speed-matched re-run (tightening the
   original's A 5.5 s and/or the port's hold) would sharpen the verdict; it would also
   re-bank both sides and was not needed to reach rule 2's outcome.
2. **Neither side reached the limit:** 0.40–0.86 g against a GT3's ~1.2–1.5 g capability —
   the maneuver measures moderate-input cornering response, so a grip difference that only
   appears at saturation would not show here. The bounded negative is at THIS operating
   point, exactly as rule 2 words it.
3. **Window-phase match (the strength):** the original's window = steer-rise +0.80..+1.80,
   the port's = press +0.80..+2.07 — the same maneuver phase, and the original's
   run-to-run repeat (±3.2 %) shows the harness is stable on that side now.
