# AM3 original weather-source provenance audit (2026-12-29)

## Decision

The evidence now supports a **generated then file-backed** path for the
executable's internal selector value `0`: one initialization path can generate
and write a `weather.txt`, and a distinct session-restart path conditionally
loads a `Weather` block from a `weather.txt`. It does **not** establish that
the result metadata value `FRACE Weather=0` maps to that internal selector in
runs 453/454, which dynamic path those runs used, or what bytes were read for
either run. It also does not prove that the generator is randomized. Effective
ambient/track-temperature provenance for those runs remains unresolved.

The two 15:00 observations remain valid: run 453 recorded 10.4/17.1 °C and
run 454 recorded 19.4/28.4 °C ambient/track. Run 453 is incomplete and has no
fuel interval. The 9.0 °C same-time ambient difference is evidence of variable
output, not evidence that a seeded file was read or that the generator is
random. No fuel sensitivity or parity claim follows.

## Evidence and method

### Owned executable: direct binary observations

The read-only writable test copy's GTR2 1.1000 `GTR2.exe` has SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f` and is
PE32 with image base `0x00400000`. The same hash is recorded in the prior AM3
binary traces. Targeted `objdump -d` slices, `strings -a -t x`, and a bounded
radare2 `aaa` / `axt` reference lookup were used; no executable was launched.

- At VA `0x0043348b`, the `Game::Init` body beginning at `0x004333d0` calls
  `0x005a5990` with the weather object pointer. At `0x005a5990`, a global
  32-bit selector at `0x00950b98` is compared with zero. On equality the
  routine calls `0x005a52d0`, formats the string at VA `0x006a5168`
  (`%s%sweather.txt`, file offset `0x002a4568`) using two global path
  pointers, then calls `0x005a22a0`. The matching Ghidra-derived function
  labels identify these as `M_Weather_GenerateWeatherData` and
  `M_Weather_WriteWeatherFile`. The binary proves the branch, call targets,
  path-template use, and following call; the semantic labels come from the
  local reference analysis described below.
- In `Game::Restart` at VA `0x00433570`, the call at `0x004335e2` reaches
  `0x005a7a30` when its restart flag is zero. This function has a separate
  equality test against the same selector at `0x00950b98`; on equality it
  formats VA `0x006a5188` (`%sweather.txt`, source string begins at file
  offset `0x002a4587`) and calls `0x005a21f0`.
- The call target `0x005a21f0` is the weather-config load helper in the
  local Ghidra-derived reference. Its recorded dataflow is a file-map read,
  lookup of the `Weather` block, then `AmbientTemp` and `TrackTemp` parsing,
  including time-series entries. The same source labels `0x005a7a30` as
  `M_Weather_InitSessionWeather` and `0x005a1870` as the weather-state update
  that consumes the loaded time series. Exact field names and these semantic
  labels are analysis-derived interpretation, not symbols in the PE.

The two path templates show that path selection is dynamic; their pointer
contents and the session-specific file actually read were not resolved here.
The binary comparison is against its own internal selector. This audit did
not trace where that selector is assigned from the PLR, so it must not be
renamed `FRACE Weather` or equated with the result metadata's value `0`.

### Content and prior-run reconciliation

- The writable-copy Imola GDB is
  `GameData/Locations/Imola/4Imol.gdb`, SHA-256
  `49e3e70df317d7c5dc264774f9f40572219cfc33c3993e59f20fbd7e6ab091f8`.
  It records `RaceStart = 11:30`, `RaceDate = August 30`, and `Average rain =
  0.1`; it has no `Average Day Temp` key. The UI's saved 15:00 value is a
  separate readback. These GDB fields do not explain the same-time 9.0 °C
  ambient difference by themselves.
- The currently present writable-copy `UserData/Log/weather.txt` has SHA-256
  `914ee19a3b7f6045dab307e52709580e5ba330b70554e9385d6b12a96538f4a9` and
  filesystem time 2026-12-28 23:15 local. It is a current/post-run snapshot,
  not a captured input for 217 or 453/454; do not use its contents to infer
  those sessions' weather.
- Run 217's retained files contain telemetry/result only, not the seed text,
  before/after file hash, or read trace. Its 21.2/30.3 °C reading differs from
  the cited dry runs, but the older report's causal assertion that the seed
  was read is unsupported. The malformed fraction-vs-percent interpretation
  is plausible for the described seed, but the exact run-217 bytes were not
  retained.
- Run 435 does preserve input and after-load files. The file was rewritten to
  a dry forecast and the live readings/monitor were dry-like. This proves a
  rewrite and the absence of an observed effective rainy result in run 435;
  it cannot distinguish “seed not read” from “seed read then replaced or
  overridden.”
- The rFactor 1.255 `spec_meteo.md` describes a different executable and its
  mode numbering is not evidence for GTR2's internal selector. Simwiki's
  generated-file / Changeable-only description remains a community hypothesis.

### Confidence labels

**Directly observed:** PE hash and instructions above; run 453/454 metadata and
telemetry; GDB hash/fields; current weather-file hash; run 217's missing input
capture; run 435's input/after-load distinction. **Analysis-backed:** semantic
function labels and weather-block field meanings from the local
Ghidra-derived `../agentshare/gtr2.1` reference, cross-checked against PE call
sites and strings. **Inference:** if the internal selector was zero at both
startup and session restart, generated output could replace an earlier seed
before the session loader reads it. **Unknown:** selector-to-PLR mapping,
actual per-run file opens/content, writer/reader path prefixes, and whether
generation has a random input.

## Runtime follow-up (2026-12-29)

The one-session path-filtered attempt is recorded at
[`fuel_weather_runtime_read_trace_20261229.md`](fuel_weather_runtime_read_trace_20261229.md).
The existing launcher reached the verified main menu, but one previously used
click / Return / click Race Weekend route did not advance. The trace therefore
contains no `weather.txt` path event before the session, and no telemetry or
session result metadata was produced. Saved Config.ini, PLR and weather-file
hashes were unchanged. This is a navigation stop, not evidence against a
session read. Do not repeat that route or make another weather/fuel run until a
materially different, evidenced session-start route is available.
