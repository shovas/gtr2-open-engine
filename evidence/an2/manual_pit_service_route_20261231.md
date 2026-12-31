# AN2 Card90: Autopit-off manual service route (read-only)

Card89 verified physical-input XPITIN entry. Its subsequent movement and
service were strongly source-consistent with enabled Autopit, so this review
maps the distinct **manual** route. No game run, engine change or original
install write occurred in Card90. The pinned writable Imola AIW has SHA-256
`1d07b91f69120400c7cf9974e32db2a07a3728702e6a1c83ac4cc276aa4d50a4`.

## Control and state conditions

| Stage | Port source condition | Card89 observation / remaining gap |
| --- | --- | --- |
| Request | `game/main_drive.c:452` forwards `CTL_PIT_REQUEST`; `race_pits.c:1743–1773` toggles NONE/LEAVING to REQUESTED and times out an unserved request | Physical S gave `stop=1`; request control is verified |
| Entry | `race_results.c:458–496` takes physical triggers when `!pl_ai()`, sets `g_in_pits=1`, calls `pit_lane_in()` and updates physics lane flag | Card89's A7 gave physical `inPits=0→1`, `stop=2 ai=0` |
| Autopit gate | `physics.c:1098–1104,1148–1151` requires player pass, enabled `PHYS_AID_AUTOPIT` and pit-lane flag; then substitutes internal `throttle=1-brake`, forces aid levels and calls `autopit_drive` (`physics_line_aids.c:582–678`) | Card89 PLR `Autopit="1"`; its later no-key motion is consistent with this gate. `Autopit=0` would leave normal player physics control, subject to any other enabled aids; this is source-backed, not runtime-tested |
| Limiter | `race_control.c:716–729` auto-switches with Autopit; with it off, a car with a SpeedLimiter can retain its manually chosen limiter switch | Must pin/read back limiter and enforce speed independently |
| Service | `race_pits.c:1805–1857` requires active/green lane, valid `track_pit(stall_pit())`, APPROACH or eligible stop-go, point R within 5 m, along [-1.5,+5] m, across ≤1.5 m, heading dot ≥0.85 and speed ≤0.2 m/s to latch/hold arrival; service timer/fuel logic is independent of Autopit | Autopit-on Card89 reached stop3/4 and refuel; no Autopit-off stop/hold is verified |
| Exit | `race_results.c:473–496` takes physical PITOUT, calls `pit_lane_out()`; `race_pits.c:163–198` clears object state from LEAVING/APPROACH | Card89 later logged XPITOUT `ai=0`, but movement followed enabled Autopit |

`pl_ai()` is a separate takeover path (`game/race.c:775–777`).
Card89's `ai=0` excludes that takeover; it does not exclude Autopit.
`game/rfmap.c:238–240` exports unfiltered *driver* pedals, so its zero
post-controller CSV throttle is compatible with internal Autopit throttle.

## Selected Imola stall and static route

The Card89 Race log says `garages: player 0/0`; `stall_pit()` uses that
assignment (`game/race_start.c:72–75`). The pinned Porsche has
`Team="AB Motorsport"`, empty `PitGroup`; the source falls back from
PitGroup to Team before allocation (`game/race_session.c:525–528`,
`game/ai_field.c:748–886`). The **run's 0/0 readback**, not team-name
inference, identifies the selected pit target.

Pit0 `PitPos=(-241.293,-27.594,417.535)`, `PitOri.yaw=1.743 rad`
(99.867°). Following corrected `WP_PTRS.next` links from wp968, the
nearest point on 1015→1016 is about **245.50 m** of branch path from wp968
and **3.160 m** in 3D from PitPos. Relative to stall-forward
`(-sin(yaw),-cos(yaw))`, the nearest centerline point is about 0.010 m
along but **3.159 m across**. Therefore following the AIW centerline alone
misses the ≤1.5 m service window: a manual driver must peel laterally into
the stall and hold ≤0.2 m/s in the pose window. The XPITOUT lower-face cut
is about **276.96 m** along the branch from wp968, or about **31.46 m**
beyond pit0's projected centerline station. These are static polyline
estimates, not a driven tyre path.

Card89 measured a near-straight point-R→CG offset of about +2.269 m x,
-0.020 m z. Transforming the same Porsche local offset to stall yaw 1.743
rad estimates CG−R ≈(+2.234,-0.397) m in x/z; this is **not** a stall
measurement. The service gate uses point R, while RFMap reports CG
(`game/physics.c:711–743`, `game/rfmap.c:194–226`). A future pose
controller must transform, not compare CG directly to PitPos.

## Go / no-go

Source and content identify a manual route, so `Autopit=0` is a meaningful
follow-on hypothesis. **No safe runtime recipe is ready:** Card89's slow
A/Z bursts are unsuitable for ~245 m, and no measured low-speed steering
waveform or stop-distance feedback exists for the required ~3.16 m lateral
peel and narrow stall window. A full manual service launch should wait for
a bounded steering/point-R calibration on a safe, test-placed near-stall
segment, a pinned private `Autopit=0` profile readback, and a controller
with fresh pose/speed/focus, heading, lateral and stop-distance guards.
If any of those cannot be established, do not improvise a 245 m drive.
This is a local evidence prerequisite, not a Windows or authorization blocker.
