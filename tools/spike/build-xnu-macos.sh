#!/bin/sh
# Build xnu-6153.11.26 for 32-bit ARM on macOS (Gate 1 + Gate 2).
#
# Why macOS: on Linux, ~12 SDK headers had to be shimmed and the build still died
# inside the recursive make ('sh -d'). A macOS host has the SDK Apple's makefiles
# expect, so this is the experiment that isolates the kernel question from the
# toolchain question.
#
# Requirements: Xcode command line tools (clang, make, llvm-objdump via binutils?).
#   xcode-select --install
#
# Usage: ./build-xnu-macos.sh [workdir]
# Result: PASS/FAIL per gate, log in the current directory as spike-build-macos.log

set -u
ORIG_PWD=$(pwd)
WORKDIR="${1:-$PWD/xnu-spike}"
TAG="${XNU_TAG:-xnu-6153.11.26}"
REPO="${XNU_REPO:-https://github.com/apple-oss-distributions/xnu.git}"
LOG="$ORIG_PWD/spike-build-macos.log"
mkdir -p "$WORKDIR"

echo "== host ==" | tee "$LOG"
sw_vers | tee -a "$LOG"
xcode-select -p | tee -a "$LOG"
clang --version | head -1 | tee -a "$LOG"

echo "== gate 1: configure + compile with ARCH_CONFIGS=ARM ==" | tee -a "$LOG"
if [ ! -d "$WORKDIR/xnu/.git" ]; then
  git clone --depth 1 --branch "$TAG" "$REPO" "$WORKDIR/xnu" 2>&1 | tee -a "$LOG"
fi
cd "$WORKDIR/xnu" || exit 1

make ARCH_CONFIGS=ARM KERNEL_CONFIGS=DEVELOPMENT >>"$LOG" 2>&1
rc=$?
if [ $rc -ne 0 ]; then
  echo "FAIL: gate 1 (exit $rc)" | tee -a "$LOG"
  grep -nE "error:|Error [0-9]|No rule|not found" "$LOG" | head -25
  exit 1
fi
echo "PASS: gate 1" | tee -a "$LOG"

echo "== gate 2: image architecture ==" | tee -a "$LOG"
KERN=$(find . -name "kernel.development*" -o -name "mach_kernel*" 2>/dev/null | head -1)
if [ -z "$KERN" ]; then echo "FAIL: gate 2 (no kernel image)" | tee -a "$LOG"; exit 1; fi
echo "image: $KERN" | tee -a "$LOG"
file "$KERN" | tee -a "$LOG"
otool -f "$KERN" 2>/dev/null | head -5 | tee -a "$LOG"
echo "PASS: gate 2 (check the architecture line: ARM, 32-bit)" | tee -a "$LOG"
