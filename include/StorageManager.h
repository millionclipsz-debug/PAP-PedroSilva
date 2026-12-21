#pragma once
#include <Arduino.h>

namespace StorageManager {
    bool begin();
    bool isAvailable();
    bool appendLog(const String& message);
}
