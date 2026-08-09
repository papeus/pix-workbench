# DevLog 0007 — Home Screen Foundation

## Goal

Create the first structured PIX Workbench home screen using LVGL.

The goal of this milestone was to move beyond the temporary LVGL test screen and
prepare the project for future screen navigation and engineering tools.

## Context

Previous milestones completed the hardware and GUI foundation:

- The ST7789 display works through LovyanGFX.
- The XPT2046 touch controller is verified.
- LVGL can render to the display.
- LVGL can receive touch input.
- A clickable LVGL test button was already verified.

This milestone focuses on separating the first real screen from the LVGL runtime
wrapper.

## Completed

- Updated firmware metadata to `0.7.0-dev`.
- Updated milestone metadata to `M07 Home Screen Foundation`.
- Added `HomeScreen` as a separate UI screen class.
- Added `include/pix/ui/screens/HomeScreen.hpp`.
- Added `src/ui/screens/HomeScreen.cpp`.
- Moved screen layout logic out of `Gui.cpp`.
- Kept `Gui` focused on LVGL runtime, display driver and touch driver handling.
- Added a simple home screen layout.
- Added three main action buttons:
  - Tools
  - Notes
  - Settings
- Added basic button event handling.
- Added status label updates after button clicks.
- Verified touch interaction through LVGL.
- Verified that the screen loads correctly after boot.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- LVGL initializes correctly.
- LVGL display driver works.
- LVGL touch input works.
- Home screen loads correctly.
- `Tools` button updates the status label.
- `Notes` button updates the status label.
- `Settings` button updates the status label.
- Serial Monitor prints selected home actions.
- Serial heartbeat still works.

## Technical Notes

The previous M06 test screen was created directly inside `Gui.cpp`.

That was acceptable for validating LVGL display and touch integration, but it
would not scale well as PIX grows.

In this milestone, the first screen was moved into a dedicated class:

 
pix::ui::screens::HomeScreen

This keeps responsibilities clearer:

Gui
 ├── LVGL runtime
 ├── display driver
 ├── touch driver
 └── initial screen loading

HomeScreen
 ├── screen layout
 ├── menu buttons
 ├── button callbacks
 └── status label updates

The home screen buttons do not navigate to real tools yet. They only update the
status label. This is intentional because full screen navigation will be added
in a future milestone.

## Result

M07 Home Screen Foundation completed successfully.

PIX now has its first structured LVGL home screen.

## Next Goal

Prepare screen navigation and begin separating future screens such as Tools,
Notes and Settings.

 