#include "BoardDiagnostics.h"
#include "cranet_config.h"
#include <Wire.h>

namespace BoardDiagnostics {

void printBootInfo() {
    Serial.println();
    Serial.println(F("===================================="));
    Serial.println(F("          CRANET-C6"));
    Serial.println(F("     Network Diagnostic Tool"));
    Serial.println(F("===================================="));
    Serial.printf("Chip: %s\n", ESP.getChipModel());
    Serial.printf("Revision: %u\n", ESP.getChipRevision());
    Serial.printf("CPU: %u MHz\n", ESP.getCpuFreqMHz());
    Serial.printf("Flash: %u bytes\n", ESP.getFlashChipSize());
    Serial.printf("Free heap: %u bytes\n", ESP.getFreeHeap());
    Serial.println(F("------------------------------------"));
}

void scanI2C() {
    Serial.println(F("[I2C] A procurar dispositivos..."));
    uint8_t found = 0;

    for (uint8_t address = 1; address < 127; ++address) {
        Wire.beginTransmission(address);
        const uint8_t error = Wire.endTransmission();

        if (error == 0) {
            Serial.printf("[I2C] Dispositivo encontrado: 0x%02X\n", address);
            ++found;
        }
        delay(2);
    }

    if (found == 0) {
        Serial.println(F("[I2C] Nenhum dispositivo respondeu."));
    } else {
        Serial.printf("[I2C] Total: %u dispositivo(s).\n", found);
    }
}

} // namespace BoardDiagnostics
