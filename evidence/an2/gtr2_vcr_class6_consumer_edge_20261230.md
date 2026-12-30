# Bounded original replay class-6 consumer edge (2026-12-30)

## Scope and method

Read-only disassembly used owned `../isimotor/GTR2Steam/GTR2.exe`, SHA-256 `0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`. The investigator inspected direct callee `0x004dee30` with `objdump -d -M intel --start-address=0x004dee30 --stop-address=0x004defa0`, a scoped replay region with `--start-address=0x00520000 --stop-address=0x00535000` filtered for `+0x75c` and the known storage calls, then only consumer slices `0x00528d00–0x00528f50` and `0x00521b90–0x00521db0`. The coordinator independently reread the linked-container helper and the candidate consumer's relevant instructions at `0x00528d00–0x00528f18` and `0x00521b90–0x00521bc9`. No original/port launch, owned replay read, payload dump, source edit or broad cross-reference search occurred. This is static control/dataflow, not a live playback observation.

The scoped candidate list retained `0x00528d3a`, `0x00528de5`, `0x0052a760`, `0x0052ba55`, `0x0052c245`, `0x0052c4a2`; only the first two caller uses of the same `+0x75c` field and the known producer at `0x0052c245` were followed. Other matches were not adjudicated within the card's budget.

## Addressed result

The prior producer passes a record pointer and `edi+0x75c` as `this` to `0x004dee30`. That callee tests the pointer at `0x004dee3a`, allocates 16 bytes at `0x004dee3e–0x004dee40`, and passes the pointer plus a second argument to uninspected node constructor `0x004bfad0` at `0x004dee54`. Its empty branch `0x004dee5d–0x004dee6f` assigns head/tail fields and increments `[container+0xc]`; the nonempty branch `0x004dee77–0x004dee8b` links old tail `+4` to the new node, stores old tail into node `+8`, updates tail and increments the count. This supports linked-container append, correcting the prior insertion inference. The exact node's record-pointer field is still inferred until `0x004bfad0` is read.

At `0x00528d3a`, a later candidate uses `ebp+0x75c` as a container argument. `0x00528de5–0x00528df0` passes the same address to `0x004bfa20` and retains its returned pointer. `0x00528e16` loads `[esi+4]` as a candidate record pointer; an indirect call through `[eax+0x34]` follows at `0x00528e2b`. It then calls `0x00526730` at `0x00528e37`, loops on `[esi+8]` and calls `0x00527800` for each element at `0x00528e60`. `0x00528e81–0x00528e8b` tests the top control class against `0x20000000` (class 1). Non-class-1 elements, including the owned files' dominant class 6, can reach `0x00521b90` at `0x00528f0e`; exact incoming replay-mode reachability was not proved in this card.

`0x00521b90–0x00521bc4` computes `((word>>8)&0x3ff)+8` at `0x00521b96–0x00521ba0`, copies that many bytes through `0x0063c190` at `0x00521bac`, and copies the word at source `+0x34c` to destination `+0x34c` at `0x00521bb4–0x00521bba`. It has **no class-6 subtype test** and no 16-byte payload interpretation. The “+8” is a generic object-copy size, not evidence of an on-disk 24-byte payload. The uninspected `0x00527800` per-element stream-read/assembly function is the first precise unresolved payload edge; later consumers of the copied object are also unknown.

## Decision

This card meets its exact-edge alternative: a bounded candidate consumer of the reader's record container and the class-1 versus non-class-1 branch are addressed, while a class-6/subtype-6 or -7 decoder was **not** found. A class-6 playback implementation remains blocked on the `0x00527800` read/assembly contract and a downstream class-specific consumer. The next bounded card may inspect that one direct element helper and one immediate caller continuation; it must stop if the payload still has no semantic dispatch rather than infer vehicle pose from frequency or 16-byte size.
