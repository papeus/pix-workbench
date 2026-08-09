#pragma once

#include <cstdint>

#include <lvgl.h>

namespace pix::ui::screens
{

/**
 * @brief First PIX home screen.
 *
 * This screen is intentionally simple. Its job is to verify that PIX can show
 * a structured LVGL screen with several touchable actions.
 *
 * Real navigation will be added in a future milestone.
 */
class HomeScreen
{
public:
    HomeScreen() = default;
    ~HomeScreen() = default;

    HomeScreen(const HomeScreen&) = delete;
    HomeScreen& operator=(const HomeScreen&) = delete;

    /**
     * @brief Create and load the home screen.
     */
    void create();

private:
    enum class Action
    {
        Tools,
        Notes,
        Settings
    };

    static void toolsButtonEventCallback(lv_event_t* event);
    static void notesButtonEventCallback(lv_event_t* event);
    static void settingsButtonEventCallback(lv_event_t* event);

    lv_obj_t* createMenuButton(
        lv_obj_t* parent,
        const char* text,
        int32_t yOffset,
        lv_event_cb_t eventCallback);

    void handleAction(Action action);

    const char* actionName(Action action) const;

    lv_obj_t* screen_ = nullptr;
    lv_obj_t* statusLabel_ = nullptr;

 
};

} // namespace pix::ui::screens