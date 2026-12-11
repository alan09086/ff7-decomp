#!/bin/bash
# play the opening movie natively and check it.
#
#   tools/native/native-movie.sh <label> [unit] [seconds] [movie-id]
#
# Builds the 32-bit game (the unit's slot, or main), starts NEW GAME with
# movies on (no FF7_MOVIE_SKIP) and FF7_TRACE=1, and takes a shot every 4 s
# for <seconds> (default 170: the opening movie, OPENINGE.MOV, is 1789 frames
# at 15 a second, then the field takes over). Output in
# ~/.cache/ff7-decomp/native/movie-<label>/: the shots, sheet.png (all shots),
# game.log and result.txt. It holds the native run lock for the whole run, so
# no other game answers its input or its shots.
#
# Exit codes: 0 pass; 1 build or run failed; 2 no movie stream started;
# 3 the movie shots show fewer than 10 different lit frames (with a movie id:
# fewer than 2, or for a memory movie fewer decoded frames than the table
# gives); 4 the stream did
# not stop by itself (the field would wait on the movie); 5 no field dialog
# opened after the movie.
# With a movie id (or FF7_BOOT_MOVIE), play that id on FF7_DISC instead. The
# deadline defaults to the table's frame limit at 15 fps plus 180 seconds for
# boot and the field's own movie. Shots are taken while the selected movie
# plays. Mode 2 loops are stopped after one loop; modes 2 and 3 use memory,
# not the CD stream. A selected movie does not need a dialog after it.
# FF7_MOVIE_NO_BUILD=1 reuses a 32-bit build in the selected unit's slot.
set -uo pipefail
label="${1:?usage: native-movie.sh <label> [unit] [seconds]}"
unit="${2:-}"
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
movie_id="${4:-${FF7_BOOT_MOVIE:-}}"
disc="${FF7_DISC:-1}"
movie_mode=""; movie_frames=""; movie_sector=""; movie_file=""
if [ -n "$movie_id" ]; then
    if [[ ! "$movie_id" =~ ^[0-9]+$ ]] || [[ ! "$disc" =~ ^[123]$ ]] || [ "${#movie_id}" -gt 2 ]; then
        echo "native-movie: movie id must be 0-60 and FF7_DISC must be 1-3" >&2
        exit 1
    fi
    movie_id=$((10#$movie_id))
    row="$(awk -F '\t' -v d="$disc" -v n="$movie_id" '$1 == d && $2 == n {print; exit}' "$repo/tools/native/native-movies.tsv")"
    if [ -z "$row" ]; then
        echo "native-movie: movie $movie_id is not in disc $disc's table" >&2
        exit 1
    fi
    IFS=$'\t' read -r _ _ movie_file movie_sector movie_frames movie_mode _ <<< "$row"
    if [ "$movie_frames" -eq 0 ]; then
        echo "native-movie: disc $disc movie $movie_id ($movie_file) is a placeholder" >&2
        exit 1
    fi
    after="${3:-$((180 + (movie_frames + 14) / 15))}"
    # Aim for 20 shots per movie; take no more than four seconds between them.
    interval="$(awk -v f="$movie_frames" 'BEGIN { t=f/15/20; if (t<0.25) t=0.25; if (t>4) t=4; printf "%.2f", t }')"
    # FF7_BOOT_MOVIE_FAST: the opening of NEW GAME ends at once (src/pc/drive.c)
    export FF7_BOOT_MOVIE="$movie_id" FF7_DISC="$disc" FF7_MOVIE_SKIP=0 FF7_BOOT_MOVIE_FAST="${FF7_BOOT_MOVIE_FAST:-1}"
else
    after="${3:-170}"
    interval=4
    unset FF7_MOVIE_SKIP
fi
if [[ ! "$after" =~ ^[0-9]+$ ]] || [ "$after" -eq 0 ]; then
    echo "native-movie: seconds must be a positive integer" >&2
    exit 1
fi
main=$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd) # run-native.sh, native32.sh and the disc images
cache="$HOME/.cache/ff7-decomp/native"
mkdir -p "$cache"
exec 9> "$cache/run.lock"
flock 9
export FF7_NATIVE_LOCK_HELD=1
out="$cache/movie-$label"
rm -rf "$out"
mkdir -p "$out"
cd "$main" || exit 1
if [ -n "$unit" ]; then export FF7_SLOT="$unit" FF7_TREE="$HOME/.cache/ff7-decomp/units/$unit"; fi
if [ "${FF7_MOVIE_NO_BUILD:-0}" != 1 ]; then
    timeout 1800 tools/native/native32.sh > "$out/build.log" 2>&1 || { echo "build failed" | tee "$out/result.txt"; exit 1; }
fi
# Remove the previous run's log before looking for a start line.
: > "$cache/run.log"
run_seconds=$((60 + after))
[ -z "$movie_id" ] || run_seconds=$((120 + after))
FF7_TRACE=1 FF7_NATIVE=psyz32 tools/native/run-native.sh "$run_seconds" > "$out/run.log" 2>&1 &
pid=$!
for _ in $(seq 90); do
    if [ -n "$movie_id" ] && ! kill -0 "$pid" 2>/dev/null; then
        wait "$pid"
        cp "$cache/run.log" "$out/game.log"
        echo "native-movie: run ended before input" | tee "$out/result.txt"
        exit 1
    fi
    f=$(curl -s -m 2 http://127.0.0.1:8081/metrics | sed -n 's/^psyz_frames_total //p')
    [ "${f:-0}" -ge 600 ] && break
    sleep 1
done
if [ -n "$movie_id" ] && ! kill -0 "$pid" 2>/dev/null; then
    wait "$pid"
    cp "$cache/run.log" "$out/game.log"
    echo "native-movie: run ended before input" | tee "$out/result.txt"
    exit 1
fi
if [ -n "$movie_id" ]; then
    # A short movie can start before the input script returns.
    tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive.log" 2>&1 &
    drive_pid=$!
else
    tools/native/native-drive.sh wait:2 start:8 wait:6 up:4 circle > "$out/drive.log" 2>&1
fi
t0=$(date +%s)
n=0
while [ $(($(date +%s) - t0)) -lt "$after" ] && kill -0 "$pid" 2> /dev/null; do
    if [ -z "$movie_id" ] || grep -Fq "FF7_BOOT_MOVIE: playback starts movie $movie_id on disc $disc " "$cache/run.log"; then
        if [ -n "$movie_id" ] && grep -Fq "FF7_BOOT_MOVIE: playback stops movie $movie_id on disc $disc " "$cache/run.log"; then
            break
        fi
        n=$((n + 1))
        curl -s -m 3 -o "$out/s$(printf %03d "$n").png" http://127.0.0.1:8081/screenshot
    fi
    sleep "$interval"
done
run_failed=0
if [ -n "$movie_id" ] && ! kill -0 "$pid" 2>/dev/null; then
    wait "$pid" || run_failed=1
else
    # under the run lock the only game is this one
    pkill -TERM -x ff7
    sleep 3
    pkill -KILL -x ff7 2> /dev/null
    wait "$pid"
fi
[ -z "$movie_id" ] || wait "$drive_pid" 2>/dev/null
cp "$cache/run.log" "$out/game.log"
python3 - "$out" "$movie_id" "$disc" "$movie_mode" "$movie_sector" "$run_failed" "${movie_frames:-0}" > "$out/result.txt" <<'EOF'
import glob, re, sys
from PIL import Image

out, movie_id, disc, mode, sector, run_failed, table_frames = sys.argv[1:]
log = open(out + "/game.log", errors="replace").read().splitlines()
if movie_id:
    queue = next((i for i, l in enumerate(log) if f"FF7_BOOT_MOVIE: loading movie {movie_id} on disc {disc} " in l), None)
    log = log[queue:] if queue is not None else []
start = [l for l in log if "movie stream starts" in l]
stop = [l for l in log if "movie stream stops" in l]
play_start = next((l for l in log if f"FF7_BOOT_MOVIE: playback starts movie {movie_id} on disc {disc} " in l), None)
play_stop = next((l for l in log if f"FF7_BOOT_MOVIE: playback stops movie {movie_id} on disc {disc} " in l), None)
print("\n".join(([play_start] if play_start else []) + start + stop + ([play_stop] if play_stop else [])) or "no movie stream line")
shots, lit = [], []
for p in sorted(glob.glob(out + "/s[0-9]*.png")):
    try:
        im = Image.open(p).convert("L").resize((80, 60))
    except Exception:
        continue
    shots.append(im)
    px = list(im.tobytes())
    if sum(v > 24 for v in px) > len(px) // 10:
        lit.append(px)
distinct = 0
for i, px in enumerate(lit):
    if i == 0 or sum(abs(a - b) for a, b in zip(px, lit[i - 1])) > len(px) * 4:
        distinct += 1
print(f"shots {len(shots)}, lit {len(lit)}, different lit frames {distinct}")
if shots:
    w, h = 256, 192
    sheet = Image.new("RGB", (w * 6, h * ((len(shots) + 5) // 6)))
    for i, p in enumerate(sorted(glob.glob(out + "/s[0-9]*.png"))[: len(shots)]):
        try:
            sheet.paste(Image.open(p).convert("RGB").resize((w, h)), ((i % 6) * w, (i // 6) * h))
        except Exception:
            pass
    sheet.save(out + "/sheet.png")
rc = 0
if movie_id:
    stream_start = next((l for l in start if f"sector {sector} (movie {movie_id})" in l), None)
    stopped = re.search(r"(\d+) frames, (\d+) sectors lost", stop[-1]) if stop else None
    memory = re.search(r"(\d+) memory frames", play_stop) if play_stop else None
    frames = stopped.group(1) if mode == "0" and stopped else memory.group(1) if memory else "-"
    lost = stopped.group(2) if mode == "0" and stopped else "-"
    print(f"frames {frames} sectors lost {lost}")
    if run_failed == "1":
        rc = 1
    elif not play_start or (mode == "0" and not stream_start):
        rc = 2
    elif not play_stop or (mode == "0" and not stopped):
        rc = 4
    elif mode != "0":
        # A memory movie (modes 2 and 3) draws only in the field made for it:
        # in the opening field the shots show that field's own background
        # (FSHIP2.BIN, 2026-10-28). Check the frames the drive counted.
        print("picture: not checked; a memory movie draws only in its own field")
        if frames == "-" or int(frames) < int(table_frames):
            rc = 3
    elif distinct < 2:
        rc = 3
else:
    stop_line = next((i for i, l in enumerate(log) if "movie stream stops" in l), None)
    window = stop_line is not None and any(re.search(r"TRACE frame \d+ window \d+ state -?\d+ -> [1-9]", l) for l in log[stop_line:])
    print("dialog after the movie:", "yes" if window else "no")
    if not start:
        rc = 2
    elif distinct < 10:
        rc = 3
    elif not stop:
        rc = 4
    elif not window:
        rc = 5
print("rc", rc)
EOF
cat "$out/result.txt"
echo "out: $out"
exit "$(sed -n 's/^rc //p' "$out/result.txt")"
