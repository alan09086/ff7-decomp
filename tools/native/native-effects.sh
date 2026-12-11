#!/bin/bash
# native-effects.sh <label> <action>[,...] [scene]
#
# Runs battle effects in the 32-bit native game that the walker never
# reaches. It builds the game (tools/native/native32.sh, FF7_SLOT and FF7_TREE
# as for the other native tools), boots battle <scene> (default 323, the
# reactor MPs) and sets FF7_BOOT_ACTIONS (src/pc/drive.c, which has the form
# of an action): one action at a time, the next one 10 s after the last one
# started (FF7_BOOT_ACTION_SECONDS). Command 2 is Magic, 3 Summon, 13 Enemy
# Skill, 20 Limit, 32 Enemy attack. FF7_BOOT_PARTY and FF7_LIMIT_LEVEL set the
# party and its limit level for the battle. FF7_OT_CHECK is 1 unless the
# caller sets it (src/pc/otcheck.c).
#
# A battle can end before its list does: Death reflected by an enemy's
# Reflect is a game over, a kill spell a victory. Each run therefore takes
# at most FF7_EFFECTS_CHUNK actions (default 12) in a fresh battle, and the
# actions a run did not reach start the next one.
#
# Output in ~/.cache/ff7-decomp/native/effects-<label>/: one shot every 2 s
# (r<run>-s<n>.png), game-<run>.log, sheet-<n>.png contact sheets, and
# summary.txt with each action, the effect ids that started, the MAGIC files
# it ran natively or skipped, its FF7_OT_CHECK lines and engine errors, and
# how each run ended. Exits 2 when a battle never started, 3 when the game
# stopped drawing and 4 when a run crashed (the next run goes on after the
# action that crashed it). One native run at a time: port 8081 and the run
# cache are shared.
set -uo pipefail
# The opening movie takes 2 minutes natively (2026-10-28): the field script's movie lock skips it
# unless the caller sets FF7_MOVIE_SKIP=0 (src/pc/movie_native.c).
export FF7_MOVIE_SKIP="${FF7_MOVIE_SKIP:-1}"
export FF7_OT_CHECK="${FF7_OT_CHECK:-1}"
# One native game at a time (port 8081 and the run cache are shared): the
# script runs under the lock unless its caller holds it already.
if [ -z "${FF7_NATIVE_LOCK_HELD:-}" ]; then
    mkdir -p "$HOME/.cache/ff7-decomp/native"
    export FF7_NATIVE_LOCK_HELD=1
    exec flock "$HOME/.cache/ff7-decomp/native/run.lock" bash "$0" "$@"
fi
label="$1"; actions="$2"; scene="${3:-323}"
chunk="${FF7_EFFECTS_CHUNK:-12}"
# the main tree's tools, as native-trace.sh: a unit clone has no tools/psyz,
# and FF7_TREE picks the tree that is built
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cache="$HOME/.cache/ff7-decomp/native"; log="$cache/run.log"
out="$cache/effects-$label"; rm -rf "$out"; mkdir -p "$out"
cd "$repo" || exit 1
# FF7_EFFECTS_NO_BUILD=1: the caller built the game already (outside the lock)
if [ -z "${FF7_EFFECTS_NO_BUILD:-}" ]; then
    timeout 2400 tools/native/native32.sh > "$out/build.log" 2>&1 || { echo "native-effects: build failed" >&2; tail -5 "$out/build.log" >&2; exit 1; }
fi

