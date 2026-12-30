# GTR2 replay interchange and header format

Status: **two reference and two session-end 1.05 files structurally checked to exact EOF; playable format incomplete** (2026-12-30).
Use this topic when changing `.Vcr` listing, load, playback, or Replay Studio
navigation for GTR2. The detailed three-file field table and exact offsets
are in `evidence/an2/gtr2_vcr_header_map_20261229.md`; the bounded port run
failure is in `evidence/an2/original_vcr_interchange_20261229.md`.

## Sources and authority

- Owned, read-only files: `../isimotor/GTR2Steam/ReplayData/Imola.Vcr`
  (`551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3`),
  `Monza HOT LAP.Vcr`
  (`2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1`),
  and `Monza.Vcr`
  (`88f641c8314313d12d7a7c1f109f24b65c669c085fce7df3f58e3254525a910c`).
  Two files were structurally walked through all declared records and elements;
  no element payload decode or original playback occurred.
- `evidence/an2/gtr2_vcr_session_end_output_20261230.md`: one completed original 4Imol race, two copied generated `.Vcr` outputs, gzip/shape checks and exact reversible test-copy recovery; raw files are in a private external SHA-256 bundle.
- `game/replay_file.c`: `read_header()`, `skip_studio()`, `replay_file_info()`;
  `game/replay_playback.c`: `replay_file_open()`; `game/main.c`: `studiotest`.
- `docs/specs/spec_replay.md` §4: inherited rFactor 1 reference, **not a GTR2
  format specification**. `evidence/an2_replaytest_20261221.md` exercises a
  port-produced file only.

## Observations and interpretation

All three owned GTR2 files are gzip streams with a 45-byte engine line,
`IRSR` at decompressed offset 45 and f32 version 1.05 at 49. Unlike the
inherited RF1 four-string prelude, two length-prefixed `.TRK` and `.AIW`
names follow. A repeatable 15-byte region then contains a candidate slot,
candidate session code, a f32 of 36,000/43,200/46,800, two unknown fields,
and a corroborated 3/6/6 car-entry count. The f32 values match 10/12/13
hours in seconds, so a time-of-day role is plausible but unproven.

The car-entry envelopes have slot/name fields and a fixed 32-byte `.CAR`
basename. Each full stride is `139 + length(name1) + length(name2)` bytes;
the 104-byte region after the vehicle field is not segmented. Predicted
boundaries align with 3, 6 and 6 entries, ending at offsets 579, 1091 and
1090. A zero byte and two count-like u32 values follow. Their roles and the
timeline/frame start are unresolved. The RF1 reader's four-string assumption
rejects at its third `rd_str()` before playback; its shorter car-entry stride
would also misalign the following records.

A follow-up bounded scan (`evidence/an2/gtr2_vcr_frame_boundary_20261229.md`)
tested candidate frame starts from entry-end +9 through +127 in all three
files using the inherited RF1/port f32-time, u16-count and encoded element-size
rules (`game/replay_playback.c:143–171`). None yielded more than 20 valid
consecutive frames. The post-entry u32 pairs are 1,985/5,815, 7,260/142,974,
and 4,920/78,264, respectively; they are plausible frame/item counts but
have no independent identification. The next two f32 values also lack a
confirmed timeline role. The first unresolved length is therefore the
post-entry block itself; do not infer a frame start from these numbers.

A two-pivot static original-loader trace
(`evidence/an2/gtr2_vcr_loader_boundary_20261229.md`) corroborates one
post-entry byte followed by three four-byte reads in a replay file-block
helper. With the zero byte in the owned samples, the next helper call begins
at candidate offset `E+13` (592 for Imola and 1104 for Monza HOT LAP).
This is a read-order boundary, not a verified frame/index start or block
length. The next discriminator is the original `0x00526b40` stream-block
read/skip contract and its normal-playback caller context.

The bounded follow-up (`evidence/an2/gtr2_vcr_block_contract_20261229.md`)
established that `0x00526b40` requests 248 logical bytes through the stream
read vtable slot, without a variable skip in that helper. Assuming the
preceding read-order map applies, its candidate end is `E+261` (840 Imola,
1352 Monza HOT LAP), well before file end. The inspected caller edge uses a
constructed `__new.tmp` path, so direct `.Vcr` playback's use of this helper
is still unproven. The next discriminator is the next original read/seek and
normal-playback caller chain, then cross-file boundary validation. Do not
interpret `E+261` as a frame start without that evidence.

