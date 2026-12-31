# Original Time Trial FILES population boundary (2026-12-30)

## Scope and pin

This is a bounded read-only static trace of the three mission-card literals
and their direct callers. The input was the writable GTR2 test-copy PE at
`${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/GTR2.exe`; an
`O_RDONLY|O_NOATIME` SHA-256 read returned
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`
(3,541,504 bytes), matching the owned-PE record in `knowledge/SOURCES.md`.
No original-install PE was opened, no `.GTT` contents were read in this
task, and there was no game launch, debugger, build, or engine edit.

Method: the PE32 section headers established image base `0x00400000` and
`.rdata` RVA `0x0026b000`, raw file pointer `0x0026a400`; therefore
`VA = image base + section RVA + (file offset - raw pointer)` for these
three bytes. One radare2 `aaa; axt` command queried
only the three requested target VAs; bounded `objdump -d -M intel` windows
then checked those callsites, the enclosing list routine, and its one direct
boolean helper. No unrelated string or xref sweep was performed. The
test-copy path
`${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/TimeTrial/Imola/Henrik Roos - 1_42_146_Imola_550.GTT`
exists (105,900 bytes by metadata); its contents were not read. Card59's
fresh selector image shows Imola GP 2004 and an empty `FILES` list, but the
screen and filename do not establish file eligibility.

## Three literal xrefs

| Literal | PE file offset → VA | Direct reference and observed use |
|---|---|---|
| `TimeTrial\` | `0x0026c1b0` → `0x0066cdb0` | `0x0041afbf` pushes the VA, sets `ECX` to an object member at `ESI+0x58`, then calls `0x006259d0`. The callee copies the passed string into that member. This is a default string assignment; it does not by itself show a scan root. |
| `TIMETRIALDIR=%s` | `0x0026c510` → `0x0066d110` | `0x0041c17a` pushes the `ESI+0x58` string (or a fallback string pointer when null), this format VA, a 256-byte destination address, and its size before calling `0x0063d7d3`. This formats the member as a configuration line. No link from this field to the list scan is shown in this window. |
| `*.GTT` | `0x00277f5c` → `0x00678b5c` | `0x004975b9` pushes the pattern, literal `1`, a path pointer loaded from global `0x00b697e4` (or fallback `0x0066bc50` if null), then zero; `ECX=0x00f373fc`; calls `0x00625f30`. The surrounding caller then obtains entries through calls at `0x004975ce`, `0x004975d8`, and `0x004975e2`. The exact meaning of argument `1` and the global path's producer are unresolved. |

The list caller constructs a candidate-path buffer at `0x00497603–0x00497616`
from an enumerated entry member at `ESI+0x2c` and a format pointer, then
passes that buffer to `0x00529740` at `0x00497620–0x00497626`. It tests the
returned `AL` at `0x0049762b`; false branches to `0x0049767b` and skips the
remaining per-entry work. This is the first observed boolean candidate gate,
not a complete inclusion contract. A true result reaches a helper at
`0x004974d0` that derives a display-like stem from an entry field. The caller
measures that stem at `0x00497654–0x00497660`; an empty stem also branches to
`0x0049767b`, while only a nonempty stem reaches the later owner call at
`0x00497676`. The downstream owner behavior was not followed.

## Direct inclusion predicate

At `0x00529740`, the direct candidate argument is copied into a local string
object. A direct helper call at `0x00529793` uses object member `+0x18`; its
result is tested as a floating value, and a failing condition returns false.
Before that call, helper `0x00623db0` is invoked at `0x0052977e`; the returned
`AL` is tested at `0x00529783–0x00529785`, and zero branches directly to the
false return path at `0x00529848`. The role of that helper/result is unknown.
The predicate then obtains string data through two calls at
`0x005297b2` and `0x005297c5`. At `0x005297f5–0x00529820` it finds the final
backslash in the global string pointer at `0x0094fc0c` and compares the
resulting suffix byte-for-byte with a local string. Equality produces true;
the other comparison path produces false. It cleans up the local object and
returns the boolean at `0x00529844–0x00529874`.

This is evidence of a state-dependent predicate that includes a string-suffix
comparison. It does **not** identify the compared string as a track, car,
profile, session, or folder rule: the preceding helper/field roles and the
runtime values of the globals are unclassified here. Do not rename the
predicate or infer compatibility from a matching `Imola` directory/file
name.

## Result and exact unresolved boundary

Static evidence establishes a pattern-based enumeration call with a dynamic
root argument, a candidate-path construction, a boolean per-candidate gate,
and a separate nonempty-stem gate before the owner call. The available direct
windows do not prove that the assigned `TimeTrial\` member is the root
supplied through `0x00b697e4`, whether the enumerator descends into
subdirectories, or what the `1` argument means.
The predicate's global/configuration inputs have not been connected to the
card59 selector instance or to the tested Imola/F550 state.

Therefore this evidence does **not** explain why the fresh `FILES` list was
empty. The list may have received no candidates from the dynamic root,
candidates may have failed either observed gate, or a later uninspected owner
step may reject them. Runtime values and the exact selector/list object
identity are missing. Stop here: the next useful discriminator must supply
that state/identity or a separately approved controlled list observation;
do not continue broad xrefs or claim a track/car/profile filter.

## Sources

- Owned binary pin and authority: `knowledge/SOURCES.md`,
  `../isimotor/GTR2Steam/GTR2.exe` entry.
- UI route and empty-list image observation:
  [`gtr2_timetrial_select_page_20261230.md`](gtr2_timetrial_select_page_20261230.md).
- Shipped corpus inventory (metadata and decoded-format facts from an
  earlier, separately scoped task):
  [`gtr2_gtt_corpus_20261230.md`](gtr2_gtt_corpus_20261230.md).
