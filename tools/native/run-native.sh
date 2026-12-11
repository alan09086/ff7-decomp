#!/bin/bash
# run the native PSY-Z build on the host, offscreen.
#
#   tools/native/run-native.sh [seconds]      default 60
#   FF7_SLOT=native-r1 tools/native/run-native.sh 120    a unit's build
#   FF7_NATIVE=psyz32 tools/native/run-native.sh 120     the 32-bit build
#                                                       (tools/native/native32.sh)
#
# Build it first with: tools/native/dk.sh "make psyz" (same FF7_SLOT).
# Drive it with tools/native/native-drive.sh while it runs.
#
# The container has no GPU, so the executable runs on the host. It is copied out
# of the ff7_build volume into a cache directory and started from the repo root,
# because it opens the disc by the relative path
# "disks/Final Fantasy VII (USA) (Disc N).cue": disc 1, or FF7_DISC=<1-3>.
# A disc change in the game opens the image of the disc it asks for.
#
# SDL_VIDEODRIVER=offscreen opens no window. SDL_AUDIODRIVER=dummy keeps it silent.
# While it runs, the PSY-Z debug server listens on 127.0.0.1:8081:
#
#   curl -s http://127.0.0.1:8081/                      endpoint list
#   curl -s -o shot.png http://127.0.0.1:8081/screenshot
#   curl -s -o vram.png http://127.0.0.1:8081/vram
#   curl -s http://127.0.0.1:8081/metrics               frame count and frame time
#   curl -s -X POST 'http://127.0.0.1:8081/input?port=0&buttons=start&frames=6'
#
# Buttons: up down left right cross circle square triangle l1 l2 l3 r1 r2 r3
# start select. The log goes to the cache directory; the path is printed.

set -euo pipefail
# One native game at a time (port 8081 and the run cache are shared): the
# script runs under the lock unless its caller holds it already.
if [ -z "${FF7_NATIVE_LOCK_HELD:-}" ]; then
    mkdir -p "$HOME/.cache/ff7-decomp/native"
    export FF7_NATIVE_LOCK_HELD=1
    exec flock "$HOME/.cache/ff7-decomp/native/run.lock" bash "$0" "$@"
fi

seconds="${1:-60}"
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
cache="${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native"
mkdir -p "$cache"

if ss -ltn 2>/dev/null | grep -q ':8081 '; then
    echo "run-native.sh: port 8081 is in use; another run may be active" >&2
    exit 1
fi

slot="${FF7_SLOT:-main}"
if [ "$slot" = main ]; then
    build_vol=ff7_build
else
    build_vol="ff7_build_$slot"
fi
native="${FF7_NATIVE:-psyz}"
docker run --rm --entrypoint /bin/cat -v "$build_vol":/b:ro ff7-build:latest \
    "/b/$native/ff7" > "$cache/ff7"
chmod +x "$cache/ff7"

cd "$repo"
echo "log: $cache/run.log"
set +e
# --kill-after: a game that stopped drawing frames does not react to SIGTERM,
# so the time limit needs SIGKILL behind it (a stuck run stayed up for 22
# minutes on 2026-10-12). The awk filter folds repeated lines: the same stuck
# run wrote a 336 MB log of one line.
# FF7_GDB=<gdb script>: run the game under gdb with that script (a watchpoint
# on memory that something overwrites; 2026-10-27, g_Channels after a battle).
SDL_VIDEODRIVER=offscreen SDL_AUDIODRIVER=dummy \
    timeout --kill-after=5 "$seconds" ${FF7_GDB:+gdb -batch -x "$FF7_GDB" --args} "$cache/ff7" 2>&1 |
    awk '$0 == prev { n++; next }
         { if (n) print "  (the line above came " n " more times)"; n = 0; print; fflush(); prev = $0 }
         END { if (n) print "  (the line above came " n " more times)" }' > "$cache/run.log"
rc=${PIPESTATUS[0]}
set -e
# 124 is the time limit, 137 the SIGKILL behind it: the game ran until stopped.
echo "exit: $rc"
[ "$rc" = 124 ] || [ "$rc" = 137 ] || [ "$rc" = 0 ]
