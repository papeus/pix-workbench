#pragma once

namespace pix::config
{

/**
 * @brief Project display name.
 *
 * Used on splash screens, diagnostics and documentation.
 */
constexpr const char* kProjectName = "PIX Workbench";

/**
 * @brief Current development firmware version.
 *
 * The "-dev" suffix means this is not a stable release yet.
 */
constexpr const char* kFirmwareVersion = "0.7.0-dev";

/**
 * @brief Current development milestone.
 */
constexpr const char* kMilestoneName = "M07 Home Screen Foundation";

} // namespace pix::config