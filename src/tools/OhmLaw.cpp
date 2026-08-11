#include "pix/tools/OhmLaw.hpp"

namespace pix::tools
{

float OhmLaw::calculateVoltage(
    const float currentA,
    const float resistanceOhm)
{
    // Ohm's law:
    //
    //     V = I * R
    //
    // The function does not perform unit conversion. The caller must pass:
    // - current in amperes,
    // - resistance in ohms.
    return currentA * resistanceOhm;
}

float OhmLaw::calculateCurrent(
    const float voltageV,
    const float resistanceOhm)
{
    // Ohm's law transformed to current:
    //
    //     I = V / R
    //
    // For M10 we keep this function simple because the UI will use safe,
    // predefined demo values. In a future milestone, when user input is added,
    // we will validate division by zero before calling this function.
    return voltageV / resistanceOhm;
}

float OhmLaw::calculateResistance(
    const float voltageV,
    const float currentA)
{
    // Ohm's law transformed to resistance:
    //
    //     R = V / I
    //
    // As with calculateCurrent(), input validation will become more important
    // when the user can type custom values on the device.
    return voltageV / currentA;
}

} // namespace pix::tools