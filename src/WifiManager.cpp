#include "WifiManager.h"
#include <WiFi.h>

namespace {
int foundNetworks = 0;
bool scanInProgress = false;
}

namespace WifiManager {
void begin() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    Serial.println(F("[WIFI] Radio Wi-Fi inicializado; sem credenciais guardadas."));
}

bool scan() {
    if (scanInProgress) return false;
    Serial.println(F("[WIFI] A procurar redes proximas..."));
    const int count = WiFi.scanNetworks(false, true);
    if (count < 0) {
        foundNetworks = 0;
        Serial.println(F("[WIFI] Falha durante o scan."));
        return false;
    }
    foundNetworks = count;
    Serial.printf("[WIFI] Encontradas %d redes.\n", foundNetworks);
    for (int i = 0; i < foundNetworks; ++i) {
        Serial.printf("  %2d | %-24s | %4d dBm | %s\n",
                      i + 1,
                      WiFi.SSID(i).c_str(),
                      WiFi.RSSI(i),
                      WiFi.encryptionType(i) == WIFI_AUTH_OPEN ? "ABERTA" : "PROTEGIDA");
    }
    return true;
}

int networkCount() { return foundNetworks; }

String networkName(int index) {
    if (index < 0 || index >= foundNetworks) return String();
    return WiFi.SSID(index);
}

int networkRssi(int index) {
    if (index < 0 || index >= foundNetworks) return 0;
    return WiFi.RSSI(index);
}

bool isScanning() { return scanInProgress; }
}