The bounded post-block check
(`evidence/an2/gtr2_vcr_post_block_20261229.md`) reproduced the inherited
RF1 frame scan at `E+261 ±16` in Imola and Monza HOT LAP. No start yielded
more than 3 and 2 consecutive valid frames, respectively; the exact
candidate end yielded 1 and 0. Original `0x00529880` closes its stream
immediately after the 248-byte helper call, with no following read/seek in
that function. **Park format implementation and further offset scans** until
an independent normal-playback loader or format source supplies an index and
frame contract. The direct `.Vcr` playback role of this helper remains
unproven.

A distinct mode-2 path from original `Game::Init` reaches replay load
routine `0x0052f140`. It opens a replay-manager path, copies chunks of up
to 1024 bytes to a second stream, then calls a session loader on that
destination path. A zero-argument branch can reach reader `0x0052be30`,
which conditionally reads two length-prefixed strings matching the two
owned files **if** its earlier gate leaves the stream at offset 53. Neither
the menu-selected filename assignment nor that gate's seek/return contract
is verified, so a first frame/index boundary remains unknown. The other
session-loader branch calls an unidentified virtual slot. Follow these
specific identity/gate edges before another reader scan or code change.
Exact VAs and limits: `evidence/an2/gtr2_vcr_normal_playback_chain_20261230.md`
and [gtr2-binary-reverse.md](gtr2-binary-reverse.md) §“AN2 normal playback Vcr branch boundary”.

A two-pivot continuation established the replay-button success path's
assignment: its probed `.Vcr` path is copied through `0x005273d0` into the
same `[manager+8]+0x2c24b4` field opened by mode-2 playback. The reader's
`0x00527000` gate checks magic/version (`IRSR` plus one of 1.02–1.05 on
the non-mode-1 branch) before any length-prefixed string. Its preceding
stream `+0x2c` call reconciles a stored cursor whose value is not known.
The button's `0x004d4b00` helper obtains the last list element; whether
that means the player-selected row is not yet established. Consequently,
the owned-file offset-45/49/53 match remains conditional; there is still
no identified frame/index boundary or basis for a GTR2
reader implementation. The smallest next observation is the logical
cursor before/after the `+0x2c` call, the destination stream identity and
the selected UI row on the zero-argument playback branch. See
`evidence/an2/gtr2_vcr_selected_stream_gate_20261230.md`.

The bounded Imola port run reached the menu and listed one file, then logged
`Not a replay file of this version` and `replaytest: file not loaded`. This
message reflects structural rejection, not an observed version mismatch.
The existing `studiotest` also requested absent `REPLAY MINIMIZED` under the
GTR2 menu. No replay time advance, posed car or visual fidelity is proven.

An original Wine launch on 2026-12-30 verified main REPLAY click at 1280×1024
screen `(943,880)` reaches the original Replay Studio page. The saved image
visibly contains `REPLAYS`, nine named rows including Imola, Replay Fidelity,
and PLAY/RENAME/DELETE controls. Estimated OCR crops missed those visible
markers, so the controller stopped before row selection or PLAY. A calibrated
postrun crop reads `REPLAYS` on the saved page and rejects the main-menu image.
The writable Imola file served only as a UI fixture and differs in hash from
the owned original; no file-format, selection or playback behavior follows.
See `evidence/an2/gtr2_vcr_original_menu_route_20261230.md`.

A separately calibrated original menu run then clicked the visible Imola row
at screen `(420,568)`. The saved after image shows Imola yellow while adjacent
rows remain white, and PLAY changes from gray to white/enabled. A controller
parser expected integer ImageMagick AE output but received a decimal, and
stopped before reviewer approval or PLAY. This verifies named-row selection
and PLAY enablement only; no playback or replay-reader conclusion follows.
See `evidence/an2/gtr2_vcr_named_row_play_20261230.md`.

