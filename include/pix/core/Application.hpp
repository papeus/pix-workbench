#pragma once

#include "pix/hal/Display.hpp"
#include "pix/ui/Gui.hpp"

namespace pix::core
{

/**
 * @brief Main PIX firmware application.
 *
 * The Application class owns the high-level firmware lifecycle:
 * startup initialization and periodic updates.
 */
class Application
{
public:
    Application() = default;
    ~Application() = default;

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;

    /**
     * @brief Initialize PIX firmware.
     */
    void begin();

    /**
     * @brief Periodic firmware update called from Arduino loop().
     */
    void update();

private:
    void printSystemInformation();

    pix::hal::Display display_;
    pix::ui::Gui gui_;
};

} // namespace pix::core