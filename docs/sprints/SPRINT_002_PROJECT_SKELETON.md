# Sprint 002 — Project Skeleton

## Branch

`feature/project-skeleton`

## Goal

Create the first modular firmware structure for PIX Workbench.

The main objective was to move firmware lifecycle logic out of `main.cpp` and
introduce a dedicated application entry point.

## Scope

Included:

- `pix::core::Application`
- Minimal `main.cpp`
- Startup lifecycle separation
- Periodic update lifecycle
- Initial architecture documentation
- DevLog entry

Not included:

- Display driver
- Touch support
- LVGL
- Application modules
- Storage
- Network features

## Completed

- Added `pix::core::Application`.
- Moved startup diagnostics into `Application::begin()`.
- Moved heartbeat handling into `Application::update()`.
- Reduced `main.cpp` to Arduino entry point only.
- Added initial architecture documentation.
- Added DevLog for the project skeleton milestone.
- Verified that the refactored firmware still builds and runs.

## Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] Startup diagnostics still work
- [x] Heartbeat still works
- [x] `main.cpp` remains minimal
- [x] Application lifecycle is separated from Arduino entry points
- [x] Documentation was updated

## Result

Sprint completed successfully.

The project now has a cleaner firmware entry structure:


setup() -> pix::core::Application::begin()
loop()  -> pix::core::Application::update()


## Technical Notes

The Application class became the first core component of PIX Workbench.

This approach keeps main.cpp small and prepares the firmware for future
layers such as HAL, services and UI modules.

## Lessons Learned

Keeping main.cpp minimal is a good practice in larger embedded projects.
It makes the firmware easier to extend and prevents the entry file from
becoming a collection of unrelated logic.

## Merge Strategy

The feature branch was merged into develop using squash merge.

## Next Sprint

Bring up the display and verify the LCD configuration.