A third guarded original menu run used a fresh screenshot-bound review and
clicked the enabled PLAY control. Two saved images show a cockpit/track replay
view with transport controls and `TIME: 0.000 / 866.488`; both remained at
time zero. The controller returned failure because OCR missed the visibly
present FULL SCREEN label. This confirms the UI transition for the writable
Imola fixture, not advancement, owned-file interchange or the reader/cursor
contract. See `evidence/an2/gtr2_vcr_play_transition_20261230.md`.

One later guarded WineDbg run staged the exact owned Imola file in the writable test copy, selected its yellow Replay Studio row and clicked enabled PLAY after independent screenshot review. Live breakpoints linked the selected path to the same source open, `__vcr.tmp` destination, reader entry and gate stream. The gate stream had backend mode 1 and stored desired position 45; its effective cursor and gate result were not captured. A postrun temp snapshot matches the decoded owned file in length and all but byte 38, with in-run mtime but no pre-run temp hash. This is path and backend evidence, not verified replay import or a frame contract. See `evidence/an2/gtr2_vcr_debugger_menu_readiness_20261230.md` and the cumulative binary RE topic.

A bounded static follow-up shows the observed mode-1 stream's `+0x2c` method requests an absolute backend seek to stored desired 45 and checks the returned position; `+0x1c` reads from that same backend. Both decoded owned Imola and Monza headers place `IRSR` and 1.05 at predicted offsets 45/49. This was a conditional contract before the later live gate readback; see `evidence/an2/gtr2_vcr_mode1_stream_contract_20261230.md`.

The later single-launch WineDbg trace selected the owned Imola replay, linked the same source path to `__vcr.tmp` and one reader/gate stream, and observed mode 1 with backend `+0x58=1`. The backend position was already 45 before the gate seek; the virtual seek returned success and left it at 45. Both virtual reads returned four bytes and advanced the backend position to 49 and 53. Their bytes were exactly decoded owned Imola offsets 45–53: `IRSR` and little-endian f32 approximately 1.05. The reader selector was 0, which takes the PE gate's alternate `IRSR`/version comparison branch. The gate return and subsequent reader result were not observed, and no car-entry/frame or playback advance was verified. The port's original-file import remains unsupported. See `evidence/an2/gtr2_vcr_live_gate_readback_20261230.md` and the cumulative binary RE topic.

The read-only selector-0 crosswalk shows the original gate accepts exact `IRSR` with one of four f32 versions 1.02–1.05; the live owned 1.05 inputs therefore predict, but do not measure, a nonzero gate return and first-string continuation. The original selector-0 reader has two initial length/string reads at PE `0x0052be77–0x0052be98` and `0x0052bf2e–0x0052bf4f`. The port's first two `rd_str()` calls parse the owned `.TRK` and `.AIW` bytes but assign RF1 labels; its third `rd_str()` sees the B word (`0xa0000101` Imola, `0xc0000601` Monza HOT LAP) and rejects it as an overlong string. This is the first exact port incompatibility, while the rest of GTR2's 15-byte pre-entry region, 104-byte entry tail and frames remain unknown. Do not broaden version acceptance or patch only the string count. See `evidence/an2/gtr2_vcr_selector0_port_crosswalk_20261230.md`.

The original selector-0 f32-1.05 reader's bounded static B-region slice consumes 1+1+4+1+4+4 bytes before its first car-entry call. These widths align all three owned B-to-entry distances (15 bytes; Imola 79→94, both Monza 81→96). The first four fields are stored as two unsigned scalars, one f32, one version-gated scalar; B+7 is passed to an unexamined state helper; B+11 is a signed positive entry count 3/6/6. This supports read order and count, not field names, entry-tail semantics or frame parsing. Versions other than 1.05 can take a different path. See `evidence/an2/gtr2_vcr_preentry_reader_edge_20261230.md` and the binary RE topic.

The direct original car-entry reader asks for a packed byte, two one-byte length/string pairs, two fixed 64-byte blocks and two four-byte words: `139+L1+L2` requested bytes. Its first fixed block begins with the observed 32-byte `.CAR` basename; the 104-byte remainder after it is bounded as 32+64+8, but its meanings are not established. Imola first-to-second entry stride 157 equals `139+2+16`; Monza HOT LAP stride 160 equals `139+9+12`. The original routine does not check read counts locally. This is a static entry-envelope match, not a verified frame or safe port loader. See `evidence/an2/gtr2_vcr_entry_envelope_20261230.md`.

