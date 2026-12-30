# GTR2 selector-1 setter and unresolved Time Trial caller (2026-12-30)

## Scope and pin

Read-only static inspection of owned `../isimotor/GTR2Steam/GTR2.exe`,
SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`.
Scope: one targeted direct-call search for reader `0x0052be30`, its one
incoming site, the known field setter at `0x00526ff0`, and two incoming call
sites to that setter in one local routine. No runtime, staging, build, code
change, broad cross-reference search, or game-asset copy occurred.

The call-site search scanned only executable `.text` bytes for an x86
near-call encoding resolving to the fixed target `0x0052be30`, then inspected
the resulting address window. It found one hit at `0x0052f0d7`. The field
displacement search was also fixed-target (`+0x2c2474`); no candidate setter
sites outside the two explicitly reviewed below were followed. Address
windows were inspected with bounded `objdump -d -M intel`; no disassembly
snippets or generated symbols are copied here.

## Observed selector write and reader call

At `0x00526ff0–0x00526ffa`, a small setter reads its 32-bit argument and
writes that value to its object's `+0x2c2474` field. In the routine beginning
at `0x0052e980`, two calls to this setter are visible:

- `0x0052e9c5–0x0052e9d3` loads the object pointer from the caller's `+0x18`
  member, supplies immediate value 1, and calls the setter.
- `0x0052e9d8–0x0052e9dd` loads the pointer from `+0x1c`, supplies 1, and
  calls the same setter.

Thus this bounded path writes selector value 1 into two objects reached via
those member slots. Their later identity/alias with the reader object was
not followed.

The only targeted direct incoming call found to `0x0052be30` is
`0x0052f0d7`. At this site the caller passes its `+0x6f4` stream member and
uses its own object pointer as `this`; the gate reads selector at that
object's `+0x2c2474`. The nearby `0x0052f004` instruction only compares that
field with 1. This site does not itself show the selector write or establish
that either object initialized in the `0x0052e980` routine is the reader's
owner.

The targeted direct-call search for setter `0x00526ff0` found three sites:
`0x005276f5` and the two `0x0052e9d3/0x0052e9dd` sites above. Only the pair
inside one routine was examined; the other site was left untouched to honor
the two-site cap. This result therefore proves one selector-1 write path,
not that it is the unique producer.

## Relationship and stop boundary

No evidence in these bounded sites ties either initialized object to
`APP_BUTTON_GAMEMODESELECT_TIMETRIAL`, `SUMMARY_GHOST`, or a selected
Time Trial session. The first unresolved edge is object identity/dataflow
from the `+0x18/+0x1c` initialized objects to the `this` object at
`0x0052f0d7`, followed by the unexamined setter caller at `0x005276f5`.
Those require additional prioritized caller evidence; no wider search was
performed. Do not claim original Time Trial reaches the selector-1 gate and
do not add a port session enum or `.GTT` importer from this result.

**Acceptance:** one source-backed selector-1 producer path is identified;
its relationship to the original Time Trial UI is explicitly unresolved at
the object-identity/caller boundary. No gameplay or file-body semantics are
claimed. Exact cumulative address context is added to
`knowledge/topics/gtr2-binary-reverse.md`.
