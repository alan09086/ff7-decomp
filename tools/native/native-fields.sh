#!/bin/bash
# native-fields.sh <label> <first> <last> [seconds]
#
# A sweep of field maps in the 32-bit native game. It builds the game
# (tools/native/native32.sh, FF7_SLOT and FF7_TREE as for the other native
# tools; FF7_FIELDS_NO_BUILD=1 skips it), drives NEW GAME, and sets
# FF7_BOOT_MAPS (src/pc/main.c): one map change after another, from <first>
# to <last>, each <seconds> (default 8) of field time, with the player at
# (0, 0) on triangle 0. Ids 1 to 64 are the world map and are skipped, and so
# are the 20 ids with no loadable DAT (tools/native/field-unloadable.py). Circle
# goes every 3 s, so a dialog or a battle that a map's script starts goes on.
# FF7_FIELDS_NO_CIRCLE=1 presses no Circle after NEW GAME, so each map runs
# with no key held. FF7_FIELDS_ONLY=<id,id,...> runs only those ids of the
# range (the others are skipped as the unloadable ones are).
# FF7_BOOT_MAPS_SET and FF7_BOOT_MAPS_DISC (src/pc/main.c) pass through to
# the game.
#
# A run that crashes, stops drawing, or shows no new map for 3 times
# <seconds> plus 30 s ends there, and the next run starts after that map.
#
# Output in ~/.cache/ff7-decomp/native/fields-<label>/: map-<id>.png (a shot
# 4 s into each map), game-<run>.log, and summary.txt with one row per map:
# whether the field loaded it, the game state it was in at the next change,
# its FF7_OT_CHECK lines and engine errors, and how its run ended there.
#
# With FF7_BG_SHOT=<dir> (src/pc/bgshot.c) each run of each range writes in
# its own folder, <dir>/s<k>/r<run> (k is 1 without shards): bgshot writes a
# map's files at each entry to the map, so in one folder the last writer
# would win. At the end tools/native/field-shots-merge.py gathers one entry
# per map into <dir> (the run whose range covers the map) and names each
# choice in <dir>/frames.tsv.
#
# FF7_FIELDS_SHARDS=<n> splits the ids into n ranges and runs them at once;
# a machine-check line in the kernel log stops them all. Each range runs this script in its own user, network, PID and mount
# namespace (unshare), so each game has its own 127.0.0.1:8081 and its own
# `pkill -x ff7`, with XDG_CACHE_HOME at ~/.cache/ff7-decomp/shards/<label>-s<k>
# for its run cache and lock. Each range starts from NEW GAME, so it loses
# the story state that the maps before it set. A new machine-check line in
# the kernel log stops every range. The game logs, shots, ends.txt and
# stops.txt are merged here (game-<k * 1000 + run>.log), then summarised.
# Exits 0 when every map loaded with no crash, 4 when a map crashed the
# game or stopped it drawing, 3 when a map loaded nothing. One native run at a
# time: port 8081 and the run cache are shared.
set -uo pipefail
export FF7_MOVIE_SKIP="${FF7_MOVIE_SKIP:-1}"
export FF7_OT_CHECK="${FF7_OT_CHECK:-1}"
if [ -z "${FF7_NATIVE_LOCK_HELD:-}" ]; then
    mkdir -p "${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native"
    export FF7_NATIVE_LOCK_HELD=1
    exec flock "${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native/run.lock" bash "$0" "$@"
fi
label="${1:?usage: native-fields.sh <label> <first> <last> [seconds]}"
first="${2:?first map id}"; last="${3:?last map id}"; secs="${4:-8}"
repo=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)
cache="${XDG_CACHE_HOME:-$HOME/.cache}/ff7-decomp/native"; log="$cache/run.log"
out="$cache/fields-$label"; rm -rf "$out"; mkdir -p "$out"
cd "$repo" || exit 1
if [ -z "${FF7_FIELDS_NO_BUILD:-}" ]; then
    timeout 2400 tools/native/native32.sh > "$out/build.log" 2>&1 || { echo "native-fields: build failed" >&2; tail -5 "$out/build.log" >&2; exit 1; }
fi

# The maps with no loadable DAT (tools/native/field-unloadable.py) are skipped:
# the game cannot run them on the PS1 either. FF7_FIELDS_SKIP=0 runs them too.
skip=""
[ "${FF7_FIELDS_SKIP:-1}" != 0 ] && skip=$(python3 tools/native/field-unloadable.py)
if [ -n "${FF7_FIELDS_ONLY:-}" ]; then
    only=$(python3 - "$first" "$last" "$FF7_FIELDS_ONLY" <<'PY'
import sys
first, last, only = int(sys.argv[1]), int(sys.argv[2]), {int(i) for i in sys.argv[3].split(',') if i}
print(','.join(str(i) for i in range(first, last + 1) if i not in only))
PY
)
    skip="${skip:+$skip,}$only"
