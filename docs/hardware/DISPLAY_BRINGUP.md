# Display Bring-up

## Milestone

M03 — Display Foundation

## Status

Passed

## Target Board

| Item | Value |
|---|---|
| Board | ESP32_2432S028 |
| Common name | CYD 2.8 |
| Display module | TPM408-2.8 |
| USB ports | USB-C + microUSB |
| MCU module | ESP32-WROOM-32 |
| Display driver | ST7789 |
| Graphics library | LovyanGFX |
| Framework | Arduino |
| Build system | PlatformIO |

## Display Configuration

| Parameter | Value |
|---|---|
| Physical resolution | 240 × 320 |
| Orientation | Portrait |
| Color depth | 16-bit |
| SPI host | HSPI |
| SPI mode | 3 |
| Write frequency | 40 MHz |
| Read frequency | 16 MHz |
| Backlight control | PWM |

## LCD Pinout

| Signal | GPIO |
|---|---:|
| TFT SCLK | 14 |
| TFT MOSI | 13 |
| TFT MISO | 12 |
| TFT DC | 2 |
| TFT CS | 15 |
| TFT RESET | Not connected |
| Backlight | 21 |

## Verification Procedure

The display was tested using a full-screen color sequence:

1. Red
2. Green
3. Blue
4. White
5. Black

After the color test, the firmware displayed a PIX splash screen.

## Verification Result

| Check | Result |
|---|---|
| LovyanGFX initialization | Passed |
| Full red screen | Passed |
| Full green screen | Passed |
| Full blue screen | Passed |
| Full white screen | Passed |
| Full black screen | Passed |
| No ghosting artifacts | Passed |
| Splash screen displayed | Passed |
| Portrait orientation | Passed |
| Serial diagnostics | Passed |

## Notes

Earlier TFT_eSPI tests produced partial screen updates and persistent ghosting.
The issue was caused by an incompatible display configuration.

The working configuration uses the ST7789 panel driver through LovyanGFX.
This confirms that the tested ESP32_2432S028 board revision uses an
ST7789-compatible display configuration rather than the classic ILI9341
configuration often used by older CYD boards.

## Next Steps

- Keep LovyanGFX hidden behind the PIX display HAL.
- Add a cleaner splash screen layout.
- Add display diagnostics to the serial output.
- Prepare for touch bring-up in a later milestone.
- Integrate LVGL only after the display HAL is stable.