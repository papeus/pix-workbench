#pragma once

namespace pix::config
{

/**
 * @brief Project display name.
 *
 * Used on splash screens, diagnostics and documentation.
 */
inline constexpr const char* kProjectName = "PIX Workbench";

/**
 * @brief Current development firmware version.
 *
 * The "-dev" suffix means this is not a stable release yet.
 */
inline constexpr const char* kFirmwareVersion = "0.4.0-dev";

/**
 * @brief Current development milestone.
 */
inline constexpr const char* kMilestoneName = "M04 Display HAL Cleanup";

} // namespace pix::config