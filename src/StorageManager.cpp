#include "StorageManager.h"
#include "cranet_config.h"
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>

namespace {
bool sdReady = false;
}

namespace StorageManager {

bool begin() {
    // O SPI será partilhado com o W5500. Cada periférico deve manter o CS
    // inativo quando o outro está a comunicar.
    pinMode(CranetConfig::PIN_W5500_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_W5500_CS, HIGH);
    pinMode(CranetConfig::PIN_SD_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_SD_CS, HIGH);

    SPI.begin(
        CranetConfig::PIN_SPI_SCK,
        CranetConfig::PIN_SPI_MISO,
        CranetConfig::PIN_SPI_MOSI
    );

    sdReady = SD.begin(
        CranetConfig::PIN_SD_CS,
        SPI,
        CranetConfig::SD_FREQUENCY_HZ
    );

    if (!sdReady) {
        Serial.println(F("[SD] Cartao nao inicializado (verificar cabos/CS/formato)."));
        return false;
    }

    Serial.printf("[SD] Cartao pronto. Tamanho: %llu MB\n",
                  SD.cardSize() / (1024ULL * 1024ULL));
    return true;
}

bool isAvailable() {
    return sdReady;
}

} // namespace StorageManager
