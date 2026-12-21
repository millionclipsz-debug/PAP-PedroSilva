#pragma once
#include <Arduino.h>

namespace DisplayManager {
    enum Screen : uint8_t {
        DASHBOARD,
        ETHERNET,
        WIFI,
        BLUETOOTH,
        STORAGE,
        SYSTEM,
        SCREEN_COUNT
    };

    bool begin();
    void showBootScreen(const char* status);
    void showMessage(const char* title, const char* message);
    void render(Screen screen,
                bool ethernetReady,
                bool ethernetLink,
                const String& ip,
                const String& gateway,
                const String& subnet,
                const String& dns,
                bool sdReady,
                uint32_t sdCapacityMB,
                int wifiCount,
                int bleCount,
                uint32_t uptimeSeconds,
                uint32_t freeHeap);
}
