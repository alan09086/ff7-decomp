#!/bin/bash
# native-menu-check.sh <label> [slot]: builds the 32-bit native game, starts
# NEW GAME, closes the opening dialog, opens the party menu with triangle and
# takes screenshots. Exits 4 with MENU NOT OPEN when the menu does not open.
# One native run at a time (port 8081 and the run cache are shared).
set -uo pipefail
# The opening movie takes 2 minutes natively (2026-10-28): the field script's movie lock skips it
# unless the caller sets FF7_MOVIE_SKIP=0 (src/pc/movie_native.c).
export FF7_MOVIE_SKIP="${FF7_MOVIE_SKIP:-1}"
# One native game at a time (port 8081 and the run cache are shared): the
# script runs under the lock unless its caller holds it already.
if [ -z "${FF7_NATIVE_LOCK_HELD:-}" ]; then
    mkdir -p "$HOME/.cache/ff7-decomp/native"
    export FF7_NATIVE_LOCK_HELD=1
    exec flock "$HOME/.cache/ff7-decomp/native/run.lock" bash "$0" "$@"
fi
label="$1"; u="${2:-}"; R=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd); P=${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/checks; mkdir -p "$P"; out="$P/nativem-$label"
shots=~/.cache/ff7-decomp/native/shots
mkdir -p "$out"; cd "$R" || exit 1
if [ -n "$u" ]; then export FF7_SLOT="$u" FF7_TREE=~/.cache/ff7-decomp/units/$u; fi
timeout 2400 tools/native/native32.sh > "$out/build.log" 2>&1; echo "build rc $?" > "$out/result.txt"
# FF7_CHECK_SECONDS: a longer run for a victory path (2026-10-19, BATRES in C)
secs=${FF7_CHECK_SECONDS:-150}
FF7_NATIVE=psyz32 timeout $((secs + 20)) tools/native/run-native.sh "$secs" > "$out/run.log" 2>&1 &
pid=$!
# the first input only after the game draws frames: under load the start takes longer (2026-10-19 15:55: start:8
# got no answer, and the run stayed at the title)
for i in $(seq 60); do f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p'); [ "${f:-0}" -ge 600 ] && break; sleep 1; done
echo "frames before input: ${f:-none}" > "$out/drive.log"
# the waits are game time at the PS1 speed: the title and the field run at
# 30 frames a second since PSY-Z's VSync(2) waits two blanks (2026-10-28;
# the waits before were half these)
tools/native/native-drive.sh wait:2 start:8 wait:6 shot:$label-title up:4 circle wait:24 shot:$label-field \
    circle wait:6 circle wait:12 shot:$label-free triangle wait:6 shot:$label-menu1 frames wait:6 shot:$label-menu2 down:4 wait:4 shot:$label-menu3 frames ${FF7_CHECK_EXTRA:-} >> "$out/drive.log" 2>&1
# FF7_CHECK_EXTRA: more native-drive.sh steps after the battle shots, such as circle presses for a command path
curl -s -m 5 http://127.0.0.1:8081/metrics > "$out/metrics.txt" 2>&1
wait $pid; echo "run rc $?" >> "$out/result.txt"
cp "$shots/$label"-*.png "$out/" 2>/dev/null
log=$(sed -n 's/^log: //p' "$out/run.log" | head -1)
if [ -f "$log" ]; then
    tail -60 "$log" > "$out/game-log-tail.txt"; cp "$log" "$out/game.log"
    grep -E "stubs_battle.c" "$log" | sed "s/^\[[A-Z]\]\[[^]]*\]//" | awk '!s[$0]++' > "$out/battle-stub-order.txt"
    grep -E 'FF7_BOOT_BATTLE|NOT_IMPLEMENTED|not implemented|ERROR|\[E\]' "$log" | sort | uniq -c | sort -rn | head -40 > "$out/game-log-marks.txt"
fi
# a black field shot fails the check (2026-10-27: from 2026-10-19 the field was black in every run and no check saw it)
lit=$(python3 "$R/tools/native/shot-lit.py" "$out/$label-field.png" 2>/dev/null); litrc=$?
echo "field lit: ${lit:-no shot}" >> "$out/result.txt"
[ "$litrc" -eq 0 ] || { echo "FIELD BLACK: the field shot has under 25% lit pixels; the field did not draw" >> "$out/result.txt"; exit 3; }
# the menu must open (2026-10-27: triangle came during the opening dialog, the menu shots showed the field, and the
# check passed). The two circles close the dialog; then the menu shot must differ from the field shot taken before
# triangle. A shot that is not an image means the game stopped drawing (the party menu hung natively until the
# fade waits called VSync).
diff=$(python3 "$(dirname "${BASH_SOURCE[0]}")/shot_diff.py" "$out/$label-free.png" "$out/$label-menu1.png" 2>/dev/null); diffrc=$?
echo "menu differs from field: ${diff:-no shot}" >> "$out/result.txt"
[ "$diffrc" -eq 0 ] || { echo "MENU NOT OPEN: the menu shot is not a drawn menu (rc $diffrc)" >> "$out/result.txt"; exit 4; }
echo done >> "$out/result.txt"
