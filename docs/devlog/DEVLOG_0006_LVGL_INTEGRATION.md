# DevLog 0006 — LVGL Integration

## Goal

Integrate LVGL into PIX Workbench and verify that the firmware can render a
basic GUI screen and receive touch input through LVGL.

## Context

Previous milestones confirmed the low-level hardware foundation:

- ST7789 display works correctly with LovyanGFX.
- XPT2046 touch controller works correctly.
- Touch coordinates are mapped correctly to the display.
- Display and touch are available through the PIX HAL layer.

This milestone connects LVGL on top of the verified display and touch layers.

## Completed

- Added LVGL dependency to PlatformIO.
- Added project-level `lv_conf.h`.
- Configured LVGL for 16-bit color.
- Fixed LVGL RGB565 byte order using `LV_COLOR_16_SWAP`.
- Added `pix::ui::Gui` as a LVGL runtime wrapper.
- Initialized LVGL with `lv_init()`.
- Added LVGL tick handling through `lv_tick_inc()`.
- Added periodic LVGL task handling through `lv_timer_handler()`.
- Added LVGL display buffer.
- Registered LVGL display driver.
- Connected LVGL flush callback to the PIX Display HAL.
- Added `Display::drawRgb565Bitmap()` for LVGL rendering.
- Added LVGL touch input driver.
- Connected LVGL touch callback to `Display::readTouch()`.
- Added a test LVGL screen.
- Added a clickable LVGL button.
- Verified button click events.
- Updated firmware metadata to `0.6.0-dev`.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- LVGL initializes correctly.
- LVGL display driver registers successfully.
- LVGL renders a test screen on the ST7789 display.
- Display colors are correct after enabling `LV_COLOR_16_SWAP`.
- LVGL touch input driver receives touch coordinates.
- LVGL button reacts to touch.
- Button click counter updates the status label.
- Serial Monitor prints button click events.
- Serial heartbeat still works.

## Technical Notes

The first LVGL display test rendered correctly, but colors were incorrect.
The background appeared pink and the button appeared yellow.

This indicated an RGB565 byte order mismatch between LVGL output and the display
pipeline. The issue was fixed by enabling:

#define LV_COLOR_16_SWAP 1

in lv_conf.h.

The LVGL flush callback does not access LovyanGFX directly. Instead, it calls
the PIX Display HAL method:

Display::drawRgb565Bitmap()

This keeps LVGL connected to the display through the project abstraction layer.

The touch input path now flows through LVGL:

XPT2046 -> Display HAL -> Gui touch callback -> LVGL input driver

The previous raw touch diagnostics remain available behind a development flag,
but LVGL is now the main owner of touch input.

## Result

M06 LVGL Integration completed successfully.

PIX Workbench now has a working GUI foundation:

LVGL rendering works.
LVGL touch input works.
A clickable UI element works.


## Next Goal

Prepare the first structured PIX home screen and start separating test UI from
future production UI screens.


```c