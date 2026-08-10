#include "pix/ui/screens/PlaceholderScreen.hpp"

#include "pix/config/Version.hpp"

namespace pix::ui::screens
{

lv_obj_t* PlaceholderScreen::create(
    const char* title,
    const char* subtitle,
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
    lv_obj_align(projectName, LV_ALIGN_TOP_MID, 0, 18);

    lv_obj_t* screenTitle = lv_label_create(screen);
    lv_label_set_text(screenTitle, title);
    lv_obj_set_style_text_color(screenTitle, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(screenTitle, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(screenTitle, LV_ALIGN_TOP_MID, 0, 55);

    lv_obj_t* subtitleLabel = lv_label_create(screen);
    lv_label_set_text(subtitleLabel, subtitle);
    lv_obj_set_style_text_color(subtitleLabel, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(subtitleLabel, LV_ALIGN_CENTER, 0, -10);

    lv_obj_t* backButton = lv_btn_create(screen);
    lv_obj_set_size(backButton, 150, 45);
    lv_obj_align(backButton, LV_ALIGN_CENTER, 0, 60);

    // The PlaceholderScreen instance is passed as user data, so the static
    // LVGL callback can call requestBack() on the correct object.
    lv_obj_add_event_cb(backButton, backButtonEventCallback, LV_EVENT_CLICKED, this);

    lv_obj_t* backLabel = lv_label_create(backButton);
    lv_label_set_text(backLabel, "Back");
    lv_obj_center(backLabel);

    return screen;
}

void PlaceholderScreen::backButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<PlaceholderScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestBack();
    }
}

void PlaceholderScreen::requestBack()
{
    if (navigationCallback_ != nullptr)
    {
        navigationCallback_(ScreenId::Home, navigationContext_);
    }
}

} // namespace pix::ui::screens