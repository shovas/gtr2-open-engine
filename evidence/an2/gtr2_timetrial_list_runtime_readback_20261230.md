# Original Time Trial FILES-list runtime readback: pre-route guard stop (2026-12-30)

## One-run scope and pins

One approved, one-shot WineDbg controller was launched on the writable GTR2 test copy under `scripts/runtime_with_lock.sh`. It used the reviewed card62 list-observation plan and a fresh private bundle at `../open-gtr2-evidence/an2_timetrial_list_runtime_readback_20261230.hDKlVj/`. No original-install content was read or written. The input PE was pinned to SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`; repository HEAD was `8547eb1e0fe03941ab693f239a96dff2e3952373`. The complete private rollback covered 4,229 test-copy paths and 3,999 files (55 selected plus 3,944 outside files), 6,394,034,521 bytes. Its 4,010-entry PREPARE manifest SHA-256 was `9cc272055a85dc39ad81f8add300f254fda27c2655411cf175b9620abc95207d` and passed `sha256sum -c --quiet` before launch.

The controller checked the named wrapper lock, current HEAD, test-copy inventory and backups, scratch/adjacent capacity, free owned display, process absence and NVIDIA availability. It started owned `:90`, staged only the writable test-copy F550 profile and `.gal`, and started the existing WineDbg GDB-proxy recipe without `preexec_fn=os.setsid`. Fresh `info files` gave preferred `.text` `0x00401000` and runtime `.text` `0x00f31000`, delta `+0x00b30000`. All eight planned list breakpoints were armed before any Time Trial navigation. The breakpoint sites were PE VAs `0x004975ac`, `0x004975b5`, `0x004975c3`, `0x004975e7`, `0x0049768f`, `0x00497620`, `0x0049762b`, and `0x00497660`; the private `addresses.json` records the corresponding runtime VAs.

## First failed guard and result boundary

At 42.21 seconds, after finding the original GTR2 window, the controller stopped on `RuntimeError: game window process cmdline is not pinned test copy`. Its extra identity guard required the process command line to contain `GTR2Steam`; the fresh `/proc` process readback instead showed the relative Wine command line `GTR2.exe -trace=100`. The debugger command line was `start.exe /exec winedbg --gdb GTR2.exe`. The game process was same-user and had an exact window PID/start-time token, but this run did **not** capture the game process working directory or another independent path identity before the guard. Therefore the relative argv cannot by itself prove the absolute executable path, and the controller correctly stopped under its configured guard. The next controller must establish an independent path/ancestry identity if it accepts relative Wine argv; that is a new prelaunch review item, not permission to relax the check in this spent run.

No `TIME TRIALS` click, summary, monitor, TIMETRIAL-tab click, selector screenshot, LOAD or DRIVE action occurred. The trace has zero hits at all eight breakpoints because the route stopped before their intended trigger. That is **not** evidence of zero enumerated `.GTT` files, a null root, predicate rejection, or an empty-list cause. No retry was made.

## Rollback and raw evidence

The exact attributed game and debugger processes were stopped. At 57.19 seconds the controller found three selected-root changes, no outside changes, and copied 57,046 bytes of output; none was omitted. It restored selected roots by 72.16 seconds, checked outside paths by 86.94 seconds, and directly verified all 4,229 original paths, launcher outputs and read-only TimeTrial state by 116.64 seconds. The owned Xvfb stopped. The wrapper returned code 1 and released its exact lock. A separate readback found no same-user GTR2 process, no `:90` display or X lock, and no runtime lock. `RESTORE_VERDICT.json` says `restored=true`, `paths_checked=4229`, zero outside changes and display stopped. No `RECOVERY_REQUIRED.json` was produced.

The private bundle retains `PREPARE.json`, full rollback bytes, addresses, debugger transcript, exact process readbacks, `events.txt`, `output_diff.json`, `RESTORE_VERDICT.json` and `verdict.json`. Its final `RUN_SHA256SUMS` SHA-256 is `e148749acb27034abc86c9733c3c85ce074fb247dee96dee25cc20d7653b0ca7`, and all listed files passed `sha256sum -c --quiet`. This is a safe pre-route guard failure with verified rollback, not a list-runtime observation. Do not reuse the bundle or repeat this run unchanged.

## Sources

- Reviewed observation contract: [`gtr2_timetrial_list_runtime_preflight_20261230.md`](gtr2_timetrial_list_runtime_preflight_20261230.md).
- Proven original page route and rollback precedent: [`gtr2_timetrial_select_page_20261230.md`](gtr2_timetrial_select_page_20261230.md).
- Private bundle named above, including `pre_stop_process.json`, `addresses.json`, `events.txt`, both SHA-256 manifests and final verdict.
