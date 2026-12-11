#!/bin/bash
# Differential test of the hand-written functions (docs/native/difftest.md).
#
#   tools/native/difftest/run.sh [-n trials] [-s seed] [-t trial] [-v] [name ...]
#   tools/native/difftest/run.sh -T     the interpreter's own checks
#   tools/native/difftest/run.sh -M     the mutants: wrong bodies that must FAIL
#   FF7_SLOT=<unit> FF7_TREE=<clone> tools/native/difftest/run.sh ...
#
# Builds the harness as a 32-bit x86 program in the ff7-build:m32 image and
# runs it there, through dk.sh. The original bytes come from build/us/ in the
# slot's build volume, so a matching build (`tools/native/dk.sh "ninja"`) must
# have run in that slot. With no name it runs every case; a name is a case
# (`func_8001C3CC:overlap`) or a function (all of its cases).
#
# FF7_DK names the dk.sh to use (default: the one next to this script). A
# unit clone holds no submodules, so from a clone run the main tree's dk.sh:
#   FF7_DK=tools/native/dk.sh
# DIFFTEST_BODY_CFLAGS adds flags to the C bodies (default none: the native
# build compiles them at -O0). `-O2` shows whether a body relies on
# undefined behaviour. DIFFTEST_FIX_DPQCOLOR=1 links the PS1 form of
# DpqColor ahead of PSY-Z's (fix_dpqcolor.c).
set -euo pipefail

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

if [ "${1:-}" != --inside ]; then
    repo="$(cd "$here/../../.." && pwd)"
    dk="${FF7_DK:-$repo/tools/native/dk.sh}"
    docker image inspect ff7-build:m32 >/dev/null 2>&1 || {
        echo "run.sh: no ff7-build:m32 image; run tools/native/build-image-m32.sh" >&2
        exit 1
    }
    args=""
    for a in "$@"; do
        args+=" $(printf '%q' "$a")"
    done
    FF7_IMAGE=ff7-build:m32 exec "$dk" \
        "DIFFTEST_BODY_CFLAGS=$(printf '%q' "${DIFFTEST_BODY_CFLAGS:-}") DIFFTEST_FIX_DPQCOLOR=$(printf '%q' "${DIFFTEST_FIX_DPQCOLOR:-}") tools/native/difftest/run.sh --inside$args"
fi
shift

# ---- inside the container, in /ff7 ----
src=tools/native/difftest
out=build/difftest
mkdir -p "$out"

if [ ! -f build/us/main.exe ]; then
    echo "run.sh: build/us/main.exe is missing; run a matching build in this slot first" >&2
    exit 1
fi
if [ ! -f tools/psyz/psyz/include/psyz/gte.h ]; then
    echo "run.sh: tools/psyz is empty; from a unit clone set FF7_DK to the main tree's dk.sh" >&2
    exit 1
fi

# The flags of the native build (CMakeLists.txt, ff7_configure) for the bodies.
# -fno-pie throughout: the data symbols below are absolute addresses, and
# 32-bit PIE code reaches extern data relative to the GOT.
body_flags=(
    -m32 -fno-pie -ffunction-sections -fdata-sections -fcommon
    -Wno-implicit-function-declaration -Wno-int-conversion -Wno-return-mismatch
    -Wno-incompatible-pointer-types -Wno-builtin-declaration-mismatch
    -DSKIP_ASM=1 -DNON_MATCHINGS -DFF7_STR -DPLATFORM_PSYZ -D__psyz
    -Iinclude -Isrc/pc -Itools/psyz/psyz/include
    -w # the native build shows these warnings; here they hide the result
)
# shellcheck disable=SC2206
body_flags+=(${DIFFTEST_BODY_CFLAGS:-})
# Keep call relocations for the object redirect, including at -O2. Disable
# IPA side-effect inference too, so an empty same-file callee is still called.
body_flags+=(-fno-inline -fno-ipa-cp -fno-ipa-sra -fno-ipa-pure-const -fno-ipa-modref -fsemantic-interposition)

gcc -O2 tools/str.c -o "$out/str"

objs=()
# Whole files: the native compiler builds them as they are; the link keeps
# only the functions under test (--gc-sections).
for f in src/battle/battle2.c src/main/1C0EC.c src/world/world.c src/world/world2.c src/field/field_model.c \
    src/mini/chocobo/chocobo_model.c src/mini/highway/highway_model_gte.c src/pc/gte_native.c \
    src/main/14C70.c src/field/field_kawai_char_model.c; do
    b="$(basename "$f" .c)"
    "$out/str" <"$f" >"$out/body_$b.c"
    gcc "${body_flags[@]}" "-I$(dirname "$f")" -c "$out/body_$b.c" -o "$out/body_$b.o"
    python3 "$src/redirect.py" "$f" "$out/body_$b.o"
    objs+=("$out/body_$b.o")
