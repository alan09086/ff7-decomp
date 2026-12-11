#!/bin/bash
# build ff7-build:m32, the build image plus a 32-bit x86 compiler.
#
#   tools/native/build-image-m32.sh
#
# It is for the 32-bit native build (tools/native/native32.sh). The game's data
# files hold 32-bit pointers, so a 64-bit native build cannot read them as
# they are. The image is ff7-build:latest with three more packages. The
# matching build keeps using ff7-build:latest; this tag changes nothing there.

set -euo pipefail

docker image inspect ff7-build:latest >/dev/null 2>&1 || {
    echo "build-image-m32.sh: build ff7-build:latest first (tools/native/build-image.sh)" >&2
    exit 1
}

ctx="$(mktemp -d)"
trap 'rm -rf "$ctx"' EXIT
cat > "$ctx/Dockerfile" <<'DOCKER'
FROM ff7-build:latest
USER root
RUN apt-get update \
    && apt-get install -y --no-install-recommends gcc-multilib g++-multilib lib32z1-dev \
    && rm -rf /var/lib/apt/lists/*
USER ubuntu
DOCKER
docker build --platform=linux/amd64 --tag ff7-build:m32 "$ctx"
