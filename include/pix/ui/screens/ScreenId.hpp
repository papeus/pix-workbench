#pragma once

namespace pix::ui::screens
{

/**
 * @brief Logical identifiers for PIX UI screens.
 *
 * ScreenId is used by the GUI navigation layer to decide which screen should
 * be shown.
 *
 * This enum avoids passing raw numbers or string names between screens.
 * For example, this:
 *
 *     ScreenId::Tools
 *
 * is safer and clearer than:
 *
 *     1
 *     "tools"
 *
 * As PIX grows, every real screen should get its own ScreenId entry.
 */
enum class ScreenId
{
    Home,
    Tools,
    Notes,
    Settings,

    /**
     * @brief First real engineering tool screen.
     *
     * Opened from ToolsScreen after pressing the Ohm Law button.
     */
    OhmLawCalculator
};

} // namespace pix::ui::screens