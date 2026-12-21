#pragma once
#include <Arduino.h>

namespace EthernetManager {
    bool begin();
    void update();
    bool isReady();
    bool hasLink();
    String statusText();
    String ipText();
    String gatewayText();
    String subnetText();
    String dnsText();
}
