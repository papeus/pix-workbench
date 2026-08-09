#pragma once

#include <cstdint>

#include <lvgl.h>

namespace pix::hal
{
class Display;
} // namespace pix::hal

namespace pix::ui
{

/**
 * @brief LVGL runtime and display driver wrapper.
 *
 * This class owns the LVGL lifecycle:
 * - initialization,
 * - tick updates,
 * - timer handling,
 * - display buffer,
 * - display flush callback.
 */
class Gui
{
public:
    Gui() = default;
    ~Gui() = default;

    Gui(const Gui&) = delete;
    Gui& operator=(const Gui&) = delete;

    /**
     * @brief Initialize LVGL and register the display driver.
     *
     * @param display Display HAL used by LVGL to draw pixels.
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

    void flushDisplay(
        const lv_area_t* area,
        lv_color_t* colorMap);

    void createTestScreen();

    bool initialized_ = false;
    uint32_t lastTickTimeMs_ = 0;

    pix::hal::Display* display_ = nullptr;

    lv_disp_draw_buf_t drawBuffer_;
    lv_disp_drv_t displayDriver_;

    lv_color_t drawBuffer1_[kDrawBufferPixels];
    lv_color_t drawBuffer2_[kDrawBufferPixels];
};

} // namespace pix::ui