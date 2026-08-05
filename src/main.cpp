#include <Arduino.h>

namespace
{
constexpr uint32_t kSerialBaudRate = 115200;
constexpr uint32_t kHeartbeatIntervalMs = 1000;

uint32_t lastHeartbeatTime = 0;
} // namespace

void setup()
{
    Serial.begin(kSerialBaudRate);
    delay(500);

    Serial.println();
    Serial.println("================================");
    Serial.println("PIX Workbench");
    Serial.println("Hardware bring-up build");
    Serial.println("================================");

    Serial.printf("Chip model: %s\n", ESP.getChipModel());
    Serial.printf("Chip revision: %u\n", ESP.getChipRevision());
    Serial.printf("CPU frequency: %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Flash size: %u bytes\n", ESP.getFlashChipSize());
    Serial.printf("Free heap: %u bytes\n", ESP.getFreeHeap());
}

void loop()
{
    const uint32_t currentTime = millis();

    if (currentTime - lastHeartbeatTime >= kHeartbeatIntervalMs)
    {
        lastHeartbeatTime = currentTime;

        Serial.printf(
            "PIX heartbeat | uptime: %lu ms | free heap: %u bytes\n",
            static_cast<unsigned long>(currentTime),
            ESP.getFreeHeap());
    }
}