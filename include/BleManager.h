#pragma once
#include <Arduino.h>

namespace BleManager {
    void begin();
    bool scan(uint32_t durationMs = 5000);
    int deviceCount();
    String deviceName(int index);
    int deviceRssi(int index);
}
