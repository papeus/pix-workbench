#pragma once

#include "pix/boards/ESP32_2432S028_ST7789.hpp"

namespace pix::hal
{

/**
 * @brief High-level display interface used by the PIX application.
 *
 * This class hides the concrete LovyanGFX board configuration from the
 * application core. Application code should use pix::hal::Display instead
 * of accessing LovyanGFX directly.
 */
class Display
{
public:
    /**
     * @brief Initialize the LCD display and backlight.
     *
     * @return true if the display was initialized successfully.
     * @return false if LovyanGFX reported initialization failure.
     */
    bool begin();

    /**
     * @brief Run a simple full-screen color test.
     *
     * This is used during hardware bring-up to verify that the whole display
     * area is updated correctly and that no ghosting artifacts remain.
     */
    void runColorTest();

    /**
     * @brief Draw the PIX display bring-up screen.
     */
    void showBringupScreen();

private:
    pix::boards::ESP32_2432S028_ST7789 display_;
};

} // namespace pix::hal