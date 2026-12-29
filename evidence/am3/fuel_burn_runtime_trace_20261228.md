# AM3 original fuel-burn runtime trace (2026-12-28)

## Result

A bounded, read-only static trace reached the original GTR2 fuel-tank store. It
found a candidate field-level bridge from the `FuelConsumption` load at
`ESI+0x740`, through a setup routine that derives and stores a coefficient at
`this+0x4328`, to a later update that subtracts a product containing
`this+0x4328` from `this+0x431c` and writes the result back. This advances beyond
the prior trace boundary at the engine-data loader.

The concrete object-pointer identity from the loader's `ESI+0x740` to the
setup routine's second-argument `ESI+0x740` was not proven by this bounded pass.
The exact new boundary is therefore **field-layout/dataflow correspondence
found; pointer provenance and semantic labels for the remaining multiplicands
unresolved**. No direct ambient/track-temperature operand appears in the
observed decrement sequence, but indirect temperature effects through
`+0x433c`, `+0x3f04`, the stack argument, or other state are not ruled out.
Fuel parity is not established. No game was launched, no debugger was attached,
and no original asset or physics setting was changed.

## Read-only method and evidence

The target was the locally owned GTR2 1.1000 PE32 image and the same-hash executable
in the writable Wine test copy, both identified by SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`. The
work used bounded `objdump -d -M intel --start-address/--stop-address` windows,
two radare2 `aaa`/`afij`/`axt` passes around the candidate call contexts, then
one confirmation pass on the same-hash writable copy, plus an `objdump` text
scan for accesses to the derived coefficient fields. It copied no original code or decompiler output into the repository.

### Field path

1. The earlier key-reference trace remains the first node: `fcn.005957c0`
   prepares `ESI+0x740` at `0x005958bf`, pushes the key at
   `0x005958c6`, and calls parser/helper `0x00622ea0` at `0x005958d2`.
   `FuelEstimate` is separately loaded at `ESI+0x748`.
2. The setup candidate is `fcn.0058c0b0`, called by `fcn.00591400` at
   `0x00591654`. Its prologue sets `EBX=ECX` and loads the second stack argument
   into `ESI`. At `0x0058cfd3–0x0058cfeb`, it loads `ESI+0x740`, multiplies by
   three static integer/float operands (addresses `0x00953388`, `0x009525a0`,
   `0x00b6ad80`), and stores a single-precision result at `EBX+0x4328`.
   It then copies the `ESI+0x748` value to `EBX+0x432c` (`0x0058cff1–0x0058cff7`).
   The observed caller passes a pointer to a stack-local second argument; this
   pass did not trace how that local's `+0x740` was populated from the earlier
   loader object. The same offset and paired `+0x748` use are a strong candidate
   layout match, not proof of pointer identity.
3. A later sequence beginning at `0x00588590` reads `this+0x431c`,
   `this+0x433c`, `this+0x4328`, `this+0x3f04`, and a stack value at
   `[ESP+0x10]` after the three-register prologue pushes (entry `ESP+0x4`). On
   the branch with positive tank state, its x87 arithmetic is equivalent to
   `tank_after = tank_before - field_433c * field_4328 * field_3f04 *
   stack_value_at_entry_ESP_plus_4`, with the write to `this+0x431c` at
   `0x005885cc`. The surrounding conditional checks are retained in the
   disassembly; the report does not assign human-readable meanings to these
   offsets or to the stack value without caller evidence.

## Interpretation and limits

The static sequence gives a concrete decrement consumer and its arithmetic
operands, with `+0x4328` as the candidate coefficient derived from the
`FuelConsumption`-offset field. It does not prove the source and setup pointers
are identical, explain the three static scaling values, identify the meanings
of `+0x433c` and `+0x3f04`, or prove how ambient/track temperature may affect
those values. The result is not a complete original formula-semantic recovery
and cannot be used to claim cross-engine parity.

The smallest next discriminator, if temperature sensitivity remains material
after a matched fuel pilot, is one same-original controlled pair using the
existing weather-file temperature input and live shared-map readback. Require
the actual temperature fields to separate before accepting a comparison; do
not trust seeded file contents alone. If the object-pointer provenance itself
must be proved, a debugger can break at the setup/decrement addresses and
compare the captured pointers and field values in one writable Wine run.

## Bounded stop record

The pass stayed within the planned two-pivot static scope: (1) candidate
loader/use function context; (2) accesses to the derived `+0x4328` field and
the adjacent tank update. Scratch was preflighted, but no runtime session was
needed to find the decrement sequence. The unresolved source-pointer provenance
is recorded rather than inferred away.
