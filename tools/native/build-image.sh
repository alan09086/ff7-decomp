#!/bin/bash
# build the ff7-build image on a host without `docker buildx`.
#
# Two problems with a plain `docker build .` in the repo:
#   1. The build context would include disks/ (about 2 GB).
#   2. The legacy builder creates WORKDIR /ff7 as root, so the Dockerfile's
#      `chown ubuntu:ubuntu /ff7` (run after `USER ubuntu`) fails with EPERM.
#
#   3. The Dockerfile is behind upstream CI (.github/workflows/build.yaml). CI
#      runs on ubuntu-latest, which ships zlib headers, and it installs
#      libsdl2-dev and libxtst-dev. Without zlib1g-dev, `make lint` fails in
#      clang-tidy ('zlib.h' file not found, src/pc/unzip.c). cmake and the SDL
#      dependencies are for `make psyz`.
#
# This script copies the Dockerfile and requirements.txt into a temp context,
# adds the missing packages, and gives /ff7 to `ubuntu` before the USER switch.
# The tracked Dockerfile is not edited, so upstream merges stay clean.

set -euo pipefail

repo="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
ctx="$(mktemp -d)"
trap 'rm -rf "$ctx"' EXIT

extra_pkgs="zlib1g-dev libsdl2-dev libxtst-dev cmake pkg-config"

cp "$repo/requirements.txt" "$ctx/"
sed "s|^USER ubuntu\$|RUN apt-get update \&\& apt-get install -y $extra_pkgs \&\& apt-get clean \&\& rm -rf /var/lib/apt/lists/*\nRUN mkdir -p /ff7 \&\& chown ubuntu:ubuntu /ff7\nUSER ubuntu|" \
    "$repo/Dockerfile" > "$ctx/Dockerfile"

# Fail loudly if upstream reshapes the Dockerfile and the patch stops applying.
if [ "$(grep -c '^RUN mkdir -p /ff7 && chown ubuntu:ubuntu /ff7$' "$ctx/Dockerfile")" != 1 ]; then
    echo "build-image.sh: the USER ubuntu anchor was not found exactly once" >&2
    exit 1
fi

docker build --platform=linux/amd64 --tag ff7-build:latest "$ctx"