done
# Extracted bodies: files with MIPS inline assembly elsewhere.
python3 "$src/extract.py" src/mini/submar/submar.c func_800A3534 func_800A35F4 func_800A9914 func_800A99D4 func_800A9FD0 func_800A8124 func_800A832C func_800A36F4 | "$out/str" >"$out/body_submar.c"
gcc "${body_flags[@]}" -Isrc/mini/submar -c "$out/body_submar.c" -o "$out/body_submar.o"
# Keep the earlier arctangent and normalizer cases calling their real bodies.
python3 "$src/redirect.py" src/mini/submar/submar.c "$out/body_submar.o" func_800A3534 func_800A35F4 func_800A9914 func_800A99D4
objs+=("$out/body_submar.o")
# Only the orientation callers use the recorded arctangent and normalizer.
python3 "$src/extract.py" src/mini/submar/submar.c func_800A32C8 func_800A96C8 | "$out/str" >"$out/body_submar_orientation.c"
gcc "${body_flags[@]}" -Isrc/mini/submar -c "$out/body_submar_orientation.c" -o "$out/body_submar_orientation.o"
python3 "$src/redirect.py" src/mini/submar/submar.c "$out/body_submar_orientation.o"
objs+=("$out/body_submar_orientation.o")

# These overlays share function names with other overlays: extract only the
# selected guarded body and its declarations, then expose native layout sizes.
for spec in \
    "condor src/mini/condor/condor.c func_800A46E4" \
    "condor_frame src/mini/condor/condor.c func_800B9668" \
    "condor_input src/mini/condor/condor.c func_800A9B20" \
    "hmoon src/magic/hmoon.c func_801B05E8" \
    "satan src/magic/satan.c func_801B4B98" \
    "nanntoka src/magic/nanntoka.c func_801B0240" \
    "lgirl src/magic/lgirl.c func_801B0270" \
    "phoenix src/magic/phoenix.c func_801B41C0" \
    "tifa src/magic/tifa.c func_801B7574" \
    "deadsef src/magic/deadsef.c func_801B0060" \
    "reward src/main/1F6B4.c func_80021F58"; do
    read -r b f function <<<"$spec"
    python3 "$src/extract.py" "$f" "$function" | "$out/str" >"$out/body_$b.c"
    if [ -f "$src/layout_$b.inc" ]; then
        cat "$src/layout_$b.inc" >>"$out/body_$b.c"
    fi
    gcc "${body_flags[@]}" "-I$(dirname "$f")" -c "$out/body_$b.c" -o "$out/body_$b.o"
    python3 "$src/redirect.py" "$f" "$out/body_$b.o" "$function"
    objs+=("$out/body_$b.o")
done

# Magic menu: only the selected caller, with its exact source declarations.
python3 "$src/extract.py" src/menu/mgicmenu.c func_801D0490 | "$out/str" >"$out/body_mgicmenu.c"
cat "$src/layout_mgicmenu.inc" >>"$out/body_mgicmenu.c"
gcc "${body_flags[@]}" -Isrc/menu -c "$out/body_mgicmenu.c" -o "$out/body_mgicmenu.o"
python3 "$src/redirect.py" src/menu/mgicmenu.c "$out/body_mgicmenu.o"
objs+=("$out/body_mgicmenu.o")

# Synthetic caller and its deliberately incorrect same-file callee.
gcc "${body_flags[@]}" -c "$src/call_fixture.c" -o "$out/call_fixture.o"
python3 "$src/redirect.py" "$src/call_fixture.c" "$out/call_fixture.o"
objs+=("$out/call_fixture.o")

# The PSY-Z GTE, as the native build compiles it (no -O).
gcc -m32 -fno-pie -ffunction-sections -D__psyz -Itools/psyz/psyz/include -Itools/psyz/psyz/src \
    -c tools/psyz/psyz/src/psyz/libgte.c -o "$out/libgte.o"

# DIFFTEST_FIX_DPQCOLOR=1: a correct DpqColor ahead of PSY-Z's (fix_dpqcolor.c).
fix=()
if [ "${DIFFTEST_FIX_DPQCOLOR:-}" = 1 ]; then
    objcopy --weaken-symbol=DpqColor "$out/libgte.o"
    gcc -m32 -fno-pie -ffunction-sections -D__psyz -Itools/psyz/psyz/include \
        -c "$src/fix_dpqcolor.c" -o "$out/fix_dpqcolor.o"
    fix=("$out/fix_dpqcolor.o")
    echo "DpqColor: the PS1 library form (fix_dpqcolor.c), not PSY-Z's"
