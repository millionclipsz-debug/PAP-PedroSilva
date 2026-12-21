#pragma once
#include <Arduino.h>

namespace StorageManager {
    bool begin();
    bool isAvailable();
    uint32_t cardSizeMB();
    bool appendLog(const String& message);
}
