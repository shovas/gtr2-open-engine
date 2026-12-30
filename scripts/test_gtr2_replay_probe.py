#!/usr/bin/env python3
"""Targeted decoded GTR2 replay probe checks; owned inputs are read only."""

import argparse
import ctypes
import hashlib
import struct
import subprocess
import tempfile
import time
import zlib
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OWNED = (
    ("Imola", "551094e689b0a7f3a8b34ba30613c5f0a45347e67da519db767d3e06c11269e3", 3, 1985, 5815, 147372, 79, 94, 579, 592),
    ("Monza HOT LAP", "2e433a677ea6c4c8e151a45c988f41e18a2fa529034efcc9b5faeb71eb88e5a1", 6, 7260, 142974, 3116603, 81, 96, 1091, 1104),
)


class Shape(ctypes.Structure):
    _fields_ = [
        ("first_name_offset", ctypes.c_size_t), ("first_name_length", ctypes.c_size_t),
        ("second_name_offset", ctypes.c_size_t), ("second_name_length", ctypes.c_size_t),
        ("fields_offset", ctypes.c_size_t), ("entries_offset", ctypes.c_size_t),
        ("entries_end", ctypes.c_size_t), ("records_offset", ctypes.c_size_t),
        ("decoded_end", ctypes.c_size_t), ("entries", ctypes.c_uint32),
        ("records", ctypes.c_uint32), ("elements", ctypes.c_uint32),
        ("post_entry_word", ctypes.c_uint32),
    ]


def fixture(word=0x100, payload=b"x", count=1):
    data = bytearray(b"//[[gM" + b"\0" * 39 + b"IRSR" + struct.pack("<f", 1.05))
    at = {"first_len": len(data)}
    for name in (b"Test.TRK", b"Test.AIW"):
        data += struct.pack("<I", len(name)) + name
    at["fields"] = len(data)
    data += b"\x01\x01" + struct.pack("<f", 36000.0) + b"\x05" + struct.pack("<II", 1, 1)
    at["entry"] = len(data)
    data += b"\0\x01A\x01B" + b"\0" * 136
    at["optional"] = len(data)
    data += b"\0"
    at["counts"] = len(data)
    data += struct.pack("<III", 1, count, 0)
    at["record"] = len(data)
    data += struct.pack("<fH", 1.0, count)
    if count:
        at["word"] = len(data)
        data += struct.pack("<I", word) + payload
    return bytes(data), at


def replace_u32(data, at, value):
    return data[:at] + struct.pack("<I", value) + data[at + 4:]


def run_probe(probe, data):
    shape = Shape()
    shape.entries = 999
    buf = ctypes.create_string_buffer(data)
    result = probe(buf, len(data), ctypes.byref(shape))
    if not result:
        assert shape.entries == 999, "failure modified the result"
    return result, shape


