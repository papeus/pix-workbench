
# Sprint 003 — Display Foundation

## Branch

`feature/display-lovyangfx` / display bring-up branch

## Goal

Initialize the CYD 2.8 display correctly and verify that the full screen can be
updated without artifacts.

The main objective was to establish a stable display foundation before adding
LVGL or touch support.

## Scope

Included:

- Display library evaluation
- TFT_eSPI investigation
- LovyanGFX integration
- ST7789 board configuration
- Basic Display HAL
- Full-screen color test
- Initial PIX splash screen
- Display bring-up documentation
- DevLog entry

Not included:

- LVGL
- Touch input
- Screen manager
- Application menu
- Advanced UI
- Engineering tools

## Completed

- Investigated TFT_eSPI behavior on the target board.
- Observed partial screen refresh and ghosting artifacts with incorrect LCD configuration.
- Identified the board as ESP32_2432S028 with TPM408-2.8 display module.
- Switched from TFT_eSPI to LovyanGFX.
- Added LovyanGFX dependency.
- Created board-specific ST7789 configuration.
- Added initial `pix::hal::Display`.
- Added full-screen RGB color validation sequence.
- Added simple PIX splash screen.
- Verified correct display operation.

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] LovyanGFX initializes successfully
- [x] Red screen fills 100% of display
- [x] Green screen fills 100% of display
- [x] Blue screen fills 100% of display
- [x] White screen fills 100% of display
- [x] Black screen fills 100% of display
- [x] No ghosting artifacts observed
- [x] Splash screen displays correctly
- [x] Serial heartbeat still works

## Result

Sprint completed successfully.

The display works correctly with LovyanGFX and the ST7789 panel configuration.

## Technical Notes

Initial TFT_eSPI tests showed that the display was only partially refreshed.
Old screen contents remained visible as ghosting artifacts.

This indicated a display driver or panel configuration mismatch.

LovyanGFX was selected because it allows explicit configuration of:

- SPI bus
- panel type
- panel resolution
- backlight
- rotation
- display parameters

The working configuration uses:


Board: ESP32_2432S028
Display module: TPM408-2.8
Driver: ST7789
Resolution: 240 x 320
Orientation: portrait
Library: LovyanGFX


## Lessons Learned

A display that "partially works" is not necessarily correctly configured.

Before building GUI layers such as LVGL, the low-level display foundation must
be verified using full-screen color tests.

This sprint showed the importance of hardware validation before adding higher
software layers.

## Merge Strategy

The feature branch was merged into develop using squash merge.

## Next Sprint

Clean up the Display HAL and prepare the display layer for future LVGL
integration.