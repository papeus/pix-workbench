#pragma once

#include <cstdint>

namespace pix::ui
{

/**
 * @brief LVGL runtime wrapper.
 *
 * This class owns the basic LVGL lifecycle:
 * initialization, tick updates and periodic LVGL task handling.
 *
 * Display and touch drivers will be connected in later steps.
 */
class Gui
{
public:
    Gui() = default;
    ~Gui() = default;

    Gui(const Gui&) = delete;
    Gui& operator=(const Gui&) = delete;

    /**
     * @brief Initialize the LVGL runtime.
     */
    void begin();

    /**
     * @brief Update LVGL timers and internal tasks.
     *
     * This method should be called repeatedly from the main application loop.
     */
    void update();

private:
    bool initialized_ = false;
    uint32_t lastTickTimeMs_ = 0;
};

} // namespace pix::ui