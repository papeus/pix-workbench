# Sprint 009 — Tools Screen Foundation

## Branch

`feature/tools-screen-foundation`

## Goal

Replace the temporary Tools placeholder with a dedicated Tools screen.

The sprint goal was to create the first structured entry point for future
engineering tools in PIX Workbench.

## Scope

Included:

- Firmware metadata update to M09
- Dedicated `ToolsScreen` class
- Tools screen layout
- Ohm Law button
- Resistor Code button
- GPIO Helper button
- Local tool selection status
- Back button
- Connection between `ScreenId::Tools` and `ToolsScreen`
- Sprint and DevLog documentation

Not included:

- Real Ohm Law calculator
- Real Resistor Code calculator
- Real GPIO Helper screen
- Notes screen implementation
- Settings screen implementation
- Persistent storage
- Wi-Fi
- Home Assistant integration
- Icons
- Advanced screen transitions

## Completed

- Updated firmware version to `0.9.0-dev`.
- Updated milestone name to `M09 Tools Screen Foundation`.
- Added `include/pix/ui/screens/ToolsScreen.hpp`.
- Added `src/ui/screens/ToolsScreen.cpp`.
- Added initial Tools screen layout.
- Added tool buttons for:
  - Ohm Law
  - Resistor Code
  - GPIO Helper
- Added status label updates for selected tools.
- Added serial diagnostics for selected tools.
- Added Back navigation from Tools to Home.
- Updated `Gui` to load `ToolsScreen` for `ScreenId::Tools`.
- Kept Notes and Settings as placeholders.
- Verified build, upload and touch interaction.

## Commits

- `chore(config): update firmware milestone to M09`
- `feat(ui): add tools screen`
- `feat(ui): connect tools screen to navigation`
- `docs(devlog): record tools screen foundation`

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] LVGL initializes correctly
- [x] Home screen loads correctly
- [x] Tools button opens Tools screen
- [x] Ohm Law button updates status
- [x] Resistor Code button updates status
- [x] GPIO Helper button updates status
- [x] Back button returns to Home
- [x] Notes placeholder still works
- [x] Settings placeholder still works
- [x] Touch input works through LVGL
- [x] Serial Monitor prints tool selection logs
- [x] Serial heartbeat still works

## Result

Sprint completed successfully.

PIX Workbench now has a dedicated Tools screen foundation.

## Next Sprint

Ohm Law Calculator Foundation.