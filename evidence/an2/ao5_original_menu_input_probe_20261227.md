# AO5 original Race Weekend navigation probe — 2026-12-27

## Result

The original game reached its OCR-verified main menu under the existing Wine prefix.
The launch helper reported `VERDICT=MENU` only after it found both `SINGLE PLAYER` and
`RACE WEEKEND` markers. DXVK identified NVIDIA GeForce GTX 1060, driver 580.196.11.

One X11 click on the visible Race Weekend row selected/highlighted it, but left the game
on the main menu. One Return with the row visibly selected also left the game on the main
menu. No Race Weekend page, Brno challenge, or race session was reached. No further input
cycle was attempted. This was a bounded attempt at a different menu route from the
Driving School probes; it did not repeat those probes' target or sequence.

The reference `gtr2-nav.py --help` entry point also fails under the host Python before
navigation starts because its client passes Windows-only `creationflags` to
`subprocess.Popen`. This is a tooling limitation, not evidence that the game needs the
native Windows OS. Classification: **WINE-EXTEND / current Wine configuration failure**
for this automation path. The remaining input-to-page transition needs a Wine-compatible
automation route; native Windows is not established as necessary. The screenshot marker
and row selection are verified under Wine, but start-light parity is still unobserved.

## Preserved output

Screenshots and final-frame OCR are outside the shared scratch mount at
`../open-gtr2-evidence/ao5_original_menu_probe_20261227/`:

- `original_main_menu.png` SHA-256 `5a00655bcce2c3681ce2dc2a2c9a2e4c3fbc6ab9ef440124133befb63bca07e4`
- `race_weekend_selected_after_enter.png` SHA-256 `7fe0f0a3df8fde4b70a9ed1fa822876bf0dc0d449022ccb0fd577b84464075b6`
- `race_weekend_selected_after_enter.txt` SHA-256 `5c2b886fa5602eed56b0a52dac62223b04c81a174170159f6ebfb5bf47e53139`

The original game install remained read-only; the launch used the writable test copy.
