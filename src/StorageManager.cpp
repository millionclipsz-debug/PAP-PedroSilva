#include "StorageManager.h"
#include "cranet_config.h"
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <string.h>

namespace {
bool sdReady = false;
uint32_t sdCapacityMB = 0;

bool runReadWriteTest() {
    constexpr char testPath[] = "/cranet_sd_test.txt";
    constexpr char testData[] = "CRANET-C6-SD-OK";
    char readBack[sizeof(testData)] = {};

    SD.remove(testPath);
    File writeFile = SD.open(testPath, FILE_WRITE);
    if (!writeFile) return false;
    const size_t written = writeFile.write(
        reinterpret_cast<const uint8_t*>(testData), sizeof(testData) - 1);
    writeFile.flush();
    writeFile.close();

    File readFile = SD.open(testPath, FILE_READ);
    if (!readFile) {
        SD.remove(testPath);
        return false;
    }
    const size_t bytesRead = readFile.readBytes(readBack, sizeof(testData) - 1);
    readFile.close();

    const bool passed = written == sizeof(testData) - 1 &&
        bytesRead == sizeof(testData) - 1 &&
        memcmp(readBack, testData, sizeof(testData) - 1) == 0;
    SD.remove(testPath);
    Serial.printf("[SD] Teste de leitura/escrita: %s\n", passed ? "OK" : "FALHOU");
    return passed;
}
}

namespace StorageManager {
bool begin() {
    pinMode(CranetConfig::PIN_W5500_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_W5500_CS, HIGH);
    pinMode(CranetConfig::PIN_SD_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_SD_CS, HIGH);

    SPI.begin(CranetConfig::PIN_SPI_SCK,
              CranetConfig::PIN_SPI_MISO,
              CranetConfig::PIN_SPI_MOSI);

    sdReady = SD.begin(CranetConfig::PIN_SD_CS, SPI,
                       CranetConfig::SD_FREQUENCY_HZ);
    if (!sdReady) {
        sdCapacityMB = 0;
        Serial.println(F("[SD] Falha ao montar cartao. Verificar CS, fios e FAT16/FAT32."));
        return false;
    }

    sdCapacityMB = static_cast<uint32_t>(SD.cardSize() / (1024ULL * 1024ULL));
    Serial.printf("[SD] Capacidade: %lu MB\n", static_cast<unsigned long>(sdCapacityMB));

    if (!runReadWriteTest()) {
        Serial.println(F("[SD] Cartao montado, mas o teste de escrita/leitura falhou."));
        sdReady = false;
        return false;
    }
    Serial.println(F("[SD] Pronta."));
    return true;
}

bool isAvailable() { return sdReady; }
uint32_t cardSizeMB() { return sdCapacityMB; }

bool appendLog(const String& message) {
    if (!sdReady) return false;
    File file = SD.open("/cranet_log.txt", FILE_APPEND);
    if (!file) return false;
    file.printf("%lu,%s\n", static_cast<unsigned long>(millis()), message.c_str());
    file.flush();
    file.close();
    return true;
}
}
