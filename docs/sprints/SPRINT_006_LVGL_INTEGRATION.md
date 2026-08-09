# Sprint 006 — LVGL Integration

## Branch

`feature/lvgl-integration`

## Goal

Integrate LVGL with the existing PIX display and touch foundation.

The goal of this sprint was to verify that LVGL can render a screen, update the
display through the PIX HAL and react to touch input.

## Scope

Included:

- LVGL dependency
- LVGL configuration
- LVGL runtime wrapper
- LVGL display driver
- LVGL display flush callback
- Display HAL bitmap drawing method
- LVGL touch input driver
- Test LVGL screen
- Clickable LVGL button
- Firmware metadata update
- Sprint and DevLog documentation

Not included:

- Final home screen
- Production UI layout
- Screen manager
- Navigation system
- Engineering tools
- Icons
- Storage
- Wi-Fi
- Home Assistant integration

## Completed

- Added LVGL to `platformio.ini`.
- Added `include/lv_conf.h`.
- Configured LVGL for 16-bit color.
- Fixed LVGL RGB565 color order.
- Added `pix::ui::Gui`.
- Initialized LVGL runtime.
- Added LVGL tick and timer handling.
- Added LVGL display buffer.
- Registered LVGL display driver.
- Connected LVGL rendering to `Display::drawRgb565Bitmap()`.
- Registered LVGL touch input driver.
- Connected LVGL touch input to the existing Display HAL.
- Added test screen with project name, firmware version and milestone name.
- Added clickable `Tap M06` button.
- Verified that touch events update the UI.
- Updated firmware version to `0.6.0-dev`.

## Commits

- `build(ui): add LVGL dependency`
- `feat(ui): initialize LVGL runtime`
- `feat(ui): add LVGL display driver`
- `feat(ui): add LVGL touch input driver`
- `chore(config): update firmware milestone to M06`
- `docs(devlog): record LVGL integration`

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] LVGL initializes correctly
- [x] Display driver registers correctly
- [x] LVGL test screen appears on the display
- [x] Colors render correctly
- [x] Touch input is received by LVGL
- [x] Button reacts to touch
- [x] Button click counter updates the label
- [x] Serial heartbeat still works
- [x] Firmware metadata shows `0.6.0-dev`
- [x] Milestone metadata shows `M06 LVGL Integration`

## Result

Sprint completed successfully.

PIX Workbench now has a working LVGL foundation with display and touch support.

## Next Sprint

Home Screen Foundation.