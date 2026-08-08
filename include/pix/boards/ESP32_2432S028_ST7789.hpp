#pragma once

#include <LovyanGFX.hpp>
#include <driver/spi_master.h>

namespace pix::boards
{

/**
 * @brief LovyanGFX configuration for ESP32_2432S028 CYD boards
 *        equipped with an ST7789-based 240x320 TFT panel.
 *
 * This configuration targets the newer CYD revision with both USB-C
 * and microUSB connectors. Older boards may use an ILI9341 panel instead.
 */
class ESP32_2432S028_ST7789 : public lgfx::LGFX_Device
{
public:
    ESP32_2432S028_ST7789()
    {
        configureBus();
        configurePanel();
        configureBacklight();
        configureTouch();


        setPanel(&panel_);
    }

private:
    void configureBus()
    {
        auto cfg = bus_.config();

        // CYD LCD is connected to the ESP32 HSPI peripheral.
        // Pins match the common ESP32_2432S028 display bus mapping.
        cfg.spi_host = HSPI_HOST;
        cfg.spi_mode = 3;

        // 40 MHz is commonly stable for TFT writes on ESP32.
        // Read speed is lower for better signal reliability.
        cfg.freq_write = 40000000;
        cfg.freq_read = 16000000;

        cfg.spi_3wire = false;
        cfg.use_lock = true;
        cfg.dma_channel = 1;

        cfg.pin_sclk = 14;
        cfg.pin_mosi = 13;
        cfg.pin_miso = 12;
        cfg.pin_dc = 2;

        bus_.config(cfg);
        panel_.setBus(&bus_);
    }

    void configurePanel()
    {
        auto cfg = panel_.config();

        // LCD chip select pin.
        cfg.pin_cs = 15;

        // No dedicated reset or busy pin is exposed on this board.
        cfg.pin_rst = -1;
        cfg.pin_busy = -1;

        // Physical TFT resolution.
        cfg.memory_width = 240;
        cfg.memory_height = 320;
        cfg.panel_width = 240;
        cfg.panel_height = 320;

        // Offsets may need adjustment on some ST7789 panel revisions.
        cfg.offset_x = 0;
        cfg.offset_y = 0;
        cfg.offset_rotation = 0;

        // ST7789 panels often require color inversion.
        // If colors look washed out or inverted, this is the first setting to test.
        cfg.invert = false;

        cfg.readable = false;
        cfg.rgb_order = false;
        cfg.dlen_16bit = false;
        cfg.bus_shared = false;

        panel_.config(cfg);
    }

    void configureBacklight()
    {
        auto cfg = backlight_.config();

        // Display backlight PWM pin on ESP32_2432S028.
        cfg.pin_bl = 21;
        cfg.invert = false;
        cfg.freq = 44100;
        cfg.pwm_channel = 7;

        backlight_.config(cfg);
        panel_.setLight(&backlight_);
    }

    void configureTouch()
{
    auto cfg = touch_.config();

    // CYD 2.8 commonly uses a separate SPI bus for the XPT2046 touch controller.
    // These pins match the typical ESP32_2432S028 touch wiring.
    cfg.spi_host = VSPI_HOST;
    cfg.freq = 1000000;

    cfg.pin_sclk = 25;
    cfg.pin_mosi = 32;
    cfg.pin_miso = 39;
    cfg.pin_cs = 33;
    cfg.pin_int = 36;

    // Initial raw calibration range.
    // We will verify and adjust these values during the touch bring-up test.
    cfg.x_min = 200;
    cfg.x_max = 3900;
    cfg.y_min = 200;
    cfg.y_max = 3900;

    cfg.bus_shared = false;
    cfg.offset_rotation = 0;

    touch_.config(cfg);
    panel_.setTouch(&touch_);
}

    lgfx::Bus_SPI bus_;
    lgfx::Panel_ST7789 panel_;
    lgfx::Light_PWM backlight_;
    lgfx::Touch_XPT2046 touch_;
};

} // namespace pix::boards