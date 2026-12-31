# HUD time rollover formatting

HUD lap and gap formatters previously calculated minutes before rounding seconds, allowing a near-boundary value such as 59.9999 seconds to display `00:60.000`. They now round the finite magnitude to milliseconds before splitting minutes and seconds. Existing sign, padding and nonpositive lap placeholders are retained; nonfinite or too-large values display a placeholder rather than undergoing an invalid integer conversion. `nearbyint` follows the active floating-point rounding mode; exact halfway tests below use the host default mode.

`python3 tests/test_hud_time_carry.py` compiles the actual formatter bodies with minimal host dependencies. The pre-change body produced `00:60.000` and `0:60.000` for 59.9999 seconds; the fixed body passes rollover at 60 and 120, exact and ordinary times, halfway cases under the host default mode, signed and zero gaps, small positive values, placeholders, nonfinite/large values and short/zero output capacities. No game or original-GTR2 runtime result or exact original rounding claim follows.

Quick documentation checks and `./scripts/build_pc_linux.sh --mode release --jobs 4` passed. The Windows-target executable SHA-256 is `55aa6a9ad642fb629fd8ec5c621bcb232abf43177d659a71749a7561f04d3618`. No Wine or game was launched.
