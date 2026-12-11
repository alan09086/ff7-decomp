#!/bin/bash
# Play each movie of one disc. The field drive selects FF7_DISC again after
# NEW GAME switches to disc 1. The three-byte GDUMMY rows are placeholders.
#
#   tools/native/native-movies.sh <label> [disc]
#
# Use FF7_SLOT for a unit, or run this from its unit clone. Results go to
# ~/.cache/ff7-decomp/native/movies-<label>/summary.txt; each individual run
# also has a movie-<label>-d<disc>-<id>/ directory. The first run builds the
# 32-bit game and the other runs reuse it. The run lock is taken separately
# for each movie. Exit 0 only when every playable entry passed.
set -uo pipefail

label="${1:?usage: native-movies.sh <label> [disc]}"
disc="${2:-${FF7_DISC:-1}}"
if [[ ! "$disc" =~ ^[123]$ ]] || [[ ! "$label" =~ ^[A-Za-z0-9._-]+$ ]]; then
    echo "native-movies: disc must be 1-3 and label must contain only letters, numbers, ., _ or -" >&2
    exit 1
fi
repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
unit="${FF7_SLOT:-}"
if [ -z "$unit" ] && [[ "$repo" == "$HOME/.cache/ff7-decomp/units/"* ]]; then
    unit="${repo##*/}"
fi
cache="$HOME/.cache/ff7-decomp/native"
out="$cache/movies-$label"
mkdir -p "$out"
summary="$out/summary.txt"
printf 'Disc %s\n\n| ID | File | Exit | Frames | Sectors lost |\n|---:|---|---:|---:|---:|\n' "$disc" > "$summary"
result=0
built="${FF7_MOVIE_NO_BUILD:-0}"
while IFS=$'\t' read -r row_disc movie_id file _ frames _ _; do
    [ "$row_disc" = "$disc" ] || continue
    if [ "$frames" -eq 0 ]; then
        printf '| %s | %s | skipped (placeholder) | - | - |\n' "$movie_id" "$file" >> "$summary"
        continue
    fi
    run_label="$label-d$disc-$movie_id"
    echo "disc $disc movie $movie_id: $file"
    FF7_DISC="$disc" FF7_MOVIE_NO_BUILD="$built" \
        "$repo/tools/native/native-movie.sh" "$run_label" "$unit" "" "$movie_id" > "$out/$movie_id.log" 2>&1
    rc=$?
    run_result="$cache/movie-$run_label/result.txt"
    actual_frames=-
    lost=-
    if [ -f "$run_result" ]; then
        read -r actual_frames lost < <(awk '/^frames / {print $2, $5; found=1} END {if (!found) print "- -"}' "$run_result")
    fi
    printf '| %s | %s | %s | %s | %s |\n' "$movie_id" "$file" "$rc" "$actual_frames" "$lost" >> "$summary"
    if [ "$rc" -eq 1 ] && [ -f "$run_result" ] && grep -qx 'build failed' "$run_result"; then
        echo "native-movies: build failed; the remaining movies were not run" >&2
        result=1
        break
    fi
    built=1
    [ "$rc" -eq 0 ] || result=1
done < "$repo/tools/native/native-movies.tsv"
cat "$summary"
echo "out: $out"
exit "$result"
