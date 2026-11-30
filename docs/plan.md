# Plan

Target: **iOS 6.1.3**, armv7, iPhone 4S-class userland, native XNU on HTC One (M7) / APQ8064T.
Current phase: **0 — base recovery** (see [phase-0-findings.md](phase-0-findings.md)).

## Phase 0 — base and host (in progress)

- Recover the S III mini (GT-I8190) port sources; the XDA thread is the only record and needs a human browser. Without it this becomes a from-scratch bring-up.
- Get a working cross-compiler (`arm-none-eabi-gcc` in `.tools/`, host toolchain for XNU later).
- Check the public `osfmk/arm` tree builds.

Stop condition: if no base is recoverable and the armv7 XNU does not build, the project is a multi-month research effort with no starting point and should be re-scoped before any phone work.

> **STOP CONDITION MET (2026-11-30).** The S III mini port is unreleased: its thread was closed as a placeholder with no download and no kernel source, and its author states that a different SoC means starting over. There is no base. Continuing means a from-scratch msm8960 armv7 bring-up. See [phase-0-findings.md](phase-0-findings.md) §3a–3b.

## Phase 1 — prove the boot path on hardware

- Back up the current `boot` partition (`adb shell dd if=/dev/block/... of=/sdcard/boot.img`) and keep the stock/LineageOS image.
- Build a minimal ARMv7 payload that prints one line on the panel (msm8960 MDP4 + DSI) and flash it as `boot.img`.
- Success = text on the 4.7" screen, photographed. Failure = `fastboot flash boot boot-stock.img`.
- No `fastboot boot` exists on hboot 1.54–1.61; every test is a flash and a reboot. Unlocking is already done.

## Phase 2 — XNU armv7 to a console

Platform glue below `osfmk/arm` for msm8960: memory map, timers (QTimer/DGT), GIC, CPU start, console on the panel or USB. Boot arguments, kernel load address, and the device-tree/ATAGS handoff the m7 bootloader provides.

## Phase 3 — display and touch

- msm8960 MDP4 + DSI panel init (the S III mini port's display work is the shape of this, for a different panel).
- Synaptics S32028 over I2C as an iOS HID source.
- **1080p problem**: iOS 6's UI never exceeded 1136×640. Render at 640×1136 and scale, or patch UIScreen. Decide before writing the framebuffer path.

## Phase 4 — storage and userland

eMMC 4.5 block device, the root filesystem layout the ports use, then the iOS 6.1.3 userland the maintainer supplies from their own IPSW. Nothing vendor-signed goes in the repo.

## Phase 5 — GPU, Wi-Fi, audio, battery

- GLES through freedreno a3xx (GPL: reference for registers/firmware/power sequencing; do not link into MIT code).
- BCM4335 Wi-Fi, WCD9310 audio, PM8921 charger/battery.
- iOS 6 has no Metal and no HEVC encoder, so the tracker's white-widget/black-UI failure classes do not apply here.

## Risks

| Risk | Mitigation |
|---|---|
| Brick | hboot + fastboot still work; boot-partition flashes are recoverable. Never touch `hboot`/radio partitions. |
| Data loss | Boot flash does not wipe data. Later userdata layout does — ask first, every time. |
| No base | Phase 0 stop condition; re-scope rather than pretend. |
| 1080p UI | Decide the scaling strategy in Phase 3 before driver work. |
| Time | Months. Report progress per phase, never as "works" without a capture. |
