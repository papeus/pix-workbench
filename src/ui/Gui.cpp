#include "pix/ui/Gui.hpp"

#include "pix/hal/Display.hpp"

#include <Arduino.h>

namespace pix::ui
{

namespace
{
Gui* activeGui = nullptr;
} // namespace

void Gui::begin(pix::hal::Display& display)
{
    display_ = &display;
    activeGui = this;

    lv_init();

    lv_disp_draw_buf_init(
        &drawBuffer_,
        drawBuffer1_,
        drawBuffer2_,
        kDrawBufferPixels);

    lv_disp_drv_init(&displayDriver_);

    displayDriver_.hor_res = display.width();
    displayDriver_.ver_res = display.height();
    displayDriver_.flush_cb = flushCallback;
    displayDriver_.draw_buf = &drawBuffer_;

    lv_disp_drv_register(&displayDriver_);

    lv_indev_drv_init(&inputDriver_);

    inputDriver_.type = LV_INDEV_TYPE_POINTER;
    inputDriver_.read_cb = touchCallback;

    lv_indev_drv_register(&inputDriver_);

    loadInitialScreen();

    initialized_ = true;
    lastTickTimeMs_ = millis();

    Serial.printf(
        "LVGL display and touch drivers registered: %ld x %ld\n",
        static_cast<long>(display.width()),
        static_cast<long>(display.height()));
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

void Gui::flushCallback(
    lv_disp_drv_t* driver,
    const lv_area_t* area,
    lv_color_t* colorMap)
{
    if (activeGui != nullptr)
    {
        activeGui->flushDisplay(area, colorMap);
    }

    lv_disp_flush_ready(driver);
}

void Gui::touchCallback(
    lv_indev_drv_t* driver,
    lv_indev_data_t* data)
{
    (void)driver;

    if (activeGui == nullptr)
    {
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    activeGui->readTouch(data);
}

void Gui::flushDisplay(
    const lv_area_t* area,
    lv_color_t* colorMap)
{
    if (display_ == nullptr)
    {
        return;
    }

    const int32_t x = area->x1;
    const int32_t y = area->y1;
    const int32_t width = area->x2 - area->x1 + 1;
    const int32_t height = area->y2 - area->y1 + 1;

    display_->drawRgb565Bitmap(
        x,
        y,
        width,
        height,
        reinterpret_cast<const uint16_t*>(colorMap));
}

void Gui::readTouch(lv_indev_data_t* data)
{
    if (display_ == nullptr)
    {
        data->state = LV_INDEV_STATE_REL;
        return;
    }

    pix::hal::TouchPoint touchPoint;

    if (display_->readTouch(touchPoint))
    {
        lastTouchPoint_.x = touchPoint.x;
        lastTouchPoint_.y = touchPoint.y;

        data->point = lastTouchPoint_;
        data->state = LV_INDEV_STATE_PR;

        return;
    }

    data->point = lastTouchPoint_;
    data->state = LV_INDEV_STATE_REL;
}

void Gui::loadInitialScreen()
{
    homeScreen_.create();
}

} // namespace pix::ui