The same original selector-0 reader then consumes one optional-item count byte; E+0 is zero in all three owned files. It reads three four-byte fields at E+1, E+5 and E+9. The first is used as a positive signed per-record loop count, but the record type is not established. Selector 0 skips the `0x00526b40` fixed-block helper previously reached through `__new.tmp`, so that helper cannot locate frames in selected owned-file playback. The first per-record helper is `0x00526730` at conditional E+13. Do not interpret E+13 as a frame start until its read contract is known. See `evidence/an2/gtr2_vcr_postentry_reader_edge_20261230.md`.

That first record helper requests a four-byte value and then a two-byte count, after storing a cursor-like helper result. For the owned Imola/Monza HOT LAP first E+13 bytes, these have plausible f32 values 17.018/20.385 and u16 counts 2/16; the caller loops over the count and invokes `0x00527890` for each element. A six-byte header and element loop are source-backed, but the mode-1 cursor helper's side effects and element width remain unresolved, so E+19 is only a conditional next boundary and frame/timing labels remain hypotheses. See `evidence/an2/gtr2_vcr_first_record_contract_20261230.md`.

The next bounded PE check predicts that mode-1 cursor tell uses a zero-delta relative seek, so a successful call does not advance the direct-file backend. The element helper reads a four-byte control word and skips `((word>>8)&0x3ff)` bytes, adding one only for top-class `0x20000000` with zero subtype bits. One owned first-element check predicts Imola E+19→E+76 and Monza HOT LAP E+19→E+39, conditional on complete reads and successful seeks. Whole-record next boundaries and playback are still unknown. See `evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md`.

A one-record offline walk with the same source rule and exactly the declared 2/16 first-element counts reached plausible next 4+2 headers in both owned files: Imola byte 660 (f32 30.407/u16 3) and Monza HOT LAP byte 1430 (f32 20.408/u16 18). Independent review reproduced the arithmetic. This is a repeatable first-record boundary, not a full count/end check or runtime frame/playback evidence. See `evidence/an2/gtr2_vcr_one_record_walk_20261230.md`.

A bounded full declared-count walk then matched **both** owned files exactly: Imola E+1 declared 1,985 records and E+5 declared 5,815 elements; walking those counts with the original element skip formula ended at decoded length 147,372. Monza HOT LAP declared 7,260/142,974 and ended at decoded length 3,116,603. Every read/skip was in bounds with finite headers; the two files completed in 0.143 s. This strongly supports E+1/E+5 as record/element totals and the structural framing for these selector-0 1.05 files, but says nothing about payload semantics, port rendering or original playback. See `evidence/an2/gtr2_vcr_declared_count_walk_20261230.md`.

The engine now links a side-effect-free `replay_gtr2_probe()` for this decoded
1.05 shape; it is not called by `replay_file_info()` or playback. Two pinned
owned files matched entries, records, elements and exact EOF; synthetic
malformed/truncated cases rejected. The port's existing RF1 reader/writer and
playback sources are unchanged. This is a reusable structural import primitive,
not playable interchange. See `evidence/an2/gtr2_vcr_structural_probe_20261230.md`
and `game/replay_gtr2_probe.{c,h}`.

A subsequent source-backed class count found class 6 in 88.37% of Imola and
94.85% of Monza HOT LAP elements, mainly subtypes 6/7 with base skip 16;
neither file contains class-0 pose elements. The inherited port playback
decoder ignores class 6, and its unconditional fifth element byte misaligns
the dominant records. Class frequency does **not** identify a pose format.
The original selected-reader caller passes a record pointer and `edi+0x75c`
to an uninspected helper, then invokes the known element reader; it does not
decode class 6. See `evidence/an2/gtr2_vcr_element_class_crosswalk_20261230.md`
and the cumulative binary RE topic for exact addresses.

A bounded follow-up verified that helper appends a node to a linked container
at `edi+0x75c`. A later candidate reads the same container, re-reads a record
and its elements, and distinguishes class 1 from other classes. Its non-class-1
path copies an `8+base-size` in-memory object through a generic helper; this
does not decode the dominant class-6 subtype-6/7 payload or prove its runtime
reachability. The exact next read/assembly edge is original `0x00527800`.
See `evidence/an2/gtr2_vcr_class6_consumer_edge_20261230.md`.

