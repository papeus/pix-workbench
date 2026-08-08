# DevLog 0005 — Touch Bring-up

## Goal

Bring up the touch controller on the ESP32_2432S028 CYD board and verify that
touch coordinates can be read correctly.

## Context

The previous milestone confirmed that the ST7789 display works correctly with
LovyanGFX. Before integrating LVGL, the touch layer needs to be verified
independently.

## Completed

- Added XPT2046 touch controller configuration.
- Connected the touch controller to the existing LovyanGFX display device.
- Added `TouchPoint` structure.
- Added `Display::readTouch()` API.
- Added serial touch diagnostics.
- Added visual touch markers.
- Verified that touch input is detected.
- Verified that touch markers appear in the touched location.
- Corrected mirrored horizontal touch mapping.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- Display still initializes correctly.
- Serial heartbeat still works.
- Touch input is detected.
- Serial Monitor prints touch coordinates.
- Visual markers are drawn on touch.
- Vertical axis mapping is correct.
- Horizontal axis mapping was corrected and now matches the display.

## Technical Notes

The touch controller reports coordinates separately from the display controller.
During visual validation, the vertical axis matched the display orientation, but
the horizontal axis was mirrored.

The issue was corrected in the touch configuration by reversing the X-axis
calibration range.

Visual touch markers were useful because serial coordinates alone confirmed that
touch existed, but did not prove that the coordinates matched the display
orientation.

## Result

M05 Touch Bring-up completed successfully.

## Next Goal

Prepare LVGL integration using the verified display and touch foundation.