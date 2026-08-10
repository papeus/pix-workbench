# DevLog 0009 — Tools Screen Foundation

## Goal

Create the first structured Tools screen for PIX Workbench.

The goal of this milestone was to replace the temporary Tools placeholder with a
dedicated screen that can act as the entry point for future engineering tools.

## Context

Previous milestones created the GUI and navigation foundation:

- LVGL renders correctly on the ST7789 display.
- LVGL receives touch input from the XPT2046 touch controller.
- HomeScreen exists as a structured LVGL screen.
- Basic navigation works between Home and placeholder screens.

This milestone starts turning the Tools section into a real application area.

## Completed

- Updated firmware metadata to `0.9.0-dev`.
- Updated milestone metadata to `M09 Tools Screen Foundation`.
- Added dedicated `ToolsScreen` class.
- Added `include/pix/ui/screens/ToolsScreen.hpp`.
- Added `src/ui/screens/ToolsScreen.cpp`.
- Added initial tool entries:
  - Ohm Law
  - Resistor Code
  - GPIO Helper
- Added local tool selection handling.
- Added status label updates after selecting a tool.
- Added serial logs for selected tools.
- Added Back button to return to Home.
- Connected `ScreenId::Tools` to `ToolsScreen` in `Gui`.
- Kept Notes and Settings as placeholder screens.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- Home screen loads correctly.
- Tools button opens the dedicated Tools screen.
- Ohm Law button updates the Tools status label.
- Resistor Code button updates the Tools status label.
- GPIO Helper button updates the Tools status label.
- Back button returns from Tools to Home.
- Notes placeholder still works.
- Settings placeholder still works.
- Touch input works through LVGL.
- Serial Monitor prints tool selection logs.
- Serial heartbeat still works.

## Technical Notes

Before this milestone, the Tools entry used a generic placeholder screen.

This was useful during navigation bring-up, but it did not represent the future
structure of PIX Workbench.

`ToolsScreen` is now a dedicated screen class. It owns only the layout and local
tool selection behavior for the Tools section.

The screen does not yet open real calculators or tools. This is intentional.
The purpose of this milestone is to prepare the UI structure before adding
feature-specific screens.

The first planned tool entries are:


    Ohm Law
    Resistor Code
    GPIO Helper

These were selected because they match the embedded/electronics direction of
PIX Workbench and can later become practical engineering utilities.

## Result

M09 Tools Screen Foundation completed successfully.

PIX now has a dedicated Tools screen connected to the existing navigation layer.

Next Goal

Create the first real engineering tool screen, starting with an Ohm Law
calculator.
