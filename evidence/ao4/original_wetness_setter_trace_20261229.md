# Original Rainfall slider: bounded PE dataflow

Date: 2026-12-29. Read-only examination of the owned GTR2 PE32 `GTR2.exe` (SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`). Three targeted pivots were used; no game launch or asset edit. The local symbol labels are not treated as authoritative names.

## Verified direction: active mode to slider

The `APP_SLIDER_WETNESS` vtable at VA `0x0067891c` differs from its base slider at `0x00673564`: slot `+0x5c` leads to `0x004a3420`, `+0xb0` to `0x004a3480`, and `+0xbc` to `0x00497160` (which returns object `+0x130`). Independent `llvm-objdump` inspection of the owned PE confirms `0x004a3437` loads active mode index from `0x00952894`; `0x004a343c–0x004a343f` computes and reads `0x00950b98 + 36×mode`. If the selected mode is `1`, `0x004a344b` writes integer 0 to slider object `+0x130`. If it is `0`, `0x004a345b` writes integer 11 there. For other values, `0x004a3467–0x004a3478` reads f32 `0x00950dd8`, scales/rounds it and stores the result at `+0x130`.

At `0x004a3499–0x004a34a7`, the display method reads `+0x130` and branches for values below 1. It loads string data at `0x0066dbec` for the `NONE` branch. Values above 10 branch at `0x004a34e1–0x004a34e6` to string data at `0x0067b274` for `CHANGEABLE`. This is a concrete setting-to-widget/display path, consistent with the controlled FRACE1/NONE and FRACE0/CHANGEABLE screenshots. It does not prove a drag writes the setting.

## Unresolved reverse edge and stop

The three targeted pivots did not identify a write from the generic drag path or slider object `+0x130` back to the active mode-indexed `0x00950b98`, f32 `0x00950dd8`, FRACE PLR field, or a separate persistence file. Targeted references around `0x00524220`, `0x00524ecd`, and `0x0052a691` compare or serialize a mode value, but did not establish the slider caller/write edge. The controlled visual drag left the PLR byte-identical both immediately and after BACK (see `evidence/ao4/original_rainfall_slider_20261229.md`). The first unresolved edge is the generic slider input callback or a later commit handler consuming object `+0x130`.

The bounded card stops here. A next independent discriminator would be a scoped static trace from the `+0xbc` value-pointer use through the generic input callback. A separately budgeted single-run watchpoint on `0x00950b98 + 36×activeMode` and `0x00950dd8` during the proven drag could then distinguish an immediate in-memory write from a display-only change; it must not be inferred from another screenshot alone. Do not implement the port slider mapping from the 0–11 range by itself.
