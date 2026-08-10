#pragma once

#include "pix/ui/screens/ScreenId.hpp"

#include <lvgl.h>

namespace pix::ui::screens
{

/**
 * @brief First PIX home screen.
 *
 * HomeScreen owns the main menu layout. It does not perform navigation directly.
 * Instead, it reports requested screen changes through a callback.
 */
class HomeScreen
{
public:
    using NavigationCallback = void (*)(ScreenId screenId, void* context);

    HomeScreen() = default;
    ~HomeScreen() = default;

    HomeScreen(const HomeScreen&) = delete;
    HomeScreen& operator=(const HomeScreen&) = delete;

    /**
     * @brief Create the home screen.
     *
     * @param navigationCallback Callback used to request screen navigation.
     * @param navigationContext User context passed back to the callback.
     *
     * @return Created LVGL screen object.
     */
    lv_obj_t* create(
        NavigationCallback navigationCallback,
        void* navigationContext);

private:
    static void toolsButtonEventCallback(lv_event_t* event);
    static void notesButtonEventCallback(lv_event_t* event);
    static void settingsButtonEventCallback(lv_event_t* event);

    lv_obj_t* createMenuButton(
        lv_obj_t* parent,
        const char* text,
        int32_t yOffset,
        lv_event_cb_t eventCallback);

    void requestNavigation(ScreenId screenId);

    NavigationCallback navigationCallback_ = nullptr;
    void* navigationContext_ = nullptr;
};

} // namespace pix::ui::screens