#!/usr/bin/env python3
"""Deterministic pixel checker for the GTR2 HUD modes (port tool).

Compares three screenshots taken on the same frozen scene:
  Full    = HUD mode 1 (GTR2 composite overlay)
  Minimal = HUD mode 2 (compact bottom box, Minimal HUD Position 0/1/2)
  Off     = HUD mode 0 (no HUD)

Asserts (mean absolute channel difference, 0..255):
  Full vs Off:    all four screen corners > --full-threshold; centre < --quiet-threshold.
  Minimal vs Off: the configured minimal box > --min-threshold; every other corner and the
                  centre < --quiet-threshold.

Images are decoded with ffmpeg/ffprobe (raw rgb24); no image library is needed.
"""
import argparse
import json
import subprocess
import sys


def decode(path):
    probe = subprocess.run(
        ["ffprobe", "-v", "error", "-select_streams", "v:0",
         "-show_entries", "stream=width,height", "-of", "csv=p=0", path],
        capture_output=True, text=True)
    if probe.returncode != 0:
        raise SystemExit("hud_mode_diff_check: ffprobe failed on %s: %s" % (path, probe.stderr.strip()))
    try:
        w, h = [int(x) for x in probe.stdout.strip().split(",")[:2]]
    except ValueError:
        raise SystemExit("hud_mode_diff_check: bad image size from %s: %r" % (path, probe.stdout))
    raw = subprocess.run(
        ["ffmpeg", "-loglevel", "error", "-i", path, "-f", "rawvideo", "-pix_fmt", "rgb24", "-"],
        capture_output=True)
    if raw.returncode != 0 or len(raw.stdout) != w * h * 3:
        raise SystemExit("hud_mode_diff_check: ffmpeg decode failed on %s (%d bytes for %dx%d)"
                         % (path, len(raw.stdout), w, h))
    return w, h, raw.stdout


def region_diff(a, b, w, h, x0, y0, x1, y1):
    total = 0
    count = 0
    for y in range(y0, y1):
        i0 = (y * w + x0) * 3
        i1 = (y * w + x1) * 3
        sa = a[i0:i1]
        sb = b[i0:i1]
        total += sum(abs(x - y) for x, y in zip(sa, sb))
        count += len(sa)
    return total / float(count) if count else 0.0


def rects(w, h, pos):
    cw, ch = int(0.28 * w), int(0.20 * h)
    corners = {
        "TL": (0, 0, cw, ch),
        "TR": (w - cw, 0, w, ch),
        "BL": (0, h - ch, cw, h),
        "BR": (w - cw, h - ch, w, h),
    }
    cx0, cx1, cy0, cy1 = int(0.35 * w), int(0.65 * w), int(0.35 * h), int(0.65 * h)
    center = (cx0, cy0, cx1, cy1)
    # Same geometry as gtr2_hud_draw_minimal() in game/hud.c.
    bw, bh, m = 160, 56, 12
    bx = m if pos == 0 else (w - bw) // 2 if pos == 1 else w - bw - m
    box = (bx, h - bh - m, bx + bw, h - bh - m + bh)
    return corners, center, box


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--full", required=True, help="screenshot with HUD mode 1 (Full)")
    ap.add_argument("--minimal", required=True, help="screenshot with HUD mode 2 (Minimal)")
    ap.add_argument("--off", required=True, help="screenshot with HUD mode 0 (Off)")
    ap.add_argument("--pos", type=int, default=2, help="Minimal HUD Position 0=left 1=center 2=right")
    ap.add_argument("--full-threshold", type=float, default=1.0)
    ap.add_argument("--min-threshold", type=float, default=1.0)
    ap.add_argument("--quiet-threshold", type=float, default=0.2)
    ap.add_argument("--json", help="write the measurements to this JSON file")
    args = ap.parse_args()

    w, h, off = decode(args.off)
    wf, hf, full = decode(args.full)
    wm, hm, mini = decode(args.minimal)
    if (wf, hf) != (w, h) or (wm, hm) != (w, h):
        raise SystemExit("hud_mode_diff_check: image sizes differ: off=%dx%d full=%dx%d minimal=%dx%d"
                         % (w, h, wf, hf, wm, hm))

    corners, center, box = rects(w, h, args.pos)
    res = {"size": [w, h], "pos": args.pos, "full": {}, "minimal": {}}
    ok = True

    print("scene %dx%d, Minimal HUD Position=%d" % (w, h, args.pos))
    print("Full vs Off:")
    for name, (x0, y0, x1, y1) in corners.items():
        d = region_diff(full, off, w, h, x0, y0, x1, y1)
        res["full"][name] = d
        good = d > args.full_threshold
        ok = ok and good
        print("  %-4s %.3f %s" % (name, d, "ok" if good else "FAIL (>%.2f)" % args.full_threshold))
    d = region_diff(full, off, w, h, *center)
    res["full"]["center"] = d
    good = d < args.quiet_threshold
    ok = ok and good
    print("  %-6s %.3f %s" % ("center", d, "ok" if good else "FAIL (<%.2f)" % args.quiet_threshold))

    print("Minimal vs Off:")
    bx0, by0, bx1, by1 = box
    d = region_diff(mini, off, w, h, bx0, by0, bx1, by1)
    res["minimal"]["box"] = d
    good = d > args.min_threshold
    ok = ok and good
    print("  %-4s %.3f %s (box %d,%d..%d,%d)" % ("box", d, "ok" if good else "FAIL (>%.2f)" % args.min_threshold,
                                                bx0, by0, bx1, by1))
    for name, (x0, y0, x1, y1) in corners.items():
        if args.pos != 1 and name == ("BL" if args.pos == 0 else "BR"):
            continue
        d = region_diff(mini, off, w, h, x0, y0, x1, y1)
        res["minimal"][name] = d
        good = d < args.quiet_threshold
        ok = ok and good
        print("  %-4s %.3f %s" % (name, d, "ok" if good else "FAIL (<%.2f)" % args.quiet_threshold))
    d = region_diff(mini, off, w, h, *center)
    res["minimal"]["center"] = d
    good = d < args.quiet_threshold
    ok = ok and good
    print("  %-6s %.3f %s" % ("center", d, "ok" if good else "FAIL (<%.2f)" % args.quiet_threshold))

    res["pass"] = ok
    if args.json:
        with open(args.json, "w") as f:
            json.dump(res, f, indent=2, sort_keys=True)
            f.write("\n")
    print("RESULT: %s" % ("PASS" if ok else "FAIL"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
