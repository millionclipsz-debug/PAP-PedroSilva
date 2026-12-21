#include "BoardDiagnostics.h"
#include <Wire.h>

namespace BoardDiagnostics {
void printBootInfo() {
    Serial.println();
    Serial.println(F("===================================="));
    Serial.println(F("             CRANET-C6"));
    Serial.println(F("         NETWORK DIAGNOSTICS"));
    Serial.println(F("===================================="));
    Serial.print(F("Chip: "));
    Serial.println(ESP.getChipModel());
    Serial.printf("Revision: %u\n", ESP.getChipRevision());
    Serial.printf("CPU: %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Flash: %lu bytes\n",
                  static_cast<unsigned long>(ESP.getFlashChipSize()));
    Serial.printf("Free heap: %lu bytes\n",
                  static_cast<unsigned long>(ESP.getFreeHeap()));
    Serial.println(F("------------------------------------"));
}

void scanI2C() {
    Serial.println(F("[I2C] Scanning bus..."));
    uint8_t found = 0;
    for (uint8_t address = 1; address < 127; ++address) {
        Wire.beginTransmission(address);
        if (Wire.endTransmission() == 0) {
            Serial.printf("[I2C] Device at 0x%02X\n", address);
            ++found;
        }
        delay(2);
    }
    Serial.printf("[I2C] %u device(s) found.\n", found);
}
}
