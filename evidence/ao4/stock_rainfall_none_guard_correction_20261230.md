# AO4 stock Rainfall NONE and display guard (2026-12-30)

## Verdict

One card-30 port launch established the **stock GTR2 Grand Prix Rainfall 50%→NONE preview, delayed save and fixed-dry Race selection**. The run did **not** meet the card's full acceptance: after the game process group ended, the isolated X display retained one unnamed 10×10 child window, so the byte-exact display cleanup guard failed. The controller marked `success=false` and preserved its private work copy. Do not classify the window's owner from its geometry alone or mark display cleanup passed. No retry was made.

The sealed private evidence is `../open-gtr2-evidence/ao4_port_rainfall_none_guard_20261230.Sreb68/`; all 33 entries in `SHA256SUMS` verified, with three screenshots and 3,340,995 bytes of files. The one command from project cwd was:

```sh
bash ../open-gtr2-evidence/ao4_port_rainfall_none_guard_20261230.Sreb68/run_locked.sh --dist dist/rfpc --targets 0
```

Before this launch, the fresh bundle's Xvfb-only control captured two byte-identical empty-display `xwininfo -root -tree` outputs, a distinct tree with an `xmessage` child, then the restored baseline. The four raw outputs and hashes are in `offline_display/`; no Wine/game was used in that control. The previous card-29 bundle was not relaunched.

## Runtime observations

- The seed profile had `FRACE Weather="2"`, `Rain Amount="0.50000"`, `QUICK Weather="1"`, Donington and stock Grand Prix settings. The executable, menu, options, source and seed hashes were pinned by the controller. The game logged NVIDIA GTX 1060/Vulkan 1.4.
- `summary_before.png` visibly showed Donington, Rainfall **50%** and the middle thumb. One held drag from x=909 to x=780 produced two settled `NONE` screenshots with the thumb at the left endpoint. The Rainfall crop and thumb detector accepted all three images. Distance remained visibly 50%.
- `before_drag.PLR`, `after_drag.PLR` and `before_continue.PLR` were byte-identical (SHA-256 `f43a8a1ae2ea6a762ffd0b754fe4144ee2cf22b8889b9968b5f6e7cd9d5cdf66`). After the single Continue, the PLR differed only in `FRACE Weather` **2→1** and `Rain Amount` **0.50000→0.30000**; `QUICK Weather` remained 1. This observed rain amount likely reflects intermediate thumb traversal, but its cause was not separately isolated.
- The session log reached `weather: session 7 ... Weather mode 0` and `session: Race begins (type 7, 4 AI)`. No generated `run/UserData/Log/weather.txt` was present in the preserved work copy. The controller recorded 51.89 seconds from staging through cleanup. These are port-side selection/readback results, not original rain intensity or wet-physics parity.

## Cleanup boundary

`result.json` records no remaining work-cwd process and no remaining member of the launched process group. However, `prelaunch_tree.txt` had zero root children and `runs/target_00/postcleanup_tree.txt` had one unnamed `0x200001` child, 10×10 at -20,-20. The guard refused success and kept the work copy at the path recorded in `runs/target_00/scratch_work_path.txt`. The wrapper subsequently stopped its owned Xvfb; a post-command check found no `rfpc.exe`, `Xvfb :77`, display socket or runtime lock. This later host cleanup does not erase the earlier guard failure.

The stock target-0 functional observation may be incorporated into the scoped AO4 UI/runtime assessment. The display-window ownership and cleanup mismatch require separate evidence before claiming the card passed in full or treating the private scratch work as safe to delete.
