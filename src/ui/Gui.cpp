#include "pix/ui/Gui.hpp"

#include "pix/config/Version.hpp"
#include "pix/hal/Display.hpp"

#include <Arduino.h>

#include <cstdio>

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

    createTestScreen();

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

void Gui::buttonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* gui = static_cast<Gui*>(lv_event_get_user_data(event));

    if (gui == nullptr)
    {
        return;
    }

    gui->handleButtonClicked();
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

void Gui::createTestScreen()
{
    lv_obj_t* screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, pix::config::kProjectName);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 28);

    lv_obj_t* version = lv_label_create(screen);
    lv_label_set_text(version, pix::config::kFirmwareVersion);
    lv_obj_set_style_text_color(version, lv_color_hex(0xAAB7C4), LV_PART_MAIN);
    lv_obj_align(version, LV_ALIGN_TOP_MID, 0, 55);

    lv_obj_t* milestone = lv_label_create(screen);
    lv_label_set_text(milestone, pix::config::kMilestoneName);
    lv_obj_set_style_text_color(milestone, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(milestone, LV_ALIGN_TOP_MID, 0, 78);

    statusLabel_ = lv_label_create(screen);
    lv_label_set_text(statusLabel_, "LVGL display + touch OK");
    lv_obj_set_style_text_color(statusLabel_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(statusLabel_, LV_ALIGN_CENTER, 0, -15);

    lv_obj_t* button = lv_btn_create(screen);
    lv_obj_set_size(button, 150, 45);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, 50);
    lv_obj_add_event_cb(button, buttonEventCallback, LV_EVENT_CLICKED, this);

    lv_obj_t* buttonLabel = lv_label_create(button);
    lv_label_set_text(buttonLabel, "Tap M06");
    lv_obj_center(buttonLabel);

    lv_scr_load(screen);
}

void Gui::handleButtonClicked()
{
    ++buttonPressCount_;

    char text[48];
    std::snprintf(
        text,
        sizeof(text),
        "Touch OK: %lu",
        static_cast<unsigned long>(buttonPressCount_));

    if (statusLabel_ != nullptr)
    {
        lv_label_set_text(statusLabel_, text);
    }

    Serial.printf(
        "LVGL button clicked: %lu\n",
        static_cast<unsigned long>(buttonPressCount_));
}

} // namespace pix::ui