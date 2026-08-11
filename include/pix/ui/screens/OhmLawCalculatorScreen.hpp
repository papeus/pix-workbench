#pragma once

#include "pix/ui/screens/ScreenId.hpp"

#include <lvgl.h>

namespace pix::ui::screens
{

/**
 * @brief First real calculator screen in PIX Workbench.
 *
 * This screen demonstrates Ohm's law calculations using fixed demo values.
 *
 * In M10 we intentionally do not add text input yet. On a small embedded device
 * it is better to first prove that:
 *
 * - navigation works,
 * - calculation logic can be called from UI,
 * - result text can be updated,
 * - the screen can return to the Tools screen.
 *
 * User input and numeric keyboard will come in a later milestone.
 */
class OhmLawCalculatorScreen
{
public:
    using NavigationCallback = void (*)(ScreenId screenId, void* context);

    OhmLawCalculatorScreen() = default;
    ~OhmLawCalculatorScreen() = default;

    OhmLawCalculatorScreen(const OhmLawCalculatorScreen&) = delete;
    OhmLawCalculatorScreen& operator=(const OhmLawCalculatorScreen&) = delete;

    /**
     * @brief Create the Ohm Law calculator screen.
     *
     * @param navigationCallback Callback used to request screen navigation.
     * @param navigationContext User context passed back to the callback.
     *
     * @return Created LVGL screen object.
     */
    lv_obj_t* create(
        NavigationCallback navigationCallback,
        void* navigationContext);

private:
    static void calculateVoltageButtonEventCallback(lv_event_t* event);
    static void calculateCurrentButtonEventCallback(lv_event_t* event);
    static void calculateResistanceButtonEventCallback(lv_event_t* event);
    static void backButtonEventCallback(lv_event_t* event);

    lv_obj_t* createButton(
        lv_obj_t* parent,
        const char* text,
        int32_t yOffset,
        lv_event_cb_t eventCallback);

    void showVoltageResult();
    void showCurrentResult();
    void showResistanceResult();

    void requestBack();

    NavigationCallback navigationCallback_ = nullptr;
    void* navigationContext_ = nullptr;


    /**
     * @brief Label showing demo input values used by the selected calculation.
     *
     * In M10 the calculator does not have user input yet, so each button uses fixed
     * demo values. This label explains which values were used for the visible
     * result.
     */
    lv_obj_t* demoLabel_ = nullptr;

    /**
     * @brief Label updated after pressing calculation buttons.
     *
     * We keep the pointer because LVGL labels are objects created dynamically.
     * The screen needs this pointer later to change the visible text.
     */
    lv_obj_t* resultLabel_ = nullptr;
};

} // namespace pix::ui::screens