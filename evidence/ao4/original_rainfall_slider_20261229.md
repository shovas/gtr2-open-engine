# Original GTR2 Rainfall slider: visual change without PLR save

Date: 2026-12-29. Scope: stock `SUMMARY_GRANDPRIX` in an exact writable test copy of the owned GTR2 installation. The original installation was read-only. This is a UI and save-boundary observation, not a claim of weather-session or physics parity.

## Controls and evidence

The controlled input retained `FRACE Weather=1`, `CURNT Weather=0`, `QUICK Weather=1`, and `Rain Amount=0.00000`. The pre-run PLR, install weather file and Config hashes were respectively `7d89f6da805b0b602c605a79db15d0af1c7cd2cb9448edd44aee5d9ab30fae2a`, `914ee19a3b7f6045dab307e52709580e5ba330b70554f9385d6b12a96538f4a9`, and `2015419efb73f41e323e62739678b50de1826dcae518479aba305b9041844494`. Each run restored those exact bytes. The original game process and runtime lock were cleared. No session was entered.

Earlier controlled summary screenshots on the same 1280×1024 display showed `RAINFALL CHANGEABLE` with a right-hand thumb under FRACE0 and `RAINFALL NONE` with a left-hand thumb under a one-byte FRACE1 input. That establishes a saved FRACE-to-display association, not the reverse assignment. The stock menu uses `APP_SLIDER_WETNESS` at `gtr2ui.mnu` line 14870; the Grand Prix page does not use `APP_SPINBOX_RACECOND_WEATHER`. The owned PE has a distinct slider object with a 0–11 constructor range and a separate unprefixed `Rain Amount` descriptor (0–1 range). See `knowledge/topics/gtr2-binary-reverse.md` for addresses and method.

| Bounded run | Result | PLR observation | Raw bundle and verified manifest SHA-256 |
|---|---|---|---|
| Initial guard check | Reached summary on first attempt. Full-screen `tesseract --psm 11` omitted visibly present `RAINFALL NONE`; stopped before input. | Exact baseline restored. | `../open-gtr2-evidence/ao4_original_rainfall_slider_20261229/`; `9934541a1b8875fa9ea8c9c8f28de25ab057a7a3a0ee8ff91b62ee0ac6663225` |
| Corrected held drag | Held at about (800,501), moved to (1040,501), released. Independent screenshot inspection shows thumb left→right and NONE→CHANGEABLE. Full-screen OCR omitted the changed label and falsely reported no movement. | Before drag, after drag and post-run PLR were byte-identical; FRACE1, QUICK1, CURNT0 and Rain Amount0 persisted. | `../open-gtr2-evidence/ao4_original_rainfall_slider_retry1_20261229/`; `c228cbf5916779393d7359a1e8da68d27922b155f6041678dfeec1d22c7a0561` |
| Distinct BACK page exit | Repeated the proven drag. The 140×45 label crop changed by 846 pixels. Clicked BACK; OCR confirmed main menu. | Before drag, after drag and after BACK PLR were byte-identical with the same four values. | `../open-gtr2-evidence/ao4_original_rainfall_page_exit_20261229/`; `e94518b971b116019fce99f65d1aa63a582af57989ec7448adae6d2f71a6f4e8` |

All three top-level `SHA256SUMS` manifests passed `sha256sum -c`. The screenshots and PLR snapshots are in the external bundles, not the repository. The BACK run rules out an immediate or BACK-page **PLR** save for that input. A later Continue/session commit or another state file is unresolved. The static UI range alone does not justify mapping the port's 0–100 generic slider to FRACE or Rain Amount.

## Next discriminator

Trace at most three targeted owned-PE caller/write pivots from the `APP_SLIDER_WETNESS` value pointer and vtable toward its commit boundary. Record concrete addresses and context, or the first indirect edge and one follow-up observation. Avoid another live drag or Continue run until the trace identifies what that observation would discriminate. The bounded card and stop condition are in `docs/MISSION.md` under AO4-WETNESS-SETTER-TRACE.
