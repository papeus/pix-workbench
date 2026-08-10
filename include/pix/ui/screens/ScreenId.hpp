#pragma once

namespace pix::ui::screens
{

/**
 * @brief Logical identifiers for PIX UI screens.
 *
 * ScreenId is used by the GUI navigation layer to decide which screen should
 * be shown. Using an enum is safer and more readable than passing raw numbers
 * or string names between screens.
 */
enum class ScreenId
{
    Home,
    Tools,
    Notes,
    Settings
};

} // namespace pix::ui::screens