def decode_bounded(path):
    cap = 64 * 1024 * 1024
    assert path.stat().st_size <= cap, "compressed input exceeds cap"
    raw = path.read_bytes()
    decoder = zlib.decompressobj(wbits=31)
    decoded = decoder.decompress(raw, cap + 1)
    assert len(decoded) <= cap and decoder.eof and not decoder.unused_data, "decoded input exceeds cap or is incomplete"
    return raw, decoded


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--mode", choices=("quick", "normal", "full"), default="normal")
    parser.add_argument("--imola", type=Path)
    parser.add_argument("--monza", type=Path)
    args = parser.parse_args()
    if bool(args.imola) != bool(args.monza):
        parser.error("provide both --imola and --monza or neither")
    started = time.monotonic()
    scratch = subprocess.check_output(
        ["sh", "-c", ". scripts/lib_scratch.sh && open_gtr2_scratch"], cwd=ROOT, text=True,
    ).strip()
    with tempfile.TemporaryDirectory(prefix="gtr2-probe-", dir=scratch) as tmp:
        libpath = Path(tmp) / "probe.so"
        subprocess.run(
            ["ionice", "-c", "3", "nice", "-n", "10", "cc", "-std=c11", "-Wall", "-Wextra",
             "-Werror", "-fPIC", "-shared", "-o", str(libpath), str(ROOT / "game/replay_gtr2_probe.c")],
            check=True, cwd=ROOT,
        )
        lib = ctypes.CDLL(str(libpath))
        probe = lib.replay_gtr2_probe
        probe.argtypes = [ctypes.c_void_p, ctypes.c_size_t, ctypes.POINTER(Shape)]
        probe.restype = ctypes.c_int
        ordinary, at = fixture()
        ok, shape = run_probe(probe, ordinary)
        assert ok and (shape.entries, shape.records, shape.elements, shape.decoded_end) == (1, 1, 1, len(ordinary))
        assert (shape.first_name_offset, shape.first_name_length, shape.second_name_length) == (57, 8, 8)
        assert (shape.fields_offset, shape.entries_offset, shape.entries_end, shape.records_offset) == (
            at["fields"], at["entry"], at["optional"], at["record"])
        assert run_probe(probe, fixture(count=0)[0])[0]
        assert run_probe(probe, fixture(word=0, payload=b"")[0])[0]
        for word, payload in ((0x20000100, b"xy"), (0x20040100, b"x"), (0x40000100, b"x")):
            assert run_probe(probe, fixture(word, payload)[0])[0]
        bad = [
            ("trailing", ordinary + b"x"),
            ("version", ordinary[:49] + struct.pack("<f", 1.04) + ordinary[53:]),
            ("long-string", replace_u32(ordinary, at["first_len"], 0xffffffff)),
            ("long-second-string", replace_u32(ordinary, 65, 0xffffffff)),
            ("entry-zero", replace_u32(ordinary, at["fields"] + 11, 0)),
            ("entry-cap", replace_u32(ordinary, at["fields"] + 11, 10001)),
            ("optional", ordinary[:at["optional"]] + b"\x01" + ordinary[at["optional"] + 1:]),
            ("record-zero", replace_u32(ordinary, at["counts"], 0)),
            ("record-cap", replace_u32(ordinary, at["counts"], 10001)),
            ("element-total", replace_u32(ordinary, at["counts"] + 4, 2)),
            ("element-cap", replace_u32(ordinary, at["counts"] + 4, 200001)),
            ("record-element-cap", ordinary[:at["record"] + 4] + struct.pack("<H", 257) + ordinary[at["record"] + 6:]),
            ("nan-record", replace_u32(ordinary, at["record"], 0x7fc00000)),
            ("inf-record", replace_u32(ordinary, at["record"], 0x7f800000)),
            ("payload-overrun", replace_u32(ordinary, at["word"], 0x3ff00)),
            ("special-byte-missing", fixture(0x20000100, b"xy")[0][:-1]),
        ]
        for label, data in bad:
            assert not run_probe(probe, data)[0], label
        truncations = range(len(ordinary)) if args.mode != "quick" else (0, 44, 45, 49, at["fields"], at["entry"], at["counts"], at["record"], len(ordinary) - 1)
        for end in truncations:
            assert not run_probe(probe, ordinary[:end])[0], f"truncation at {end}"
        if args.imola:
            for (label, expected_hash, entries, records, elements, end, fields, entry, entry_end, record), path in zip(OWNED, (args.imola, args.monza)):
                raw, decoded = decode_bounded(path)
                assert hashlib.sha256(raw).hexdigest() == expected_hash, label
                ok, shape = run_probe(probe, decoded)
                assert ok and (shape.entries, shape.records, shape.elements, shape.decoded_end) == (entries, records, elements, end), label
                assert (shape.fields_offset, shape.entries_offset, shape.entries_end, shape.records_offset) == (fields, entry, entry_end, record), label
                print(f"{label}: entries={entries} records={records} elements={elements} end={end}")
    print(f"probe checks: PASS mode={args.mode} malformed={len(bad)} truncations={len(truncations)} elapsed_s={time.monotonic() - started:.3f}")


if __name__ == "__main__":
    main()
