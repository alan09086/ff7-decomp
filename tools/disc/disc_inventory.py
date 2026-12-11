#!/usr/bin/env python3
"""Hash and classify every file on the extracted discs.

Runs inside the build container (see disc-inventory.sh). It walks /discs/d1,
/discs/d2 and /discs/d3 and writes one TSV row per distinct (path, content):

    discs  path  size  sha1  kind  functions  detail

`kind` is one of:
    psx-exe     PS-X EXE header
    code-gz     8-byte header + gzip stream that inflates to MIPS code
    code        raw MIPS code (an overlay loaded at a fixed address)
    lzs         FF7 LZSS container (data; flagged in `detail` if it inflates to code)
    data        everything else

`functions` is the number of `jr $ra` instructions found on a 4-byte boundary,
which is a floor for the function count. A file counts as code when it holds at
least MIN_FUNCS of them and at least as many stack-frame set-ups
(`addiu $sp, $sp, -N`). Game data almost never meets both conditions; review the
low counts by hand.
"""

import hashlib
import os
import struct
import sys
import zlib

JR_RA = 0x03E00008
MIN_FUNCS = 4


def mips_stats(buf):
    """Return (jr_ra_count, stack_frame_count) for 4-byte aligned words."""
    n = len(buf) // 4
    if n == 0:
        return 0, 0
    words = struct.unpack("<%dI" % n, buf[: n * 4])
    jr = 0
    frames = 0
    for w in words:
        if w == JR_RA:
            jr += 1
        elif (w & 0xFFFF8000) == 0x27BD8000:  # addiu sp, sp, -N
            frames += 1
    return jr, frames


def looks_like_code(buf):
    jr, frames = mips_stats(buf)
    return jr >= MIN_FUNCS and frames >= MIN_FUNCS, jr, frames


def lzs_inflate(buf):
    """FF7 LZSS: u32 length, then flag bytes; 4 KB window, base 0xFEE."""
    if len(buf) < 8:
        return None
    (size,) = struct.unpack("<I", buf[:4])
    if size != len(buf) - 4:
        return None
    src = buf[4:]
    out = bytearray()
    i = 0
    try:
        while i < len(src):
            flags = src[i]
            i += 1
            for bit in range(8):
                if i >= len(src):
                    break
                if flags & (1 << bit):
                    out.append(src[i])
                    i += 1
                else:
                    if i + 1 >= len(src):
                        i = len(src)
                        break
                    b0, b1 = src[i], src[i + 1]
                    i += 2
                    offset = b0 | ((b1 & 0xF0) << 4)
                    length = (b1 & 0x0F) + 3
                    pos = len(out) - ((len(out) - 18 - offset) & 0xFFF)
                    for k in range(length):
                        p = pos + k
                        out.append(out[p] if p >= 0 else 0)
            if len(out) > 64 * 1024 * 1024:
                return None
    except IndexError:
        return None
    return bytes(out)


def classify(buf):
    """Return (kind, functions, detail)."""
    if buf[:8] == b"PS-X EXE":
        _, jr, _ = looks_like_code(buf[0x800:])
        return "psx-exe", jr, ""
    if buf[8:11] == b"\x1f\x8b\x08":
        try:
            raw = zlib.decompress(buf[8:], 16 + zlib.MAX_WBITS)
        except zlib.error as exc:
            return "data", 0, "gzip header, inflate failed: %s" % exc
        is_code, jr, frames = looks_like_code(raw)
        detail = "inflated=%d frames=%d" % (len(raw), frames)
        return ("code-gz" if is_code else "data"), jr, detail
    is_code, jr, frames = looks_like_code(buf)
    if is_code:
        return "code", jr, "frames=%d" % frames
    raw = lzs_inflate(buf)
    if raw is not None:
        is_code, jr2, frames2 = looks_like_code(raw)
        detail = "inflated=%d" % len(raw)
        if is_code:
            detail += " CODE-INSIDE frames=%d" % frames2
        return "lzs", (jr2 if is_code else 0), detail
    return "data", jr, ""


def main():
    root = sys.argv[1]
    out_path = sys.argv[2]
    rows = {}
    for disc in ("1", "2", "3"):
        base = os.path.join(root, "d" + disc)
        for dirpath, _, files in os.walk(base):
            for name in files:
                if name == ".done":
                    continue
                full = os.path.join(dirpath, name)
                rel = os.path.relpath(full, base)
                with open(full, "rb") as fh:
                    buf = fh.read()
                sha = hashlib.sha1(buf).hexdigest()
                key = (rel, sha)
                if key in rows:
                    rows[key]["discs"] += disc
                    continue
                kind, funcs, detail = classify(buf)
                rows[key] = {
                    "discs": disc,
                    "size": len(buf),
                    "kind": kind,
                    "funcs": funcs,
                    "detail": detail,
                }
    with open(out_path, "w") as fh:
        fh.write("discs\tpath\tsize\tsha1\tkind\tfunctions\tdetail\n")
        for (rel, sha), r in sorted(rows.items()):
            fh.write(
                "%s\t%s\t%d\t%s\t%s\t%d\t%s\n"
                % (r["discs"], rel, r["size"], sha, r["kind"], r["funcs"], r["detail"])
            )
    print("rows: %d" % len(rows))


if __name__ == "__main__":
    main()
