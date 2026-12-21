#include <Arduino.h>
#include "cranet_config.h"
#include "BoardDiagnostics.h"
#include "DisplayManager.h"
#include "StorageManager.h"
#include "EthernetManager.h"
#include "WifiManager.h"
#include "InputManager.h"

DisplayManager::Screen currentScreen = DisplayManager::DASHBOARD;
bool oledOk = false;
bool sdOk = false;
bool ethOk = false;
uint32_t lastRefresh = 0;
uint32_t lastHeartbeat = 0;

void renderCurrentScreen() {
    DisplayManager::render(currentScreen, ethOk, EthernetManager::hasLink(),
        ethOk ? EthernetManager::statusText().substring(4) : String("--"),
        sdOk, WifiManager::networkCount(), millis() / 1000, ESP.getFreeHeap());
}

void handleInput(char key) {
    if (key >= '1' && key <= '5') {
        currentScreen = static_cast<DisplayManager::Screen>(key - '1');
    } else if (key == 'n' || key == 'N') {
        currentScreen = static_cast<DisplayManager::Screen>(
            (currentScreen + 1) % DisplayManager::SCREEN_COUNT);
    } else if (key == 'p' || key == 'P') {
        currentScreen = static_cast<DisplayManager::Screen>(
            (currentScreen + DisplayManager::SCREEN_COUNT - 1) %
            DisplayManager::SCREEN_COUNT);
    } else if (key == 'w' || key == 'W') {
        WifiManager::scan();
        currentScreen = DisplayManager::WIFI;
    } else if (key == 'r' || key == 'R') {
        renderCurrentScreen();
    }
    renderCurrentScreen();
}

void setup() {
    Serial.begin(CranetConfig::SERIAL_BAUD);
    delay(700);
    BoardDiagnostics::printBootInfo();

    oledOk = DisplayManager::begin();
    if (oledOk) DisplayManager::showBootScreen("A iniciar modulos...");

    BoardDiagnostics::scanI2C();

    // SPI bus is initialized once by SD; W5500 uses its own CS on same bus.
    sdOk = StorageManager::begin();
    ethOk = EthernetManager::begin();
    WifiManager::begin();
    InputManager::begin();

    Serial.println(F("------------------------------------"));
    Serial.printf("[BOOT] OLED: %s | SD: %s | W5500: %s\n",
        oledOk ? "OK" : "FALHA", sdOk ? "OK" : "FALHA",
        ethOk ? "OK" : "SEM LINK/IP");
    Serial.println(F("[INPUT] Serial fallback ativo ate confirmar o teclado fisico."));
    StorageManager::appendLog(String("BOOT,OLED=") + oledOk +
        ",SD=" + sdOk + ",ETH=" + ethOk);

    renderCurrentScreen();
}

void loop() {
    EthernetManager::update();
    const char key = InputManager::poll();
    if (key) handleInput(key);

    const uint32_t now = millis();
    if (now - lastRefresh >= 1000) {
        lastRefresh = now;
        renderCurrentScreen();
    }

    if (now - lastHeartbeat >= 60000) {
        lastHeartbeat = now;
        StorageManager::appendLog(String("HEARTBEAT,heap=") + ESP.getFreeHeap() +
                                  ",eth=" + EthernetManager::statusText());
        Serial.printf("[SYSTEM] uptime=%lu s | heap=%u bytes\n",
            static_cast<unsigned long>(now / 1000), ESP.getFreeHeap());
    }
    delay(10);
}
