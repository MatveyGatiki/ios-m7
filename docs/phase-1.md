# Phase 1 — boot path on the phone

Goal: prove the m7 can run our code at all, before any XNU work. Success is **one line of text on the 4.7" panel, photographed**. Nothing else counts.

## Why a flashed image and not `fastboot boot`

hboot 1.54–1.61 refuses `fastboot boot` (only 1.44 had it). So a test cycle is:

1. `m7boot pack` a `boot.img` with our payload as the kernel,
2. `fastboot flash boot boot.img`,
3. reboot, observe,
4. to go back: `fastboot flash boot boot-stock.img`.

Unlocking is already done (HTCdev), so `fastboot flash boot` is available. The `boot` partition is not the radio, `hboot` or `userdata`: a bad image means no boot, not a dead phone, and the stock image restores it.

**Before the first flash:**
- dump the current boot partition and keep it (`adb shell dd if=/dev/block/platform/msm_sdcc.1/by-name/boot of=/sdcard/boot-stock.img`),
- run `m7boot info boot-stock.img` and **correct the base/offsets in the source if they differ** (`M7_BASE 0x80200000`, kernel +0x8000, tags +0x100 are the msm8960 convention, not a measurement),
- keep the phone's own `boot.img` out of the repo (vendor file).

## What exists now

`tools/m7boot` — Rust, no dependencies, builds and tests on this machine:

| Command | State |
|---|---|
| `m7boot pack <kernel> <out.img> [--ramdisk --dtb --cmdline --base --kernel-offset --tags-offset --page-size]` | works |
| `m7boot info <boot.img>` | works, recomputes the SHA-1 id and reports `ok`/`MISMATCH` |
| `m7boot unpack <boot.img> <dir>` | works |

Verified: `cargo test` (SHA-1 against three known vectors; pack→parse round trip), and an end-to-end `pack`/`info`/`unpack` producing `checksum ok`.

Android boot header v0 only; newer headers (v1–v4) are not handled and `info` says so.

## The payload, in order

1. **UART first** — msm8960 debug UART, 115200 8N1, so a build can be checked before the panel path exists. Note: m7 has no external UART, so this is a *development* aid only (it can be read with a USB-serial mod on the board's test points, or not at all).
2. **Panel** — msm8960 MDP4 + DSI: GDSC/clock enable, DSI PLL, panel power sequencing, the panel's own init sequence, then a solid colour. The init sequence must come from the panel driver in the m7 kernel tree (`LineageOS/android_kernel_htc_msm8960`, `arch/arm/mach-msm/…panel…`), not guessed.
3. **Text** — a framebuffer blit of a fixed string, so "our code runs here" is visible in one photo.

Until step 2 lands, nothing is visible on the device and no claim of a booting payload is made.

## Rust for the payload

`armv7a-none-eabi` is a tier-3 target: no prebuilt `core`, so it needs `-Z build-std=core` on nightly plus the `rust-src` component. That is the plan (the language rule says new code is Rust). The `arm-none-eabi-gcc` in `.tools/` stays as a cross-check and for anything that must be C (XNU itself).

## Risks

| Risk | Note |
|---|---|
| Wrong base address | Payload never executes; symptom is a silent black screen. Confirm from the dumped `boot.img` first. |
| Panel init wrong | Screen stays black or shows garbage; the panel is not damaged by wrong DSI data in practice, but the sequence must match the panel variant. |
| No recovery | Hold power + volume-down for hboot; `fastboot flash boot` restores. |
| Data loss | None in this phase; boot partition only. |
