#include <Arduino.h>
#include "cranet_config.h"
#include "BoardDiagnostics.h"
#include "DisplayManager.h"
#include "StorageManager.h"
#include "EthernetManager.h"
#include "WifiManager.h"
#include "BleManager.h"
#include "InputManager.h"

namespace {
DisplayManager::Screen currentScreen = DisplayManager::DASHBOARD;
bool oledOk = false;
bool sdOk = false;
bool ethOk = false;
uint32_t lastRefresh = 0;
uint32_t lastHeartbeat = 0;

void renderCurrentScreen() {
    DisplayManager::render(
        currentScreen,
        ethOk,
        EthernetManager::hasLink(),
        EthernetManager::ipText(),
        EthernetManager::gatewayText(),
        EthernetManager::subnetText(),
        EthernetManager::dnsText(),
        sdOk,
        StorageManager::cardSizeMB(),
        WifiManager::networkCount(),
        BleManager::deviceCount(),
        millis() / 1000,
        ESP.getFreeHeap()
    );
}

String csvSafe(String value) {
    value.replace(",", "_");
    value.replace("\r", " ");
    value.replace("\n", " ");
    return value;
}

void logWifiResults() {
    for (int i = 0; i < WifiManager::networkCount(); ++i) {
        StorageManager::appendLog(String("WIFI,") +
            csvSafe(WifiManager::networkName(i)) + "," +
            WifiManager::networkRssi(i) + "," +
            (WifiManager::networkIsOpen(i) ? "OPEN" : "SECURE"));
    }
}

void logBleResults() {
    for (int i = 0; i < BleManager::deviceCount(); ++i) {
        StorageManager::appendLog(String("BLE,") +
            csvSafe(BleManager::deviceName(i)) + "," +
            BleManager::deviceRssi(i));
    }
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
        currentScreen = DisplayManager::WIFI;
        renderCurrentScreen();
        if (WifiManager::scan()) logWifiResults();
    } else if (key == 'b' || key == 'B') {
        currentScreen = DisplayManager::BLUETOOTH;
        renderCurrentScreen();
        if (BleManager::scan()) logBleResults();
    } else if (key == 'r' || key == 'R') {
        // Force redraw without changing the selected page.
    } else {
        return;
    }
    renderCurrentScreen();
}

void logBootState() {
    const String message = String("BOOT,OLED=") + (oledOk ? "OK" : "FAIL") +
        ",SD=" + (sdOk ? "OK" : "FAIL") +
        ",ETH=" + (ethOk ? "READY" : "WAIT");
    StorageManager::appendLog(message);
}
}

void setup() {
    Serial.begin(CranetConfig::SERIAL_BAUD);
    delay(700);
    BoardDiagnostics::printBootInfo();

    oledOk = DisplayManager::begin();
    if (oledOk) DisplayManager::showBootScreen("Starting modules");
    BoardDiagnostics::scanI2C();

    // I2C OLED; microSD + W5500 share one SPI bus with independent CS pins.
    sdOk = StorageManager::begin();
    ethOk = EthernetManager::begin();
    WifiManager::begin();
    BleManager::begin();
    InputManager::begin();

    Serial.println();
    Serial.println(F("========== CRANET-C6 READY =========="));
    Serial.printf("[BOOT] OLED:%s | SD:%s | W5500:%s\n",
        oledOk ? "OK" : "FAIL",
        sdOk ? "OK" : "FAIL",
        ethOk ? "READY" : "WAITING");
    Serial.println(F("[MENU] 1-6 select | n/p navigate | w Wi-Fi scan | b BLE scan | r refresh"));
    Serial.println(F("====================================="));

    logBootState();
    renderCurrentScreen();
}

void loop() {
    EthernetManager::update();
    ethOk = EthernetManager::isReady();

    while (Serial.available() > 0) {
        const char key = InputManager::poll();
        if (key != '\r' && key != '\n') handleInput(key);
    }

    const uint32_t now = millis();
    if (now - lastRefresh >= 1000) {
        lastRefresh = now;
        renderCurrentScreen();
    }

    if (now - lastHeartbeat >= 60000) {
        lastHeartbeat = now;
        StorageManager::appendLog(
            String("HEARTBEAT,HEAP=") + ESP.getFreeHeap() +
            ",ETH=" + EthernetManager::statusText());
        Serial.printf("[SYSTEM] uptime=%lu s | free heap=%u bytes\n",
            static_cast<unsigned long>(now / 1000),
            static_cast<unsigned int>(ESP.getFreeHeap()));
    }
    delay(10);
}
