#!/usr/bin/env python3
"""List every file on FF7 PS1 disc images with its first sector and size.

Usage:
    tools/disc/disc-sectors.py disks/*.bin > disks/manifests/sectors.tsv

Each image is a raw MODE2/2352 CD image. The tool reads the ISO 9660
directory tree and prints one tab-separated row per file:

    disc    path    sector    size

disc    1, 2 or 3, taken from "(Disc N)" in the image file name
path    DIR/NAME.EXT in upper case, without the ";1" version suffix
sector  first logical block of the file's extent
size    file size in bytes, from the directory record

The first row is the header. Rows are sorted by disc, then sector. The tool
seeks and reads only the directory sectors, never the whole image. It never
writes to the images.

The sector constants in the C tables (`Lba` in include/game.h,
`g_FieldFileInfo`, the minigame enums) are these numbers: checked 2026-10-13,
2,405 of 2,405 equal on all three discs. docs/ASSETS.md section 4 uses the
output to tie a load to a file name.
"""
import re
import struct
import sys

RAW_SECTOR = 2352      # bytes per sector in the image
USER_OFFSET = 24       # sync (12) + header (4) + subheader (8)
USER_SIZE = 2048       # user data bytes per sector
PVD_SECTOR = 16        # primary volume descriptor
ROOT_RECORD_OFFSET = 156


def read_sectors(image, first, count):
    """Return the user data of `count` sectors starting at sector `first`."""
    data = b""
    for sector in range(first, first + count):
        image.seek(sector * RAW_SECTOR + USER_OFFSET)
        data += image.read(USER_SIZE)
    return data


def parse_record(data, pos):
    """Decode one directory record at `pos`: (name, sector, size, is_dir)."""
    sector, = struct.unpack_from("<I", data, pos + 2)
    size, = struct.unpack_from("<I", data, pos + 10)
    flags = data[pos + 25]
    name_length = data[pos + 32]
    raw_name = data[pos + 33:pos + 33 + name_length]
    return raw_name, sector, size, bool(flags & 2)


def list_directory(image, sector, size):
    """Yield the records of one directory extent, skipping '.' and '..'."""
    count = (size + USER_SIZE - 1) // USER_SIZE
    data = read_sectors(image, sector, count)
    pos = 0
    while pos < len(data):
        length = data[pos]
        if length == 0:
            # Records never cross a sector boundary: skip to the next one.
            pos = (pos // USER_SIZE + 1) * USER_SIZE
            continue
        raw_name, entry_sector, entry_size, is_dir = parse_record(data, pos)
        pos += length
        if raw_name in (b"\x00", b"\x01"):
            continue
        yield clean_name(raw_name), entry_sector, entry_size, is_dir


def clean_name(raw_name):
    """Upper-case name without the ';1' version suffix."""
    name = raw_name.decode("ascii", errors="replace").upper()
    return re.sub(r";\d+$", "", name)


def walk(image, sector, size, prefix=""):
    """Yield (path, sector, size) for every file below a directory."""
    for name, entry_sector, entry_size, is_dir in list_directory(image, sector, size):
        path = prefix + name
        if is_dir:
            yield from walk(image, entry_sector, entry_size, path + "/")
        else:
            yield path, entry_sector, entry_size


def root_extent(image):
    """Return (sector, size) of the root directory from the volume descriptor."""
    pvd = read_sectors(image, PVD_SECTOR, 1)
    if pvd[0] != 1 or pvd[1:6] != b"CD001":
        raise ValueError("no ISO 9660 primary volume descriptor at sector 16")
    _name, sector, size, _is_dir = parse_record(pvd, ROOT_RECORD_OFFSET)
    return sector, size


def disc_number(file_name):
    """Take the disc number from a name such as '... (Disc 2).bin'."""
    match = re.search(r"Disc (\d)", file_name)
    if not match:
        raise ValueError("no 'Disc N' in file name: " + file_name)
    return int(match.group(1))


def main(paths):
    if not paths:
        sys.exit(__doc__)
    rows = []
    for path in paths:
        disc = disc_number(path)
        with open(path, "rb") as image:
            sector, size = root_extent(image)
            for name, file_sector, file_size in walk(image, sector, size):
                rows.append((disc, name, file_sector, file_size))
    rows.sort(key=lambda row: (row[0], row[2], row[1]))
    print("disc\tpath\tsector\tsize")
    for row in rows:
        print("\t".join(str(field) for field in row))


if __name__ == "__main__":
    main(sys.argv[1:])
