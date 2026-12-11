#!/bin/bash
# extract all three discs and write the file inventory.
#
# The discs are extracted into the `ff7_discs` Docker volume, not into the repo
# tree, so that many small-file writes stay off the repository's file system. Only the inventory TSV is written to
# the tree, at disks/manifests/inventory.tsv (ignored by git, cheap to rebuild).
#
# `make disks` still owns disks/us, which the build reads. This script does not
# touch it.

set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
mkdir -p "$repo/disks/manifests"

# A new named volume is owned by root. Hand it to the build user once.
docker run --rm --platform=linux/amd64 --user 0 --entrypoint /bin/chown \
    -v ff7_discs:/discs ff7-build:latest ubuntu:ubuntu /discs

docker run --rm --platform=linux/amd64 --name ff7-inventory \
    -v "$repo":/ff7 -v ff7_discs:/discs \
    ff7-build:latest -lc '
set -euo pipefail
for n in 1 2 3; do
    out=/discs/d$n
    if [ ! -f "$out/.done" ]; then
        rm -rf "$out" /discs/tmp$n*
        mkdir -p "$out"
        bchunk "/ff7/disks/Final Fantasy VII (USA) (Disc $n).bin" \
               "/ff7/disks/Final Fantasy VII (USA) (Disc $n).cue" /discs/tmp$n >/dev/null
        7z x -bd -y "/discs/tmp${n}01.iso" -o"$out" >/dev/null
        rm -f /discs/tmp$n*
        touch "$out/.done"
    fi
    echo "disc $n: $(find "$out" -type f ! -name .done | wc -l) files"
done
python3 /ff7/tools/disc/disc_inventory.py /discs /ff7/disks/manifests/inventory.tsv
'
