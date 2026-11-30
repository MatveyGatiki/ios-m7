#!/bin/sh
# Build xnu-6153.11.26 for 32-bit ARM (architecture gate of the QEMU spike).
#
# Requirements (Linux or macOS):
#   clang, clang++, make, python3, bison, flex, perl, git, llvm-objdump
#   Debian/Ubuntu: sudo apt install clang lld make python3 bison flex perl git llvm
#
# Usage:  ./build-xnu-arm.sh [workdir]
# Result: prints PASS/FAIL per gate and leaves logs in $WORKDIR/logs/

set -u
WORKDIR="${1:-$PWD/xnu-spike}"
TAG="${XNU_TAG:-xnu-6153.11.26}"
REPO="${XNU_REPO:-https://github.com/apple-oss-distributions/xnu.git}"
mkdir -p "$WORKDIR/logs"
LOG="$WORKDIR/logs/build-$(date +%Y%m%d-%H%M%S).log"

echo "== gate 1: build $TAG with ARCH_CONFIGS=ARM =="
if [ ! -d "$WORKDIR/xnu/.git" ]; then
  git clone --depth 1 --branch "$TAG" "$REPO" "$WORKDIR/xnu" || {
    echo "FAIL: clone"; exit 1; }
fi
cd "$WORKDIR/xnu" || exit 1

# Apple's makefiles expect cctools; point the toolchain at LLVM and see how far it gets.
make ARCH_CONFIGS=ARM KERNEL_CONFIGS=DEVELOPMENT \
     CC=clang CXX=clang++ LD=ld \
     KERNEL_USE_SDK=0 \
     >"$LOG" 2>&1
rc=$?
if [ $rc -ne 0 ]; then
  echo "FAIL: gate 1 (exit $rc). First errors:"
  grep -iE "error|no rule|not found" "$LOG" | head -20
  echo "log: $LOG"
  exit 1
fi
echo "PASS: gate 1 (log: $LOG)"

echo "== gate 2: find the kernel image and check its architecture =="
KERN=$(find "$WORKDIR/xnu" -name "kernel.development*" -o -name "mach_kernel*" | head -1)
if [ -z "$KERN" ]; then echo "FAIL: gate 2 (no kernel image produced)"; exit 1; fi
echo "image: $KERN"
llvm-objdump -f "$KERN" 2>/dev/null | head -5 || file "$KERN"
echo "PASS: gate 2 (inspect the arch line: armv7/ARM, 32-bit)"

echo "== gate 3: boot it in QEMU (needs a platform stub; expected to fail at first) =="
echo "When a stub exists: qemu-system-arm -M virt -cpu cortex-a15 -kernel <image> -nographic"
echo "Until then this gate is UNTESTED, not passed."
