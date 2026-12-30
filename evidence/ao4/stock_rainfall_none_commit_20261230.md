# AO4 stock Rainfall NONE held-summary attempt (2026-12-30)

## Result

The single card-29 command stopped at a **prelaunch cleanup guard**. Wine and the port game were never started. No Rainfall, PLR save or session claim follows. The card's one-command budget is exhausted; do not retry it under this card.

The fresh private bundle is `../open-gtr2-evidence/ao4_port_rainfall_none_20261230.RUqQKr/`. Its final `SHA256SUMS` verified all 9 files (163,549 bytes, no screenshots). The attempted command from the project directory was:

```sh
bash ../open-gtr2-evidence/ao4_port_rainfall_none_20261230.RUqQKr/run_locked.sh --dist dist/rfpc --targets 0
```

It acquired the named `AO4-port-rainfall-none` runtime lock, started its own isolated 1280×1024 Xvfb `:77`, verified the pinned controller/source/executable/menu/options/seed inputs, and passed `scripts/check_limits.sh`. The controller then called `game_cleanup_state()` to require an empty display before launch. That helper expected `xwininfo -root -tree` to contain `There are <N> children`; the local `xwininfo` uses a `<N> child...` format, so the parser raised `RuntimeError: cannot parse isolated display window count`. The command exited 1 after 16.09 seconds. The controller did not create a `runs/` directory or invoke Wine.

The wrapper stopped its Xvfb child and released the lock. A post-command process check found no `rfpc.exe` or `Xvfb :77` process, and the lock was absent. The terminal showed the `RuntimeError` described above; the sealed bundle contains the limits output, X display description, controller, input, offline classifier matrix and manifest, but no separate copy of stderr. `check_limits` reported 7.0 GiB shared scratch free and 32.0 GiB state usage; it returned OK with tight headroom.

## Offline preparation and reconsideration

The seed PLR has FRACE2, Rain Amount 0.50000, QUICK1 and Donington. The retained Donington 50% and NONE screenshots passed both Rainfall-text and thumb-position guards offline; swapped-label controls were rejected (`offline_matrix.json`). Those are classifier checks, not a live target-0 result.

A separate, newly budgeted card could correct the `xwininfo` parser against captured local output or use a display probe with a documented output grammar, review it independently, then perform the first actual target-0 launch. Keep the fixed-dry save/session and original rain-physics questions open until live evidence exists.
