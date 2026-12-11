#!/bin/bash
# native-battle-check.sh <label> [slot]: builds the 32-bit native game, starts
# NEW GAME with FF7_BOOT_BATTLE=300, and checks that the battle draws. One
# offscreen run of 90 s; screenshots at the title, the field and twice in the
# battle, metrics in the battle, and the log lines of the boot battle. Exits 2
# with NO BATTLE when the run did not reach the battle, 4 with BATTLE NOT DRAWN
# when the battle shot is missing. One native run at a time (port 8081 and the
# run cache are shared).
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
label="$1"; u="${2:-}"; R=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd); P=${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/checks; mkdir -p "$P"; out="$P/native2-$label"
shots=~/.cache/ff7-decomp/native/shots
mkdir -p "$out"; cd "$R" || exit 1
if [ -n "$u" ]; then export FF7_SLOT="$u" FF7_TREE=~/.cache/ff7-decomp/units/$u; fi
timeout 2400 tools/native/native32.sh > "$out/build.log" 2>&1; echo "build rc $?" > "$out/result.txt"
# FF7_CHECK_SECONDS: a longer run for a victory path (2026-10-19, BATRES in C)
secs=${FF7_CHECK_SECONDS:-120}
FF7_BOOT_BATTLE=300 FF7_NATIVE=psyz32 timeout $((secs + 20)) tools/native/run-native.sh "$secs" > "$out/run.log" 2>&1 &
pid=$!
# the first input only after the game draws frames: under load the start takes longer (2026-10-19 15:55: start:8
# got no answer, and the run stayed at the title)
for i in $(seq 60); do f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p'); [ "${f:-0}" -ge 600 ] && break; sleep 1; done
echo "frames before input: ${f:-none}" > "$out/drive.log"
# the waits are game time at the PS1 speed (see native_menu_check.sh). The
# field shows for about 5 s before the boot battle takes over (VSync 1172 to
# 1472 on 2026-10-28), so its shot comes 3 s after NEW GAME.
tools/native/native-drive.sh wait:2 start:8 wait:6 shot:$label-title up:4 circle wait:3 shot:$label-field \
    wait:21 shot:$label-battle1 frames wait:20 shot:$label-battle2 frames ${FF7_CHECK_EXTRA:-} >> "$out/drive.log" 2>&1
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
# a run that never reached the boot battle proves nothing about battle code: fail it (the first script's runs did not)
if ! grep -q "FF7_BOOT_BATTLE: scene" "$out/game.log" 2>/dev/null; then
    echo "NO BATTLE: the run did not reach the boot battle; this check proves nothing" >> "$out/result.txt"; exit 2
fi
# a black field shot fails the check (2026-10-27: from 2026-10-19 the field was black in every run and no check saw it)
lit=$(python3 "$R/tools/native/shot-lit.py" "$out/$label-field.png" 2>/dev/null); litrc=$?
echo "field lit: ${lit:-no shot}" >> "$out/result.txt"
[ "$litrc" -eq 0 ] || { echo "FIELD BLACK: the field shot has under 25% lit pixels; the field did not draw" >> "$out/result.txt"; exit 3; }
# the battle must draw: a hung game leaves a JSON error where the shot should be (2026-10-27)
blit=$(python3 "$R/tools/native/shot-lit.py" "$out/$label-battle2.png" 2>/dev/null); blitrc=$?
echo "battle lit: ${blit:-no shot}" >> "$out/result.txt"
[ "$blitrc" -eq 0 ] || { echo "BATTLE NOT DRAWN: the second battle shot is missing or dark" >> "$out/result.txt"; exit 4; }
echo "battle reached: $(grep -c . "$out/battle-stub-order.txt") battle stubs printed" >> "$out/result.txt"
echo done >> "$out/result.txt"
