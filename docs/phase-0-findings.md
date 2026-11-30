# Phase 0 findings — base recovery and build host

Date: 2026-11-30. Bounded by design: this phase exists to price the project before any code or phone action.

## 1. Apple's armv7 XNU: present

`osfmk/arm` exists in current `apple-oss-distributions/xnu` (`main`) with the 32-bit ARM platform code intact:

- `arm_init.c` (26 KB), `machine_routines_apple.c`, `machine_routines_common.c` (49 KB), `model_dep.c` (51 KB)
- `pmap/`, `trap.c`, `caches.c`, `cpuid.c`, `rtclock.c`, `commpage/`, `cpu_common.c`
- listing: `https://api.github.com/repos/apple-oss-distributions/xnu/contents/osfmk/arm?ref=main`

This is the armv7k (watchOS) path, so 32-bit ARM is not dead code — but it is Apple's platform, not Qualcomm's. Everything below `osfmk/arm` that touches msm8960 hardware is ours to write.

**Not verified:** that the *public* build system produces an armv7 kernel. Checking that needs a compiler, which this machine does not have (below).

## 2. Build host: this machine cannot build anything

| Tool | State |
|---|---|
| `node` (bundled 24.21.0), `git` 2.52, `curl.exe`, `tar` | present |
| `clang`, `gcc`, `make`, `cmake` | **missing** |
| `rustc`, `cargo` | **missing** |
| `qemu-system-arm` | **missing** |
| WSL | `wsl.exe` present, **no distributions installed** |
| `gh` | **missing** (so no tracker login, no repo push) |

Outbound HTTPS is also blocked for native tooling: `curl` fails with schannel `SEC_E_NO_CREDENTIALS` and .NET HTTP aborts. Only Node's TLS stack and the harness fetch tool reach the network. That means "just download LLVM and build" is not a one-liner here.

**Resolved the same day — partly.** `ziglang.org` is unreachable from here (reset after 70 s) and Zig publishes no Windows binaries on GitHub, so the portable-compiler route went to **xPack GNU Arm Embedded GCC 15.2.1** from GitHub (335 MB, resumable download):

```
.tools/arm/xpack-arm-none-eabi-gcc-15.2.1-1.1/bin/arm-none-eabi-gcc.exe
```

Probe (`-mcpu=cortex-a9 -marm -mfloat-abi=soft -O2 -ffreestanding -nostdlib -c`):

- `file format elf32-littlearm`, **`e_machine = 40` (EM_ARM)**, `e_flags = 0x05000000` (EABI5), ARM (A32) encodings, `movt`/`mul` as expected.
- So **ARMv7 payloads for Phase 1 can be built on this machine today**.

What this does *not* solve: an XNU build needs a Unix host with clang/LLVM and a full userland (no `make`, no shell, no libc here). **Phase 2 still requires WSL2 Ubuntu or a Linux box.** Phase 1 does not.

## 3. Base recovery: not found, attempts listed

| Attempt | Result |
|---|---|
| `https://xdaforums.com/t/dev-port-ios-for-samsung-galaxy-s-iii-mini-gt-i8190.4807375/` | **403** (bunny.net bot block) |
| `https://xdaforums.com/t/closed-port-ios-6-1-3-for-samsung-galaxy-s-iii-mini-gt-i8190.4806413/` | indexed, not fetchable |
| `https://r.jina.ai/<xda thread>` | **451** unavailable for legal reasons |
| `https://web.archive.org/web/2026/<xda thread>` | **404** (not archived) |
| GitHub repo search: `ios+hd2`, `i8190+ios`, `u8500+ios`, `novathor+ios`, `ios6+xnu+port`, `htc+leo+ios` | no matching repo |
| GitHub code search: `I8190 IOS` | **401**, needs auth |
| GitHub users `J0SH1X` (HD2 iOS 7 author) and `BunnHack` | 100 / 60 repos listed, none an iOS port (`qemu-hd2` is a QEMU target) |
| Reddit `search.json` (3 queries) | HTML challenge, no JSON |
| Tracker: `catalog`, `status-get`, `references --chip APQ8064T`, `--gpu "Adreno 320"`, `porting --codename m7` | empty — no HTC device, no 32-bit device at all |

