#include "StorageManager.h"
#include "cranet_config.h"
#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <string.h>

namespace {
bool sdReady = false;

bool runReadWriteTest() {
    constexpr char testPath[] = "/cranet_sd_test.txt";
    constexpr char testData[] = "CRANET-C6-SD-OK";
    char readBack[sizeof(testData)] = {};

    File writeFile = SD.open(testPath, FILE_WRITE);
    if (!writeFile) {
        Serial.println(F("[SD][TESTE] Nao foi possivel criar ficheiro."));
        return false;
    }

    const size_t written = writeFile.write(
        reinterpret_cast<const uint8_t*>(testData), sizeof(testData) - 1
    );
    writeFile.flush();
    writeFile.close();

    File readFile = SD.open(testPath, FILE_READ);
    if (!readFile) {
        Serial.println(F("[SD][TESTE] Nao foi possivel reabrir ficheiro."));
        SD.remove(testPath);
        return false;
    }

    const size_t bytesRead = readFile.readBytes(readBack, sizeof(testData) - 1);
    readFile.close();

    const bool passed =
        written == sizeof(testData) - 1 &&
        bytesRead == sizeof(testData) - 1 &&
        memcmp(readBack, testData, sizeof(testData) - 1) == 0;

    SD.remove(testPath);
    Serial.printf("[SD][TESTE] escrita=%u bytes | leitura=%u bytes | %s\n",
                  static_cast<unsigned>(written),
                  static_cast<unsigned>(bytesRead),
                  passed ? "PASSOU" : "FALHOU");
    return passed;
}
}

namespace StorageManager {
bool begin() {
    // Ambos os periféricos ficam deselecionados durante o arranque do SPI.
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
        Serial.println(F("[SD] Falha de inicializacao. Verificar alimentacao, fios, CS e FAT32."));
        return false;
    }

    Serial.printf("[SD] Cartao detetado. Capacidade: %llu MB\n",
                  SD.cardSize() / (1024ULL * 1024ULL));

    if (!runReadWriteTest()) {
        Serial.println(F("[SD] Cartao montado, mas o teste de escrita/leitura falhou."));
        sdReady = false;
        return false;
    }

    Serial.println(F("[SD] Inicializacao e teste de leitura/escrita OK."));
    return true;
}

bool isAvailable() { return sdReady; }
} // namespace StorageManager
