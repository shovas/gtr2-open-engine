# SPDX-License-Identifier: MPL-2.0
# Copyright (c) 2026 retromodding90 and the Open-rFactor contributors
"""The census of the port tool "gmtsurvey" (game/gmt.c gmt_survey_material), and what changed between two runs.

    python3 -I tools/gmtsurvey_diff.py <run>                      the summary of one census
    python3 -I tools/gmtsurvey_diff.py <before run> <after run>   both, and what changed
    options: --md (a Markdown table for the diff), --all (list every material, not only the changed ones),
             --stages (the changed stages' rows as well)

A run is the port's folder of a test run with the word "gmtsurvey" (its gmtsurvey.txt), or that gmtsurvey.txt
itself. The word opens the census at the autotest read, so a bare "gmtsurvey" case walks every car of the
series (the matsurvey walk) and a track= case counts that race's own content.

The census, one line per material ("M") and one per stage ("S"):
  M <name> lvl=<shader level> base=<base stage> stages=<count> uv=<uv set> shader=<level's shader name>
  S <name>#<i> tex=<texture> flags=0x.. w68=<mip levels> w112=<stage index> type=<t> op=<o> key=0x.. aref=<a>

Materials are matched by name (the first occurrence wins, as matsurvey counts them by name), so two runs of
the same content compare even when they load a different number of cars. Useful for content audits like A2's
(how many stages ask for a capped mip chain) and for seeing exactly what a content or parser change moved.
"""
import argparse
import os
import re
import sys

M_RE = re.compile(r"^M (.*?) lvl=(-?\d+) base=(-?\d+) stages=(-?\d+) uv=(-?\d+) shader=(\S*)")
S_RE = re.compile(r"^S (.*?)#(\d+) tex=(\S*) flags=(0x[0-9a-fA-F]+) w68=(-?\d+) w112=(-?\d+) type=(-?\d+) "
                  r"op=(-?\d+) key=(0x[0-9a-fA-F]+) aref=(-?\d+)")


def census_path(p):
    """The gmtsurvey.txt of a run folder, or the file itself."""
    if os.path.isdir(p):
        q = os.path.join(p, "gmtsurvey.txt")
        return q if os.path.isfile(q) else None
    return p if os.path.isfile(p) else None


def load(path):
    """(materials {name: fields} first-wins, stages {(name, i): fields} first-wins, census rows).

    The maps dedupe by name for the diff (matsurvey's rule); the census keeps EVERY row, so the
    summary's histograms count every material of every loaded car - the audit view A2's count used.
    """
    mats, stages, rows, n = {}, {}, [], 0
    with open(path, encoding="utf-8", errors="replace") as f:
        for line in f:
            line = line.rstrip("\n")
            n += 1
            m = M_RE.match(line)
            if m:
                name = m.group(1)
                fields = {"lvl": int(m.group(2)), "base": int(m.group(3)), "stages": int(m.group(4)),
                          "uv": int(m.group(5)), "shader": m.group(6)}
                rows.append(("M", fields))
                if name not in mats:  # first occurrence wins (matsurvey's rule)
                    mats[name] = fields
                continue
            s = S_RE.match(line)
            if s:
                fields = {"tex": s.group(3), "flags": s.group(4), "w68": int(s.group(5)),
                          "w112": int(s.group(6)), "type": int(s.group(7)), "op": int(s.group(8)),
                          "key": s.group(9), "aref": int(s.group(10))}
                rows.append(("S", fields))
                key = (s.group(1), int(s.group(2)))
                if key not in stages:
                    stages[key] = fields
    return mats, stages, rows, n


def histogram(items, key):
    h = {}
    for it in items:
        v = it[key]
        h[v] = h.get(v, 0) + 1
    return sorted(h.items(), key=lambda kv: (-kv[1], str(kv[0])))


