# m7 panel bring-up — what the kernel actually does

Source: `LineageOS/android_kernel_htc_msm8960`, branch `cm-14.1` (kernel 3.4), read 2026-11-30.

| File | What it holds |
|---|---|
| `arch/arm/mach-msm/htc/m7/display/board-m7-panel.c` | board wiring: rails, reset, TE, MDP/DSI platform data |
| `arch/arm/mach-msm/htc/m7/display/mipi_m7.c` | DSI panel driver: per-panel on/off command tables, power sequencing |
| `arch/arm/mach-msm/htc/m7/display/mipi_m7_1080p_pt.c` | DSI PHY programming tables (video-mode and JDI command-mode variants) |

## There are eight panel IDs, not one

`mipi_m7_lcd_probe()` switches on `panel_type` (`mipi_m7.c:1341`) over at least: `PANEL_ID_DLXJ_SHARP_RENESAS`, `PANEL_ID_M7_SHARP_RENESAS`, `PANEL_ID_M7_SHARP_RENESAS_C1`, `PANEL_ID_DLXJ_SONY_RENESAS`, `PANEL_ID_M7_JDI_SAMSUNG`, `…_C2`, `…_C2_1`, `…_C2_2`, `PANEL_ID_M7_JDI_RENESAS`. Each selects a different `panel_on_cmds[]` table and, for the JDI parts, a different PHY table.

**Consequence for the payload:** a single hard-coded init sequence is wrong for most m7s. The panel must be identified first (`mach/panel_id.h`; the board file consumes it), or the payload must be built per panel variant for the one phone in hand.

## Power and control lines (board-m7-panel.c)

| Line | Purpose |
|---|---|
| PM8921 GPIO 36 (`V_LCM_N5V_EN`) | panel −5 V rail |
| PM8921 GPIO 37 (`V_LCM_P5V_EN`) | panel +5 V rail |
| `LCD_RST` | panel reset (TLMM GPIO, driven in `mipi_dsi_panel_power()`) |
| `LCD_TE` | tearing effect input, configured active/sleep |
| I2C `pwm_i2c` | **backlight is an I2C PWM device**, not a simple PWM pin |

Order in `mipi_dsi_panel_power()` (`board-m7-panel.c:305`): regulators (`reg_lvs5`, `reg_l2`) → rails → reset release → `gpio_set_value(LCD_RST, 1)` at `:377`.

## DSI PHY tables

`mipi_m7_1080p_pt.c:21` `dsi_video_mode_phy_db` and `:30` `dsi_jdi_cmd_mode_phy_db` are the two 5-part register sets (`reg_values`, `timing_ctl`, `ctrl`, `strength`, `pll`). They differ; the JDI panel uses command mode, the others video mode.

## What the payload must do, in order

1. Enable the panel rails and release reset (PM8921 GPIO 36/37, `LCD_RST`), with the delays the driver uses.
2. Identify the panel (or build for one known panel), pick its `panel_on_cmds`.
3. Program the DSI PHY with the matching table, then the panel init commands over DSI.
4. Program MDP4 (DMA pipe + overlay) for a solid colour or text frame.
5. Backlight over I2C `pwm_i2c` (level 0–255) — until this runs, a working panel still shows black.

Steps 1, 2 and 5 are where a from-scratch payload most often dies silently: the screen stays black with no error path.

## Licensing

The kernel is **GPL-2.0**. The command tables and PHY values are facts about the hardware, but the code is not ours to copy: the Rust payload re-derives the sequences and keeps its own implementation, with the kernel cited as the source of the values. Nothing GPL is vendored into this MIT repo.

## Open questions before writing the payload

- **How is `panel_type` determined at boot** — ADC channel, board-ID GPIOs, or a bootloader-provided value? Needed to pick a table at runtime; `mach/panel_id.h` is the place to read.
- **Does hboot leave the panel initialised and scanning out?** If yes, a much cheaper first light exists: take over the MDP4 pipe and blit without touching DSI at all. Worth testing before writing four hundred lines of DSI code.
- **Which panel does this specific phone have?** Unanswerable without the device: `adb shell dmesg | grep -i panel` on the running Android names it.
