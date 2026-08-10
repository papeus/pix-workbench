#pragma once

#include "pix/ui/screens/ScreenId.hpp"

#include <lvgl.h>

namespace pix::ui::screens
{

/**
 * @brief Simple temporary screen used before real feature screens exist.
 *
 * PlaceholderScreen allows us to test screen navigation without implementing
 * the final Tools, Notes or Settings screens yet.
 */
class PlaceholderScreen
{
public:
    using NavigationCallback = void (*)(ScreenId screenId, void* context);

    PlaceholderScreen() = default;
    ~PlaceholderScreen() = default;

    PlaceholderScreen(const PlaceholderScreen&) = delete;
    PlaceholderScreen& operator=(const PlaceholderScreen&) = delete;

    /**
     * @brief Create a placeholder screen with a title and subtitle.
     *
     * @param title Main screen title.
     * @param subtitle Short description shown below the title.
     * @param navigationCallback Callback used to request screen navigation.
     * @param navigationContext User context passed back to the callback.
     *
     * @return Created LVGL screen object.
     */
    lv_obj_t* create(
        const char* title,
        const char* subtitle,
        NavigationCallback navigationCallback,
        void* navigationContext);

private:
    static void backButtonEventCallback(lv_event_t* event);

    void requestBack();

    NavigationCallback navigationCallback_ = nullptr;
    void* navigationContext_ = nullptr;
};

} // namespace pix::ui::screens