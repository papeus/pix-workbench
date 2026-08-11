#include "pix/ui/screens/ToolsScreen.hpp"

#include "pix/config/Version.hpp"

#include <Arduino.h>

namespace pix::ui::screens
{

lv_obj_t* ToolsScreen::create(
    const NavigationCallback navigationCallback,
    void* navigationContext)
{
    navigationCallback_ = navigationCallback;
    navigationContext_ = navigationContext;

    lv_obj_t* screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* projectName = lv_label_create(screen);
    lv_label_set_text(projectName, pix::config::kProjectName);
    lv_obj_set_style_text_color(projectName, lv_color_hex(0xAAB7C4), LV_PART_MAIN);
    lv_obj_align(projectName, LV_ALIGN_TOP_MID, 0, 15);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, "Tools");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 45);

    lv_obj_t* subtitle = lv_label_create(screen);
    lv_label_set_text(subtitle, "Engineering toolkit");
    lv_obj_set_style_text_color(subtitle, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(subtitle, LV_ALIGN_TOP_MID, 0, 70);

    statusLabel_ = lv_label_create(screen);
    lv_label_set_text(statusLabel_, "Status: Select tool");
    lv_obj_set_style_text_color(statusLabel_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_align(statusLabel_, LV_ALIGN_TOP_MID, 0, 95);

    createButton(screen, "Ohm Law", -25, ohmLawButtonEventCallback);
    createButton(screen, "Resistor Code", 20, resistorCodeButtonEventCallback);
    createButton(screen, "GPIO Helper", 65, gpioHelperButtonEventCallback);
    createButton(screen, "Back", 120, backButtonEventCallback);

    Serial.println("Tools screen created");

    return screen;
}

lv_obj_t* ToolsScreen::createButton(
    lv_obj_t* parent,
    const char* text,
    const int32_t yOffset,
    lv_event_cb_t eventCallback)
{
    lv_obj_t* button = lv_btn_create(parent);

    lv_obj_set_size(button, 155, 38);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, yOffset);

    // The ToolsScreen instance is passed as user data, so static LVGL
    // callbacks can call methods on the correct screen object.
    lv_obj_add_event_cb(button, eventCallback, LV_EVENT_CLICKED, this);

    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    return button;
}

void ToolsScreen::ohmLawButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<ToolsScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        // Ohm Law is now a real screen, so pressing this button no longer only
        // updates the local status label. It requests navigation to the
        // calculator screen.
        screen->requestNavigation(ScreenId::OhmLawCalculator);
    }
}

void ToolsScreen::resistorCodeButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<ToolsScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->handleToolSelected(ToolId::ResistorCode);
    }
}

void ToolsScreen::gpioHelperButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<ToolsScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->handleToolSelected(ToolId::GpioHelper);
    }
}

void ToolsScreen::backButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<ToolsScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestBack();
    }
}

void ToolsScreen::handleToolSelected(const ToolId toolId)
{
    const char* selectedToolName = toolName(toolId);

    if (statusLabel_ != nullptr)
    {
        lv_label_set_text_fmt(
            statusLabel_,
            "Selected tool: %s",
            selectedToolName);
    }

    Serial.printf("Tool selected: %s\n", selectedToolName);
}

void ToolsScreen::requestNavigation(const ScreenId screenId)
{
    if (navigationCallback_ != nullptr)
    {
        navigationCallback_(screenId, navigationContext_);
    }
}

void ToolsScreen::requestBack()
{
    if (navigationCallback_ != nullptr)
    {
        navigationCallback_(ScreenId::Home, navigationContext_);
    }
}

const char* ToolsScreen::toolName(const ToolId toolId) const
{
    switch (toolId)
    {
    case ToolId::OhmLaw:
        return "Ohm Law";

    case ToolId::ResistorCode:
        return "Resistor Code";

    case ToolId::GpioHelper:
        return "GPIO Helper";

    default:
        return "Unknown";
    }
}

} // namespace pix::ui::screens