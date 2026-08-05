# PIX Workbench Architecture

## Status

Initial architecture draft for the project skeleton milestone.

## Overview

PIX Workbench uses a layered and modular firmware architecture.

The initial execution flow is:

```
Arduino setup()
    |
    v
pix::core::Application::begin()
    |
    v
System initialization
```

## The runtime flow is:

Arduino loop()
    |
    v
pix::core::Application::update()
    |
    v
Application services and modules


## Planned Layers
Applications
    |
    v
Core and services
    |
    v
Hardware abstraction layer
    |
    v
Board drivers
    |
    v
ESP32 hardware

## Core
The Core layer coordinates the firmware lifecycle.

Initial component:
    pix::core::Application
Future responsibilities may include:
-   module lifecycle management,
-   event dispatching,
-   application state,
-   system startup and shutdown.

## Hardware Abstraction Layer
The HAL will expose hardware operations through stable interfaces.

Planned areas:
-   display,
-   touch input,
-   storage,
-   backlight,
-   board information.

Board-specific implementation details should not leak into application
modules.

## Services
Services will provide reusable functionality that is not tied directly to
one user-facing application.

Examples:
-   settings storage,
-   logging,
-   time,
-   network connectivity,
-   diagnostics.

## Applications
Applications are user-facing PIX modules.

Planned examples:
-   engineering calculators,
-   notes,
-   diagnostics,
-   settings,
-   automation tools.

## User Interface
The UI layer will contain:
-   screens,
-   reusable widgets,
-   themes,
-   navigation logic.

## Design Principles
1.  Keep main.cpp minimal.
2.  Separate hardware access from application logic.
3.  Add abstractions only when required by real functionality.
4.  Prefer small, testable components.
5.  Keep platform-specific code isolated.
6.  Document important architectural decisions.
7.  Preserve the ability to support additional ESP32 boards.

## Current Scope
The current milestone implements only the application entry point.
Display, touch, storage and module management are not implemented yet.