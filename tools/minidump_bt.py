#!/usr/bin/env python3
# SPDX-License-Identifier: MPL-2.0
# Copyright (c) 2026 retromodding90 and the Open-rFactor contributors
"""Symbolise a Windows minidump against an MSVC /MAP file (or the executable itself).

    python3 -I tools/minidump_bt.py <crash.dmp> <rfpc.map|rfpc.exe> [--frames N] [--json]

Why it exists: an access violation on Windows gives an address and nothing else. The technique that found the
`strtok_r` crash (knowledge/topics/msvc-probe-build.md) needs four things - the exception address, the faulting
thread's CONTEXT (Rip, Rsp, Rbp), the modules' load addresses, and the link map of **the same objects in the
script's order** - and it lived only as prose. This is that technique as a command.

The map must come from the link that produced the binary in the dump: `scripts/build_pc_msvc_full.sh` writes
`/MAP` by default (`--map`), and a naive `find | sort` links a different object order, a different layout and
therefore useless symbols.

What it prints: the exception, the module it hit, the faulting thread's registers, then the stack - Rip first,
then every 8-byte slot of that thread's stack that falls inside a loaded module, each resolved to the nearest
public at or below it. A slot is a *candidate* return address: without frame pointers a scan is what a debugger
does too, and the frames of interest (the caller chain) are all in the same module, so the noise is obvious.
"""
import argparse
import json
import os
import struct
import sys

# --- minidump ----------------------------------------------------------------------------------------------------
MDMP_SIGNATURE = 0x504D444D
ModuleListStream = 4
ExceptionStream = 6
ThreadListStream = 3
SystemInfoStream = 7
Memory64ListStream = 9
MemoryListStream = 5

# x64 CONTEXT field offsets (winnt.h): the dump stores the raw structure.
CTX_RSP = 0x98
CTX_RBP = 0xA0
CTX_RIP = 0xF8

EXCEPTION_NAMES = {
    0x80000003: "EXCEPTION_BREAKPOINT",
    0xC0000005: "EXCEPTION_ACCESS_VIOLATION",
    0xC0000094: "EXCEPTION_INT_DIVIDE_BY_ZERO",
    0xC0000096: "EXCEPTION_PRIV_INSTRUCTION",
    0xC00000FD: "EXCEPTION_STACK_OVERFLOW",
    0xC0000135: "DLL_NOT_FOUND",
    0xC0000142: "DLL_INIT_FAILED",
    0xE06D7363: "C++ exception (MSVC)",
}