The immediate original element helper `0x00527800` requests and validates
four control bytes, then a size-coded payload into output `+8`. Only class
1/subtype 0 requests an extra byte and adjusts the base time-like value by
that unsigned byte times about 0.000167; the extra read itself is unchecked.
Class-6/subtypes 6 and 7 size-16 elements use the base value and request
exactly 16 bytes, as the first bounded positions in Imola and Monza HOT LAP
confirm. This resolves framing and an in-memory destination, not the content
meaning or a playable decoder. See
`evidence/an2/gtr2_vcr_element_read_assembly_20261230.md`.

## Open questions and next use

The observed 1.05 selector-0 record/element shape has a bounded structural
probe. Keep it distinct from playable import: the port's scanner
assumes a timing byte in every element, while the original helper includes
one only for class `0x20000000` with zero subtype. Track, vehicle, player,
upgrade and payload meanings remain insufficient for `ReplayFileInfo` and
PLAY. Preserve RF1 behavior and keep original assets out of the repository.

A single original Wine run with the exact owned Imola replay staged in the
writable test copy reached the Replay Studio cockpit view after a verified
named-row selection and list PLAY click. The fresh image visibly read
`TIME: 0.000 / 284.168` and showed a transport Play triangle. The crop OCR
misread the duration and stopped before transport was clicked, so original
time advancement and vehicle motion remain unknown. The earlier `866.488`
duration belonged to a different writable fixture. See
`evidence/an2/gtr2_vcr_owned_play_advance_20261230.md`; card 49 in the
mission specifies the next bounded transport discriminator.

That transport discriminator passed: an original owned Imola Replay Studio
view, independently confirmed at `0.000 / 284.168`, advanced its displayed
elapsed time to `2.430` and `5.645` after one transport Play click. Two
fixed track and cockpit regions had no pixel with an RGB-channel delta over
20 during this opening span and appeared essentially static. Later replay
scene motion remains unknown; displayed time alone does not identify a
class-6 field or establish port playback. See
`evidence/an2/gtr2_vcr_transport_timeline_20261230.md` and mission card 50
for the bounded later-position discriminator.

One original owned-Imola midpoint seek then moved the displayed time from
`0.000` to `149.245 / 284.168` and changed over 52,000 of 110,000 pixels
in a fixed exterior region by more than 20 RGB levels. After one transport
click, the next full image visibly read `151.504 / 284.168`, but the same
region changed in only 127 pixels above that threshold over about 2.3 s.
The latter elapsed value was read visually because six OCR variants failed.
This proves later-position scene update, not animated vehicle pose or field
semantics. See `evidence/an2/gtr2_vcr_midpoint_seek_20261230.md`.

### Controlled original capture output boundary

A single original 4Imol Race Weekend completed six laps under Autopilot/time
acceleration, then returned from its post-race monitor to the single-player
menu. The writable test copy produced a new `ReplayData/Imola HOT LAP.Vcr`
(7,346 bytes) and changed `ReplayData/Imola.Vcr` (48,308 bytes). Both copied
outputs passed gzip integrity and the bounded 1.05 structural probe; the hot
lap has 2 entries/310 records/1,221 elements, and the session replay has
2/2,318/9,128. This is **observed original output**, with exact fixture
restoration verified across 4,229 paths. It does not establish the replay
payload's vehicle-pose fields, controlled stationary/moving behavior or port
playback. The earlier read-only preflight and full run/recovery records are
`evidence/an2/gtr2_vcr_controlled_capture_preflight_20261230.md` and
`evidence/an2/gtr2_vcr_session_end_output_20261230.md`; raw files remain in
the private external bundle, not the repository.

Wine put the original game in its launcher's `timeout` child process group,
not the bash PGID printed by the launcher. The guarded cleanup stopped and a
separate exact-identity recovery was needed. Recursive postrestore inventory
also advanced directory atime, so the final verifier restored directory
timestamps after its last traversal and checked file hashes via O_NOATIME
and direct stat. Reuse those two cleanup lessons for future original runs.
