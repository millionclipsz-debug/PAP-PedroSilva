#include <Arduino.h>
#include "cranet_config.h"
#include "BoardDiagnostics.h"
#include "DisplayManager.h"
#include "StorageManager.h"
#include "EthernetManager.h"

void setup() {
    Serial.begin(CranetConfig::SERIAL_BAUD);
    delay(700);

    BoardDiagnostics::printBootInfo();

    const bool oledOk = DisplayManager::begin();
    if (oledOk) DisplayManager::showBootScreen("A iniciar diagnosticos...");

    BoardDiagnostics::scanI2C();

    // A SD inicia primeiro; W5500 e SD partilham o mesmo bus SPI.
    const bool sdOk = StorageManager::begin();
    const bool ethOk = EthernetManager::begin();

    Serial.println(F("------------------------------------"));
    Serial.printf("[RESULTADO] OLED: %s\n", oledOk ? "OK" : "FALHA");
    Serial.printf("[RESULTADO] microSD: %s\n", sdOk ? "OK" : "FALHA");
    Serial.printf("[RESULTADO] W5500: %s\n", ethOk ? "OK" : "FALHA/SEM LINK"));
    Serial.println(F("[SISTEMA] Bring-up concluido; validar em hardware real."));

    if (oledOk) {
        String summary = String("OLED: ") + (oledOk ? "OK" : "falhou");
        summary += String("\nSD: ") + (sdOk ? "OK" : "falhou");
        summary += String("\nW5500: ") + (ethOk ? "OK" : "sem link/IP");
        DisplayManager::showMessage("CRANET-C6 / TESTE", summary.c_str());
    }
}

void loop() {
    static uint32_t lastReport = 0;
    const uint32_t now = millis();

    EthernetManager::update();

    if (now - lastReport >= 5000) {
        lastReport = now;
        Serial.printf("[HEARTBEAT] uptime=%lu s | heap=%u bytes | %s\n",
                      static_cast<unsigned long>(now / 1000),
                      ESP.getFreeHeap(),
                      EthernetManager::statusText().c_str());
    }
    delay(20);
}