class Dump:
    """The parts of a minidump this tool needs, read lazily from the file."""

    def __init__(self, path):
        self.path = path
        with open(path, "rb") as f:
            self.data = f.read()
        if len(self.data) < 32 or struct.unpack_from("<I", self.data, 0)[0] != MDMP_SIGNATURE:
            raise SystemExit("%s: not a minidump (no MDMP signature)" % path)
        # Signature(0) Version(4) NumberOfStreams(8) StreamDirectoryRva(12) CheckSum(16) TimeDateStamp(20) Flags(24, u64)
        (_, _, self.nstreams, dir_rva, _, _, _, _) = struct.unpack_from("<IIIIIIII", self.data, 0)
        self.streams = {}
        for i in range(self.nstreams):
            stype, size, rva = struct.unpack_from("<III", self.data, dir_rva + i * 12)
            self.streams[stype] = (size, rva)

    def has(self, stype):
        return stype in self.streams

    def modules(self):
        """[(base, size, name), ...] - MINIDUMP_MODULE is 108 bytes (VS_FIXEDFILEINFO inside it is 52)."""
        if not self.has(ModuleListStream):
            return []
        _, rva = self.streams[ModuleListStream]
        count = struct.unpack_from("<I", self.data, rva)[0]
        out = []
        off = rva + 4
        for _ in range(count):
            base, size, _csum, _ts, name_rva = struct.unpack_from("<QIIII", self.data, off)
            out.append((base, size, self.minidump_string(name_rva)))
            off += 108
        return out

    def minidump_string(self, rva):
        (length,) = struct.unpack_from("<I", self.data, rva)
        raw = self.data[rva + 4:rva + 4 + length]
        return raw.decode("utf-16-le", "replace")

    def exception(self):
        """(thread_id, code, address, parameters, context_bytes)"""
        if not self.has(ExceptionStream):
            return None
        _, rva = self.streams[ExceptionStream]
        tid = struct.unpack_from("<I", self.data, rva)[0]
        er = rva + 8                       # MINIDUMP_EXCEPTION_STREAM: ThreadId, __alignment, then the record
        code, flags, _rec, addr, nparams = struct.unpack_from("<IIQQI", self.data, er)
        params = list(struct.unpack_from("<15Q", self.data, er + 32))[:nparams]
        # code(4) flags(4) rec(8) addr(8) nparams(4) unused(4) information[15](120) = 152
        ctx_size, ctx_rva = struct.unpack_from("<II", self.data, er + 152)
        ctx = self.data[ctx_rva:ctx_rva + ctx_size] if ctx_rva else b""
        return tid, code, addr, params, ctx

    def threads(self):
        """{tid: (teb, stack_start, stack_size, stack_rva, context_bytes)} - MINIDUMP_THREAD is 48 bytes."""
        out = {}
        if not self.has(ThreadListStream):
            return out
        _, rva = self.streams[ThreadListStream]
        count = struct.unpack_from("<I", self.data, rva)[0]
        off = rva + 4
        for _ in range(count):
            tid = struct.unpack_from("<I", self.data, off)[0]
            teb = struct.unpack_from("<Q", self.data, off + 16)[0]
            stack_start, stack_size, stack_rva = struct.unpack_from("<QII", self.data, off + 24)
            ctx_size, ctx_rva = struct.unpack_from("<II", self.data, off + 40)
            ctx = self.data[ctx_rva:ctx_rva + ctx_size] if ctx_rva else b""
            out[tid] = (teb, stack_start, stack_size, stack_rva, ctx)
            off += 48
        return out

    def memory(self, start, size):
        """The bytes at a virtual address, from the dump's memory streams."""
        if self.has(Memory64ListStream):
            _, rva = self.streams[Memory64ListStream]
            count, base_rva = struct.unpack_from("<QQ", self.data, rva)
            off = rva + 16
            cursor = base_rva
            for _ in range(count):
                mstart, msize = struct.unpack_from("<QQ", self.data, off)   # both are u64 in this stream
                if mstart <= start and start + size <= mstart + msize:
                    at = cursor + (start - mstart)
                    return self.data[at:at + size]
                cursor += msize
                off += 16
        if self.has(MemoryListStream):
            _, rva = self.streams[MemoryListStream]
            count = struct.unpack_from("<I", self.data, rva)[0]
            off = rva + 4
            for _ in range(count):
                mstart, msize, mrva = struct.unpack_from("<QII", self.data, off)
                if mstart <= start and start + size <= mstart + msize:
                    at = mrva + (start - mstart)
                    return self.data[at:at + size]
                off += 16
        return b""


# --- map and executable -------------------------------------------------------------------------------------------

