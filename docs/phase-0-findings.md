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

**Only remaining route to the base:** a human opens the thread in a browser and pulls the attached repo/patches. I cannot do that from here.

## 4. What Phase 0 concludes

- The ISA, GPU and RAM objections to iOS 6 on m7 are answered by the hardware and by two existing 32-bit ports.
- No base is recoverable by automated means from this machine; the S III mini thread must be read by hand.
- No build is possible on this machine; a Linux toolchain is a prerequisite for Phase 1 and everything after.
- Neither blocker is a reason to claim the port works. Nothing is proven on hardware.

## 5. Next actions (in order)

1. **Human**: open the two XDA threads, save any repo links / patch attachments / build instructions into `docs/`.
2. **Host**: install WSL2 Ubuntu + `clang lld llvm make` (or point the project at a Linux box), then verify `osfmk/arm` builds.
3. **Then** Phase 1: `boot` partition backup, minimal ARMv7 payload on the panel.
