#include "pix/core/Application.hpp"

#include <Arduino.h>

namespace pix::core
{

namespace
{
constexpr uint32_t kSerialBaudRate = 115200;
constexpr uint32_t kStartupDelayMs = 500;
constexpr uint32_t kHeartbeatIntervalMs = 1000;
constexpr uint32_t kTouchLogIntervalMs = 150;

constexpr bool kDrawTouchMarkers = false;
constexpr bool kLogRawTouch = false;

// Keep enabled during display development.
// Later this will be disabled for normal product-like startup.
constexpr bool kRunDisplayColorTestOnBoot = false;

uint32_t lastHeartbeatTimeMs = 0;
uint32_t lastTouchLogTimeMs = 0;

} // namespace

void Application::begin()
{
    Serial.begin(kSerialBaudRate);
    delay(kStartupDelayMs);

    Serial.println();
    Serial.println("================================");
    Serial.println("PIX Workbench");
    Serial.println("Display HAL Cleanup build");
    Serial.println("================================");

    printSystemInformation();

    if (!display_.begin())
    {
        Serial.println("Display initialization failed");
        return;
    }

    if (kRunDisplayColorTestOnBoot)
    {
        display_.runColorTest();
    }

    display_.showSplashScreen();

    gui_.begin(display_);

    Serial.println("LVGL runtime started");
}

void Application::update()
{
    const uint32_t currentTimeMs = millis();

    gui_.update();

    if (kLogRawTouch)
    {
        pix::hal::TouchPoint touchPoint;

        if (display_.readTouch(touchPoint))
        {
            if (currentTimeMs - lastTouchLogTimeMs >= kTouchLogIntervalMs)
            {
                lastTouchLogTimeMs = currentTimeMs;

                Serial.printf(
                    "Touch: x=%ld y=%ld\n",
                    static_cast<long>(touchPoint.x),
                    static_cast<long>(touchPoint.y));

                if (kDrawTouchMarkers)
                {
                    display_.drawTouchMarker(touchPoint);
                }
            }
        }
    }

    if (currentTimeMs - lastHeartbeatTimeMs >= kHeartbeatIntervalMs)
    {
        lastHeartbeatTimeMs = currentTimeMs;

        Serial.printf(
            "PIX heartbeat | uptime: %lu ms | free heap: %u bytes\n",
            static_cast<unsigned long>(currentTimeMs),
            ESP.getFreeHeap());
    }
}

void Application::printSystemInformation()
{
    Serial.printf("Chip model: %s\n", ESP.getChipModel());
    Serial.printf("Chip revision: %u\n", ESP.getChipRevision());
    Serial.printf("CPU frequency: %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Flash size: %u bytes\n", ESP.getFlashChipSize());
    Serial.printf("Free heap: %u bytes\n", ESP.getFreeHeap());
}

} // namespace pix::core