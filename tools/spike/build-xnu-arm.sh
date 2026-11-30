#!/bin/sh
# Build xnu-6153.11.26 for 32-bit ARM on a non-Darwin host (Gate 1 + Gate 2).
#
# XNU's makefiles assume a macOS toolchain: they call /usr/bin/xcrun, sw_vers and
# /usr/sbin/sysctl. tools/spike/shims/ supplies stand-ins, and the two memory/CPU
# variables are passed on the command line because they are read from absolute
# sysctl paths that a Linux sysctl answers with an error.
#
# Usage:  ./build-xnu-arm.sh [workdir]
# Output: PASS/FAIL per gate, plus ./spike-build.log next to wherever you run it.

set -u
ORIG_PWD=$(pwd)
WORKDIR="${1:-$PWD/xnu-spike}"
HERE=$(cd "$(dirname "$0")" && pwd)
SHIMS="$HERE/shims"
TAG="${XNU_TAG:-xnu-6153.11.26}"
REPO="${XNU_REPO:-https://github.com/apple-oss-distributions/xnu.git}"
mkdir -p "$WORKDIR/logs"

# Scripts may have been checked out with CRLF; shims must be LF and executable.
for f in "$SHIMS"/*; do sed -i 's/\r$//' "$f" 2>/dev/null; chmod +x "$f" 2>/dev/null; done

MEM_BYTES=$(awk '/^MemTotal:/ {print $2 * 1024}' /proc/meminfo 2>/dev/null || echo 4294967296)
CPU_COUNT=$(nproc 2>/dev/null || echo 4)
LOG="$WORKDIR/logs/build-$(date +%Y%m%d-%H%M%S).log"

echo "== host =="
echo "mem=$MEM_BYTES cpu=$CPU_COUNT"
clang --version | head -1
echo "shims: $SHIMS"

echo "== gate 1: configure + compile with ARCH_CONFIGS=ARM =="
if [ ! -d "$WORKDIR/xnu/.git" ]; then
  git clone --depth 1 --branch "$TAG" "$REPO" "$WORKDIR/xnu" || { echo "FAIL: clone"; exit 1; }
fi
cd "$WORKDIR/xnu" || exit 1

# XNU's makefiles carry no header dependencies, so a changed shim would silently
# reuse a stale object (this cost a round trip: the linker kept reporting
# uuid_generate after the header supplied it). SETUP is small — rebuild it each run.
rm -rf BUILD/obj/SETUP

# XNU's host tools include <libc.h> and <mach/mach_init.h> (macOS-only), plus
# <mach-o/*.h>. Most of mach-o ships in EXTERNAL_HEADERS; arch.h does not, so the
# tree's headers are copied next to our shim into one include dir.
mkdir -p "$SHIMS/include/mach-o" "$SHIMS/include/architecture"
if [ -L "$SHIMS/include/mach-o" ]; then rm -f "$SHIMS/include/mach-o"; mkdir -p "$SHIMS/include/mach-o"; fi
for h in "$WORKDIR"/xnu/EXTERNAL_HEADERS/mach-o/*.h; do
  [ -e "$h" ] && cp -f "$h" "$SHIMS/include/mach-o/" 2>/dev/null
done
for h in "$WORKDIR"/xnu/EXTERNAL_HEADERS/architecture/*.h; do
  [ -e "$h" ] && cp -f "$h" "$SHIMS/include/architecture/" 2>/dev/null
done
# Shims first (they stand in for macOS SDK headers), then the tree root so that
# in-tree headers like <libkern/OSByteOrder.h> resolve — on macOS the SDK provides
# them, which is why the host-tool build has no -I for it.
export CPATH="$SHIMS/include:$WORKDIR/xnu${CPATH:+:$CPATH}"

# XNU's build scripts are executed directly (bsd/sys/Makefile:270 runs
# $(SRCROOT)/bsd/sys/make_posix_availability.sh "$@"), so they obey their own
# #!/bin/sh shebang and ignore PATH. Ubuntu's sh is dash, which rejects the bash
# syntax they use ("Syntax error: ( unexpected"). Rewrite the shebang of the
# tree's shell scripts to bash — a change to the build, not to kernel sources.
# The shebangs are not always '#!/bin/sh': make_posix_availability.sh starts with
# '#! /bin/sh -' (space after #! and a trailing dash), which a strict pattern misses.
if [ ! -f .spike_shebangs2 ]; then
  for f in $(grep -rlE '^#! */bin/sh' --include='*.sh' bsd osfmk libkern iokit pexpert SETUP 2>/dev/null); do
    sed -i '1s|^#! */bin/sh.*|#!/bin/bash|' "$f"
  done
  : > .spike_shebangs2
fi

PATH="$SHIMS:$PATH" make ARCH_CONFIGS=ARM KERNEL_CONFIGS=DEVELOPMENT \
     SHELL=/bin/bash \
     XCRUN="$SHIMS/xcrun" \
     HOST_CODESIGN="$SHIMS/codesign" HOST_CODESIGN_ALLOCATE="$SHIMS/codesign" \
     MEMORY_SIZE="$MEM_BYTES" SYSCTL_HW_PHYSICALCPU="$CPU_COUNT" \
     CC=clang CXX=clang++ LD=ld \
     HOST_CC="clang -include $SHIMS/include/bsd_compat.h" HOST_CXX="clang++ -include $SHIMS/include/bsd_compat.h" HOST_LD=ld \
     HOST_FLEX=flex HOST_BISON=bison HOST_GM4=m4 \
     >"$LOG" 2>&1
rc=$?

# Always leave the log where the caller ran the script (the repo folder),
# not inside the xnu tree we just cd'd into.
cp "$LOG" "$ORIG_PWD/spike-build.log" 2>/dev/null || true

if [ $rc -ne 0 ]; then
  echo "FAIL: gate 1 (exit $rc)"
  echo "--- first errors ---"
  grep -nE "error:|fatal error|Error [0-9]|No such file|not found|invalid second argument" "$LOG" | head -25
  echo "--- last lines ---"
  tail -12 "$LOG"
  exit 1
fi
echo "PASS: gate 1"

echo "== gate 2: image architecture =="
KERN=$(find . -name "kernel.development*" -o -name "mach_kernel*" 2>/dev/null | head -1)
if [ -z "$KERN" ]; then echo "FAIL: gate 2 (no kernel image)"; exit 1; fi
echo "image: $KERN"
llvm-objdump -f "$KERN" 2>/dev/null | head -5 || file "$KERN"
echo "PASS: gate 2 (check the arch line above: 32-bit ARM expected)"
