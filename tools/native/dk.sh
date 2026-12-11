#!/bin/bash
# Runs a command in the build container, with generated output in Docker volumes.
#
#   tools/native/dk.sh "<command>"
#   FF7_SLOT=battle tools/native/dk.sh "<command>"     a second, separate container
#   FF7_SLOT=x FF7_TREE=<other checkout> tools/native/dk.sh "<command>"
#                                                     another checkout of the repository
#
# Same idea as tools/docker-build.sh, with two changes:
#
#   1. expected/ is a Docker volume too. The builder ends every matching build
#      with `rm -rf expected/build && cp -r build expected/`. On the NFS tree
#      that costs about 45 s per build (measured 2026-10-12). On a volume it
#      costs about 0.1 s. The volume covers expected/, not expected/build: the
#      builder must be able to remove expected/build, and a mount point cannot
#      be removed (`unlinkat expected/build: device or resource busy`). The
#      tracked symlink expected/report/build is hidden inside the container; it
#      points into upstream's home directory and nothing here reads it.
#   2. The container name and the build volumes carry a slot name, so two builds
#      can run at once without sharing objects. The default slot is "main" and
#      reuses the ff7_build volume that tools/docker-build.sh fills.
#
# The fast loop while matching one function is `ninja`, not `make build`:
#
#   tools/native/dk.sh "ninja"        compiles what changed, links, checks SHA-1
#
# A no-change `ninja` takes about 50 ms. `make build` is for a full gate.
#
# FF7_IMAGE names another image tag. The 32-bit native build uses ff7-build:m32.
#
# A kept container: `tools/native/dk.sh --keep-start` (with the slot and tree
# variables) starts one container for the slot that only sleeps, and
# `--keep-stop` removes it. While it runs, every call for that slot and tree
# runs in it through `docker exec`. On the development machine a new container costs 6 to
# 28 s, because Docker's root is on the HDD (measured 2026-10-18 with four
# relay units running); an exec costs about 0.04 s. flock keeps one command at
# a time per slot, as the container name did.
#
# FF7_TREE names the tree to mount at /ff7. The default is this repo. A unit
# clone holds only tracked files, so the parts git does not carry are mounted
# read-only from this repo: the extracted disc and the four tool submodules.
# A unit never edits those.

set -euo pipefail

if [ "${1:-}" = --keep-stop ]; then  # before the tree check: the tree can be gone already
    docker rm -f "ff7k-${FF7_SLOT:-main}" >/dev/null 2>&1 || true
    exit 0
fi

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
slot="${FF7_SLOT:-main}"
tree="${FF7_TREE:-$repo}"
image="${FF7_IMAGE:-ff7-build:latest}"
tree="$(cd "$tree" && pwd)"
# A tree that is a link to another clone (a reused relay slot, see the orch
# scripts) builds in that clone's volumes, so ninja keeps its objects.
if [ -L "$tree" ]; then
    slot="$(basename "$(readlink -f "$tree")")"
fi

if [ "$slot" = main ]; then
    build_vol=ff7_build
    expected_vol=ff7_expected
else
    build_vol="ff7_build_$slot"
    expected_vol="ff7_expected_$slot"
fi

# Docker's root cannot create mount points inside an NFS tree. Make them here.
mkdir -p "$tree/.venv" "$tree/build" "$tree/expected"

extra=()
if [ "$tree" != "$repo" ]; then
    if [ "$slot" = main ]; then
        echo "dk.sh: a unit tree needs its own FF7_SLOT, not the default slot" >&2
        exit 2
    fi
    mkdir -p "$tree/disks"
    extra+=(-v "$repo/disks":/ff7/disks:ro)
    for sub in maspsx m2c asm-differ psyz; do
        mkdir -p "$tree/tools/$sub"
        extra+=(-v "$repo/tools/$sub":"/ff7/tools/$sub":ro)
    done
fi

# A new named volume is owned by root. Hand it to the build user once.
for vol in "$build_vol" "$expected_vol"; do
    if ! docker volume inspect "$vol" >/dev/null 2>&1; then
        docker volume create "$vol" >/dev/null
        docker run --rm --platform=linux/amd64 --user 0 --entrypoint /bin/chown \
            -v "$vol":/v ff7-build:latest ubuntu:ubuntu /v
    fi
done

kept="ff7k-$slot"
if [ "${1:-}" = --keep-start ]; then
    docker rm -f "$kept" >/dev/null 2>&1 || true
    exec docker run -d --rm --platform=linux/amd64 \
        --name "$kept" --label "ff7.tree=$tree" \
        -v "$tree":/ff7 \
        -v ff7_venv:/ff7/.venv \
        -v "$build_vol":/ff7/build \
        -v "$expected_vol":/ff7/expected \
        -v go_cache:/gocache \
        "${extra[@]}" \
        --entrypoint /bin/sleep "$image" infinity
fi
if [ -n "$(docker ps -q --filter "name=^$kept\$" --filter "label=ff7.tree=$tree")" ]; then
    exec docker exec "$kept" flock /ff7/build/.dk.lock bash -lc "cd /ff7 && $*"
fi

# The container name refuses a second command for the slot. Wait for the first
# instead of failing: on 2026-10-29 a world probe's build made twelve builds of
# a sweep in the same slot stop with "Conflict. The container name ... is
# already in use". The docker client keeps fd 8, so the lock lasts the run.
mkdir -p "$HOME/.cache/ff7-decomp"
exec 8> "$HOME/.cache/ff7-decomp/dk-$slot.lock"
flock 8
exec docker run --rm --platform=linux/amd64 \
    --name "ff7-$slot" \
    -v "$tree":/ff7 \
    -v ff7_venv:/ff7/.venv \
    -v "$build_vol":/ff7/build \
    -v "$expected_vol":/ff7/expected \
    -v go_cache:/gocache \
    "${extra[@]}" \
    "$image" -lc "cd /ff7 && $*"
