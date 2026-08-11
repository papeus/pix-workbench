#pragma once

#include "pix/ui/screens/ScreenId.hpp"

#include <cstdint>

#include <lvgl.h>

namespace pix::ui::screens
{

/**
 * @brief First structured Tools screen.
 *
 * ToolsScreen is the entry point for future engineering tools.
 * In this milestone, tool buttons only update the status label.
 * Real tool screens will be added in future sprints.
 */
class ToolsScreen
{
public:
    using NavigationCallback = void (*)(ScreenId screenId, void* context);

    ToolsScreen() = default;
    ~ToolsScreen() = default;

    ToolsScreen(const ToolsScreen&) = delete;
    ToolsScreen& operator=(const ToolsScreen&) = delete;

    /**
     * @brief Create the Tools screen.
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
    enum class ToolId
    {
        OhmLaw,
        ResistorCode,
        GpioHelper
    };

    static void ohmLawButtonEventCallback(lv_event_t* event);
    static void resistorCodeButtonEventCallback(lv_event_t* event);
    static void gpioHelperButtonEventCallback(lv_event_t* event);
    static void backButtonEventCallback(lv_event_t* event);

    lv_obj_t* createButton(
        lv_obj_t* parent,
        const char* text,
        int32_t yOffset,
        lv_event_cb_t eventCallback);

    void handleToolSelected(ToolId toolId);

    void requestNavigation(ScreenId screenId);
    
    void requestBack();

    const char* toolName(ToolId toolId) const;

    NavigationCallback navigationCallback_ = nullptr;
    void* navigationContext_ = nullptr;

    lv_obj_t* statusLabel_ = nullptr;
};

} // namespace pix::ui::screens