IFS=, read -ra left <<< "$actions"
run=0; rc=0
while [ "${#left[@]}" -gt 0 ]; do
    run=$((run + 1))
    take=("${left[@]:0:$chunk}")
    list=$(IFS=,; echo "${take[*]}")
    # an action waits for the one before it to start: a summon takes up to a minute
    secs=$((90 + ${#take[@]} * (${FF7_BOOT_ACTION_SECONDS:-10} + 20) + 60))
    FF7_TRACE=1 FF7_PARTY_HP=1 FF7_BOOT_BATTLE="$scene" FF7_BOOT_ACTIONS="$list" FF7_NATIVE=psyz32 \
        tools/native/run-native.sh "$secs" > "$out/run-$run.log" 2>&1 &
    pid=$!
    for _ in $(seq 90); do
        f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
        [ "${f:-0}" -ge 600 ] && break
        sleep 1
    done
    tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive-$run.log" 2>&1
    for _ in $(seq 120); do grep -qE "frame [0-9]+ state 1 -> 2" "$log" && break; sleep 1; done
    if ! grep -qE "frame [0-9]+ state 1 -> 2" "$log"; then
        echo "run $run: NO BATTLE, the boot battle did not start" >> "$out/ends.txt"
        pkill -TERM -x ff7; sleep 3; pkill -KILL -x ff7 2>/dev/null; wait "$pid"
        cp "$log" "$out/game-$run.log"; rc=2; break
    fi
    n=0; last=""; stalled=0; done_at=""; end="time out"
    while kill -0 "$pid" 2>/dev/null; do
        n=$((n + 1))
        curl -s -m 2 -o "$out/r$(printf %02d "$run")-s$(printf %03d "$n").png" http://127.0.0.1:8081/screenshot
        f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
        if [ -n "$f" ] && [ "$f" = "$last" ]; then stalled=$((stalled + 1)); else stalled=0; fi
        last="$f"
        [ "$stalled" -ge 5 ] && { end="STOPPED DRAWING"; break; }
        if grep -qE "frame [0-9]+ state 2 -> " "$log"; then
            end=$(grep -q "game over" "$log" && echo "game over" || echo "battle ended")
            break
        fi
        grep -q "FF7_BOOT_ACTIONS: list done" "$log" && [ -z "$done_at" ] && done_at=$n
        [ -n "$done_at" ] && [ $((n - done_at)) -ge 2 ] && { end="list done"; break; }
        sleep 2
    done
    pkill -TERM -x ff7; sleep 3; pkill -KILL -x ff7 2>/dev/null; wait "$pid"
    cp "$log" "$out/game-$run.log"
    if grep -qE "^exit: (13[4-9]|1[45][0-9])$" "$out/run-$run.log"; then
        end="CRASHED ($(grep -oE "^exit: [0-9]+" "$out/run-$run.log"))"; rc=4
    fi
    ran=$(grep -c "FF7_BOOT_ACTIONS: command" "$out/game-$run.log")
    echo "run $run: ${#take[@]} actions, $ran queued, $end" >> "$out/ends.txt"
    [ "$end" = "STOPPED DRAWING" ] && { rc=3; break; }
    # a run that queued nothing would repeat itself: drop its first action
    [ "$ran" -eq 0 ] && ran=1
    left=("${left[@]:$ran}")
done

python3 - "$out" <<'EOF'
import glob, re, sys
out = sys.argv[1]
rows = []
for path in sorted(glob.glob(out + "/game-*.log"), key=lambda p: int(re.search(r"game-(\d+)", p).group(1))):
    cur = None
    pending = None
    for line in open(path, errors="replace"):
        m = re.search(r"FF7_BOOT_ACTIONS: command (\d+) (?:attack (-?\d+) \((0x[0-9A-F]+)\) effect (-?\d+)\.(-?\d+) actor (\d+)|attack (-?\d+) skipped|slot (\d+) skipped)", line)
        if m:
            if m.group(3):
                act = "%s:%s" % (m.group(1), m.group(3))
                if m.group(5) != "-1":
                    act += "=%s%s" % ("" if m.group(4) == "-1" else m.group(4) + ".", m.group(5))
                act += "@" + m.group(6)
                pending = {"action": act, "actor": m.group(6), "native": [], "skipped": [], "starts": [], "ot": 0,
                           "err": []}
                rows.append(pending)
            else:
                rows.append({"action": "%s:%s skipped" % (m.group(1), m.group(7) or "s" + m.group(8)), "native": [],
                             "skipped": [], "starts": [], "ot": 0, "err": []})
            continue
        # an action's lines run from its start to the next action's start
        m = re.search(r"FF7_BOOT_ACTIONS: actor (\d+) starts command (\d+) effect (\d+)", line)
        if m and pending and m.group(1) == pending["actor"]:
            cur, pending = pending, None
        if m and cur and m.group(1) == cur["actor"] and "%s.%s" % (m.group(2), m.group(3)) not in cur["starts"]:
            cur["starts"].append("%s.%s" % (m.group(2), m.group(3)))
        if not cur:
            continue
        m = re.search(r"\]: (\S+) at (0x[0-9A-F]+), native", line)
        if m:
            cur["native"].append(m.group(1))
        m = re.search(r"PS1 effect code at (0x[0-9A-F]+) \(([^)]*)\), skipped|no native function at (0x[0-9A-F]+) \(([^)]*)\)", line)
        if m:
            cur["skipped"].append(m.group(2) or m.group(4))
        if "FF7_OT_CHECK:" in line:
            cur["ot"] += 1
        m = re.search(r"engine error code (\d+)", line)
        if m and m.group(1) not in cur["err"]:
            cur["err"].append(m.group(1))
with open(out + "/summary.txt", "w") as f:
    for r in rows:
        f.write("%-18s starts %-14s native %-28s skipped %-12s ot %d%s\n" % (
            r["action"], ",".join(r["starts"][:3]) or "-", ",".join(sorted(set(r["native"]))) or "-",
            ",".join(sorted(set(r["skipped"]))) or "-", r["ot"],
            " error " + ",".join(r["err"]) if r["err"] else ""))
    f.write(open(out + "/ends.txt").read())
try:
    from PIL import Image
    shots = sorted(glob.glob(out + "/r*-s*.png"))
    for k in range(0, len(shots), 20):
        ims = [Image.open(p).convert("RGB").resize((320, 240)) for p in shots[k:k + 20]]
        sheet = Image.new("RGB", (320 * 5, 240 * ((len(ims) + 4) // 5)))
        for i, im in enumerate(ims):
            sheet.paste(im, ((i % 5) * 320, (i // 5) * 240))
        sheet.save("%s/sheet-%02d.png" % (out, k // 20))
except Exception as e:
    print("native-effects: no contact sheets:", e)
EOF
cat "$out/summary.txt"
exit "$rc"
