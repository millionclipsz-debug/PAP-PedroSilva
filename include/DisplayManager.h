#pragma once

#include <Arduino.h>

namespace DisplayManager {
    bool begin();
    void showBootScreen(const char* status);
    void showMessage(const char* title, const char* message);
}
