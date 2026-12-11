#!/usr/bin/env python3
"""List the field ids whose DAT file cannot be loaded as a field.

    tools/native/field-unloadable.py          the ids, comma-separated
    tools/native/field-unloadable.py --why    one line per id with the reason

FIELD_Main reads the DAT's header, a table of PS1 pointers to the scripts,
the walkmesh, the camera, the triggers and the models (field_main.c). Some
entries of g_FieldFileInfo (src/field/field_fileInfo.c) have no such file:

- a placeholder that holds its own name ("q_5" ...) instead of LZS data. The
  LZS decoder reads the name as the length and writes past the end of RAM.
- an LZS file that unpacks to a few bytes with no pointer table (36 bytes
  for BLACKBGA, BLACKBGF, BLACKBGG and WHITEBG1). FIELD_Main then reads the
  triggers at address 0.

The game cannot run these maps on the PS1 either, so the field sweep
(tools/native/native-fields.sh) skips them. Ids 1 to 64 are the world map and
are not listed. Reads disks/us/FIELD (make disks).
"""
import os
import re
import struct
import sys

REPO = os.path.realpath(os.path.join(os.path.dirname(__file__), "..", ".."))
# a unit clone has no disks/: read the main tree's
DISKS = os.path.join(REPO, "disks")
if not os.path.isdir(os.path.join(DISKS, "us", "FIELD")):
    DISKS = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../disks")


def lzs(data):
    """FF7's LZS: a 4-byte length, then 8 flag bits per group, a set bit for a
    literal byte and a clear bit for a 12-bit ring offset and a 4-bit length."""
    n = struct.unpack_from("<I", data, 0)[0]
    src = data[4:4 + n]
    out = bytearray()
    i = 0
    while i < len(src):
        flags = src[i]
        i += 1
        for bit in range(8):
            if i >= len(src):
                break
            if flags & (1 << bit):
                out.append(src[i])
                i += 1
                continue
            if i + 1 >= len(src):
                i = len(src)
                break
            lo, hi = src[i], src[i + 1]
            i += 2
            pos = len(out) - ((len(out) - 18 - (lo | (hi & 0xF0) << 4)) & 0xFFF)
            for k in range((hi & 0xF) + 3):
                out.append(out[pos + k] if 0 <= pos + k < len(out) else 0)
    return bytes(out)


def unloadable():
    table = open(os.path.join(REPO, "src", "field", "field_fileInfo.c")).read()
    rows = []
    for m in re.finditer(r"^\s*(?:\d+, ){6}// (\d+), FIELD/(\S+)", table, re.M):
        mid, name = int(m.group(1)), m.group(2)
        if 1 <= mid <= 64:
            continue
        raw = open(os.path.join(DISKS, "us", "FIELD", name + ".DAT"), "rb").read()
        if struct.unpack_from("<I", raw, 0)[0] > len(raw):
            rows.append((mid, name, "not LZS: the file holds %r" % raw[:8].split(b"\0")[0].decode("ascii", "replace")))
            continue
        dat = lzs(raw)
        first = struct.unpack_from("<I", dat, 0)[0] if len(dat) >= 4 else 0
        if not 0x80000000 <= first < 0x80200000:
            rows.append((mid, name, "no pointer table: %d bytes unpacked" % len(dat)))
    return rows


if __name__ == "__main__":
    rows = unloadable()
    if "--why" in sys.argv:
        for mid, name, why in rows:
            print("%d %s: %s" % (mid, name, why))
    else:
        print(",".join(str(mid) for mid, _, _ in rows))
