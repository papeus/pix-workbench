#pragma once

#include "pix/boards/ESP32_2432S028_ST7789.hpp"

#include <cstdint>

namespace pix::hal
{

/**
 * @brief High-level display interface for PIX firmware.
 *
 * This class is the first display HAL layer in the project.
 * Application code should use this class instead of accessing LovyanGFX
 * directly.
 *
 * Important:
 * This HAL intentionally keeps the public API small. More advanced drawing
 * will be handled by LVGL in future milestones.
 */

struct TouchPoint
{
    int32_t x = 0;
    int32_t y = 0;
};

class Display
{
public:
    /**
     * @brief Initialize the display controller and backlight.
     *
     * @return true when the display was initialized correctly.
     * @return false when LovyanGFX initialization failed.
     */
    bool begin();

    /**
     * @brief Return current logical display width.
     *
     * Width depends on selected display rotation.
     */
    int32_t width();

    /**
     * @brief Return current logical display height.
     *
     * Height depends on selected display rotation.
     */
    int32_t height();

        /**
     * @brief Read current touch position.
     *
     * @param point Output touch coordinates.
     *
     * @return true when the screen is currently touched.
     * @return false when no touch is detected.
     */
    bool readTouch(TouchPoint& point);

    /**
     * @brief Run a full-screen RGB color validation test.
     *
     * This test should show full red, green, blue, white and black screens.
     * It is kept during development to verify that the display configuration
     * still works correctly after refactoring.
     */
    
        /**
     * @brief Draw a small marker at the selected touch position.
     *
     * This helper is used only for touch bring-up diagnostics.
     */
    void drawTouchMarker(const TouchPoint& point);
    
    /**
     * @brief Draw a RGB565 bitmap directly to the display.
     *
     * This method is used by LVGL flush callback to transfer rendered pixels
     * to the physical LCD through the Display HAL.
     */
    void drawRgb565Bitmap(
    int32_t x,
    int32_t y,
    int32_t width,
    int32_t height,
    const uint16_t* pixels);
    
    void runColorTest();

    /**
     * @brief Draw the PIX splash screen.
     */
    void showSplashScreen();

private:
    pix::boards::ESP32_2432S028_ST7789 display_;
};

} // namespace pix::hal