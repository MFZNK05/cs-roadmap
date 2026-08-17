#!/usr/bin/env bash
# Download and unpack an Alpine mini rootfs into ./rootfs
set -euo pipefail

VERSION=3.20.3
BRANCH=v3.20
URL="https://dl-cdn.alpinelinux.org/alpine/${BRANCH}/releases/x86_64/alpine-minirootfs-${VERSION}-x86_64.tar.gz"

cd "$(dirname "$0")/.."
if [ -d rootfs ] && [ -x rootfs/bin/sh ]; then
    echo "rootfs already present"
    exit 0
fi
mkdir -p rootfs
echo "fetching $URL"
curl -fL "$URL" | tar -xz -C rootfs
echo "rootfs ready: $(du -sh rootfs | cut -f1)"
