#!/bin/bash
# put the code files that are on Disc 3 only into disks/us.
#
# `make disks` extracts Disc 1 into disks/us, and the build reads disks/us. One
# code file is not on Disc 1: SNOVA/LASBOSS3.BIN (Disc 3 only, see
# docs/DISC_INVENTORY.md). This script copies it to disks/us/SNOVA/ and checks
# its SHA-1. It reads the `ff7_discs` volume that tools/disc/disc-inventory.sh
# fills, and extracts Disc 3 into that volume first when it is not there.
#
#   tools/native/disc3-files.sh
#
# Run it after `make disks`. It never changes a file that is already in place
# with the right SHA-1.

set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
files=("SNOVA/LASBOSS3.BIN 4037c07ed8a599557d9206628e6f0dd6e128aab6")

need=0
for row in "${files[@]}"; do
    read -r path sum <<< "$row"
    [ "$(sha1sum "$repo/disks/us/$path" 2>/dev/null | cut -d' ' -f1)" = "$sum" ] || need=1
done
[ $need = 1 ] || { echo "disc3-files: in place"; exit 0; }

# A new named volume is owned by root. Hand it to the build user once.
docker run --rm --platform=linux/amd64 --user 0 --entrypoint /bin/chown \
    -v ff7_discs:/discs ff7-build:latest ubuntu:ubuntu /discs

docker run --rm --platform=linux/amd64 --name ff7-disc3 \
    -v "$repo/disks":/disks -v ff7_discs:/discs \
    ff7-build:latest -lc '
set -euo pipefail
out=/discs/d3
if [ ! -f "$out/.done" ]; then
    rm -rf "$out" /discs/tmp3*
    mkdir -p "$out"
    bchunk "/disks/Final Fantasy VII (USA) (Disc 3).bin" \
           "/disks/Final Fantasy VII (USA) (Disc 3).cue" /discs/tmp3 >/dev/null
    7z x -bd -y /discs/tmp301.iso -o"$out" >/dev/null
    rm -f /discs/tmp3*
    touch "$out/.done"
fi
mkdir -p /disks/us/SNOVA
cp "$out/SNOVA/LASBOSS3.BIN" /disks/us/SNOVA/LASBOSS3.BIN
'

for row in "${files[@]}"; do
    read -r path sum <<< "$row"
    got="$(sha1sum "$repo/disks/us/$path" | cut -d' ' -f1)"
    [ "$got" = "$sum" ] || { echo "disc3-files: $path has SHA-1 $got, expected $sum" >&2; exit 1; }
    echo "disc3-files: $path OK"
done
