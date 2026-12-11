#!/bin/bash
# boot a field event command in the 32-bit native game and shoot it.
#
#   tools/native/boot-event.sh <label> <slot> <command>:<param>[:<game>] [seconds]
#   tools/native/boot-event.sh choco1 mini 12:116:1 60     chocobo racing
#
# Builds the slot's 32-bit game (slot "main": the main tree), starts NEW GAME,
# and sets FF7_BOOT_EVENT (src/pc/main.c): 12:<field>:<game> starts minigame
# <game> (0 highway, 1 chocobo, 2 snobo, 3 condor, 4 submar, 5 jet, 6 snobo2)
# and returns to <field>. Then it takes a shot every 3 s for <seconds>
# (default 30) and writes them as one sheet. EVENT_STEPS: native-drive.sh steps
# that run after the event (default: one circle 12 s after it). VRAM_SHOTS=1
# also saves the whole VRAM (v<NN>.png) with each shot. The output
# folder is ~/.cache/ff7-decomp/native/boot-<label>; result.txt there ends
# with the exit line of the game ("exit: 124" is the time limit: no crash).
#
# The build runs first and is copied to build/boot-<label>/ff7 in the slot's
# volume, so the tree can change while the run waits for the lock. The script
# then holds the native run lock for the whole run (port 8081 and the run
# cache are shared), and stops only the game it started.
set -uo pipefail
label="$1"; slot="$2"; event="$3"; after="${4:-30}"
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cache="$HOME/.cache/ff7-decomp/native"; log="$cache/run.log"
out="$cache/boot-$label"; rm -rf "$out"; mkdir -p "$out"
cd "$repo" || exit 1
if [ "$slot" = main ]; then unset FF7_SLOT FF7_TREE; else export FF7_SLOT="$slot" FF7_TREE="$HOME/.cache/ff7-decomp/units/$slot"; fi
timeout 1800 tools/native/native32.sh > "$out/build.log" 2>&1 || { echo "build failed" | tee "$out/result.txt"; exit 1; }
FF7_IMAGE=ff7-build:m32 tools/native/dk.sh "mkdir -p build/boot-$label && cp build/psyz32/ff7 build/boot-$label/ff7" ||
    { echo "copy failed" | tee "$out/result.txt"; exit 1; }
exec 9> "$cache/run.lock"
flock 9
export FF7_NATIVE_LOCK_HELD=1
FF7_TRACE="${FF7_TRACE:-1}" FF7_BOOT_EVENT="$event" FF7_NATIVE="boot-$label" tools/native/run-native.sh $((150 + after)) > "$out/run.log" 2>&1 &
pid=$!
# the game this script started: run-native.sh runs timeout, and timeout the game
game() { for t in $(pgrep -P "$pid" -x timeout); do pgrep -P "$t" -x ff7; done; }
for _ in $(seq 90); do
    f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
    [ "${f:-0}" -ge 600 ] && break
    sleep 1
done
tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive.log" 2>&1
for _ in $(seq 150); do grep -q "FF7_BOOT_EVENT:" "$log" && break; sleep 1; done
grep "FF7_BOOT_EVENT:" "$log" > "$out/result.txt" || echo "NO EVENT" > "$out/result.txt"
if [ -n "${EVENT_STEPS:-}" ]; then
    tools/native/native-drive.sh $EVENT_STEPS > "$out/steps.log" 2>&1 &
fi
n=0
while [ $n -lt $((after / 3)) ] && kill -0 "$pid" 2>/dev/null; do
    n=$((n + 1))
    curl -s -m 2 -o "$out/s$(printf %02d $n).png" http://127.0.0.1:8081/screenshot
    curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total /frames /p' > "$out/s$(printf %02d $n).txt"
    [ -n "${VRAM_SHOTS:-}" ] && curl -s -m 4 -o "$out/v$(printf %02d $n).png" http://127.0.0.1:8081/vram
    [ $n -eq 4 ] && [ -z "${EVENT_STEPS:-}" ] && tools/native/native-drive.sh circle > /dev/null 2>&1
    sleep 3
done
g=$(game)
if [ -n "$g" ]; then
    kill -TERM $g; sleep 3
    g=$(game); [ -n "$g" ] && kill -KILL $g
    echo "exit: 124 (stopped by the script after ${after} s)" >> "$out/result.txt"
fi
wait "$pid"
cp "$log" "$out/game.log"
cp "$cache/ff7" "$out/ff7" # for a core dump: the next run replaces the cache copy
grep -oE "^exit: [0-9]+" "$out/run.log" >> "$out/result.txt"
python3 - "$out" <<'EOF'
import glob, sys
from PIL import Image
out = sys.argv[1]
shots = sorted(glob.glob(out + "/s[0-9]*.png"))
ims = []
for p in shots:
    try:
        ims.append(Image.open(p).convert("RGB").resize((320, 240)))
    except Exception:
        ims.append(Image.new("RGB", (320, 240), (255, 0, 255)))  # no image: the game did not answer
if ims:
    sheet = Image.new("RGB", (320 * 5, 240 * ((len(ims) + 4) // 5)))
    for i, im in enumerate(ims):
        sheet.paste(im, ((i % 5) * 320, (i // 5) * 240))
    sheet.save(out + "/sheet.png")
EOF
FF7_IMAGE=ff7-build:m32 "$repo/tools/native/dk.sh" "rm -rf build/boot-$label" > /dev/null 2>&1
cat "$out/result.txt"
echo "out: $out"
