#include <Arduino.h>
#include "cranet_config.h"
#include "BoardDiagnostics.h"
#include "DisplayManager.h"
#include "StorageManager.h"
#include "EthernetManager.h"
#include "WifiManager.h"
#include "BleManager.h"
#include "InputManager.h"

DisplayManager::Screen currentScreen = DisplayManager::DASHBOARD;
bool oledOk = false;
bool sdOk = false;
bool ethOk = false;
uint32_t lastRefresh = 0;
uint32_t lastHeartbeat = 0;

void renderCurrentScreen() {
    const String status = EthernetManager::statusText();
    const String ip = (ethOk && status.length() > 4) ? status.substring(4) : String("--");
    DisplayManager::render(currentScreen, ethOk, EthernetManager::hasLink(),
        ip, sdOk, WifiManager::networkCount(), BleManager::deviceCount(),
        millis() / 1000, ESP.getFreeHeap());
}

void handleInput(char key) {
    if (key >= '1' && key <= '6') {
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
    } else if (key == 'b' || key == 'B') {
        BleManager::scan();
        currentScreen = DisplayManager::BLUETOOTH;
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

    // Todos os modulos ficam ligados: OLED em I2C; SD e W5500 no mesmo SPI.
    sdOk = StorageManager::begin();
    ethOk = EthernetManager::begin();
    WifiManager::begin();
    BleManager::begin();
    InputManager::begin();

    Serial.println(F("------------------------------------"));
    Serial.printf("[BOOT] OLED:%s SD:%s W5500:%s\n",
        oledOk ? "OK" : "FALHA", sdOk ? "OK" : "FALHA",
        ethOk ? "OK" : "SEM LINK/IP");
    Serial.println(F("[INPUT] 1-6 menus | n/p navegar | w Wi-Fi scan | b BLE scan"));
    StorageManager::appendLog(String("BOOT,OLED=") + oledOk +
        ",SD=" + sdOk + ",ETH=" + ethOk);
    renderCurrentScreen();
}

void loop() {
    EthernetManager::update();
    ethOk = EthernetManager::isReady();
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
