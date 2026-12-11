#!/bin/bash
# build the native target as a 32-bit x86 program.
#
#   tools/native/native32.sh                          the main tree
#   FF7_SLOT=native-r2 FF7_TREE=~/.cache/ff7-decomp/units/native-r2 tools/native/native32.sh
#
# Why 32-bit. The game's data files hold 32-bit pointers: the field file header
# is a table of them. A 64-bit build reads two of them as one pointer and
# stops with a segmentation fault as soon as a field loads. PSY-Z supports both
# widths, and src/pc/main.c maps the PSX RAM range at its PSX addresses, so in
# a 32-bit program those pointers are valid as they are.
#
# Needs the ff7-build:m32 image (tools/native/build-image-m32.sh). Output goes
# to build/psyz32 in the slot's build volume; `make psyz` and build/psyz are
# untouched. SDL is built without X11 and Wayland, so this program has no
# window: run it offscreen with
#
#   FF7_NATIVE=psyz32 tools/native/run-native.sh [seconds]
#
# The host needs 32-bit glibc, zlib and Vulkan libraries to run it. On
# Arch Linux they are lib32-glibc, lib32-zlib-ng-compat,
# lib32-vulkan-icd-loader and lib32-nvidia-utils.

set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
docker image inspect ff7-build:m32 >/dev/null 2>&1 || {
    echo "native32.sh: no ff7-build:m32 image; run tools/native/build-image-m32.sh" >&2
    exit 1
}

FF7_IMAGE=ff7-build:m32 "$repo/tools/native/dk.sh" "
    cmake -B build/psyz32 -GNinja \
        -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32 -DCMAKE_ASM_FLAGS=-m32 \
        -DSDL_UNIX_CONSOLE_BUILD=ON \
        -DZLIB_LIBRARY=/usr/lib32/libz.a -DZLIB_INCLUDE_DIR=/usr/include \
        > build/psyz32-configure.log 2>&1 || { tail -20 build/psyz32-configure.log; exit 1; }
    cmake --build build/psyz32 > build/psyz32-build.log 2>&1 || {
        grep -E ' error: |undefined reference|multiple definition' build/psyz32-build.log | head -20
        exit 1
    }
    ls -la build/psyz32/ff7
"
