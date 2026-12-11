#!/bin/bash
# one traced native run with scripted input.
#
#   tools/native/native-trace.sh <label> <seconds> <native-walk.py step> ...
#   FF7_SLOT=<unit> tools/native/native-trace.sh p2-walk 240 start:8 wait:6 up:4 circle
#
# Runs the 32-bit build (tools/native/native32.sh first, same FF7_SLOT) with
# FF7_TRACE=1 for at most <seconds>, waits until the game has drawn 600
# frames, sends the steps to tools/native/native-walk.py, and stops the game
# when they end. Shots are named <label>-*;
# <label>-end is taken after the last step, or after a step that failed.
# Output in ~/.cache/ff7-decomp/native/trace-<label>/: run.log, drive.log,
# trace.txt (the TRACE lines of the game log),
# marks.txt (stub and error lines by count), the shots, and result.txt.
# Exit 0 when the run drew frames to the end, 2 when it stopped drawing (the
# last frame counter in drive.log did not move), 3 when a walk step timed
# out, 1 when it did not start.
# One native run at a time: port 8081 and the run cache are shared.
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
[ $# -ge 2 ] || { sed -n '2,15p' "${BASH_SOURCE[0]}" >&2; exit 2; }
label="$1"; secs="$2"; shift 2
# The main tree: run-native.sh opens the disc by a path relative to its repo,
# and a unit clone has no disks/ (as in tools/native/native-menu-check.sh).
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
out="${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/trace-$label"
shots="${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/shots"
rm -rf "$out"; mkdir -p "$out"; cd "$repo" || exit 1
FF7_TRACE="${FF7_TRACE:-1}" FF7_NATIVE=psyz32 "$repo/tools/native/run-native.sh" "$secs" > "$out/run.log" 2>&1 &
pid=$!
f=0
for _ in $(seq 90); do
    f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
    [ "${f:-0}" -ge 600 ] && break
    sleep 1
done
echo "frames before input: ${f:-none}" > "$out/drive.log"
if [ "${f:-0}" -lt 600 ]; then
    echo "not started (frames ${f:-none})" > "$out/result.txt"
    wait $pid
    exit 1
fi
"$(dirname "${BASH_SOURCE[0]}")/native-walk.py" "$@" frames >> "$out/drive.log" 2>&1 &
wpid=$!
# The walker notices a gone game only when its presses fail, and a step that
# sends none waits on: in run p2-walk63 it waited 95 minutes after the game
# reached <seconds>. So the walker stops when the game does.
while kill -0 $wpid 2> /dev/null; do
    if ! kill -0 $pid 2> /dev/null; then
        kill $wpid
        echo "FAIL: the game exited before the steps ended" >> "$out/drive.log"
        break
    fi
    sleep 2
done
wait $wpid
walkrc=$?
"$repo/tools/native/native-drive.sh" "shot:$label-end" >> "$out/drive.log" 2>&1
a=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
sleep 2
b=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
echo "frames at the end: ${a:-none} then ${b:-none}" >> "$out/drive.log"
# the steps are done: stop the game instead of waiting out <seconds>. One
# native run at a time (port 8081), so the only ff7 process is this one. A
# game that stopped drawing does not react to SIGTERM.
pkill -TERM -x ff7
sleep 3
pkill -KILL -x ff7
wait $pid
cp "$shots/$label"-*.png "$out/" 2>/dev/null
log=$(sed -n 's/^log: //p' "$out/run.log" | head -1)
if [ -f "$log" ]; then
    cp "$log" "$out/game.log"
    grep -o 'TRACE .*' "$log" > "$out/trace.txt"
    grep -E 'NOT_IMPLEMENTED|not implemented|ERROR|\[E\]|WARN|\[W\]' "$log" | sed 's/^\[[A-Z]\]\[[^]]*\]//' |
        sort | uniq -c | sort -rn | head -60 > "$out/marks.txt"
fi
if [ -n "${a:-}" ] && [ -n "${b:-}" ] && [ "$b" -gt "$a" ]; then
    echo "drawing to the end (frames $a then $b)" > "$out/result.txt"
    if [ "$walkrc" != 0 ]; then
        grep FAIL "$out/drive.log" >> "$out/result.txt"
        exit 3
    fi
    exit 0
fi
echo "STOPPED DRAWING (frames ${a:-none} then ${b:-none})" > "$out/result.txt"
exit 2
