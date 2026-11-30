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

## What "success" and "failure" mean

- **Success at Gate 1+2**: the armv7 build path is real, and Phase 2 (m7 platform glue) becomes a question of effort.
- **Success at Gate 3**: an armv7 XNU runs on emulated non-Apple hardware — the single most load-bearing unknown of the whole project.
- **Failure**: no public 32-bit ARM XNU builds or boots. Then the only known instance is the unreleased S III mini work, and m7 is out of reach.

## Rules

- No phone, no flash, no adb write in this phase.
- No Apple binaries or firmware in the repo; QEMU and XNU are both open source.
- Report each gate as passed/failed with the log line that shows it.
