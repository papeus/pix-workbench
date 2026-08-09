# Sprint 007 — Home Screen Foundation

## Branch

`feature/home-screen-foundation`

## Goal

Create the first structured PIX Workbench home screen and separate screen layout
logic from the LVGL runtime wrapper.

## Scope

Included:

- Firmware metadata update to M07
- Dedicated `HomeScreen` class
- Basic LVGL home screen layout
- Tools button
- Notes button
- Settings button
- Status label
- Basic button event handling
- Serial action diagnostics
- Sprint and DevLog documentation

Not included:

- Full screen navigation
- Real Tools screen
- Real Notes screen
- Real Settings screen
- Engineering calculators
- Icons
- Persistent storage
- Wi-Fi
- Home Assistant integration

## Completed

- Updated firmware version to `0.7.0-dev`.
- Updated milestone name to `M07 Home Screen Foundation`.
- Added `include/pix/ui/screens/HomeScreen.hpp`.
- Added `src/ui/screens/HomeScreen.cpp`.
- Moved home screen layout out of `Gui.cpp`.
- Added structured LVGL home screen.
- Added `Tools`, `Notes` and `Settings` buttons.
- Added status text updates after button clicks.
- Added serial logs for selected actions.
- Verified touch interaction through LVGL.
- Verified build and upload.

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] LVGL initializes correctly
- [x] Home screen loads correctly
- [x] Touch input works through LVGL
- [x] Tools button works
- [x] Notes button works
- [x] Settings button works
- [x] Status label updates correctly
- [x] Serial Monitor logs selected actions
- [x] Serial heartbeat still works

## Result

Sprint completed successfully.

PIX Workbench now has a first structured home screen foundation.

## Next Sprint

Screen Navigation Foundation.