class Symbols:
    """A link map's publics, or an executable's COFF symbol table, as (address, name, object) sorted by address.

    `code_ranges` is the address ranges that hold *code*: a stack scan must only accept slots inside them, or
    every global, string literal and function pointer stored in `.data`/`.rdata` comes back as a "frame" (which
    is what the first version of this tool printed).
    """

    def __init__(self, addresses, names, objects, preferred, source, code_ranges=()):
        order = sorted(range(len(addresses)), key=lambda i: addresses[i])
        self.addrs = [addresses[i] for i in order]
        self.names = [names[i] for i in order]
        self.objects = [objects[i] for i in order]
        self.preferred = preferred
        self.source = source
        self.code_ranges = sorted(code_ranges)

    def is_code(self, addr):
        if not self.code_ranges:
            return True          # nothing known: keep every slot rather than print nothing
        lo, hi = 0, len(self.code_ranges) - 1
        while lo <= hi:
            mid = (lo + hi) // 2
            start, end = self.code_ranges[mid]
            if addr < start:
                hi = mid - 1
            elif addr >= end:
                lo = mid + 1
            else:
                return True
        return False

    def lookup(self, addr):
        """The nearest public at or below addr: (name, object, distance) or None."""
        if not self.addrs:
            return None
        lo, hi = 0, len(self.addrs) - 1
        best = -1
        while lo <= hi:
            mid = (lo + hi) // 2
            if self.addrs[mid] <= addr:
                best = mid
                lo = mid + 1
            else:
                hi = mid - 1
        if best < 0:
            return None
        return self.names[best], self.objects[best], addr - self.addrs[best]


def read_map(path):
    """An MSVC/clang-cl link map: its preferred load address, its publics, and its CODE segments.

    The section table ("Start Length Name Class") tells which ranges hold code; each segment's RVA base is
    derived from the publics themselves (a public's `Rva+Base` minus its segment offset), because the map never
    states the section table's RVAs directly.
    """
    preferred = 0
    sections = []          # (segment, offset, length, name, class)
    rows = []              # (segment, offset, absolute, name, object)
    in_publics = False
    in_sections = False
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            head = line.lstrip()
            if head.startswith("Preferred load address"):
                try:
                    preferred = int(line.split()[-1], 16)
                except ValueError:
                    pass
                continue
            if head.startswith("Start") and "Length" in line:
                in_sections, in_publics = True, False
                continue
            if head.startswith("Address") and "Publics by Value" in line:
                in_publics, in_sections = True, False
                continue
            if in_sections:
                # " 0001:00000000 0001b8e0H .text                   CODE"
                parts = line.split()
                if len(parts) >= 4 and ":" in parts[0] and parts[1].endswith("H"):
                    seg, off = parts[0].split(":")
                    try:
                        sections.append((int(seg, 16), int(off, 16), int(parts[1][:-1], 16),
                                         parts[2], parts[3]))
                    except ValueError:
                        pass
                continue
            if not in_publics:
                continue
            # " 0001:003c6540       race_load                  00000001403c7540 f   race_session.obj"
            parts = line.split()
            if len(parts) < 3 or ":" not in parts[0]:
                continue
            seg, off = parts[0].split(":")
            try:
                addr = int(parts[2], 16)
                seg = int(seg, 16)
                off = int(off, 16)
            except ValueError:
                continue
            if addr == 0:
                continue
            name = parts[1]
            obj = parts[4] if len(parts) > 4 and parts[3] in ("f", "w") else (parts[3] if len(parts) > 3 else "")
            rows.append((seg, off, addr, name, obj))
    if not rows:
        raise SystemExit("%s: no publics found (is this an MSVC link map?)" % path)
    if not preferred:
        preferred = rows[0][2]
    # The RVA base of each segment: a public's absolute address minus its offset within the segment.
    seg_base = {}
    for seg, off, addr, _n, _o in rows:
        seg_base.setdefault(seg, addr - preferred - off)
    code_ranges = []
    for seg, off, length, _name, cls in sections:
        if cls != "CODE" or seg not in seg_base or length <= 0:
            continue
        start = preferred + seg_base[seg] + off
        code_ranges.append((start, start + length))
    return Symbols([r[2] for r in rows], [r[3] for r in rows], [r[4] for r in rows],
                   preferred, path, code_ranges)


