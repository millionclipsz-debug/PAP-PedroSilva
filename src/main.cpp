#include <Arduino.h>
#include "cranet_config.h"
#include "BoardDiagnostics.h"
#include "DisplayManager.h"
#include "StorageManager.h"

void setup() {
    Serial.begin(CranetConfig::SERIAL_BAUD);
    delay(700);

    BoardDiagnostics::printBootInfo();

    const bool oledOk = DisplayManager::begin();
    if (oledOk) {
        DisplayManager::showBootScreen("A iniciar diagnosticos...");
    }

    BoardDiagnostics::scanI2C();

    const bool sdOk = StorageManager::begin();

    Serial.println(F("------------------------------------"));
    Serial.printf("[RESULTADO] OLED: %s\n", oledOk ? "OK" : "FALHA");
    Serial.printf("[RESULTADO] microSD: %s\n", sdOk ? "OK" : "FALHA");
    Serial.println(F("[W5500] Integracao prevista para a proxima fase."));
    Serial.println(F("[SISTEMA] Bring-up concluido."));
    Serial.println(F("Pinout Waveshare N8-M revisto; confirmar ligacoes fisicas."));

    if (oledOk) {
        DisplayManager::showMessage(
            "CRANET-C6 / TESTE",
            sdOk ? "OLED: OK\nSD: OK\nW5500: pendente"
                 : "OLED: OK\nSD: falhou\nW5500: pendente"
        );
    }
}

void loop() {
    static uint32_t lastReport = 0;
    const uint32_t now = millis();

    if (now - lastReport >= 5000) {
        lastReport = now;
        Serial.printf("[HEARTBEAT] uptime=%lu s | heap=%u bytes\n",
                      static_cast<unsigned long>(now / 1000),
                      ESP.getFreeHeap());
    }

    delay(20);
}
