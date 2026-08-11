#pragma once

#include "pix/ui/screens/HomeScreen.hpp"
#include "pix/ui/screens/PlaceholderScreen.hpp"
#include "pix/ui/screens/ScreenId.hpp"
#include "pix/ui/screens/ToolsScreen.hpp"
#include "pix/ui/screens/OhmLawCalculatorScreen.hpp"

#include <cstdint>

#include <lvgl.h>

namespace pix::hal
{
class Display;
} // namespace pix::hal

namespace pix::ui
{

/**
 * @brief LVGL runtime, display driver, touch input and screen navigation wrapper.
 *
 * Gui owns the LVGL runtime and decides which screen is currently visible.
 * Individual screens own only their layout and report navigation requests
 * back to Gui through callbacks.
 */
class Gui
{
public:
    Gui() = default;
    ~Gui() = default;

    Gui(const Gui&) = delete;
    Gui& operator=(const Gui&) = delete;

    /**
     * @brief Initialize LVGL and register display/touch drivers.
     *
     * @param display Display HAL used by LVGL to draw pixels and read touch.
     */
    void begin(pix::hal::Display& display);

    /**
     * @brief Update LVGL timers and internal tasks.
     *
     * This method should be called repeatedly from the main application loop.
     */
    void update();

private:
    static constexpr uint32_t kDrawBufferLines = 20;
    static constexpr uint32_t kMaxDisplayWidth = 320;
    static constexpr uint32_t kDrawBufferPixels = kMaxDisplayWidth * kDrawBufferLines;

    static void flushCallback(
        lv_disp_drv_t* driver,
        const lv_area_t* area,
        lv_color_t* colorMap);

    static void touchCallback(
        lv_indev_drv_t* driver,
        lv_indev_data_t* data);

    static void navigationCallback(
        pix::ui::screens::ScreenId screenId,
        void* context);

    void flushDisplay(
        const lv_area_t* area,
        lv_color_t* colorMap);

    void readTouch(lv_indev_data_t* data);

    void navigateTo(pix::ui::screens::ScreenId screenId);

    void loadScreen(lv_obj_t* screen);

    const char* screenName(pix::ui::screens::ScreenId screenId) const;

    bool initialized_ = false;
    uint32_t lastTickTimeMs_ = 0;

    pix::hal::Display* display_ = nullptr;

    lv_point_t lastTouchPoint_ = {0, 0};

    lv_disp_draw_buf_t drawBuffer_;
    lv_disp_drv_t displayDriver_;
    lv_indev_drv_t inputDriver_;

    lv_color_t drawBuffer1_[kDrawBufferPixels];
    lv_color_t drawBuffer2_[kDrawBufferPixels];

    lv_obj_t* currentScreen_ = nullptr;

    pix::ui::screens::HomeScreen homeScreen_;
    pix::ui::screens::PlaceholderScreen placeholderScreen_;
    pix::ui::screens::ToolsScreen toolsScreen_;
    pix::ui::screens::OhmLawCalculatorScreen ohmLawCalculatorScreen_;
};

} // namespace pix::ui