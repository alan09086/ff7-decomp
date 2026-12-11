#!/bin/bash
# boot the 32-bit native game into the world map and take shots.
#
#   tools/native/native-world.sh <label> [slot] [entry] [seconds] [step ...]
#
# NEW GAME, then FF7_BOOT_EVENT=1:<entry> (a field map change to an id from
# 1 to 64, which main hands to WORLD_Main; default 1). One shot every 3 s for
# <seconds> after the event (default 60). The steps, if any, go to
# native-drive.sh 12 s after the event (the world map fades in first), for
# example up:120 to walk north for two seconds.
#
# Exit 0 when the game ran to the time limit and drew the world map; 3 when
# the world map did not start (no "TRACE ... state 3" line); 4 when the game
# stopped before the time limit.
#
# One native game at a time: the script holds the run lock from the start of
# the game to the last shot, so another session's game never gets this run's
# input. The build comes first, outside the lock: it writes only the slot's
# own build volume. Output: ~/.cache/ff7-decomp/native/world-<label>/.

set -uo pipefail
# The opening movie takes 2 minutes natively: the field script's movie lock
# skips it unless the caller sets FF7_MOVIE_SKIP=0 (src/pc/movie_native.c).
export FF7_MOVIE_SKIP="${FF7_MOVIE_SKIP:-1}"
label="$1"
slot="${2:-main}"
entry="${3:-1}"
after="${4:-60}"
shift $(($# < 4 ? $# : 4))
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
main=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd) # the run tools; a clone has no tools/psyz
cache="$HOME/.cache/ff7-decomp/native"
mkdir -p "$cache"
out="$cache/world-$label"
rm -rf "$out"
mkdir -p "$out"
tree="$repo"
[ "$slot" != main ] && tree="$HOME/.cache/ff7-decomp/units/$slot"
cd "$main" || exit 1
# The build writes only the slot's own volume, so it runs before the lock.
FF7_SLOT="$slot" FF7_TREE="$tree" timeout 1800 tools/native/native32.sh > "$out/build.log" 2>&1 || {
    echo "build failed: $out/build.log"
    exit 1
}
exec 9> "$cache/run.lock"
flock 9
export FF7_NATIVE_LOCK_HELD=1
log="$cache/run.log"
FF7_TRACE="${FF7_TRACE:-1}" FF7_BOOT_EVENT="1:$entry" FF7_NATIVE=psyz32 FF7_SLOT="$slot" \
    tools/native/run-native.sh $((150 + after)) > "$out/run.log" 2>&1 &
pid=$!
for _ in $(seq 90); do
    f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
    [ "${f:-0}" -ge 600 ] && break
    sleep 1
done
tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive.log" 2>&1
for _ in $(seq 150); do
    grep -q "FF7_BOOT_EVENT:" "$log" && break
    sleep 1
done
grep "FF7_BOOT_EVENT:" "$log" || echo "NO EVENT"
n=0
while [ $n -lt $((after / 3)) ] && kill -0 "$pid" 2> /dev/null; do
    n=$((n + 1))
    curl -s -m 2 -o "$out/s$(printf %02d $n).png" http://127.0.0.1:8081/screenshot
    if [ $n -eq 4 ] && [ $# -gt 0 ]; then
        tools/native/native-drive.sh "$@" >> "$out/drive.log" 2>&1 &
    fi
    sleep 3
done
alive=0
kill -0 "$pid" 2> /dev/null && alive=1
[ $alive = 1 ] && pgrep -x ff7 > /dev/null && pkill -TERM -x ff7
sleep 3
pgrep -x ff7 > /dev/null && pkill -KILL -x ff7
wait "$pid"
cp "$log" "$out/game.log"
grep -oE "^exit: [0-9]+" "$out/run.log"
python3 - "$out" << 'EOF'
import glob, sys
from PIL import Image
out = sys.argv[1]
shots = sorted(glob.glob(out + "/s*.png"))
ims = [Image.open(p).convert("RGB").resize((320, 240)) for p in shots]
if ims:
    sheet = Image.new("RGB", (320 * 5, 240 * ((len(ims) + 4) // 5)))
    for i, im in enumerate(ims):
        sheet.paste(im, ((i % 5) * 320, (i // 5) * 240))
    sheet.save(out + "/sheet.png")
EOF
echo "out: $out"
if ! grep -qE "TRACE frame [0-9]+ state [0-9-]+ -> 3$" "$out/game.log"; then
    echo "WORLD NOT STARTED"
    exit 3
fi
if [ $alive = 0 ]; then
    echo "GAME STOPPED"
    exit 4
fi
