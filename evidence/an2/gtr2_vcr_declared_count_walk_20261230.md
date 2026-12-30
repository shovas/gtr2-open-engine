# Two owned GTR2 replay declared-count walks (2026-12-30)

This read-only, deterministic walk applied the source-backed selector-0 record grammar from `evidence/an2/gtr2_vcr_first_element_discriminator_20261230.md` and `evidence/an2/gtr2_vcr_one_record_walk_20261230.md` to two legally owned replay files. Source SHA-256 pins were Imola `551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3` and Monza HOT LAP `2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1`; both matched before gzip decompression in memory. No original or port game launch, file staging, build, source edit, offset search, payload dump or proprietary asset commit occurred.

For each file, begin at the already mapped E+13, read exactly the E+1 declared number of 4-byte float/2-byte element-count headers, then for each declared element read a four-byte control word and advance by four plus the original `((word>>8)&0x3ff)` skip and its special one-byte addition. The walker guarded every read and skip against decoded length, required finite header floats and `0 <= count <= 256`, limited records to 10,000 and elements to 200,000 per file, and stopped on the first failure. Wall time was limited to 120 seconds; both files finished in 0.143 seconds total. The element payloads were never decoded.

Reproduction from the repository root (prints aggregate counts only):

```sh
python3 - <<'PY'
from pathlib import Path
import gzip, hashlib, math, struct, time
cases = [
    ('Imola.Vcr', '551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3', 579),
    ('Monza HOT LAP.Vcr', '2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1', 1091),
]
started = time.monotonic()
for name, expected_hash, entry_end in cases:
    raw = (Path('../isimotor/GTR2Steam/ReplayData') / name).read_bytes()
    assert hashlib.sha256(raw).hexdigest() == expected_hash
    data = gzip.decompress(raw)
    records, elements = struct.unpack_from('<II', data, entry_end + 1)
    assert 0 < records <= 10000 and 0 < elements <= 200000
    pos, walked = entry_end + 13, 0
    for record in range(records):
        assert time.monotonic() - started < 120 and pos + 6 <= len(data)
        value, count = struct.unpack_from('<fH', data, pos)
        assert math.isfinite(value) and 0 <= count <= 256
        pos += 6
        for element in range(count):
            assert pos + 4 <= len(data)
            word = struct.unpack_from('<I', data, pos)[0]
            extra = int((word & 0xe0000000) == 0x20000000 and (word & 0x00fc0000) == 0)
            pos += 4 + ((word >> 8) & 0x3ff) + extra
            assert pos <= len(data)
            walked += 1
            assert walked <= 200000
    print(name, records, elements, walked, pos, len(data))
    assert walked == elements and pos == len(data)
PY
```

| Owned file | E | Declared records (E+1) | Walked records | Declared elements (E+5) | Walked elements | Computed end | Decoded length |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Imola | 579 | 1,985 | 1,985 | 5,815 | 5,815 | 147,372 | 147,372 |
| Monza HOT LAP | 1091 | 7,260 | 7,260 | 142,974 | 142,974 | 3,116,603 | 3,116,603 |

All reads/skips remained in bounds. Small first/last header samples retained for audit: Imola record 0 at byte 592 was f32 17.018167/count 2; record 1 byte 660 was 30.406725/count 3; record 1983 byte 147260 was 301.168640/count 2; record 1984 byte 147306 was 301.186432/count 3. Monza HOT LAP record 0 byte 1104 was 20.385471/count 16; record 1 byte 1430 was 20.407656/count 18; record 7258 byte 3115907 was 173.086670/count 17; record 7259 byte 3116243 was 173.107361/count 18. No timestamp order claim was made beyond these samples.

The exact-match record and element totals and end-of-file positions in both independent files make the record framing and E+1/E+5 count roles strongly supported for these two version-1.05 selector-0 files. The original runtime's gate return and actual full-file playback were not observed; original helpers do not check every read/seek result. The opaque 104-byte entry tail, B+7 state-helper effect, event/sample payload meanings and port Replay Studio path remain separate. The port currently rejects owned `.Vcr` at its inherited RF1 third-string assumption, so no port interchange or visual fidelity follows from this offline structural success.

**Decision:** the format has enough evidence to assess a narrow, guarded GTR2 parser branch, while keeping the RF1 path intact. Review how `ReplayFileInfo`, `VcrHead`, frame index and car construction consume header fields and element payloads before changing code. If those consumers require unknown metadata or payload semantics, implement only a truthful offline structural validator or record the precise prerequisite; do not claim playable import from a parser that merely reaches the end of file.
