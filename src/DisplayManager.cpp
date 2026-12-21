#include "DisplayManager.h"
#include "WifiManager.h"
#include "BleManager.h"
#include "cranet_config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1327.h>

namespace {
constexpr uint16_t UI_WHITE = SSD1327_WHITE;
Adafruit_SSD1327 display(128, 128, &Wire, -1);
bool displayReady = false;
uint8_t detectedAddress = CranetConfig::OLED_I2C_ADDRESS;

String clipped(const String& value, size_t maxChars) {
    if (value.length() <= maxChars) return value;
    if (maxChars < 2) return value.substring(0, maxChars);
    return value.substring(0, maxChars - 1) + "~";
}

void drawHeader(const char* title, uint8_t page) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(UI_WHITE);
    display.setTextWrap(false);
    display.setCursor(0, 1);
    display.print(F("CRANET"));
    display.setCursor(91, 1);
    if (page + 1 < 10) display.print('0');
    display.print(page + 1);
    display.print(F("/06"));
    display.drawFastHLine(0, 11, 128, UI_WHITE);
    display.setCursor(0, 17);
    display.print(title);
    display.drawFastHLine(0, 28, 128, UI_WHITE);
}

void drawFooter() {
    display.drawFastHLine(0, 116, 128, UI_WHITE);
    display.setCursor(0, 119);
    display.print(F("N/P MENU  W/B SCAN"));
}

void drawRow(uint8_t y, const char* label, const String& value) {
    display.setCursor(0, y);
    display.print(label);
    display.setCursor(47, y);
    display.print(clipped(value, 13));
}

void drawCard(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
              const char* label, const String& value) {
    display.drawRect(x, y, w, h, UI_WHITE);
    display.setCursor(x + 4, y + 3);
    display.print(label);
    display.setCursor(x + 4, y + 16);
    display.print(clipped(value, (w - 8) / 6));
}

void drawSignal(uint8_t y, const String& name, int rssi, bool secured) {
    display.setCursor(0, y);
    display.print(clipped(name, 14));
    display.setCursor(90, y);
    display.print(rssi);
    display.setCursor(120, y);
    display.print(secured ? '*' : 'o');
}

void drawDashboard(bool ethernetReady, bool ethernetLink,
                   bool sdReady, int wifiCount, int bleCount,
                   uint32_t uptimeSeconds, uint32_t freeHeap) {
    drawHeader("PAINEL GERAL", DASHBOARD);
    drawCard(0, 35, 62, 31, "ETHERNET", ethernetReady ? "IP OK" : (ethernetLink ? "SEM IP" : "SEM LINK"));
    drawCard(66, 35, 62, 31, "WI-FI", String(wifiCount) + " REDES");
    drawCard(0, 71, 62, 31, "BLUETOOTH", String(bleCount) + " DISP.");
    drawCard(66, 71, 62, 31, "MICROSD", sdReady ? "PRONTA" : "OFFLINE");
    display.setCursor(0, 106);
    display.print(F("TEMPO "));
    display.print(uptimeSeconds / 3600);
    display.print(F("h "));
    display.print((uptimeSeconds / 60) % 60);
    display.print(F("m"));
    display.setCursor(76, 106);
    display.print(F("RAM "));
    display.print(freeHeap / 1024);
    display.print(F(" KB"));
}

void drawEthernet(bool ready, bool link, const String& ip,
                  const String& gateway, const String& subnet,
                  const String& dns) {
    drawHeader("ETHERNET / W5500", ETHERNET);
    drawRow(36, "LIGACAO", link ? "LIGADO" : "SEM LINK");
    drawRow(50, "DHCP", ready ? "ATRIBUIDO" : "A AGUARDAR");
    drawRow(64, "IP", ip);
    drawRow(78, "GATEWAY", gateway);
    drawRow(92, "MASCARA", subnet);
    drawRow(106, "DNS", dns);
}

void drawWifi(int count) {
    drawHeader("SCAN WI-FI", WIFI);
    if (count == 0) {
        display.setCursor(0, 43);
        display.print(F("Sem resultados."));
        display.setCursor(0, 60);
        display.print(F("Prima W no Serial"));
        display.setCursor(0, 73);
        display.print(F("para pesquisar."));
    } else {
        for (int i = 0; i < count && i < 5; ++i) {
            drawSignal(36 + i * 15, WifiManager::networkName(i),
                       WifiManager::networkRssi(i), !WifiManager::networkIsOpen(i));
        }
        display.setCursor(0, 108);
        display.print(count);
        display.print(F(" redes (* protegida)"));
    }
}

