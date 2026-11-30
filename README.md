# ios-m7 — iOS 6.1.3 on the HTC One (M7)

Native XNU running Apple's iOS 6.1.3 userland on the **HTC One (2013, `m7`, APQ8064T, Adreno 320)**, with no Android underneath.

**Status: Phase 0 closed — no base exists.** The one public 32-bit iOS 6 port (Galaxy S III mini) is unreleased: its thread was closed as a placeholder with no download and no kernel source, and its author says a different SoC means starting over. Nothing here runs on a phone. See [docs/phase-0-findings.md](docs/phase-0-findings.md).

## Why this is not absurd

| M7 | iOS 6.1.3 |
|---|---|
| ARMv7-A, 4× Krait 300 @ 1.7 GHz | armv7 (iPhone 4S), 32-bit |
| Adreno 320, GLES 3.0 | OpenGL ES 2.0 UI — no Metal, no HEVC |
| 2 GB RAM | shipped on 512 MB |
| 1920×1080 panel | UI tops out at 1136×640 — needs scaling |

Precedent (32-bit, non-Apple hardware, native):

- **iOS 6.1.3 on the Samsung Galaxy S III mini (GT-I8190, NovaThor U8500)** — "Apple's XNU kernel + real iOS userland… no emulator" — [XDA thread](https://xdaforums.com/t/dev-port-ios-for-samsung-galaxy-s-iii-mini-gt-i8190.4807375/).
- **iOS 7.1.2 on the HTC HD2** (2009, ARMv7, Adreno 200) — [report](https://www.igao7.com/news/202610/OqEVpCkBDTGNrCaw.html), [author's QEMU HD2 target](https://github.com/J0SH1X/qemu-hd2).

Apple's public XNU still carries full 32-bit ARM platform code (`osfmk/arm`: `arm_init.c`, `model_dep.c`, `pmap/`, `trap.c`), kept alive for armv7k watchOS.

## Why it is hard

1. **No base repository recovered.** The S III mini thread is the only record and XDA blocks automated fetchers — see [docs/phase-0-findings.md](docs/phase-0-findings.md). Without it this is a from-scratch bring-up, not a port.
2. **No `fastboot boot` on m7** (hboot 1.54–1.61 refuses it). Every test is `fastboot flash boot` + reboot; recovery is flashing the stock boot image back.
3. **msm8960 drivers from scratch**: MDP4/DSI panel, Synaptics S32028 touch, eMMC 4.5, BCM4335 Wi-Fi, WCD9310 audio, PM8921 charger.
4. **1080p panel** against an OS whose UI never exceeded 1136×640 — render at 640×1136 and scale, or patch UIScreen.

## What is claimed here

Only what a build, log, photo or pushed document shows. There is no "it boots" claim, no tracker status, and no area marked working. `unknown` stays `unknown` until proven on the phone.

## Layout

```
docs/            findings and decisions
.claude/skills/  the iosonand-tracker skill (tracker integration)
```

## Rules for this repo

- **New code in Rust.** Boot tools, loaders, host and flashing tools, services, driver logic behind a thin C/C++ shim.
- **C or C++ only where Rust cannot go**: XNU itself, IOKit's C++ interfaces, patches to existing C/C++ code, vendor ABIs.
- **No Python on the device or in shipped tooling**; small dev scripts only.
- Reuse before writing: [`tools/op10tool`](https://github.com/akshaynexus/iOSPlus10) (MIT) and [`tools/oneios-tool`](https://github.com/akshaynexus/OneiOS) (MIT); keep licences and credit.
- No vendor files, no Apple binaries, no personal data, no keys in the repo.

## Licence

Original code MIT (see `LICENSE`). Files derived from Apple's XNU stay under the Apple Public Source License 2.0, as their headers say.
