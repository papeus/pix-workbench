#include "pix/ui/screens/OhmLawCalculatorScreen.hpp"

#include "pix/config/Version.hpp"
#include "pix/tools/OhmLaw.hpp"

#include <Arduino.h>

namespace pix::ui::screens
{

namespace
{

/**
 * @brief Demo current used by the voltage calculation.
 *
 * 0.02 A is equal to 20 mA.
 * This is a common LED-scale current, so it is useful for embedded examples.
 */
constexpr float kDemoCurrentA = 0.02F;

/**
 * @brief Demo resistance used by the voltage calculation.
 *
 * 330 ohm is a common resistor value often used with LEDs.
 */
constexpr float kDemoResistanceOhm = 330.0F;

/**
 * @brief Demo voltage used by current and resistance examples.
 */
constexpr float kDemoVoltageV = 5.0F;

/**
 * @brief Demo resistance used by current calculation.
 *
 * 1000 ohm gives:
 *
 *     5 V / 1000 ohm = 0.005 A = 5 mA
 */
constexpr float kDemoCurrentResistanceOhm = 1000.0F;

/**
 * @brief Demo current used by resistance calculation.
 *
 * 0.01 A is equal to 10 mA.
 */
constexpr float kDemoResistanceCurrentA = 0.01F;

} // namespace

lv_obj_t* OhmLawCalculatorScreen::create(
    const NavigationCallback navigationCallback,
    void* navigationContext)
{
    navigationCallback_ = navigationCallback;
    navigationContext_ = navigationContext;

    lv_obj_t* screen = lv_obj_create(nullptr);

    lv_obj_set_style_bg_color(screen, lv_color_hex(0x101820), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(screen, LV_OPA_COVER, LV_PART_MAIN);

    lv_obj_t* projectName = lv_label_create(screen);
    lv_label_set_text(projectName, pix::config::kProjectName);
    lv_obj_set_style_text_color(projectName, lv_color_hex(0xAAB7C4), LV_PART_MAIN);
    lv_obj_align(projectName, LV_ALIGN_TOP_MID, 0, 10);

    lv_obj_t* title = lv_label_create(screen);
    lv_label_set_text(title, "Ohm Law");
    lv_obj_set_style_text_color(title, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(title, &lv_font_montserrat_16, LV_PART_MAIN);
    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 36);

    lv_obj_t* formula = lv_label_create(screen);
    lv_label_set_text(formula, "V = I x R");
    lv_obj_set_style_text_color(formula, lv_color_hex(0x00D1FF), LV_PART_MAIN);
    lv_obj_align(formula, LV_ALIGN_TOP_MID, 0, 62);

    demoLabel_ = lv_label_create(screen);
    lv_label_set_text(demoLabel_, "Demo: select calculation");
    lv_obj_set_style_text_color(demoLabel_, lv_color_hex(0xAAB7C4), LV_PART_MAIN);

    // This label shows the input values used by the selected demo calculation.
    // It replaces the old static "Demo values" text, because a static label was
    // confusing: it looked like it should change, but it never did.
    lv_obj_align(demoLabel_, LV_ALIGN_TOP_MID, 0, 84);

    resultLabel_ = lv_label_create(screen);
    lv_label_set_text(resultLabel_, "Result: press button");
    lv_obj_set_style_text_color(resultLabel_, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    // The result label is placed below the demo input label.
    // On the CYD screen we keep both labels short to avoid overlapping buttons.
    lv_obj_align(resultLabel_, LV_ALIGN_TOP_MID, 0, 106);

    createButton(screen, "Calc Voltage", -28, calculateVoltageButtonEventCallback);
    createButton(screen, "Calc Current", 18, calculateCurrentButtonEventCallback);
    createButton(screen, "Calc Resist.", 64, calculateResistanceButtonEventCallback);
    createButton(screen, "Back", 110, backButtonEventCallback);

    Serial.println("Ohm Law calculator screen created");

    return screen;
}

lv_obj_t* OhmLawCalculatorScreen::createButton(
    lv_obj_t* parent,
    const char* text,
    const int32_t yOffset,
    lv_event_cb_t eventCallback)
{
    lv_obj_t* button = lv_btn_create(parent);

    lv_obj_set_size(button, 155, 38);
    lv_obj_align(button, LV_ALIGN_CENTER, 0, yOffset);

    // LVGL uses C-style callbacks, so the callback itself must be static.
    // To still reach this C++ object, we pass "this" as LVGL user data.
    //
    // Later, inside the callback, lv_event_get_user_data(event) gives us this
    // exact OhmLawCalculatorScreen instance back.
    lv_obj_add_event_cb(button, eventCallback, LV_EVENT_CLICKED, this);

    lv_obj_t* label = lv_label_create(button);
    lv_label_set_text(label, text);
    lv_obj_center(label);

    return button;
}

void OhmLawCalculatorScreen::calculateVoltageButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<OhmLawCalculatorScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->showVoltageResult();
    }
}

void OhmLawCalculatorScreen::calculateCurrentButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<OhmLawCalculatorScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->showCurrentResult();
    }
}