void drawBluetooth(int count) {
    drawHeader("BLUETOOTH LE", BLUETOOTH);
    if (count == 0) {
        display.setCursor(0, 43);
        display.print(F("No results yet."));
        display.setCursor(0, 60);
        display.print(F("Press B in Serial"));
        display.setCursor(0, 73);
        display.print(F("Monitor to scan."));
    } else {
        for (int i = 0; i < count && i < 5; ++i) {
            display.setCursor(0, 36 + i * 15);
            display.print(clipped(BleManager::deviceName(i), 15));
            display.setCursor(96, 36 + i * 15);
            display.print(BleManager::deviceRssi(i));
        }
        display.setCursor(0, 108);
        display.print(count);
        display.print(F(" dispositivos"));
    }
}

void drawStorage(bool sdReady, uint32_t capacityMB) {
    drawHeader("ARMAZENAMENTO", STORAGE);
    drawRow(38, "CARTAO", sdReady ? "MONTADO" : "NAO DETETADO");
    drawRow(54, "CAPACIDADE", sdReady ? String(capacityMB) + " MB" : "--");
    drawRow(70, "FORMATO", "FAT16 / FAT32");
    drawRow(86, "REGISTO", "/cranet_log.txt");
    drawRow(102, "REGISTOS", sdReady ? "ATIVOS" : "INATIVOS");
}

void drawSystem(uint32_t uptimeSeconds, uint32_t freeHeap) {
    drawHeader("ESTADO DO SISTEMA", SYSTEM);
    drawRow(38, "CHIP", "ESP32-C6");
    drawRow(54, "TEMPO", String(uptimeSeconds) + " s");
    drawRow(70, "RAM LIVRE", String(freeHeap / 1024) + " KB");
    drawRow(86, "BATERIA", "SEM SENSOR");
    drawRow(102, "ENTRADA", "SERIAL / DEV");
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
    display.setTextColor(UI_WHITE);
    display.display();
    Serial.printf("[OLED] SSD1327 pronto em 0x%02X.\n", detectedAddress);
    return true;
}

void showBootScreen(const char* status) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextColor(UI_WHITE);
    display.setTextWrap(false);
    display.setTextSize(2);
    display.setCursor(8, 24);
    display.print(F("CRANET"));
    display.setTextSize(1);
    display.setCursor(8, 52);
    display.print(F("NETWORK TOOL"));
    display.drawFastHLine(8, 66, 112, UI_WHITE);
    display.setCursor(8, 78);
    display.print(status);
    display.setCursor(8, 108);
    display.print(F("ESP32-C6  /  PAP"));
    display.display();
}

void showMessage(const char* title, const char* message) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(UI_WHITE);
    display.setCursor(0, 0);
    display.print(title);
    display.drawFastHLine(0, 12, 128, UI_WHITE);
    display.setCursor(0, 24);
    display.print(message);
    display.display();
}

void render(Screen screen, bool ethernetReady, bool ethernetLink,
            const String& ip, const String& gateway, const String& subnet,
            const String& dns, bool sdReady, uint32_t sdCapacityMB,
            int wifiCount, int bleCount, uint32_t uptimeSeconds,
            uint32_t freeHeap) {
    if (!displayReady) return;

    switch (screen) {
    case DASHBOARD:
        drawDashboard(ethernetReady, ethernetLink, sdReady, wifiCount,
                      bleCount, uptimeSeconds, freeHeap);
        break;
    case ETHERNET:
        drawEthernet(ethernetReady, ethernetLink, ip, gateway, subnet, dns);
        break;
    case WIFI:
        drawWifi(wifiCount);
        break;
    case BLUETOOTH:
        drawBluetooth(bleCount);
        break;
    case STORAGE:
        drawStorage(sdReady, sdCapacityMB);
        break;
    case SYSTEM:
        drawSystem(uptimeSeconds, freeHeap);
        break;
    default:
        drawHeader("UNKNOWN", 0);
        break;
    }
    drawFooter();
    display.display();
}
}
