#!/bin/bash
# send scripted input to a running native build and take
# screenshots. Start the game first with tools/native/run-native.sh.
#
#   tools/native/native-drive.sh <step> [<step> ...]
#
# Steps, run in order:
#   <button>[:frames]   press one button for that many frames (default 6)
#   wait:<seconds>      wait
#   shot:<name>         save a screenshot as <name>.png
#   frames              print the frame counter
#
#   tools/native/native-drive.sh wait:12 start:8 wait:6 shot:title up:4 circle wait:10 shot:new
#
# Buttons: up down left right cross circle square triangle l1 l2 l3 r1 r2 r3
# start select. Two buttons at once: join them with a comma (l1,r1:10).
# Screenshots go to ~/.cache/ff7-decomp/native/shots/.
#
# Every request has a 5 s limit. The debug server answers on a frame boundary,
# so a game that stopped drawing frames does not answer: the step prints
# "no answer" and the script goes on.
#
# A press goes into the server's input queue, which holds 64 presses, and the
# request returns at once. When the queue is full the server refuses the
# press (HTTP 400): the step waits and sends it again. Before this wait, a
# list of more than 64 presses lost the rest without a line.

set -uo pipefail

url=http://127.0.0.1:8081
shots="${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/shots"
mkdir -p "$shots"

if [ $# -eq 0 ]; then
    sed -n '2,20p' "${BASH_SOURCE[0]}" >&2
    exit 2
fi

for step in "$@"; do
    case "$step" in
    wait:*)
        sleep "${step#wait:}"
        ;;
    shot:*)
        name="${step#shot:}"
        if curl -s -m 5 -o "$shots/$name.png" "$url/screenshot"; then
            echo "shot $shots/$name.png"
        else
            echo "shot $name: no answer"
        fi
        ;;
    frames)
        curl -s -m 5 "$url/metrics" | grep -E '^psyz_frames_total' || echo "frames: no answer"
        ;;
    *)
        buttons="${step%%:*}"
        frames=6
        [ "$step" != "$buttons" ] && frames="${step#*:}"
        for _ in $(seq 600); do
            curl -sf -m 5 -o /dev/null -X POST "$url/input?port=0&buttons=$buttons&frames=$frames"
            rc=$?
            [ $rc = 22 ] || break
            sleep 0.2
        done
        [ $rc = 0 ] || echo "$step: no answer"
        ;;
    esac
done