void OhmLawCalculatorScreen::calculateResistanceButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<OhmLawCalculatorScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->showResistanceResult();
    }
}

void OhmLawCalculatorScreen::backButtonEventCallback(lv_event_t* event)
{
    if (lv_event_get_code(event) != LV_EVENT_CLICKED)
    {
        return;
    }

    auto* screen = static_cast<OhmLawCalculatorScreen*>(lv_event_get_user_data(event));

    if (screen != nullptr)
    {
        screen->requestBack();
    }
}

void OhmLawCalculatorScreen::showVoltageResult()
{
    const float voltageV = pix::tools::OhmLaw::calculateVoltage(
        kDemoCurrentA,
        kDemoResistanceOhm);

    if (demoLabel_ != nullptr)
    {
        // Show the exact demo inputs used for this calculation.
        // 0.02 A is shown as 20 mA because it is easier to read on the device.
        lv_label_set_text(demoLabel_, "Demo: I=20mA R=330ohm");
    }

    if (resultLabel_ != nullptr)
    {
        lv_label_set_text_fmt(
            resultLabel_,
            "Result: V=%.2fV",
            voltageV);
    }

    Serial.printf(
        "Ohm Law result: voltage = %.2f V\n",
        voltageV);
}

void OhmLawCalculatorScreen::showCurrentResult()
{
    const float currentA = pix::tools::OhmLaw::calculateCurrent(
        kDemoVoltageV,
        kDemoCurrentResistanceOhm);

    if (demoLabel_ != nullptr)
    {
        lv_label_set_text(demoLabel_, "Demo: V=5V R=1000ohm");
    }

    if (resultLabel_ != nullptr)
    {
        lv_label_set_text_fmt(
            resultLabel_,
            "Result: I=%.3fA",
            currentA);
    }

    Serial.printf(
        "Ohm Law result: current = %.3f A\n",
        currentA);
}

void OhmLawCalculatorScreen::showResistanceResult()
{
    const float resistanceOhm = pix::tools::OhmLaw::calculateResistance(
        kDemoVoltageV,
        kDemoResistanceCurrentA);

    if (resultLabel_ != nullptr)
    {
        lv_label_set_text_fmt(
            resultLabel_,
            "R = %.1f ohm",
            resistanceOhm);
    }

    Serial.printf(
        "Ohm Law result: resistance = %.1f ohm\n",
        resistanceOhm);
}

void OhmLawCalculatorScreen::requestBack()
{
    if (navigationCallback_ != nullptr)
    {
        // Back returns to Tools, not Home, because this calculator was opened
        // from the Tools screen.
        navigationCallback_(ScreenId::Tools, navigationContext_);
    }
}

} // namespace pix::ui::screens