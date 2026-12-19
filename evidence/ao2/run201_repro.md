# AO2 #41 corrected control (4Monza port, coast ingear, run201)

- Command (per #41): `scripts/am_brake.sh --engine port --n 1 --start 201 --mode coast --coast-gear ingear --veh SafetyCar.car`
- rfpc rc=124 (normal timeout). 1197 samples @20Hz. Parse: `BAND_MISSING peak=155.0 coast=37` (0-100 band not detected by parser) but telemetry shows valid accel+coast.
- Validity (required by #41): nonzero motion (max 154.98 km/h), rising speed, forward gears 1-3 (3 shift taps at 10.00/12.50/15.00s in log), throttle 0->1 then released at ~20.3s while moving, coast decayed to 0. **Valid control.**
- Surface: `surf_fl/fr/rl/rr` all 0 for all 1197 samples (4788 wheel-samples). No non-zero surface code.
- Log: `tdf: no TerrainDataFile found; using default terrain for ground` (no-TDF path). 
- Meaning (bounded): on this normal 4Monza on-track coast/ingear run, no-TDF driving remained DRY (sound code 0). This does **not** revisit run7's off-track coordinate and does **not** prove off-road no-TDF physics.

## AO2 status after #41
- run200 invalid (unsupported `--mode ingear`) — corrected.
- run201 valid on-track control: DRY only.
- run7 surf==2 anomaly: tied to interleaved fixed off-track position in a contaminated trace (run7_position_diagnosis.md); did not reproduce in clean run200/run201. No safe placement/drive path to that off-track coordinate executed. **Anomaly closed as unreproduced/corrupted-evidence for now; no-TDF off-road physics remains unknown (not a confirmed defect, not confirmed parity).**
