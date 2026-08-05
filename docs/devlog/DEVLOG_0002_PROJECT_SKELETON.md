# DevLog 0002 — Project Skeleton

## Goal

Create the initial modular firmware structure and move application lifecycle
logic out of `main.cpp`.

## Completed

- Created the `pix::core::Application` class.
- Moved startup diagnostics into the application core.
- Moved heartbeat handling into the application core.
- Reduced `main.cpp` to the firmware entry point.
- Documented the initial layered architecture.
- Verified compilation and execution on CYD 2.8.

## Result

The firmware successfully builds, uploads and runs on the target hardware.

The current execution flow is:

setup() -> Application::begin()
loop()  -> Application::update()