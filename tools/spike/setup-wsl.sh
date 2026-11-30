#!/bin/sh
# One-shot setup for the armv7 XNU spike inside WSL2 Ubuntu.
# Usage (from the repo root, inside Ubuntu):
#   sh tools/spike/setup-wsl.sh [workdir]
#
# Installs the toolchain, then runs the architecture gate.
# Disk: xnu clone ~1.5 GB, build tree ~4-6 GB. Check `df -h` first.

set -eu
WORKDIR="${1:-$HOME/xnu-spike}"

echo "== disk =="
df -h "$HOME" | tail -1

echo "== packages =="
sudo apt-get update -qq
sudo apt-get install -y -qq clang lld llvm make python3 bison flex m4 perl git file ca-certificates uuid-dev

echo "== versions =="
clang --version | head -1
make --version | head -1
llvm-objdump --version | head -1

echo "== gate 1+2 =="
sh "$(dirname "$0")/build-xnu-arm.sh" "$WORKDIR"
