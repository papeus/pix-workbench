#pragma once

namespace pix::tools
{

/**
 * @brief Utility functions for Ohm's law calculations.
 *
 * Ohm's law describes the relationship between:
 *
 *     V = I * R
 *
 * where:
 * - V is voltage in volts,
 * - I is current in amperes,
 * - R is resistance in ohms.
 *
 * This module intentionally contains only calculation logic.
 * It does not know anything about LVGL, buttons, labels or screens.
 *
 * Keeping calculations separate from the UI makes the code easier to test,
 * reuse and understand.
 */
class OhmLaw
{
public:
    OhmLaw() = delete;
    ~OhmLaw() = delete;

    /**
     * @brief Calculate voltage from current and resistance.
     *
     * Formula:
     *
     *     voltage = current * resistance
     *
     * Example:
     *
     *     0.02 A * 330 ohm = 6.6 V
     *
     * @param currentA Current in amperes.
     * @param resistanceOhm Resistance in ohms.
     *
     * @return Voltage in volts.
     */
    static float calculateVoltage(
        float currentA,
        float resistanceOhm);

    /**
     * @brief Calculate current from voltage and resistance.
     *
     * Formula:
     *
     *     current = voltage / resistance
     *
     * The caller should ensure that resistance is not zero.
     *
     * @param voltageV Voltage in volts.
     * @param resistanceOhm Resistance in ohms.
     *
     * @return Current in amperes.
     */
    static float calculateCurrent(
        float voltageV,
        float resistanceOhm);

    /**
     * @brief Calculate resistance from voltage and current.
     *
     * Formula:
     *
     *     resistance = voltage / current
     *
     * The caller should ensure that current is not zero.
     *
     * @param voltageV Voltage in volts.
     * @param currentA Current in amperes.
     *
     * @return Resistance in ohms.
     */
    static float calculateResistance(
        float voltageV,
        float currentA);
};

} // namespace pix::tools