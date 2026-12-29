# Offline repair of the original wetness-watch summary guard

Date: 2026-12-29. No game launch, profile edit or debugger run. Both images came from the verified first-watch raw bundle `../open-gtr2-evidence/ao4_original_wetness_watch_20261229/`.

The first watch script stopped before input because full-screen `tesseract --psm 11` omitted the visibly present `DISTANCE` label on the 1280×1024 stock Grand Prix summary. A targeted `225x45+590+425` crop, passed through `tesseract --psm 6`, returned `DISTANCE 6% ||` on `summary_attempt1.png` and an empty string on `menu_probe.png`. The coordinator independently repeated both commands and observed the same distinction. The next guard should require `DISTANCE` in this crop together with the saved FRACE1 input assertion, preserve the source screenshot, and proceed on the first accepted summary frame.

This rule is tested only on the two retained images at this resolution and theme. It is a page discriminator, not evidence that a drag was dispatched, a watchpoint fired, or a profile value was saved. The separately bounded one-drag/one-Continue debugger retry is specified in `docs/MISSION.md`; stop if a fresh screenshot remains ambiguous.
