#include "pix/ui/Gui.hpp"

#include <Arduino.h>
#include <lvgl.h>

namespace pix::ui
{

void Gui::begin()
{
    lv_init();

    initialized_ = true;
    lastTickTimeMs_ = millis();

    Serial.println("LVGL initialized");
}

void Gui::update()
{
    if (!initialized_)
    {
        return;
    }

    const uint32_t currentTimeMs = millis();
    const uint32_t elapsedTimeMs = currentTimeMs - lastTickTimeMs_;

    if (elapsedTimeMs > 0)
    {
        lv_tick_inc(elapsedTimeMs);
        lastTickTimeMs_ = currentTimeMs;
    }

    lv_timer_handler();
}

} // namespace pix::ui