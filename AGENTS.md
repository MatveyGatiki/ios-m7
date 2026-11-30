# Agent instructions — ios-m7

Native iOS 6.1.3 (XNU, armv7) on the HTC One (2013, codename `m7`), no Android underneath. Read `README.md` and `docs/phase-0-findings.md` before proposing work: Phase 0 (base recovery) has **not** found a base repository, and nothing has booted.

## Languages

- **New code in Rust**: boot tools and loaders, UEFI apps (the `uefi` crate), host and flashing tools, daemons and services, driver logic behind a thin C/C++ shim.
- **C or C++ only where Rust cannot go**: XNU itself, IOKit's C++ interfaces, patches to existing C/C++ code, vendor ABIs.
- **No Python in anything that ships or runs on the device.** Small dev scripts only.
- Reuse the Rust tooling that exists (MIT; keep licence and credit) before writing new: `tools/op10tool` in [akshaynexus/iOSPlus10](https://github.com/akshaynexus/iOSPlus10) (sparse images, ipsw-get, uefi-unpack/portpatch, im4p, boot log capture) and `tools/oneios-tool` in [akshaynexus/OneiOS](https://github.com/akshaynexus/OneiOS) (symbolize, log, kernel/prelink, image/im4p, signing, adb staging). New tools go in as subcommands in the same style.
- Note: iOS 6 firmware is IMG3-era, so the IM4P paths in those tools only partly apply.

## iOSOnAnd tracker

This port's per-phone status belongs on the iOSOnAnd tracker (https://hackios.appaiproxy.com), repo `OWNER/ios-m7`, phone slug **pending** — the M7 is not on the tracker yet (no HTC device exists there). Add it with `repo-add OWNER/ios-m7 --new-device "HTC One (M7)" --model m7 --soc "Snapdragon 600 (APQ8064T)"` once the repo is pushed.

Follow the `iosonand-tracker` skill (`.claude/skills/iosonand-tracker/SKILL.md`; latest at https://hackios.appaiproxy.com/SKILL.md):

- keep `cli.mjs` outside the repo (`~/.local/share/iosonand/cli.mjs`) and read/verify its sha256 before running (last seen: `3a9e6fa328df28b0227c047de01ac5c833464cf934ee26a75d7c2c6d9326cbe4`);
- ask the user once how tracker updates and release posts should go (`auto`, `ask`, `off` in `~/.config/iosonand/agent-prefs.json`), and update after a phone boot or release as they chose;
- always ask and show the file and caption before uploading any image or video, even when updates are set to `auto`;
- never include personal data, vendor files or keys, and only claim what a log, capture or pushed doc shows.

## Honesty

Only claim what a build, log, photo or pushed document shows. Unproven stays `unknown`. No Apple binaries, IPSWs, decrypted firmware or device trees in this repo.
