#include "pix/ui/screens/HomeScreen.hpp"

#include "pix/config/Version.hpp"

#include <Arduino.h>



namespace pix::ui::screens
{

void HomeScreen::create()
{
    screen_ = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen_, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen_, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* title = lv_label_create(screen_);
    lv_label_set_text(title, pix::config::kProjectName);
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 18);

    lv_obj_t* version = lv_label_create(screen_);
    lv_label_set_text(version, pix::config::kFirmwareVersion);
    lv_obj_set_style_text_color(version, lv_color_hex(0xAAB7C4), LV_PART_MAIN);
    lv_obj_align(version, LV_ALIGN_TOP_MID, 0, 43);

    lv_obj_t* milestone = lv_label_create(screen_);
    lv_label_set_text(milestone, pix::config::kMilestoneName);
    lv_obj_set_style_text_color(milestone, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(milestone, LV_ALIGN_TOP_MID, 0, 65);

    statusLabel_ = lv_label_create(screen_);
    lv_label_set_text(statusLabel_, "Status: Ready");
    lv_obj_set_style_text_color(statusLabel_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(statusLabel_, LV_ALIGN_TOP_MID, 0, 95);

    createMenuButton(screen_, "Tools", -10, toolsButtonEventCallback);
    createMenuButton(screen_, "Notes", 40, notesButtonEventCallback);
    createMenuButton(screen_, "Settings", 90, settingsButtonEventCallback);

    lv_scr_load(screen_);

    Serial.println("Home screen loaded");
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
    // can call the correct object method.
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
        screen->handleAction(Action::Tools);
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
        screen->handleAction(Action::Notes);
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
        screen->handleAction(Action::Settings);
    }
}

void HomeScreen::handleAction(const Action action)
{
    const char* selectedActionName = actionName(action);

    if (statusLabel_ != nullptr)
    {
        lv_label_set_text_fmt(
            statusLabel_,
            "Selected: %s",
            selectedActionName);
    }

    Serial.printf(
        "Home action selected: %s\n",
        selectedActionName);
}

const char* HomeScreen::actionName(const Action action) const
{
    switch (action)
    {
    case Action::Tools:
        return "Tools";

    case Action::Notes:
        return "Notes";

    case Action::Settings:
        return "Settings";

    default:
        return "Unknown";
    }
}

} // namespace pix::ui::screens