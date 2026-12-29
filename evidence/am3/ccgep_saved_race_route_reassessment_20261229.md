# CCGEP last-saved-race route reassessment — 2026-12-29

## Question and scope

Could the Crew Chief GTR2 Enhancements Project (CCGEP) `-cclsr` option provide a
materially different route into a Race Weekend session for the blocked AM3
weather-file trace?

This was a bounded, read-only review. I read the CCGEP manual's system
requirements, command-line switch, last-saved-race, and always-enabled-fixes
sections; checked the community route lead; and searched the existing original
and writable GTR2 trees plus the shared-agent directory (maximum depth 4) for
CCGEP-named files and `CrewChief.dll`. The inventory command was:

```sh
find "${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam" ../isimotor/GTR2Steam /home/agentshare -maxdepth 4 \
  \( -iname '*ccgep*' -o -iname 'CrewChief.dll' \) -print
```

No plugin was downloaded, installed, or run, and no game files were modified.
The local search found only the existing `ccgep_sample_scripts` directory in
shared-agent material, not an installed plugin in either GTR2 tree. This is a
point-in-time inventory, not proof that the plugin cannot be obtained
elsewhere.

## Evidence

**Source facts — CCGEP's own manual:**

- The manual documents `-cclsr` as loading the last saved race weekend and
  describes it as useful for repeated content/track testing, not normal play.
- Its list of “Always enabled Fixes and Enhancements” includes “Applies
  changeable weather patch by Jstn.” The manual does not document a switch to
  disable that patch.
- The manual says the plugin supports the Steam GTR2 executable. This makes it
  potentially relevant to the local target executable, but does not make the
  resulting runtime stock-equivalent.

The manual is `https://thecrewchief.org/downloads/gtr2/GTR2_CC_EP.pdf` (sections
“System Requirements,” “Video Mode Command Line Switches,” “Load Last Saved
Race,” and “Always enabled Fixes and Enhancements”). A community forum reply
also recommends `-cclsr` as a last-save shortcut; it is secondary corroboration,
not the basis for the disposition:
`https://www.overtake.gg/threads/gtr2-launcher.298259/`.

**Project-local facts:** the original-GTR2 and writable test-copy trees checked
do not contain the CCGEP plugin. The previous AM3 trace attempt reached the
verified main menu but did not enter a session; its route and evidence remain
documented in
[`fuel_weather_runtime_read_trace_20261229.md`](fuel_weather_runtime_read_trace_20261229.md).

## Assessment and decision

**Inference:** `-cclsr` could avoid the unresolved menu activation path if a
usable saved Race Weekend exists. However, it would run the game with an
always-enabled third-party changeable-weather patch. The available manual does
not establish whether that patch changes file generation, selector, session
load, or other behavior relevant to AM3. A trace from this modified runtime
cannot be accepted as evidence of stock GTR2 weather-file semantics. The
existing evidence also does not establish that a suitable saved weekend is
available in the current profile state.

**Decision:** reject CCGEP `-cclsr` as an AM3 stock-baseline route for now. Do
not install it, create a saved session, launch another trace, or claim the
weather blocker is resolved. The AM3 route blocker remains unchanged and the
mission queue gains no runnable task from this lead.

Reconsider only if either (a) new independent evidence establishes a
plugin-free, materially different route into the stock Race Weekend, or (b)
reliable documentation or a controlled comparison establishes that CCGEP's
always-enabled weather patch leaves the exact AM3 file-read behavior
stock-equivalent, and a valid saved Race Weekend input is independently
confirmed. Any later runtime plan must separately define trace events,
session-entry marker, telemetry/result acceptance, timeout, and stop budget
before launch.