fi

# The harness. Only gte_glue.c sees the PSY-Z headers: PSY-Z ships its own
# libc headers, and the harness needs the host's (sigsetjmp, mmap).
hflags=(-m32 -fno-pie -O2 -g -Wall -Wextra -Wno-unused-parameter -Wno-missing-field-initializers)
for f in harness cases r3000 selftest calls; do
    gcc "${hflags[@]}" -c "$src/$f.c" -o "$out/$f.o"
done
gcc "${hflags[@]}" -D__psyz -Itools/psyz/psyz/include -c "$src/gte_glue.c" -o "$out/gte_glue.o"

python3 "$src/redirect.py" generate >"$out/call_recorders.c"
gcc "${hflags[@]}" -I"$src" -ffunction-sections -c "$out/call_recorders.c" -o "$out/call_recorders.o"

# Data the bodies read sits at its PS1 address, where the loaded overlays
# have the original bytes: one --defsym per undefined symbol, from
# config/symbols.*.txt or from a D_<address> name.
link=(gcc -m32 -no-pie -Wl,--gc-sections -o "$out/difftest" "$out/harness.o" "$out/cases.o" "$out/r3000.o"
    "$out/selftest.o" "$out/calls.o" "$out/call_recorders.o" "$out/gte_glue.o" "${objs[@]}" "${fix[@]}" "$out/libgte.o" -lm
    # These globals are defined by whole files or extracted preludes; bind them explicitly.
    -Wl,--defsym=D_80062E24=0x80062E24 -Wl,--defsym=D_80062E28=0x80062E28 -Wl,--defsym=D_80062E2C=0x80062E2C
    -Wl,--defsym=g_FieldPrimitiveBufferIndex=0x800DF114 \
    -Wl,--defsym=g_MenuRenderBufferIndex=0x80062F58 \
    -Wl,--defsym=g_RewardMenuState=0x80062DD8 \
    -Wl,--defsym=D_80062DDA=0x80062DDA \
    -Wl,--defsym=D_80062EA8=0x80062EA8 \
    -Wl,--defsym=D_80062EAC=0x80062EAC \
    -Wl,--defsym=D_80062EB4=0x80062EB4 \
    -Wl,--defsym=D_80062EBC=0x80062EBC \
    -Wl,--defsym=D_80062EC0=0x80062EC0 \
    -Wl,--defsym=D_80062EC4=0x80062EC4 \
    -Wl,--defsym=D_80062EC8=0x80062EC8 \
    -Wl,--defsym=D_80062FEC=0x80062FEC \
    -Wl,--defsym=D_80062FF4=0x80062FF4 \
    -Wl,--defsym=D_80063018=0x80063018)
undef="$("${link[@]}" -Wl,--warn-unresolved-symbols 2>&1 |
    sed -n "s/.*undefined reference to \`\([A-Za-z0-9_]*\)'.*/\1/p" | sort -u || true)"
defsyms=()
for s in $undef; do
    if [ "$s" = D_8015730C ]; then
        defsyms+=("-Wl,--defsym=$s=0x800D0000")
        continue
    fi
    if [ "$s" = D_8011CBBC ]; then
        defsyms+=("-Wl,--defsym=$s=0x80190000")
        continue
    fi
    if [ "$s" = D_8010BB94 ]; then
        defsyms+=("-Wl,--defsym=$s=0x801C0000")
        continue
    fi
    addr="$(grep -h "^$s = 0x" config/symbols.main.us.txt config/symbols.*.txt 2>/dev/null |
        head -1 | sed -n 's/^[^=]*= *\(0x[0-9A-Fa-f]*\).*/\1/p' || true)"
    if [ -z "$addr" ] && [[ "$s" =~ ^(D_|func_)(8[0-9A-Fa-f]{7})$ ]]; then
        addr="0x${BASH_REMATCH[2]}" # splat names unnamed data/functions by address
    fi
    if [ -z "$addr" ]; then
        echo "run.sh: $s is undefined and not in config/symbols.*.txt" >&2
        exit 1
    fi
    defsyms+=("-Wl,--defsym=$s=$addr")
done
"${link[@]}" "${defsyms[@]}"
if [ ${#defsyms[@]} -gt 0 ]; then
    echo "data at PS1 addresses: ${defsyms[*]//-Wl,--defsym=/}"
fi

exec "$out/difftest" -b build/us "$@"
