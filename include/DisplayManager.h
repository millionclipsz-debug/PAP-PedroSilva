#pragma once
#include <Arduino.h>

namespace DisplayManager {
    enum Screen : uint8_t { DASHBOARD, ETHERNET, WIFI, STORAGE, SYSTEM, SCREEN_COUNT };
    bool begin();
    void showBootScreen(const char* status);
    void showMessage(const char* title, const char* message);
    void render(Screen screen, bool ethernetReady, bool ethernetLink,
                const String& ip, bool sdReady, int wifiCount,
                uint32_t uptimeSeconds, uint32_t freeHeap);
}
