# AN2: replay (.Vcr) write/read exercised in the port (2026-12-21)

`replaytest` + `replayscan` on a short 4Monza race (03064_NGT_PORSCHE_GT3, 0 opponents, no input), run in
a fresh run dir with a 700 s harness timeout. Port-internal (the .Vcr format is the port's own; no
original-side .Vcr comparison is claimed here).

## Recorded

- The session ran with the recorder active (`replaytest: instant replay on`; `prof replay: recording
  fid 3, 1 cars; ... 50 slices written ... 2 KiB to the stream`).
- The file written on unload: `${TMPDIR:-/tmp}/open-gtr2/evidence/an2/replaytest2/REPLAYFRIDGE/REPLAYS/Monza 1.Vcr`
  (2146 bytes; a `_vcr1.tmp` of 6123 bytes remains beside it - the file rewritten with its timeline,
  left as .tmp).

## Read back

- `replaytest: 1 replay files` -> `replaytest: file loaded, play` -> fast-forward through the whole
  file -> `replaytest done`.
- Playback scan (`replayscan: t=N wx <rain> <wet_on> <wet_off> pits ...`) against the recorded
  session's own scan (`scan: t=N ...`): **109 common seconds, 0 mismatches** - the replay reproduces
  the session's weather/wetness and pit-slot state second by second.

## Notes

- First attempt (timeout 320 s) was cut before the playback half; the file had already been written
  then too (2216 bytes), so the timeout was the only difference.
- The leftover `_vcr1.tmp` is noted, not investigated.
