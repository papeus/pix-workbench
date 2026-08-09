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

    createTestScreen();

    initialized_ = true;
    lastTickTimeMs_ = millis();

    Serial.printf(
        "LVGL display driver registered: %ld x %ld\n",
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

void Gui::createTestScreen()
{
    lv_obj_t* screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, "PIX Workbench");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 35);

    lv_obj_t* status = lv_label_create(screen);
    lv_label_set_text(status, "LVGL display driver OK");
    lv_obj_set_style_text_color(status, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(status, LV_ALIGN_CENTER, 0, -20);

    lv_obj_t* button = lv_btn_create(screen);
    lv_obj_set_size(button, 150, 45);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, 45);

    lv_obj_t* buttonLabel = lv_label_create(button);
    lv_label_set_text(buttonLabel, "M06");
    lv_obj_center(buttonLabel);

    lv_scr_load(screen);
}

} // namespace pix::ui