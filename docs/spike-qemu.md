# QEMU feasibility spike — armv7 XNU, no phone

Purpose: find out whether a 32-bit ARM XNU can be built and booted **at all** on non-Apple hardware, before spending anything on the m7. Zero phone risk: no flash, no wipe, no adb write.

This is the honest first step of a from-scratch attempt, not a port. If the spike works, there is a foundation; if it does not, the project is dead on evidence rather than opinion.

## What is verified (2026-11-30)

| Fact | Evidence |
|---|---|
| Current `xnu` main supports only `X86_64 X86_64H ARM64` | `makedefs/MakeInc.def:12` |
| **`xnu-4903.221.2` and `xnu-6153.11.26` list `ARM`** | same file, those tags: `X86_64 X86_64H ARM ARM64` |
| 32-bit ARM platform code is public | `osfmk/arm/*`, `pexpert/arm/*` (`pe_init.c`, `pe_serial.c`, `pe_bootargs.c`, …) |
| Apple carried an ARM board config | `config/MASTER.arm`, `MASTER.arm64.bcm2837` (Raspberry Pi 3) |

So the target is **`xnu-6153.11.26`, `ARCH_CONFIGS=ARM`** — the last public tree that advertises armv7 support — not current `main`.

## The spike, in three gates

**Gate 1 — does it configure and compile?**
On a POSIX host with clang:

```sh
git clone --depth 1 --branch xnu-6153.11.26 https://github.com/apple-oss-distributions/xnu.git
cd xnu
make ARCH_CONFIGS=ARM KERNEL_CONFIGS=DEVELOPMENT SDKROOT=... \
     CC=clang CXX=clang++ LD=ld 2>&1 | tee build.log
```

Expected failure points (each one is a finding, not a bug): Apple's `MakeInc.*` assume cctools/`ld64`, `-fapple-kext`, blocks support, and macOS SDK headers. A Linux or MSYS2 host needs substitutions; the community "xnu on Linux" work is the reference.

**Gate 2 — does the ARM kernel link into something loadable?**
Success = a Mach-O/ELF kernel image with an ARM entry point and the expected sections. Check with `llvm-objdump -f`.

**Gate 3 — does it run in QEMU?**
`qemu-system-arm -M virt -cpu cortex-a15 -kernel <image>` with a minimal platform stub. Nothing of Apple's platform expert will match `virt` out of the box: `pexpert/arm/pe_init.c` expects a device tree and Apple-style boot args, so a stub machine is itself work. Success here is "the kernel starts, prints something, and halts" — not a booted OS.

## Host requirement (the current blocker)

This machine has no POSIX host: no clang, no make, no WSL distribution, no admin rights (`wsl --install` needs elevation).

Attempts made here (2026-11-30):

| Route | Result |
|---|---|
| MSYS2 base (40.4 MB, extracted to `.tools/msys64`) | **unusable**: `bash: couldn't create signal pipe, Win32 error 5` — the sandbox forbids the named pipes MSYS2/Cygwin need |
| WSL2 | not installed, and installation requires Administrator |
| Zig (self-contained clang) | `ziglang.org` unreachable, no Windows binaries on GitHub |

So the spike **cannot run on this machine**, at all. It needs **WSL2 Ubuntu with `clang lld make`** or any Linux box. `tools/spike/build-xnu-arm.sh` is written and waiting for that host:

```sh
sudo apt install clang lld make python3 bison flex perl git llvm
./tools/spike/build-xnu-arm.sh /tmp/xnu-spike
```

It reports PASS/FAIL per gate with the log line that decided it.

## Result (2026-11-30, WSL2 Ubuntu, clang 21.1.8)

**Gate 1: not passed. Gate 2: not reached. No kernel object was ever compiled.**

What did work, after ~18 iterations, all of it Apple's *build plumbing* rather than kernel code:

| Stage | Outcome |
|---|---|
| Configure (`DEVELOPMENT^ARM^T8002`) | works — Apple's build system accepts `ARCH_CONFIGS=ARM` |
| `SETUP/config`, `kextsymboltool`, `setsegname`, `installfile`, `replacecontents` | all build, against ~12 shim headers |
| Entering `BUILD/obj/bsd` | fails before the first `CC`: `/bin/bash: -d: invalid option` |

The blockers, in order of how much they matter:

1. **Apple's host tools assume the macOS SDK.** `libc.h`, `mach/mach_init.h`, `mach-o/arch.h`, `libkern/OSByteOrder.h`, `copyfile.h`, `getprogname`, `setmode`/`getmode` — none ship with XNU. Twelve shims covered them; they were small, and none was a dead end.
2. **Build scripts assume bash and macOS paths**, fixed with a shebang rewrite and `SHELL=/bin/bash`.
3. **Unlocalised: a `sh -d` invocation inside the recursive build** (`bsd` stage) that dash tolerated and bash rejects. Its origin is not in `bsd/Makefile`, `MakeInc.dir/rule/top` or `Makefile.template`, and finding it needs interactive debugging on the host, not another blind round trip.

## What that means

The honest reading: **a public armv7 XNU is not buildable on Linux by shimming headers.** The SDK gap is real but survivable; the build-system gap (3) is where it stops, and it is exactly the kind of local, iterative work that wants a shell in front of you.

It is also not evidence that armv7 XNU *cannot* build — only that doing it needs someone sitting at the machine, with the ability to run `make -n`, bisect the recursion, and read the generated makefile. That is a different project from "run a script and paste the log".

## Recommendation

- Do not continue this spike over a log-and-paste loop. The remaining work is interactive.
- **macOS is the better host** and is now prepared: `tools/spike/build-xnu-macos.sh` (Xcode CLT + `make ARCH_CONFIGS=ARM`, PASS/FAIL per gate) and `.github/workflows/spike-macos.yml`, a manual `workflow_dispatch` job on `macos-14` that runs it and uploads the log as an artifact. On macOS the SDK gap disappears, so the run answers the kernel question instead of the toolchain question.
- The `m7boot` tool and everything in `docs/` stand on their own regardless.

## Rules

- No phone, no flash, no adb write in this phase.
- No Apple binaries or firmware in the repo; QEMU and XNU are both open source.
- Report each gate as passed/failed with the log line that shows it.
