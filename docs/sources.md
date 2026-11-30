# Sources

Everything this project rests on, with what each is good for. Prefer primary sources; a video is not evidence.

## The phone

| Fact | Source |
|---|---|
| APQ8064T, 4× Krait 300 @ 1.7 GHz, Adreno 320, 2 GB, 32/64 GB | [LineageOS wiki: HTC One (m7)](https://wiki.lineageos.org/devices/m7/) |
| 32-bit ARMv7 (`CONFIG_CPU_V7`, no LPAE) | [m7_defconfig](https://raw.githubusercontent.com/LineageOS/android_kernel_htc_msm8960/cm-14.1/arch/arm/configs/m7_defconfig) |
| BCM4335 Wi-Fi/BT, WCD9310 codec, MDM9215M modem, Synaptics S32028, eMMC 4.5 | [iFixit teardown](https://www.ifixit.com/Teardown/HTC+One+Teardown/13494), [chip list](https://evertiq.se/news/26118) |
| HTCdev unlock, fastboot, `fastboot boot` unsupported on hboot 1.54–1.61 | [LineageOS install](https://wiki.lineageos.org/devices/m7/install/), [XDA](https://xdaforums.com/t/stuck-on-fastboot-usb-while-boot-to-recovery.3370996/#post-66674885) |
| No mainline device tree, postmarketOS archived | [dts/qcom](https://git.kernel.org/pub/scm/linux/kernel/git/torvalds/linux.git/tree/arch/arm/boot/dts/qcom), [pmOS wiki](https://wiki.nura.eco/wiki/HTC_One_M7_(htc-m7)) |

## Precedent: 32-bit iOS ports

| What | Source |
|---|---|
| iOS 6.1.3 native on Galaxy S III mini (GT-I8190, NovaThor U8500) | [XDA thread](https://xdaforums.com/t/dev-port-ios-for-samsung-galaxy-s-iii-mini-gt-i8190.4807375/) (bot-blocked; read by hand) |
| iOS 7.1.2 on HTC HD2 | [report](https://www.igao7.com/news/202610/OqEVpCkBDTGNrCaw.html), [qemu-hd2](https://github.com/J0SH1X/qemu-hd2) |

## Kernel and drivers

| What | Source |
|---|---|
| XNU, 32-bit ARM platform tree | [apple-oss-distributions/xnu `osfmk/arm`](https://github.com/apple-oss-distributions/xnu/tree/main/osfmk/arm) |
| Adreno a3xx open driver (GLES) | [Mesa freedreno](https://docs.mesa3d.org/drivers/freedreno.html) — no Vulkan below a6xx, no plans to change |
| msm8960 downstream kernel, for register and power sequences | [LineageOS android_kernel_htc_msm8960](https://github.com/LineageOS/android_kernel_htc_msm8960) |
| iOS 6 is 32-bit only; 32-bit ended at iOS 10 | [Apple: 64-bit apps on iOS 11](https://developer.apple.com/news/?id=06282017b) |

## Tools to reuse (MIT)

| Tool | For |
|---|---|
| [akshaynexus/iOSPlus10 `tools/op10tool`](https://github.com/akshaynexus/iOSPlus10) | sparse images, ipsw-get, uefi-unpack/portpatch, im4p, boot-log capture |
| [akshaynexus/OneiOS `tools/oneios-tool`](https://github.com/akshaynexus/OneiOS) | symbolizer, log, kernel/prelink, image/im4p, signing, adb staging |

## Checked and rejected (2026-11-30)

`https://www.tiktok.com/@istratii_tech/video/7712534244983115029` — captioned "launched iOS 6" with `#htconem7`; its own frame shows **YMusic6, B TWRP and Apkfall 6 Free** on the home screen, i.e. Android apps in an iOS 6 theme. Not a port. Frame kept at `../evidence/tiktok-istratii-m7-frame.png` (outside this repo).
