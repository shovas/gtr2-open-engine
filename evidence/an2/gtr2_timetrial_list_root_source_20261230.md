# Time Trial file-list root global source boundary (2026-12-30)

## Scope and pin

Read-only static trace on the writable test-copy PE
`${TMPDIR:-/tmp}/open-gtr2/game-installs/GTR2Steam/GTR2.exe`. An
`O_RDONLY|O_NOATIME` hash read matched owned PE SHA-256
`0d355d96975d1748bdab216c340a7277d69f8faa92f677fbafea0a832f26550f`
(3,541,504 bytes). No original-install file was opened; there was no game
launch, debugger, build, copy, or engine edit.

The only static query was a direct xref query for global `0x00b697e4` on the
pinned test copy, followed by address classification from its PE32 section
headers. No reference outside this target was searched. Since the direct
query contained no writer site, the mission's stop condition was reached;
there is no constructor or indirect writer finding in this report.

## Direct references

The bounded query returned nine direct references, each an instruction
loading a dword from `0x00b697e4` into EAX or EBX. Their instruction
addresses are:

`0x0049733c`, `0x004975a7`, `0x004975f1`, `0x004a3638`, `0x004a37f3`,
`0x004a386f`, `0x004a3a62`, `0x004b29f0`, and `0x004b6641`.

The two reads at `0x004975a7` and `0x004975f1` are in the file-list routine
already scoped in
[`gtr2_timetrial_filelist_predicate_20261230.md`](gtr2_timetrial_filelist_predicate_20261230.md):
the first supplies its dynamic root argument (with a null fallback), and
the second reuses that value when formatting a candidate path. All nine
observed direct references are reads; the bounded query found no direct
store to the global and thus no writer site from which to follow an
immediate initializer.

The caller's null path is concrete: at `0x004975ac–0x004975b5`, a null
global value is replaced with pointer `0x0066bc50`; the caller then passes
that pointer with the literal `1`, pattern VA `0x00678b5c`, and trailing
zero to `0x00625f30`. The fallback's string contents and the meaning of
these arguments were not followed, so this does not establish whether the
fallback is a root, empty-path sentinel, or another convention.

## Storage and first unresolved edge

The PE32 header gives image base `0x00400000`. Global VA `0x00b697e4` has RVA
`0x007697e4`, inside `.data`'s virtual range (RVA `0x002e0000`, virtual size
`0x00862928`) but beyond that section's raw-backed range (raw pointer
`0x002df200`, raw size `0x0001c000`). Thus the file contains no initialized
bytes at the global's runtime address; the header alone does not name its
runtime producer. Within the permitted direct-reference query, the first
unresolved value edge is the runtime write/initialization path for this
zero-filled global.

The distinct default `TimeTrial\` string is assigned to an object member at
`ESI+0x58` in the card60 evidence, but none of these nine reads establishes
that member as the root pointer at `0x00b697e4`. No direct alias or producer
was found within this scope. Do not infer that the scan root points at the
shipped `TimeTrial` tree, or that the null fallback represents a particular
profile/session path.

## Effect on the empty FILES observation

This result does not explain why the card59 selector page showed an empty
FILES list. It leaves the scan root's runtime value unknown and does not
connect the root to the selector object. The no-writer result is bounded to
direct references recognized for this address; an indirect store or
initialization path remains possible but was not followed. Do not broaden
the xref search without a new discriminating task.

## Sources

- Pinned owned binary record: `knowledge/SOURCES.md`,
  `../isimotor/GTR2Steam/GTR2.exe`.
- Prior bounded list/predicate trace:
  [`gtr2_timetrial_filelist_predicate_20261230.md`](gtr2_timetrial_filelist_predicate_20261230.md).
- Prior UI observation and empty-list limit:
  [`gtr2_timetrial_select_page_20261230.md`](gtr2_timetrial_select_page_20261230.md).
