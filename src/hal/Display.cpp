#include "pix/hal/Display.hpp"

#include <Arduino.h>

namespace pix::hal
{

bool Display::begin()
{
    if (!display_.init())
    {
        Serial.println("LovyanGFX initialization failed");
        return false;
    }

    // Use 16-bit color because it is the standard and efficient format for
    // small TFT displays used with ESP32.
    display_.setColorDepth(16);

    // Portrait orientation for PIX on CYD 2.8.
    // If the image is upside down, rotation 2 will be tested later.
    display_.setRotation(0);

    // Brightness range in LovyanGFX is 0-255.
    display_.setBrightness(180);

    // Clear the entire display after initialization.
    // This is important because previous firmware may leave old image data
    // visible in LCD memory.
    display_.fillScreen(TFT_BLACK);

    Serial.printf(
        "Display initialized: %d x %d\n",
        display_.width(),
        display_.height());

    return true;
}

void Display::runColorTest()
{
    constexpr uint32_t kDelayMs = 700;

    // Full-screen color test.
    // Each color should cover 100% of the display area.
    // Any remaining old image or partial refresh means the panel configuration
    // still needs adjustment.
    display_.fillScreen(TFT_RED);
    delay(kDelayMs);

    display_.fillScreen(TFT_GREEN);
    delay(kDelayMs);

    display_.fillScreen(TFT_BLUE);
    delay(kDelayMs);

    display_.fillScreen(TFT_WHITE);
    delay(kDelayMs);

    display_.fillScreen(TFT_BLACK);
    delay(kDelayMs);
}

void Display::showBringupScreen()
{
    display_.fillScreen(TFT_BLACK);

    const int32_t centerX = display_.width() / 2;
    const int32_t centerY = display_.height() / 2;

    // Draw text relative to its center point.
    display_.setTextDatum(middle_center);

    display_.setTextColor(TFT_WHITE, TFT_BLACK);
    display_.setTextSize(3);
    display_.drawString("PIX", centerX, centerY - 50);

    display_.setTextColor(TFT_CYAN, TFT_BLACK);
    display_.setTextSize(2);
    display_.drawString("Workbench", centerX, centerY - 5);

    display_.setTextColor(TFT_GREEN, TFT_BLACK);
    display_.setTextSize(1);
    display_.drawString("Display Foundation", centerX, centerY + 35);

    display_.setTextColor(TFT_DARKGREY, TFT_BLACK);
    display_.drawString("M03 / LovyanGFX / ST7789", centerX, centerY + 58);
}

} // namespace pix::hal