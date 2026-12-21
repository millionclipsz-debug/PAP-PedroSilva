#pragma once
#include <Arduino.h>

namespace WifiManager {
    void begin();
    bool scan();
    int networkCount();
    String networkName(int index);
    int networkRssi(int index);
    bool isScanning();
}