What the XDA thread *says* (from search-index snippets only, not from the page): native iOS 6.1.3, no emulator, and a working list covering display regulator voltages, touchscreen, SD card, charger, battery limits and thermal cutoffs — i.e. the port author wrote the board power and display bring-up. That is the shape of the work this project would repeat for msm8960.

**Only remaining route was a human opening the thread. Done — and it closes the question.**

## 3a. The thread, read (saved page, 2026-11-30)

The closed thread `[CLOSED][PORT] iOS 6.1.3 for Samsung Galaxy S III Mini (GT-I8190)` was saved by the maintainer and parsed. Everything below is what the author wrote:

| Question | His answer |
|---|---|
| Released? | **No.** *"It's a hobby project… it is not released."* The thread was closed by a moderator *"as placeholder i.e. a thread in the development section without a download link"*, with the instruction: *"reopen… when ready to provide a download link AND a link to your kernel source."* The X account link was removed by the moderator. |
| Boot chain | *"SBL -> U-Boot -> shim -> XNU kernel -> launchd -> SpringBoard"*, booting **from the SD card**, dual-boot with Android and TWRP |
| Kernel | XNU built for **armv7**, Darwin 17, *"newer than the one iOS 6 shipped with, so there's a compatibility layer"* plus stand-ins for keystore, code signing and sandbox |
| Userland | iOS 6.1.3 (10B329) **from the iPhone 4S** |
| Drivers | *"Every piece of hardware needs a driver (IOKit kext) written from scratch: display controller, touchscreen, buttons, SD card, DMA, power management chip, fuel gauge, charger."* |
| Why unreleased | Power/charging safety: *"One wrong value means a dead display, a dead touch controller or a damaged battery… a fire risk"* |
| Works | lock screen, Setup Assistant, home screen, Settings/Notes/Calculator, display (640×960 scaled to 480×800), touch, buttons, SD with DMA, battery %, Apple logo |
| Broken | GPU (CPU-rendered), audio, Wi-Fi/BT, modem, GPS, camera, sensors, USB, sleep, internal storage |
| **Other phones** | *"**If it's not a U8500 Samsung, no.** This port depends on years of mainline Linux work on this specific SoC. **A phone with a different SoC would mean starting over.**"* |

## 3b. What that means for m7

The base does not exist to port from: there is no repository, no download, no kernel source, and the author's own position is that a different SoC means starting over. The S III mini work is a **blueprint**, not a base — and m7 is a different SoC (msm8960 vs U8500) with no mainline Linux support to stand on.

So Phase 0 concludes: **no base**. What remains is a from-scratch armv7 XNU bring-up for msm8960 — the work the author describes as depending on years of SoC-specific mainline work, on a platform that has none.

## 4. What Phase 0 concludes

- The ISA, GPU and RAM objections to iOS 6 on m7 are answered by the hardware and by a working 32-bit precedent.
- **The precedent is unreleased and unrecoverable**: closed placeholder thread, no download, no source, and its author says a different SoC means starting over.
- No build is possible on this machine for XNU (no Unix host); ARM payloads are buildable (see section 2).
- **Stop condition from `plan.md` is met.** The port is a from-scratch armv7 bring-up on a SoC with no mainline support, not a port.

## 5. Next actions (only if the project continues anyway)

1. Decide explicitly: from-scratch msm8960 bring-up (months to years, no base) or stop. The documents stand either way.
2. If continuing: a Linux host with clang, then `osfmk/arm` building for armv7, before any driver work.
3. Phase 1's boot tooling (`tools/m7boot`) is usable regardless.
