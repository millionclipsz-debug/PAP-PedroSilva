#include "DisplayManager.h"
#include "cranet_config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1327.h>

namespace {
Adafruit_SSD1327 display(128, 128, &Wire, -1);
bool displayReady = false;
uint8_t detectedAddress = CranetConfig::OLED_I2C_ADDRESS;

void header(const char* title, uint8_t page) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print(F("CRANET-C6"));
    display.setCursor(91, 0);
    display.printf("%u/6", page + 1);
    display.drawLine(0, 12, 127, 12, SSD1327_WHITE);
    display.setCursor(0, 18);
    display.println(title);
    display.drawLine(0, 29, 127, 29, SSD1327_WHITE);
}

void line(uint8_t y, const char* label, const String& value) {
    display.setCursor(0, y);
    display.print(label);
    display.setCursor(48, y);
    display.println(value);
}
}

namespace DisplayManager {
bool begin() {
    Wire.begin(CranetConfig::PIN_I2C_SDA, CranetConfig::PIN_I2C_SCL);
    Wire.beginTransmission(0x3D);
    if (Wire.endTransmission() == 0) detectedAddress = 0x3D;
    else {
        Wire.beginTransmission(0x3C);
        if (Wire.endTransmission() == 0) detectedAddress = 0x3C;
    }

    displayReady = display.begin(detectedAddress);
    if (!displayReady) {
        Serial.println(F("[OLED] SSD1327 nao encontrado em 0x3C/0x3D."));
        return false;
    }
    display.clearDisplay();
    display.setTextColor(SSD1327_WHITE);
    display.setTextSize(1);
    display.setTextWrap(true);
    display.display();
    Serial.printf("[OLED] SSD1327 pronto em 0x%02X.\n", detectedAddress);
    return true;
}

void showBootScreen(const char* status) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(4, 8);
    display.println(F("CRANET"));
    display.setTextSize(1);
    display.setCursor(4, 38);
    display.println(F("ESP32-C6"));
    display.drawLine(4, 54, 123, 54, SSD1327_WHITE);
    display.setCursor(4, 66);
    display.println(status);
    display.setCursor(4, 112);
    display.println(F("PAP / firmware"));
    display.display();
}

void showMessage(const char* title, const char* message) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println(title);
    display.drawLine(0, 12, 127, 12, SSD1327_WHITE);
    display.setCursor(0, 22);
    display.println(message);
    display.display();
}

void render(Screen screen, bool ethernetReady, bool ethernetLink,
            const String& ip, bool sdReady, int wifiCount, int bleCount,
            uint32_t uptimeSeconds, uint32_t freeHeap) {
    if (!displayReady) return;
    switch (screen) {
    case DASHBOARD:
        header("PAINEL PRINCIPAL", DASHBOARD);
        line(38, "ETH", ethernetLink ? "LINK OK" : "SEM LINK");
        line(51, "IP", ethernetReady ? ip : "--");
        line(64, "Wi-Fi", String(wifiCount) + " redes");
        line(77, "BLE", String(bleCount) + " devices");
        line(90, "microSD", sdReady ? "PRONTA" : "ERRO");
        line(108, "UPTIME", String(uptimeSeconds) + " s");
        break;
    case ETHERNET:
        header("ETHERNET / W5500", ETHERNET);
        line(38, "Link", ethernetLink ? "UP" : "DOWN");
        line(52, "DHCP", ethernetReady ? "ATRIBUIDO" : "PENDENTE");
        line(66, "IP", ethernetReady ? ip : "0.0.0.0");
        line(80, "Ping", "A IMPLEMENTAR");
        line(94, "DNS", "TESTE NO ARRANQUE");
        break;
    case WIFI:
        header("WI-FI 6", WIFI);
        line(38, "Estado", "SCAN MANUAL");
        line(52, "Redes", String(wifiCount));
        line(66, "Radio", "ATIVO");
        line(80, "Ligacao", "SEM CREDENCIAIS");
        line(100, "Serial", "W = SCAN");
        break;
    case BLUETOOTH:
        header("BLUETOOTH LE", BLUETOOTH);
        line(38, "Estado", "SCAN MANUAL");
        line(52, "Devices", String(bleCount));
        line(66, "Radio", "BLE ATIVO");
        line(84, "Serial", "B = SCAN");
        break;
    case STORAGE:
        header("ARMAZENAMENTO", STORAGE);
        line(38, "microSD", sdReady ? "MONTADA" : "INDISPONIVEL");
        line(52, "Registos", sdReady ? "ATIVOS" : "DESATIVADOS");
        line(66, "Formato", "FAT16/FAT32");
        line(84, "Ficheiro", "/cranet_log.txt");
        break;
    case SYSTEM:
        header("SISTEMA", SYSTEM);
        line(38, "CPU", "ESP32-C6");
        line(52, "Heap", String(freeHeap / 1024) + " KB");
        line(66, "Uptime", String(uptimeSeconds) + " s");
        line(80, "Bateria", "SEM SENSOR");
        line(94, "Teclado", "PENDENTE");
        break;
    default: break;
    }
    display.drawLine(0, 119, 127, 119, SSD1327_WHITE);
    display.setCursor(0, 122);
    display.print(F("<  MENU  >"));
    display.display();
}
}
