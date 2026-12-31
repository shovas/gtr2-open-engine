# GTR2 GTTF selector-object alias boundary (2026-12-30)

## Pin and bounded scope

Read-only follow-up on owned `../isimotor/GTR2Steam/GTR2.exe`, SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`.
Inspected the two card55 local windows around `0x0052e980` and
`0x0052f0d7`, then the explicitly permitted small wrapper at
`0x005276f0` because it directly calls the same selector setter with a
different value. No wider xref, runtime, build, asset copy, or code edit.
No assembly snippets or generated symbol names are retained.

## Object relationships actually established

The routine beginning at `0x0052e980` receives a parent pointer in `ECX`.
It invokes a helper with addresses of parent members `+0x18` and `+0x1c`,
then loads each resulting pointer and calls the setter at `0x00526ff0`
with value 1 (`0x0052e9c5–0x0052e9dd`). That setter writes its argument to
the target object's `+0x2c2474` field. This proves two selector-1 writes to
objects reached through those member slots, but the helper's internal
allocation/alias behavior was not followed.

The single targeted direct call to reader `0x0052be30` remains
`0x0052f0d7`. There `ECX` is the caller's `ESI` object and the stack
argument is its `+0x6f4` stream member. The reader tests selector on the
`ECX` object at `+0x2c2474`. Nothing in that local window relates this
`ESI` value to either child pointer initialized by the `0x0052e980`
routine. Exact identity or disjointness is therefore **not established**;
the first missing edge is the caller/object alias between those two
bounded windows.

The optional third setter site at `0x005276f5` is a small wrapper: it loads
an object pointer from its own `+4` member and passes value 2 to
`0x00526ff0`. It shows that another bounded path can set the same field to
2; it does not identify that object with the selector-1 objects or reader
owner. This is a field-value contrast, not a mode-name or Time Trial
mapping.

## Time Trial linkage and verdict

No address in these local windows identifies `APP_BUTTON_GAMEMODESELECT_TIMETRIAL`,
`SUMMARY_GHOST`, or a runtime path from that page to reader `0x0052be30`.
The UI's page transition remains a menu fact only. Thus the result neither
proves nor disproves that the selector-1 gate is used for Time Trial.

**Acceptance:** exact first unknown alias boundary recorded; no object
identity/disjointness claim and no `SUMMARY_GHOST` linkage claim. Do not
add a port enum or `.GTT` importer based on matching field offsets alone.
