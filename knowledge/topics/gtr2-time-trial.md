# GTR2 Time Trial and shipped ghost files

Status: original summary, cockpit and local selector page observed; ghost loading and port player journey remain open (2026-12-30).
Use this topic before changing Time Trial menu activation, session kind, ghost import,
results, or career state. Full per-file hashes and method are in
`evidence/an2/gtr2_gtt_corpus_20261230.md`.

## Sources and observations

- Original installed UI `../isimotor/GTR2Steam/UIData/gtr2ui.mnu:6142-6150`
  routes `APP_BUTTON_GAMEMODESELECT_TIMETRIAL` to `SUMMARY_GHOST`.
  The page at `:12953-13130` offers skip outlap, visible raceline,
  persistent ghost, and Continue to `MONITORPAGE`. This describes UI intent,
  not the actual session or ghost behavior.
- The installed `MONITOR_TIMETRIAL` tab action at the same UI file
  `:8788-8798` targets `TIMETRIAL_SELECT`. That page's local file-list
  and LOAD control definitions are at `:8848-8922`. This describes the
  menu's intended route; it does not establish a successful load.
- A single guarded original-GTR2 Wine route reached a fresh, reviewer-approved
  `SUMMARY_GHOST` for Imola GP 2004, then the monitor and a visible F550
  cockpit after DRIVE. A new `Entered Game::Restart()` trace line did not
  appear, so that run's defined session tier remained unmet despite the
  cockpit image. A path-filtered watcher captured zero TimeTrial opens on
  that route. See `../../evidence/an2/gtr2_timetrial_original_route_20261230.md`.
- A separate one-click original monitor route reached the local selector
  page. Fresh image review showed the TIMETRIAL tab active, an empty `FILES`
  list, blank NOTES and visible grey/disabled LOAD. No LOAD or DRIVE click
  was made. Why the list was empty is unknown; do not infer absence or
  incompatibility of the 29 shipped `.GTT` files. See
  `../../evidence/an2/gtr2_timetrial_select_page_20261230.md`.
- The owned original install contains 29 `TimeTrial/**/*.GTT` files. All 29
  are complete gzip streams. Decoded header offset 45 is `GTTF`, with f32
  version 1.0 at 49. A u32 at 53 gives a `.TRK` basename starting at 57;
  the next u32 and `.AIW` basename follow. Both lengths match per file,
  across values 8..18. Largest decoded file in this corpus is 176,557 bytes.
  See the evidence table for SHA-256, sizes and per-file lengths.
- `game/apps_input.c`, `game/apps.c`, `game/nav.h` have no distinct Time
  Trial selector/session route. Mission capability 10 remains partial for
  Time Trial. Inherited rFactor session behavior does not establish GTR2
  Time Trial semantics.

## Relationship to replay

The 45-byte prelude and first two length-prefixed track paths resemble the
original `.Vcr` envelope. `.Vcr` instead has `IRSR` and version 1.05 at
those offsets. The `GTTF` body and playback semantics are unknown. Do not
route `.GTT` to the `.Vcr` reader based on the shared prefix. See
`knowledge/topics/gtr2-replay.md` for the replay evidence and its distinct
open questions.

The bounded owned-PE selector-1 check now establishes that `0x00527051–0x0052705d` compares `GTTF`/1.0, and caller `0x0052be49` requests two path strings then one byte. Two owned files place that byte at decoded offsets 91 and 77. The selector producer and byte semantics remain unknown (`evidence/an2/gtr2_gtt_loader_edge_20261230.md`; cumulative addresses in `knowledge/topics/gtr2-binary-reverse.md`).

A further bounded static trace found a setter at original PE `0x00526ff0` and two writes of selector 1 from `0x0052e980` through member pointers `+0x18/+0x1c`. One direct incoming reader call at `0x0052f0d7` uses its owner's `+0x6f4` stream. Object aliasing and the visible UI route remain unproved; a third setter caller was not followed (`evidence/an2/gtr2_gtt_selector_producer_20261230.md`).

The bounded alias follow-up confirmed only selector-1 child pointers through parent `+0x18/+0x1c` and a reader owner in `ESI`; the third setter site writes selector 2. No object identity or UI link was established (`evidence/an2/gtr2_gtt_reader_alias_20261230.md`).

A bounded owned-PE file-list trace found the default `TimeTrial\` string
assigned to member `+0x58`, a `TIMETRIALDIR=%s` formatting reference to that
member, and a separate `*.GTT` enumerator caller supplied with a dynamic root
pointer. Its per-candidate boolean helper has a preceding value check and a
string-suffix comparison against global state. The windows do not connect
the default member to the enumerator root or identify the helper's state as
track/car/profile/session. Thus they do not explain the fresh empty FILES
list and do not justify an eligibility rule. See
[`../../evidence/an2/gtr2_timetrial_filelist_predicate_20261230.md`](../../evidence/an2/gtr2_timetrial_filelist_predicate_20261230.md).

A direct-xref-only follow-up of root global `0x00b697e4` found nine reads but
no direct writer. The global lies in the unbacked virtual tail of PE `.data`;
its runtime producer and any alias with default `TimeTrial\` at member `+0x58`
remain unknown. This does not establish the scan root or explain the empty
list. See
[`../../evidence/an2/gtr2_timetrial_list_root_source_20261230.md`](../../evidence/an2/gtr2_timetrial_list_root_source_20261230.md).

The next bounded runtime discriminator is now preflighted: arm the relocated
root, enumerator-return, candidate-predicate, and display-stem breakpoints
after the main-menu readiness guard but before the first TIME TRIALS click.
Only EAX=0 at the first enumerator return before any candidate supports “no
entry for this invocation”; a later zero after prior entries is normal
exhaustion. A predicate miss alone does not establish zero candidates. Prior
WineDbg evidence supports relocation and breakpoint control, but not this
route. No launch occurred during this preflight, and a future one-run attempt
still requires a fresh full-backup bundle and both fresh image approvals. See
[`../../evidence/an2/gtr2_timetrial_list_runtime_preflight_20261230.md`](../../evidence/an2/gtr2_timetrial_list_runtime_preflight_20261230.md).

## Next discriminator

The local page is now located. Determine the FILES population/filtering
prerequisite for a compatible ghost before any guarded LOAD action or
selector-1 trace. A bounded static predicate now exists, but it does not
explain the empty list because its runtime inputs and selector object
identity remain unknown; the empty observed list supplies no safe selection.
Then establish the object identity and following `GTTF` body/ghost
lifecycle contract; crosswalk the port's session/result consumers only
after those links are evidenced. A navigable page alone is not a playable
Time Trial journey. Treat any original-binary disassembly as read-only and
record addresses, offsets, methods and conclusions cumulatively in
`knowledge/topics/gtr2-binary-reverse.md`.
