#pragma once

#include <Arduino.h>

namespace EthernetManager {
    bool begin();
    void update();
    bool isReady();
    bool hasLink();
    String statusText();
}
