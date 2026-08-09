#include "pix/hal/Display.hpp"

#include "pix/config/Version.hpp"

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

    // 16-bit color is a good balance between memory usage and color quality
    // for small TFT displays driven by ESP32.
    display_.setColorDepth(16);

    // PIX currently uses portrait orientation on the 240x320 CYD display.
    display_.setRotation(0);

    // LovyanGFX brightness range is 0-255.
    // 180 gives good visibility without using maximum backlight power.
    display_.setBrightness(180);

    // Keep the direct LovyanGFX color constants here.
    // This avoids RGB565/RGB888 interpretation issues in the HAL API.
    display_.fillScreen(TFT_BLACK);

    Serial.printf(
        "Display initialized: %d x %d\n",
        width(),
        height());

    return true;
}

int32_t Display::width()
{
    return display_.width();
}

int32_t Display::height()
{
    return display_.height();
}

bool Display::readTouch(TouchPoint& point)
{
    uint_fast16_t x = 0;
    uint_fast16_t y = 0;

    if (!display_.getTouch(&x, &y))
    {
        return false;
    }

    point.x = static_cast<int32_t>(x);
    point.y = static_cast<int32_t>(y);

    return true;
}

void Display::drawTouchMarker(const TouchPoint& point)
{
    constexpr int32_t kMarkerRadius = 3;
    constexpr int32_t kMarkerLineLength = 7;

    // Draw a small crosshair marker. It intentionally stays on the screen,
    // because this makes touch mapping easier to verify during bring-up.
    display_.fillCircle(point.x, point.y, kMarkerRadius, TFT_YELLOW);

    display_.drawLine(
        point.x - kMarkerLineLength,
        point.y,
        point.x + kMarkerLineLength,
        point.y,
        TFT_WHITE);

    display_.drawLine(
        point.x,
        point.y - kMarkerLineLength,
        point.x,
        point.y + kMarkerLineLength,
        TFT_WHITE);
}

void Display::drawRgb565Bitmap(
    const int32_t x,
    const int32_t y,
    const int32_t width,
    const int32_t height,
    const uint16_t* pixels)
{
    if (pixels == nullptr)
    {
        return;
    }

    if (width <= 0 || height <= 0)
    {
        return;
    }

    display_.pushImage(x, y, width, height, pixels);
}

void Display::runColorTest()
{
    constexpr uint32_t kDelayMs = 700;

    // Full-screen validation sequence.
    // Each color must cover 100% of the display.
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

void Display::showSplashScreen()
{
    display_.fillScreen(TFT_BLACK);

    const int32_t centerX = width() / 2;
    const int32_t centerY = height() / 2;

    // Draw text relative to its center point.
    display_.setTextDatum(middle_center);

    display_.setTextColor(TFT_WHITE, TFT_BLACK);
    display_.setTextSize(4);
    display_.drawString("PIX", centerX, centerY - 70);

    display_.setTextColor(TFT_CYAN, TFT_BLACK);
    display_.setTextSize(2);
    display_.drawString("Workbench", centerX, centerY - 25);

    display_.setTextColor(TFT_GREEN, TFT_BLACK);
    display_.setTextSize(1);
    display_.drawString(pix::config::kFirmwareVersion, centerX, centerY + 20);

    display_.setTextColor(TFT_DARKGREY, TFT_BLACK);
    display_.setTextSize(1);
    display_.drawString(pix::config::kMilestoneName, centerX, centerY + 45);
}

} // namespace pix::hal