# DevLog 0004 — Display HAL Cleanup

## Goal

Clean up the initial display bring-up implementation and prepare the display
module for future UI work.

## Context

The previous milestone confirmed that the ESP32_2432S028 CYD board works
correctly with LovyanGFX and the ST7789 display driver.

The display can render full-screen RGB colors without ghosting artifacts.

## Completed

- Added firmware version metadata.
- Added `pix::config::Version` constants.
- Improved display HAL documentation.
- Replaced the temporary bring-up screen with a versioned PIX splash screen.
- Added a boot-time display color test flag.
- Kept direct LovyanGFX drawing inside the display HAL.
- Preserved the working ST7789 board configuration.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- Display initializes correctly.
- RGB color test works correctly.
- Splash screen displays firmware version and milestone name.
- Serial heartbeat still works.

## Technical Notes

During cleanup, `inline constexpr` variables initially produced compiler warnings
because the project is not yet explicitly configured for C++17.

The warning was resolved by using regular `constexpr` constants instead of
changing the global compiler standard. This kept the fix minimal and avoided
unnecessary build configuration changes.

The display HAL intentionally remains small. More complex UI rendering will be
introduced later through LVGL.

## Result

M04 Display HAL Cleanup completed successfully.

## Next Goal

Prepare the next milestone: Touch Bring-up or LVGL Integration.