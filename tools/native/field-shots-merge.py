#!/usr/bin/env python3
"""field-shots-merge.py <FF7_BG_SHOT dir>

native-fields.sh gives each shard and each run of a shard its own
FF7_BG_SHOT folder, <dir>/s<k>/r<run>, because src/pc/bgshot.c writes a
map's files at each entry to the map: with one folder, the last writer
(another shard, or a later run's NEW GAME start) wins. This script picks
one entry per map and gathers its files and rows into <dir> itself, in the
layout of a one-folder capture, with <dir>/frames.tsv naming the choice.

The choice, per map: the run that covers it, that is the run of the shard
whose range holds the map (<dir>/shards.txt) that started at or before the
map with no later run of the shard started at or before it (<dir>/s<k>/
ends.txt). A run's first map (its NEW GAME start, 116) is a map it covers
only when the run's range holds it. Within the run the files are those of
the run's last entry to the map, and so is the row taken from shots.tsv.
A map no covering run entered is taken from the last run that entered it
after its first row (rule "other"); a map only a NEW GAME start entered is
left out.

A first frame with models (map-<id>-full.ppm) or a later frame is kept only
when it was written after the map's last first-frame file
(map-<id>.ppm): otherwise it belongs to an earlier entry, and the map's
last entry has none (it was left before its next tick).
"""

import csv
import glob
import os
import re
import sys

root = sys.argv[1]


def runs_of(shard_dir):
    """[(run, first map)] from the shard's ends.txt, in run order."""
    out = []
    try:
        for line in open(os.path.join(shard_dir, "ends.txt")):
            m = re.match(r"run (\d+): from map (\d+),", line)
            if m:
                out.append((int(m.group(1)), int(m.group(2))))
    except OSError:
        pass
    return out


def rows(path):
    """(header, [row]) of a bgshot tsv, ([], []) when absent."""
    try:
        with open(path) as f:
            lines = [line.rstrip("\n").split("\t") for line in f if line.strip()]
    except OSError:
        return [], []
    return lines[0], lines[1:]


shards = []
for line in open(os.path.join(root, "shards.txt")):
    m = re.match(r"shard (\d+): maps (\d+) to (\d+)", line)
    if m:
        shards.append((int(m.group(1)), int(m.group(2)), int(m.group(3))))

# Each entry: (shard, run, its run folder, its shots rows by map).
entries = {}
headers = {}
for k, a, b in shards:
    sdir = os.path.join(root, "s%d" % k)
    runs = runs_of(sdir)
    for i, (run, start) in enumerate(runs):
        rdir = os.path.join(sdir, "r%d" % run)
        head, shots = rows(os.path.join(rdir, "shots.tsv"))
        if head:
            headers["shots"] = head
        nxt = runs[i + 1][1] if i + 1 < len(runs) else b + 1
        for n, row in enumerate(shots):
            m = int(row[0])
            covers = a <= m <= b and start <= m < nxt
            # the run's NEW GAME start, outside its range, is no entry of its own
            if n == 0 and not covers:
                continue
            e = entries.setdefault(m, {})
            key = "cover" if covers else "other"
            e[key] = (k, run, rdir, row)

if os.path.exists(os.path.join(root, "frames.tsv")):
    old = [os.path.join(root, n + ".tsv") for n in ("shots", "full", "later", "later-frames")]
    for f in glob.glob(os.path.join(root, "map-*")) + [f for f in old if os.path.exists(f)]:
        os.remove(f)

out = {name: [] for name in ("shots", "full", "later", "later-frames")}
frames = []


def link(src, dst):
    if os.path.exists(dst):
        os.remove(dst)
    os.link(src, dst)


for m in sorted(entries):
    rule = "cover" if "cover" in entries[m] else "other"
    k, run, rdir, row = entries[m][rule]
    out["shots"].append(row)
    first = os.path.join(rdir, "map-%d.ppm" % m)
    t0 = os.stat(first).st_mtime_ns if os.path.exists(first) else None
    if t0 is not None:
        link(first, os.path.join(root, "map-%d.ppm" % m))
    vram = os.path.join(rdir, "map-%d.vram" % m)
    if os.path.exists(vram):
        link(vram, os.path.join(root, "map-%d.vram" % m))
    kept = {}
    for name, table in (("full", "full"), ("later", "later-frames")):
        src = os.path.join(rdir, "map-%d-%s.ppm" % (m, name))
        ok = t0 is not None and os.path.exists(src) and os.stat(src).st_mtime_ns >= t0
        kept[name] = ok
        if not ok:
            continue
        link(src, os.path.join(root, "map-%d-%s.ppm" % (m, name)))
        head, frows = rows(os.path.join(rdir, table + ".tsv"))
        headers[table] = head
        out[table].append([r for r in frows if int(r[0]) == m][-1])
        if name == "later":
            head, lrows = rows(os.path.join(rdir, "later.tsv"))
            headers["later"] = head
            out["later"].append([r for r in lrows if int(r[0]) == m][-1])
    frames.append([m, k, run, rule, int(kept["full"]), int(kept["later"])])

for name, table in out.items():
    if name in headers and table:
        with open(os.path.join(root, name + ".tsv"), "w") as f:
            f.write("\t".join(headers[name]) + "\n")
            for r in table:
                f.write("\t".join(r) + "\n")
with open(os.path.join(root, "frames.tsv"), "w") as f:
    w = csv.writer(f, delimiter="\t", lineterminator="\n")
    w.writerow(["map", "shard", "run", "rule", "full", "later"])
    w.writerows(frames)
print("field-shots-merge: %d maps, %d from a run that does not cover them" % (
    len(frames), sum(1 for r in frames if r[3] == "other")))
