# Sprint 005 — Touch Bring-up

## Branch

`feature/touch-bringup`

## Goal

Verify that the CYD 2.8 touch controller works correctly and can be used by
future UI layers.

## Scope

Included:

- XPT2046 touch configuration
- Touch coordinate reading
- Touch diagnostics in Serial Monitor
- Visual touch marker
- Basic coordinate mapping validation
- Touch bring-up documentation

Not included:

- LVGL
- Full UI navigation
- Buttons
- Menu screens
- Gesture handling
- Persistent calibration storage

## Completed

- Added touch configuration to the ESP32_2432S028 board configuration.
- Added a `TouchPoint` data structure.
- Added `Display::readTouch()`.
- Added touch coordinate logs.
- Added visual marker drawing.
- Fixed mirrored horizontal touch mapping.
- Updated firmware milestone metadata to M05.
- Documented the sprint result.

## Commits

- `feat(touch): add touch controller diagnostics`
- `feat(touch): add visual touch marker`
- `fix(touch): correct horizontal touch mapping`
- `chore(config): update firmware milestone to M05`
- `docs(devlog): record touch bring-up`

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] Display still works
- [x] Splash screen still works
- [x] Serial heartbeat still works
- [x] Touch is detected
- [x] Serial Monitor prints X/Y coordinates
- [x] Visual marker appears on touch
- [x] X axis mapping is correct
- [x] Y axis mapping is correct

## Result

Sprint completed successfully.

The project now has a verified display and touch foundation.

## Next Sprint

LVGL Integration.