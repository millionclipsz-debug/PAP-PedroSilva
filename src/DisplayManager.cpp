#include "DisplayManager.h"
#include "WifiManager.h"
#include "BleManager.h"
#include "cranet_config.h"
#include <Wire.h>
#include <string.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1327.h>

namespace {
constexpr uint16_t WHITE = SSD1327_WHITE;
Adafruit_SSD1327 display(128, 128, &Wire, -1);
bool displayReady = false;
uint8_t detectedAddress = CranetConfig::OLED_I2C_ADDRESS;

String clipped(const String& value, size_t maxChars) {
    if (value.length() <= maxChars) return value;
    if (maxChars < 2) return value.substring(0, maxChars);
    return value.substring(0, maxChars - 1) + "~";
}

void printAt(int16_t x, int16_t y, const String& value, uint8_t size = 1) {
    display.setTextSize(size);
    display.setCursor(x, y);
    display.print(value);
}

void drawHeader(const char* title, uint8_t page) {
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextWrap(false);
    // Compact brand mark and page progress.
    display.drawRoundRect(0, 0, 19, 11, 3, WHITE);
    printAt(4, 2, "C6");
    printAt(25, 2, "CRANET");
    for (uint8_t i = 0; i < 6; ++i) {
        display.fillRect(84 + i * 7, 4, 5, 3, i == page ? WHITE : 0);
        if (i != page) display.drawRect(84 + i * 7, 4, 5, 3, WHITE);
    }
    display.drawFastHLine(0, 14, 128, WHITE);
    printAt(0, 19, title);
    display.drawFastHLine(0, 31, 128, WHITE);
}

void drawFooter() {
    display.drawFastHLine(0, 116, 128, WHITE);
    printAt(0, 120, "N/P PAGINA");
    printAt(78, 120, "W/B SCAN");
}

void drawStatusPill(int16_t x, int16_t y, const char* text, bool active) {
    const uint8_t width = static_cast<uint8_t>(strlen(text) * 6 + 10);
    display.drawRoundRect(x, y, width, 13, 4, WHITE);
    if (active) display.fillCircle(x + 5, y + 6, 2, WHITE);
    else display.drawCircle(x + 5, y + 6, 2, WHITE);
    printAt(x + 10, y + 3, text);
}

void drawMetricCard(uint8_t x, uint8_t y, uint8_t w, const char* label,
                    const String& value, bool active) {
    display.drawRoundRect(x, y, w, 29, 4, WHITE);
    display.fillCircle(x + 7, y + 8, 2, active ? WHITE : 0);
    if (!active) display.drawCircle(x + 7, y + 8, 2, WHITE);
    printAt(x + 13, y + 4, label);
    printAt(x + 5, y + 16, clipped(value, (w - 8) / 6));
}

void drawKeyValue(uint8_t y, const char* label, const String& value) {
    printAt(2, y, label);
    display.setCursor(49, y);
    display.print(clipped(value, 13));
    display.drawFastHLine(0, y + 12, 128, WHITE);
}

void drawSignalBars(uint8_t x, uint8_t y, int rssi) {
    uint8_t bars = rssi > -50 ? 4 : rssi > -65 ? 3 : rssi > -78 ? 2 : 1;
    for (uint8_t i = 0; i < 4; ++i) {
        uint8_t h = 3 + i * 2;
        if (i < bars) display.fillRect(x + i * 4, y + 8 - h, 2, h, WHITE);
        else display.drawRect(x + i * 4, y + 8 - h, 2, h, WHITE);
    }
}

void drawDashboard(bool ethernetReady, bool ethernetLink, bool sdReady,
                   int wifiCount, int bleCount, uint32_t uptimeSeconds,
                   uint32_t freeHeap) {
    drawHeader("PAINEL GERAL", DASHBOARD);
    display.drawRoundRect(0, 36, 128, 34, 5, WHITE);
    printAt(7, 41, "ETHERNET");
    drawStatusPill(72, 39, ethernetReady ? "ONLINE" : (ethernetLink ? "SEM IP" : "OFFLINE"), ethernetReady || ethernetLink);
    printAt(7, 55, ethernetReady ? "REDE PRONTA" : (ethernetLink ? "A OBTER IP" : "CABO DESLIGADO"));
    drawMetricCard(0, 76, 61, "WI-FI", String(wifiCount) + " redes", wifiCount > 0);
    drawMetricCard(67, 76, 61, "BLUETOOTH", String(bleCount) + " disp.", bleCount > 0);
    printAt(2, 108, sdReady ? "SD OK" : "SD OFF");
    display.setCursor(48, 108);
    display.print(uptimeSeconds / 3600);
    display.print('h');
    display.print((uptimeSeconds / 60) % 60);
    display.print('m');
    display.setCursor(91, 108);
    display.print(freeHeap / 1024);
    display.print(F("KB"));
}

void drawEthernet(bool ready, bool link, const String& ip,
                  const String& gateway, const String& subnet, const String& dns) {
    drawHeader("ETHERNET", ETHERNET);
    drawStatusPill(2, 36, ready ? "LIGADO" : (link ? "SEM IP" : "SEM LINK"), ready || link);
    drawKeyValue(55, "IP", ip);
    drawKeyValue(70, "GATEWAY", gateway);
    drawKeyValue(85, "MASCARA", subnet);
    drawKeyValue(100, "DNS", dns);
}

void drawWifi(int count) {
    drawHeader("REDES WI-FI", WIFI);
    if (count == 0) {
        printAt(3, 48, "SEM RESULTADOS");
        printAt(3, 65, "Prima W para");
        printAt(3, 78, "iniciar pesquisa.");
        return;
    }
    for (int i = 0; i < count && i < 5; ++i) {
        const uint8_t y = 37 + i * 15;
        printAt(2, y, clipped(WifiManager::networkName(i), 14));
        drawSignalBars(91, y, WifiManager::networkRssi(i));
        printAt(112, y, WifiManager::networkIsOpen(i) ? "O" : "*");
        display.drawFastHLine(0, y + 12, 128, WHITE);
    }
    printAt(2, 108, String(count) + " redes encontradas");
}

void drawBluetooth(int count) {
    drawHeader("BLUETOOTH LE", BLUETOOTH);
    if (count == 0) {
        printAt(3, 48, "SEM DISPOSITIVOS");
        printAt(3, 65, "Prima B para");
        printAt(3, 78, "iniciar pesquisa.");
        return;
    }
    for (int i = 0; i < count && i < 5; ++i) {
        const uint8_t y = 37 + i * 15;
        printAt(2, y, clipped(BleManager::deviceName(i), 15));
        display.setCursor(92, y);
        display.print(BleManager::deviceRssi(i));
        printAt(116, y, "d");
        display.drawFastHLine(0, y + 12, 128, WHITE);
    }
    printAt(2, 108, String(count) + " dispositivos");
}

void drawStorage(bool sdReady, uint32_t capacityMB) {
    drawHeader("ARMAZENAMENTO", STORAGE);
    display.drawRoundRect(0, 36, 128, 28, 4, WHITE);
    display.fillCircle(9, 50, 3, sdReady ? WHITE : 0);
    if (!sdReady) display.drawCircle(9, 50, 3, WHITE);
    printAt(18, 42, "MICROSD");
    printAt(18, 53, sdReady ? "MONTADO" : "OFFLINE");
    drawKeyValue(72, "CAPACIDADE", sdReady ? String(capacityMB) + " MB" : "--");
    drawKeyValue(87, "FICHEIRO", "cranet_log.txt");
    printAt(2, 104, sdReady ? "REGISTOS ATIVOS" : "SEM REGISTOS");
}

void drawSystem(uint32_t uptimeSeconds, uint32_t freeHeap) {
    drawHeader("SISTEMA", SYSTEM);
    drawMetricCard(0, 37, 61, "PROCESSADOR", "ESP32-C6", true);
    drawMetricCard(67, 37, 61, "MEMORIA LIVRE", String(freeHeap / 1024) + " KB", true);
    drawKeyValue(78, "TEMPO ATIVO", String(uptimeSeconds) + " s");
    drawKeyValue(94, "BATERIA", "SEM SENSOR");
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
    display.setTextColor(WHITE);
    display.display();
    Serial.printf("[OLED] SSD1327 pronto em 0x%02X.\n", detectedAddress);
    return true;
}

void showBootScreen(const char* status) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextColor(WHITE);
    display.setTextWrap(false);
    display.drawRoundRect(8, 18, 112, 28, 6, WHITE);
    display.setTextSize(2);
    display.setCursor(17, 24);
    display.print(F("CRANET"));
    display.setTextSize(1);
    printAt(19, 56, "NETWORK TOOL");
    display.drawFastHLine(8, 72, 112, WHITE);
    printAt(8, 83, status);
    printAt(8, 109, "ESP32-C6  /  PAP");
    display.display();
}

void showMessage(const char* title, const char* message) {
    if (!displayReady) return;
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setTextWrap(false);
    printAt(0, 3, title);
    display.drawFastHLine(0, 16, 128, WHITE);
    printAt(0, 29, message);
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
    case ETHERNET: drawEthernet(ethernetReady, ethernetLink, ip, gateway, subnet, dns); break;
    case WIFI: drawWifi(wifiCount); break;
    case BLUETOOTH: drawBluetooth(bleCount); break;
    case STORAGE: drawStorage(sdReady, sdCapacityMB); break;
    case SYSTEM: drawSystem(uptimeSeconds, freeHeap); break;
    default: drawHeader("DESCONHECIDO", 0); break;
    }
    drawFooter();
    display.display();
}
}
