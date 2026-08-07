# Sprint 001 — Hardware Bring-up

## Branch

Initial repository / early `develop`

## Goal

Verify that the development environment and target ESP32 board work correctly.

The purpose of this sprint was not to build UI or application features, but to
confirm that the firmware can be built, uploaded and executed on the target
hardware.

## Scope

Included:

- PlatformIO project setup
- Basic Arduino firmware
- Serial monitor diagnostics
- ESP32 hardware identification
- Flash and heap verification
- Heartbeat message
- Initial hardware documentation

Not included:

- Display support
- Touch support
- LVGL
- Application architecture
- User interface

## Completed

- Created initial PlatformIO configuration.
- Selected `esp32dev` board profile.
- Implemented first firmware startup diagnostics.
- Printed chip model, chip revision, CPU frequency, flash size and free heap.
- Added heartbeat log printed every second.
- Verified stable runtime through Serial Monitor.
- Documented the first hardware bring-up result.

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] Serial monitor works
- [x] ESP32 chip is detected correctly
- [x] Flash size is reported
- [x] Free heap is reported
- [x] Heartbeat is printed periodically
- [x] Device runs without unexpected resets

## Result

Sprint completed successfully.

The ESP32 board was verified as a working target for PIX Workbench development.

## Technical Notes

The initial hardware test confirmed that the board runs correctly using
PlatformIO with the Arduino framework.

A heartbeat message was added as a simple runtime health indicator.

## Lessons Learned

Starting with hardware bring-up before adding display or UI code makes
debugging easier. It confirms that the development toolchain, upload process
and basic firmware execution are working correctly.

## Next Sprint

Create the initial firmware project skeleton and move application lifecycle
logic out of `main.cpp`.