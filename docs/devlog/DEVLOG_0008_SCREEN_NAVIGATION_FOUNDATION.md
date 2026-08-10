# DevLog 0008 — Screen Navigation Foundation

## Goal

Add the first basic screen navigation layer to PIX Workbench.

The goal of this milestone was to move from a single home screen with status
updates to a simple multi-screen UI flow.

## Context

Previous milestones created the GUI foundation:

- LVGL renders correctly on the ST7789 display.
- LVGL receives touch input from the XPT2046 controller.
- The first structured `HomeScreen` exists.
- Home screen buttons already react to touch.

This milestone adds basic navigation between screens.

## Completed

- Updated firmware metadata to `0.8.0-dev`.
- Updated milestone metadata to `M08 Screen Navigation Foundation`.
- Added `ScreenId` enum for logical screen identification.
- Added `PlaceholderScreen` for temporary Tools, Notes and Settings screens.
- Updated `HomeScreen` to request navigation through a callback.
- Added navigation callback handling in `Gui`.
- Added `Gui::navigateTo()`.
- Added `Gui::loadScreen()`.
- Added basic screen replacement logic.
- Added asynchronous deletion of previous LVGL screens. 
- Added placeholder screens for:
  - Tools
  - Notes
  - Settings
- Added Back button handling.
- Verified navigation from Home to placeholders.
- Verified returning from placeholders to Home.

## Verification

- Project builds successfully.
- Firmware uploads successfully.
- LVGL initializes correctly.
- Home screen loads correctly.
- Tools button opens Tools placeholder.
- Notes button opens Notes placeholder.
- Settings button opens Settings placeholder.
- Back button returns to Home.
- Touch input works through LVGL.
- Serial Monitor prints navigation logs.
- Serial heartbeat still works.

## Technical Notes

The navigation layer uses `ScreenId` instead of raw strings or numeric IDs.

This makes navigation calls clearer and safer:


    navigateTo(ScreenId::Tools);

    instead of:

    navigateTo(1);

Screens do not directly control the Gui object. Instead, they report navigation
requests through callbacks. This keeps screen classes focused on layout and user
events.

The current implementation creates screens on demand and deletes the previous
screen asynchronously:

lv_obj_del_async(previousScreen);

This is intentional. It keeps the architecture simple during early UI
development and avoids deleting LVGL objects while event handling may still be
in progress.

Future milestones may introduce persistent screen objects or a screen manager if
the UI grows and preserving screen state becomes important.

## Result

M08 Screen Navigation Foundation completed successfully.

PIX now supports a basic multi-screen UI flow:

Home -> Tools -> Back -> Home
Home -> Notes -> Back -> Home
Home -> Settings -> Back -> Home

## Next Goal

Replace placeholder screens with more structured feature screens, starting with
the Tools screen foundation.

```cpp