fi
export FF7_BOOT_MAPS_SKIP="$skip"
next="$first"; run=0
shards="${FF7_FIELDS_SHARDS:-1}"
# The capture's root, and this range's folder in it (a shard's is set by
# the script that started it).
bg_root=""
if [ -n "${FF7_BG_SHOT:-}" ] && [ -z "${FF7_FIELDS_SHARD_CHILD:-}" ]; then
    bg_root="$FF7_BG_SHOT"
    mkdir -p "$bg_root"
    rm -rf "$bg_root"/s[0-9]*
    if [ "$shards" -le 1 ]; then
        echo "shard 1: maps $first to $last" > "$bg_root/shards.txt"
        export FF7_BG_SHOT="$bg_root/s1"
    else
        : > "$bg_root/shards.txt"
    fi
fi
bg_range="${FF7_BG_SHOT:-}"
if [ "$shards" -gt 1 ]; then
    mce='machine check|mce: \[hardware error\]'
    mc0=$(journalctl -k -b --no-pager 2> /dev/null | grep -ciE "$mce")
    pids=(); k=0
    while read -r a b; do
        k=$((k + 1))
        d="$HOME/.cache/ff7-decomp/shards/$label-s$k"; rm -rf "$d"; mkdir -p "$d"
        bg=()
        [ -n "$bg_root" ] && bg=(FF7_BG_SHOT="$bg_root/s$k" FF7_FIELDS_SHARD_CHILD=1)
        [ -n "$bg_root" ] && echo "shard $k: maps $a to $b" >> "$bg_root/shards.txt"
        env -u FF7_NATIVE_LOCK_HELD XDG_CACHE_HOME="$d" FF7_FIELDS_NO_BUILD=1 FF7_FIELDS_SHARDS=1 "${bg[@]}" \
            setsid unshare -rnpm --fork --mount-proc bash -c 'ip link set lo up && exec bash "$0" "$@"' \
            "$repo/tools/native/native-fields.sh" "$label-s$k" "$a" "$b" "$secs" > "$out/shard-$k.log" 2>&1 &
        pids+=($!)
        echo "shard $k: maps $a to $b" >> "$out/shards.txt"
    done < <(python3 - "$first" "$last" "$shards" <<'PY'
import sys
first, last, n = map(int, sys.argv[1:])
ids = [i for i in range(first, last + 1) if not 1 <= i <= 64]
size = -(-len(ids) // n)
for k in range(0, len(ids), size):
    print(ids[k], ids[min(k + size, len(ids)) - 1])
PY
)
    while :; do
        alive=0
        for p in "${pids[@]}"; do kill -0 "$p" 2> /dev/null && alive=1; done
        [ "$alive" = 0 ] && break
        if [ "$(journalctl -k -b --no-pager 2> /dev/null | grep -ciE "$mce")" -gt "$mc0" ]; then
            echo "a machine-check line: every shard stopped" | tee -a "$out/ends.txt" >&2
            for p in "${pids[@]}"; do kill -TERM -- "-$p" 2> /dev/null; done
            break
        fi
        sleep 20
    done
    wait
    for i in $(seq "$k"); do
        s="$HOME/.cache/ff7-decomp/shards/$label-s$i/ff7-decomp/native/fields-$label-s$i"
        sed "s/^run /shard $i run /" "$s/ends.txt" >> "$out/ends.txt" 2> /dev/null
        cat "$s/stops.txt" >> "$out/stops.txt" 2> /dev/null
        cp "$s"/map-*.png "$out/" 2> /dev/null
        for g in "$s"/game-*.log; do
            [ -e "$g" ] || continue
            r="${g##*/game-}"; r="${r%.log}"
            cp "$g" "$out/game-$((i * 1000 + r)).log"
        done
    done
    next=$((last + 1))
fi
while [ "$next" -le "$last" ]; do
    run=$((run + 1))
    limit=$((120 + (last - next + 1) * (secs + 6)))
    if [ -n "$bg_range" ]; then
        export FF7_BG_SHOT="$bg_range/r$run"
        mkdir -p "$FF7_BG_SHOT"
    fi
    FF7_TRACE=${FF7_TRACE:-1} FF7_PARTY_HP=1 FF7_HOLD_TIMER=1 FF7_BOOT_MAPS="$next-$last:$secs" FF7_NATIVE=psyz32 \
        tools/native/run-native.sh "$limit" > "$out/run-$run.log" 2>&1 &
    pid=$!
    for _ in $(seq 90); do
        f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
        [ "${f:-0}" -ge 600 ] && break
        sleep 1
    done
    tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive-$run.log" 2>&1
    cur=""; seen=0; quiet=0; lastf=""; stalled=0; end="time out"; shot_at=0
    while kill -0 "$pid" 2> /dev/null; do
        sleep 1
        m=$(grep -aoE "FF7_BOOT_MAPS: (map [0-9]+|done)" "$log" | tail -1)
        if [ "$m" = "FF7_BOOT_MAPS: done" ]; then
            sleep 2; end="done"; break
        fi
        id="${m##* }"
        if [ -n "$m" ] && [ "$id" != "$cur" ]; then
            cur="$id"; quiet=0; shot_at=4
            echo "$cur run $run" >> "$out/order.txt"
        fi
        quiet=$((quiet + 1))
        if [ "$shot_at" -gt 0 ]; then
            shot_at=$((shot_at - 1))
            [ "$shot_at" -eq 0 ] && curl -s -m 2 -o "$out/map-$cur.png" http://127.0.0.1:8081/screenshot
        fi
        seen=$((seen + 1))
        if [ $((seen % 3)) -eq 0 ]; then
            [ -z "${FF7_FIELDS_NO_CIRCLE:-}" ] && tools/native/native-drive.sh circle >> "$out/drive-$run.log" 2>&1
            f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
            if [ -n "$f" ] && [ "$f" = "$lastf" ]; then stalled=$((stalled + 1)); else stalled=0; fi
            lastf="$f"
            [ "$stalled" -ge 4 ] && { end="STOPPED DRAWING"; break; }
        fi
        [ "$quiet" -gt $((secs * 3 + 30)) ] && { end="STUCK"; break; }
    done
    kill -0 "$pid" 2> /dev/null || end="exited"
    pkill -TERM -x ff7; sleep 3; pkill -KILL -x ff7 2> /dev/null; wait "$pid"
    cp "$log" "$out/game-$run.log"
    if grep -qE "^exit: (13[4-9]|1[45][0-9])$" "$out/run-$run.log"; then
        end="CRASHED ($(grep -oE "^exit: [0-9]+" "$out/run-$run.log"))"
    fi
    echo "run $run: from map $next, ${cur:-no map} last, $end" >> "$out/ends.txt"
    [ "$end" = "done" ] && break
    if [ -z "$cur" ]; then
        # no change reached the field: skip one map so the sweep moves on
        cur="$next"
    fi
    echo "$cur $end" >> "$out/stops.txt"
    next=$((cur + 1))
    [ "$next" -ge 1 ] && [ "$next" -le 64 ] && next=65
done

if [ -n "$bg_range" ]; then
    cp "$out/ends.txt" "$bg_range/ends.txt" 2> /dev/null
fi
if [ -n "$bg_root" ]; then
    python3 "$repo/tools/native/field-shots-merge.py" "$bg_root" | tee -a "$out/ends.txt"
    cp "$bg_root/shards.txt" "$out/shards-bg.txt" 2> /dev/null
fi

python3 - "$out" "$first" "$last" "$skip" <<'EOF'
import glob, re, sys
out, first, last = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
skipped = {int(x) for x in sys.argv[4].split(",") if x}
stops = {}
try:
    for line in open(out + "/stops.txt"):
        k, v = line.split(" ", 1)
        stops[int(k)] = v.strip()
except OSError:
    pass
rows = {}
for path in sorted(glob.glob(out + "/game-*.log"), key=lambda p: int(re.search(r"game-(\d+)", p).group(1))):
    cur = None
    state = None
    for line in open(path, errors="replace"):
        m = re.search(r"FF7_BOOT_MAPS: map (\d+)", line)
        if m:
            cur = int(m.group(1))
            rows[cur] = {"loaded": False, "state": None, "ot": 0, "err": set(), "other": []}
            continue
        m = re.search(r"TRACE frame \d+ state (\d+) -> (\d+)", line)
        if m:
            state = int(m.group(2))
        if cur is None:
            continue
        r = rows[cur]
        m = re.search(r"TRACE frame \d+ map (-?\d+) -> (\d+)", line)
        if m:
            if int(m.group(2)) == cur:
                r["loaded"] = True
            elif r["loaded"]:
                r["other"].append(int(m.group(2)))
        r["state"] = state
        if "FF7_OT_CHECK:" in line:
            r["ot"] += 1
        m = re.search(r"engine error code (\d+)", line)
        if m:
            r["err"].add(m.group(1))
names = {1: "field", 2: "battle", 3: "world", 5: "menu"}
bad = 0
with open(out + "/summary.txt", "w") as f:
    f.write("| Map | Loaded | State at the end | Script map changes | OT check | Errors | Stop |\n")
    f.write("|---:|---|---|---|---:|---|---|\n")
    for mid in range(first, last + 1):
        if 1 <= mid <= 64:
            continue
        if mid in skipped:
            f.write("| %d | skipped: no loadable DAT | | | | | |\n" % mid)
            continue
        r = rows.get(mid)
        stop = stops.get(mid, "")
        if r is None:
            f.write("| %d | not reached | | | | | %s |\n" % (mid, stop))
            bad = max(bad, 3)
            continue
        if not r["loaded"]:
            bad = max(bad, 3)
        if stop and stop not in ("STUCK",):
            bad = max(bad, 4)
        f.write("| %d | %s | %s | %s | %d | %s | %s |\n" % (
            mid, "yes" if r["loaded"] else "NO", names.get(r["state"], r["state"]),
            " ".join(map(str, r["other"][:4])), r["ot"], " ".join(sorted(r["err"])), stop))
print(open(out + "/summary.txt").read())
print("out: " + out)
sys.exit(bad)
EOF
