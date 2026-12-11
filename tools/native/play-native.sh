#!/bin/bash
# play the 32-bit native game by hand, in a window, with sound
# and a real controller.
#
#   tools/native/play-native.sh            the main tree's last 32-bit build
#   FF7_SLOT=<unit> tools/native/play-native.sh
#   FF7_PLAY_BUILD=1 tools/native/play-native.sh    build it first (native32.sh)
#
# PSY-Z reads pads through SDL3's gamepad API: a DualSense (PS5) or a
# DualShock 4 by USB or Bluetooth works, by position. Cross is cross, circle
# is circle, Options is START, Create is SELECT, L1/R1/L2/R2 as on the PS1.
# The keyboard works too: arrows, D circle, X cross, S triangle, Z square,
# Enter START, Backspace SELECT, Q/R L1/R1, W/E L2/R2. F4 is full screen,
# F6 shows VRAM, Escape quits.
#
# The game saves to the memory card folder bu00/ in the repo root (ignored
# by git). FF7_DISC=<1-3> boots another disc; FF7_MOVIE_SKIP=1 skips the
# field movies; FF7_TRACE=1 logs the state trace. The log goes to
# ~/.cache/ff7-decomp/native/play-<date>.log; send it with a note of what
# went wrong and when.
#
# One native game at a time: this holds the run lock while you play, so the
# scripted runs wait until the game quits.
set -uo pipefail
if [ -z "${FF7_NATIVE_LOCK_HELD:-}" ]; then
    mkdir -p "$HOME/.cache/ff7-decomp/native"
    if ! flock -n "$HOME/.cache/ff7-decomp/native/run.lock" true; then
        echo "play-native: a scripted run holds the run lock; this waits for it to end"
    fi
    export FF7_NATIVE_LOCK_HELD=1
    exec flock "$HOME/.cache/ff7-decomp/native/run.lock" bash "$0" "$@"
fi
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cache="$HOME/.cache/ff7-decomp/native"
slot="${FF7_SLOT:-main}"
vol=ff7_build
[ "$slot" != main ] && vol="ff7_build_$slot"
cd "$repo" || exit 1
if [ -n "${FF7_PLAY_BUILD:-}" ]; then
    tree="$repo"
    [ "$slot" != main ] && tree="$HOME/.cache/ff7-decomp/units/$slot"
    FF7_SLOT="$slot" FF7_TREE="$tree" tools/native/native32.sh || exit 1
fi
docker run --rm --entrypoint /bin/cat -v "$vol":/b:ro ff7-build:latest /b/psyz32/ff7 > "$cache/play-ff7" || exit 1
chmod +x "$cache/play-ff7"
log="$cache/play-$(date +%Y%m%d-%H%M%S).log"
echo "play-native: log $log"
"$cache/play-ff7" > "$log" 2>&1
rc=$?
grep -m3 "connected" "$log" | sed 's/^/play-native: /'
echo "play-native: the game exited with $rc"