def read_exe(path):
    """The executable's image base and, when it is not stripped, its COFF symbol table."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:2] != b"MZ":
        raise SystemExit("%s: not a PE executable" % path)
    (e_lfanew,) = struct.unpack_from("<I", data, 0x3C)
    if data[e_lfanew:e_lfanew + 4] != b"PE\0\0":
        raise SystemExit("%s: no PE header" % path)
    machine, nsec, _ts, _psym_rva, nsym, opthdr = struct.unpack_from("<HHIIIH", data, e_lfanew + 4)
    opt = e_lfanew + 24
    magic = struct.unpack_from("<H", data, opt)[0]
    if magic == 0x20B:                     # PE32+
        image_base = struct.unpack_from("<Q", data, opt + 24)[0]
    else:
        image_base = struct.unpack_from("<I", data, opt + 28)[0]
    # The executable sections (IMAGE_SCN_MEM_EXECUTE), so a stack scan can tell code from data.
    code_ranges = []
    section_table = opt + opthdr
    for i in range(nsec):
        off = section_table + i * 40
        if off + 40 > len(data):
            break
        vsz, va = struct.unpack_from("<II", data, off + 8)
        (characteristics,) = struct.unpack_from("<I", data, off + 36)
        if characteristics & 0x20000000 and vsz:
            code_ranges.append((image_base + va, image_base + va + vsz))
    names, addresses = [], []
    if _psym_rva and nsym:
        off = _psym_rva
        strtab = off + nsym * 18
        i = 0
        while i < nsym:
            raw = data[off:off + 18]
            if len(raw) < 18:
                break
            name_field = raw[:8]
            value = struct.unpack_from("<I", raw, 8)[0]
            secnum = struct.unpack_from("<h", raw, 12)[0]
            _type, _class, naux = struct.unpack_from("<BBB", raw, 16)
            if name_field[:4] == b"\0\0\0\0":
                (stroff,) = struct.unpack_from("<I", name_field, 4)
                end = data.find(b"\0", strtab + stroff)
                nm = data[strtab + stroff:end].decode("ascii", "replace")
            else:
                nm = name_field.split(b"\0")[0].decode("ascii", "replace")
            if secnum > 0 and nm and not nm.startswith((".", "$")):
                addresses.append(image_base + value)
                names.append(nm)
            off += 18 * (1 + naux)
            i += 1 + naux
    if not addresses:
        raise SystemExit("%s: no COFF symbols (stripped) - pass the link map instead" % path)
    return Symbols(addresses, names, [""] * len(names), image_base, path, code_ranges)


# --- the walk -----------------------------------------------------------------------------------------------------

def resolve(symbols, addr, preferred, base):
    """addr (absolute, as the dump has it) -> 'name+0xN (obj)', or 'addr-0xN of name', or ''."""
    if preferred and base and preferred != base:
        addr = addr - base + preferred          # normalise the dump's load address to the map's
    hit = symbols.lookup(addr)
    if not hit:
        return ""
    name, obj, delta = hit
    tail = (" (%s)" % obj) if obj else ""
    if delta == 0:
        return "%s%s" % (name, tail)
    return "%s+0x%x%s" % (name, delta, tail)


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    parser.add_argument("dump")
    parser.add_argument("symbols", help="the link map of that build (.map), or the executable itself")
    parser.add_argument("--frames", type=int, default=32, help="how many stack slots to print (default 32)")
    parser.add_argument("--json", action="store_true", help="print the frames as JSON instead of a table")
    args = parser.parse_args(argv[1:])

    if not os.path.isfile(args.dump):
        raise SystemExit("%s: no such file" % args.dump)
    if not os.path.isfile(args.symbols):
        raise SystemExit("%s: no such file" % args.symbols)

    dump = Dump(args.dump)
    symbols = read_map(args.symbols) if args.symbols.lower().endswith(".map") else read_exe(args.symbols)
    modules = dump.modules()
    exception = dump.exception()
    threads = dump.threads()

    # The module the exception hit, so the reader knows which binary the addresses belong to.
    hit_module = None
    fault_module = None
    if exception:
        _tid, code, addr, params, ctx = exception
        for base, size, name in modules:
            if base <= addr < base + size:
                hit_module = (base, size, name)
                break

    frames = []
    if exception and ctx and len(ctx) >= CTX_RIP + 8:
        rip = struct.unpack_from("<Q", ctx, CTX_RIP)[0]
        rsp = struct.unpack_from("<Q", ctx, CTX_RSP)[0]
        rbp = struct.unpack_from("<Q", ctx, CTX_RBP)[0]
        tid = exception[0]
        _teb, stack_start, stack_size, _srva, _c = threads.get(tid, (0, 0, 0, 0, b""))
        if not stack_start:
            stack_start, stack_size = rsp, 0x10000
        end = stack_start + (stack_size or 0x10000)
        # Rip first - the faulting instruction itself.
        frames.append(("rip", rip))
        # Then the return addresses: every 8-byte slot of the stack that points at this program's code. The
        # whole captured stack is scanned; `--frames` only caps how many are printed (the call chain of a
        # deep load - strchr <- ter_commit <- tdf_load <- track_load <- race_load - is ~5 KB up).
        seen = {rip}
        for off in range(0, max(0, end - rsp), 8):
            if len(frames) > args.frames:
                break
            raw = dump.memory(rsp + off, 8)
            if len(raw) < 8:
                break
            (slot,) = struct.unpack("<Q", raw)
            if slot in seen:
                continue
            # Only a slot pointing at *code* is a return address: everything else on the stack that lands in a
            # loaded module is a global, a string literal or a function pointer stored in a struct, and
            # printing those as frames buries the call chain. The check is made in the map's address space
            # (the dump's module is loaded where ASLR put it), and it only accepts this program's own code -
            # a return address into Wine's or ntdll's text cannot be symbolised from this map anyway.
            if hit_module:
                if symbols.is_code(slot - hit_module[0] + symbols.preferred):
                    seen.add(slot)
                    frames.append(("rsp+0x%x" % off, slot))
                    if len(frames) >= args.frames + 1:
                        break
                continue
            if symbols.is_code(slot):
                seen.add(slot)
                frames.append(("rsp+0x%x" % off, slot))
                if len(frames) >= args.frames + 1:
                    break

    if args.json:
        out = {
            "dump": args.dump,
            "symbols": args.symbols,
            "exception_code": exception[1] if exception else None,
            "exception_name": EXCEPTION_NAMES.get(exception[1], "") if exception else "",
            "exception_address": exception[2] if exception else None,
            "module": hit_module[2] if hit_module else None,
            "module_base": hit_module[0] if hit_module else None,
            "frames": [{"where": w, "address": a, "symbol": resolve(symbols, a, symbols.preferred,
                                                                   hit_module[0] if hit_module else 0)}
                       for w, a in frames],
        }
        print(json.dumps(out, indent=2))
        return 0

    print("dump     : %s (%d bytes)" % (args.dump, len(dump.data)))
    print("symbols  : %s (%d publics, preferred load 0x%x)" % (symbols.source, len(symbols.addrs), symbols.preferred))
    if exception:
        _tid, code, addr, params, _ctx = exception
        print("exception: 0x%08x %s at 0x%x" % (code, EXCEPTION_NAMES.get(code, "unknown"), addr))
        if params:
            print("           parameters: %s" % ", ".join("0x%x" % p for p in params))
        if hit_module:
            print("           in %s (base 0x%x, size 0x%x)" % (hit_module[2], hit_module[0], hit_module[1]))
    if not frames:
        print("stack    : no faulting thread context in this dump")
        return 1
    print("stack    :")
    for where, addr in frames:
        sym = resolve(symbols, addr, symbols.preferred, hit_module[0] if hit_module else 0)
        print("  %-10s 0x%-16x %s" % (where, addr, sym or "<no symbol>"))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
