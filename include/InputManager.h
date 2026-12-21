#pragma once
#include <Arduino.h>

namespace InputManager {
    void begin();
    // Serial fallback while the exact membrane keypad model/pinout is pending.
    // Keys: 1-6 select screens, n/p move, w scans Wi-Fi, b scans BLE, r redraws.
    char poll();
}
