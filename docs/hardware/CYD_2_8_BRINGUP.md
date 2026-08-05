# CYD 2.8 Hardware Bring-up

## Document Information

| Field | Value |
|-------|-------|
| Project | PIX Workbench |
| Version | v0.0.1 |
| Date | 2026-08-05 |
| Status | ✅ Passed |

---

# Hardware

| Parameter | Value |
|-----------|-------|
| Board | ARD-ESP32-TFT28 (Cheap Yellow Display 2.8") |
| MCU | ESP32-D0WD-V3 |
| CPU | Xtensa LX6 Dual-Core |
| CPU Frequency | 240 MHz |
| Flash | 4 MB |
| PSRAM | Not detected |
| Display | 240 × 320 TFT LCD |
| Touch | Not tested |
| USB | USB-C |
| Framework | Arduino |
| Build System | PlatformIO |

---

# Detected Hardware

```
Chip model: ESP32-D0WD-V3
Chip revision: 3
CPU frequency: 240 MHz
Flash size: 4194304 bytes
Free heap: 350724 bytes
```

---

# Memory Information

| Item | Value |
|------|-------|
| Flash | 4 194 304 bytes (4 MB) |
| Initial Free Heap | 350 724 bytes |

---

# Build Information

| Parameter | Value |
|-----------|-------|
| Framework | Arduino |
| Board | esp32dev |
| Platform | espressif32 |
| Monitor Speed | 115200 |

---

# Verification Checklist

- [x] Project builds successfully
- [x] Firmware uploads successfully
- [x] Serial communication works
- [x] ESP32 detected correctly
- [x] Chip revision identified
- [x] Flash detected correctly
- [x] Heartbeat running
- [x] Device stable for at least 5 minutes

---

# Notes

The board boots successfully using the default `esp32dev`
PlatformIO configuration.

No watchdog resets or unexpected crashes were observed during the initial
hardware bring-up.

The heartbeat task remained stable and the available heap memory
did not change during execution.

This confirms that the basic PlatformIO configuration is correct and can be
used as the foundation for the PIX Workbench firmware.

---

# Next Steps

- Detect LCD controller
- Detect touch controller
- Verify display driver
- Test LVGL
- Measure RAM usage with LVGL
- Create Hardware Abstraction Layer (HAL)