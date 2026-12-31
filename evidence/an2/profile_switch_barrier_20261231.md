# Card99b: profile transition barrier placement

**Scoped result:** a host fixture using the exact extracted `profile_button` and
`load_profile` bodies, production `game/profile.c` and `game/common.c`, and
explicit POSIX/UI seams establishes the current Add Profile call order. A
fixture-only rejected guard at the start of the Add branch prevents that
fixture's creation and selection. It is not a production guard, full app/UI
integration, real grade flush, original-game observation, or durability test.

The disposable fixture first opens synthetic Alice and gives the fake career a
path. On Add Bob, its ordered events are: career-save seam; production
`profile_create` calling the fixture file writer; new-controller seam; a second
career-save seam during extracted `load_profile`; presets seam; success with Bob
active. Bob's `.PLR` exists. In a separately seeded root, a fixture-only guard
returns `-1` before the first side effect: Alice remains active, Bob's file does
not exist, and neither the career, controller nor presets seam is called. In
both cases Alice's fixture bytes and a separate legacy sentinel remain unchanged.
The fixture asserts the event sequence and bytes. The career seam logs rather
than writes; the grade failure is forced, not connected to Driving School; the
profile file writer and filesystem are POSIX seams, not the production PC
backend or shared writer. No game or Wine ran.

| Transition | First relevant action or possible persistent side effect | Caller behavior and coverage |
| --- | --- | --- |
| Add Profile | `career_save`, then `profile_create` writes a PLR before `load_profile` (`game/apps_input.c:311–345`; `game/profile.c:392–435`). | Executed extracted body + production profile with seams. A fixture-only early `return -1` blocked these actions; actual app has no such barrier. |
| Profile dropdown | `profile_scan` reads directory state, then `load_profile`; the latter may save career before opening the new profile (`game/apps_widgets.c:234–244`; `game/apps.c:940–951`). | Static source review only. `load_profile` returns `void`, so the caller has no rejection result to handle. |
| Profile list | Calls `load_profile` for a distinct selected profile (`game/apps_lists.c:1555–1560`). | Static source review only; same void-return boundary. |
| Startup requested profile | `profile_open` may clear/change the active profile; a failed open can call `profile_create` before `load_profile` (`game/apps.c:1034–1043`). | Static source review only. A restart-recovery gate must precede these calls if it depends on prior pending work. |
| Delete Profile | Closes career and invokes `profile_delete` before loading a remaining profile (`game/apps_input.c:353–370`). | Static source review only. Its ignored delete result and partial removal are separately recorded by Card101. |

The first unsupported boundary is the actual UI caller chain and production
settings/controls/career behavior: the fixture substitutes those functions and
does not execute the dropdown, list, startup or deletion handlers. The result
therefore cannot prove that a proposed guard reports failure correctly through
those handlers, nor that it saves or recovers pending grades. A viable production
change must give every side-effecting entry point a checked pre-transition
result, and define how a failed result is surfaced before proceeding; the
fixture does not implement that design. Existing registry/bootstrap and identity
ambiguities remain open.

Private bundle `../open-gtr2-evidence/ds-profile-barrier.x2os91g4/` contains
`run.py`, asserted output, source SHA-256 pins, and `SHA256SUMS`. Run from the
repository root with `python3 ../open-gtr2-evidence/ds-profile-barrier.x2os91g4/run.py`;
it compiles into a secure temporary directory and uses only disposable files.
The harness derives function bodies from current source, so compare the recorded
pins before reproducing it. No proprietary files or legacy progress are read or
changed.
