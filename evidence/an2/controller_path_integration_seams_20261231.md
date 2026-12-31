# Controller transition and PC slot-state seam — 2026-12-31

Card99ab stopped at the lack of a production-backed transition and slot-state fixture. This follow-up executes actual `game_path`, `slots_path`, `game_load`, `controls_load`, `controls_set_player`, `controls_test_game`, save-hook/save bodies and PC `plat_joy_memory` / `plat_joy_memory_save` bodies. The PC `JoyMem` declarations and state variables are extracted from source; the host defines a layout-equivalent GUID. No production code or real files were modified.

`python3 tests/test_controller_path_integration_seams.py` passed. Lock, hardware, settings, own-root mapping, directory lookup, controller I/O, slot-file read/write, slot capture and slot-difference operations are fakes. Thus the fixture executes PC slot path/ready/placed/keep control flow but does **not** establish real DirectInput, synchronization, slot selection, file format, filesystem or Windows behavior.

| Scenario | Observed within seams | Limit |
|---|---|---|
| Game startup, Alice | Actual `game_load` constructs Alice's controller path; actual PC memory routine retains her `.slots` path, clears and fills slot state via fake read, marks ready. Slot read precedes controller read. | Own-root seam returns fixed `own`; it does not test configured PC paths. |
| Switch to empty player | Actual constructors yield empty controller/slots paths; PC routine clears remembered path, ready and memory. With fake `slots_differ` returning difference, enumeration is requested; controller read is skipped. | Empty player is not a rejected overflow. The placed flag and slot-difference result are set by the fixture. |
| Valid Carol switch | Controller and PC memory paths target Carol and ready returns. `g_root` remains startup root despite another root argument. | Lookup is fake and returns a miss, exercising fallback only. |
| Test mode on/off, same active Carol | Actual `game_load` skips slot-memory calls in test mode; turning it off restores controller path and game state, retaining Carol's slot-memory path. `profile_current` is Carol throughout. | Profile changes while test mode is active are not tested. |
| Keep-slots disabled | Actual PC routine clears remembered path, memory and ready; `plat_joy_memory_save` does not call fake writer. | Keep choice and slot-difference result are fake; no real enumeration. |

**First unsupported boundary for Card99aa:** this fixture does not implement or demonstrate an overflow-invalid state. It does not exercise the Vita `settings_load` cross-call, unchecked preset operations, a profile change while test mode is active, or real platform filename mapping and identity. It cannot justify clearing `g_root` or skipping slot reset. Before production changes, review the intended ownership and state contract for those cases, or narrow the task and retain these exclusions. No no-follow, race, crash-durability, gameplay parity or PC runtime guarantee follows.
