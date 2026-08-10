#include "pix/ui/screens/HomeScreen.hpp"

#include "pix/config/Version.hpp"

#include <Arduino.h>

namespace pix::ui::screens
{

lv_obj_t* HomeScreen::create(
    const NavigationCallback navigationCallback,
    void* navigationContext)
{
    navigationCallback_ = navigationCallback;
    navigationContext_ = navigationContext;

    lv_obj_t* screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, pix::config::kProjectName);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 18);

    lv_obj_t* version = lv_label_create(screen);
    lv_label_set_text(version, pix::config::kFirmwareVersion);
    lv_obj_set_style_text_color(version, lv_color_hex(0xAAB7C4), LV_PART_MAIN);
    lv_obj_align(version, LV_ALIGN_TOP_MID, 0, 43);

    lv_obj_t* milestone = lv_label_create(screen);
    lv_label_set_text(milestone, pix::config::kMilestoneName);
    lv_obj_set_style_text_color(milestone, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(milestone, LV_ALIGN_TOP_MID, 0, 65);

    lv_obj_t* statusLabel = lv_label_create(screen);
    lv_label_set_text(statusLabel, "Status: Ready");
    lv_obj_set_style_text_color(statusLabel, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(statusLabel, LV_ALIGN_TOP_MID, 0, 95);

    createMenuButton(screen, "Tools", -25, toolsButtonEventCallback);
    createMenuButton(screen, "Notes", 30, notesButtonEventCallback);
    createMenuButton(screen, "Settings", 85, settingsButtonEventCallback);

    Serial.println("Home screen created");

    return screen;
}

lv_obj_t* HomeScreen::createMenuButton(
    lv_obj_t* parent,
    const char* text,
    const int32_t yOffset,
    lv_event_cb_t eventCallback)
{
    lv_obj_t* button = lv_btn_create(parent);

    lv_obj_set_size(button, 150, 42);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, yOffset);

    // The HomeScreen instance is passed as user data, so the static callback
    // can request navigation through the correct object.
    lv_obj_add_event_cb(button, eventCallback, LV_EVENT_CLICKED, this);

    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    return button;
}

void HomeScreen::toolsButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<HomeScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestNavigation(ScreenId::Tools);
    }
}

void HomeScreen::notesButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<HomeScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestNavigation(ScreenId::Notes);
    }
}

void HomeScreen::settingsButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<HomeScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestNavigation(ScreenId::Settings);
    }
}

void HomeScreen::requestNavigation(const ScreenId screenId)
{
    if (navigationCallback_ != nullptr)
    {
        navigationCallback_(screenId, navigationContext_);
    }
}

} // namespace pix::ui::screens