def summary(path):
    mats, stages, rows, n = load(path)
    srows = [f for k, f in rows if k == "S"]
    mrows = [f for k, f in rows if k == "M"]
    print(f"{path}: {n} census lines, {len(mrows)} material rows ({len(mats)} unique names), {len(srows)} stage rows")
    print("  w68 (mip levels): " + ", ".join(f"{k}: {v}" for k, v in histogram(srows, "w68")[:8]))
    print("  stage flags: " + ", ".join(f"{k}: {v}" for k, v in histogram(srows, "flags")[:8]))
    print("  stage types: " + ", ".join(f"{k}: {v}" for k, v in histogram(srows, "type")[:8]))
    chroma = sum(1 for s in srows if int(s["flags"], 16) & 0x80)
    keyed = sum(1 for s in srows if int(s["key"], 16) != 0)
    capped = sum(1 for s in srows if s["w68"] > 1)
    one = sum(1 for s in srows if s["w68"] == 1)
    uv = sum(1 for m in mrows if m["uv"] != 0)
    print(f"  stages with the key bit (0x80): {chroma}; with a w120 key word: {keyed}")
    print(f"  stages asking for a capped chain (w68>1): {capped}; one level (w68=1): {one}")
    print(f"  materials with uv != 0: {uv}")
    print("  shaders: " + ", ".join(f"{k or '(none)'}: {v}" for k, v in histogram(mats.values(), "shader")[:10]))


def diff(before, after, show_all=False, md=False, stages=False):
    ma, sa, _, na = load(before)
    mb, sb, _, nb = load(after)
    added = sorted(set(mb) - set(ma))
    removed = sorted(set(ma) - set(mb))
    changed = []
    for name in sorted(set(ma) & set(mb)):
        fields = [k for k in ma[name] if ma[name][k] != mb[name][k]]
        sfields = []
        for i in range(max(ma[name]["stages"], mb[name]["stages"])):
            ka, kb = (name, i), (name, i)
            if ka in sa and kb in sb and sa[ka] != sb[kb]:
                sfields.append((i, [k for k in sa[ka] if sa[ka][k] != sb[kb][k]]))
            elif (ka in sa) != (kb in sb):
                sfields.append((i, ["stage presence"]))
        if fields or sfields:
            changed.append((name, fields, sfields))
    print(f"before: {len(ma)} materials / {na} lines   after: {len(mb)} materials / {nb} lines")
    print(f"added: {len(added)}   removed: {len(removed)}   changed: {len(changed)}")
    if md:
        print("| material | what moved |")
        print("|---|---|")
        for name in added:
            print(f"| {name} | added |")
        for name in removed:
            print(f"| {name} | removed |")
        for name, fields, sfields in changed:
            what = ", ".join(fields) if fields else ""
            if sfields:
                what += ("; " if what else "") + "stages: " + "; ".join(
                    f"#{i} {','.join(fs)}" for i, fs in sfields)
            print(f"| {name} | {what} |")
    else:
        for name in added:
            print(f"  + {name}")
        for name in removed:
            print(f"  - {name}")
        for name, fields, sfields in changed:
            bits = [f"{k}: {ma[name][k]} -> {mb[name][k]}" for k in fields]
            bits += [f"stage #{i}: {','.join(fs)}" for i, fs in sfields]
            print(f"  ~ {name}: " + "; ".join(bits))
            if stages:
                for i in range(max(ma[name]["stages"], mb[name]["stages"])):
                    if (name, i) in sa or (name, i) in sb:
                        print(f"      before #{i}: {sa.get((name, i), '-')}")
                        print(f"      after  #{i}: {sb.get((name, i), '-')}")
    if show_all:
        print("every material (after):")
        for name in sorted(mb):
            print(f"  {name}: {mb[name]}")


def main():
    ap = argparse.ArgumentParser(description="gmtsurvey census summary/diff")
    ap.add_argument("runs", nargs="+", help="a run folder or gmtsurvey.txt; two of them compare")
    ap.add_argument("--md", action="store_true", help="the diff as a Markdown table")
    ap.add_argument("--all", action="store_true", help="list every material, not only the changed ones")
    ap.add_argument("--stages", action="store_true", help="the changed stages' rows as well")
    args = ap.parse_args()
    paths = []
    for r in args.runs:
        p = census_path(r)
        if not p:
            print(f"gmtsurvey_diff: no gmtsurvey.txt in {r}", file=sys.stderr)
            return 2
        paths.append(p)
    if len(paths) == 1:
        summary(paths[0])
    else:
        diff(paths[0], paths[1], show_all=args.all, md=args.md, stages=args.stages)
    return 0


if __name__ == "__main__":
    sys.exit(main())
