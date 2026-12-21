#include "WifiManager.h"
#include <WiFi.h>

namespace {
constexpr int MAX_NETWORKS = 20;
int foundNetworks = 0;
bool scanInProgress = false;
String networkNames[MAX_NETWORKS];
int networkSignals[MAX_NETWORKS];
bool networkOpen[MAX_NETWORKS];
}

namespace WifiManager {
void begin() {
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    WiFi.setSleep(false);
    Serial.println(F("[WIFI] Radio Wi-Fi inicializado; sem credenciais guardadas."));
}

bool scan() {
    if (scanInProgress) return false;
    scanInProgress = true;
    foundNetworks = 0;
    WiFi.scanDelete();

    Serial.println(F("[WIFI] A procurar redes proximas..."));
    const int count = WiFi.scanNetworks(false, true);
    if (count < 0) {
        Serial.printf("[WIFI] Scan falhou (codigo %d).\n", count);
        scanInProgress = false;
        return false;
    }

    foundNetworks = count < MAX_NETWORKS ? count : MAX_NETWORKS;
    for (int i = 0; i < foundNetworks; ++i) {
        networkNames[i] = WiFi.SSID(i);
        if (networkNames[i].length() == 0) networkNames[i] = "(hidden)";
        networkSignals[i] = WiFi.RSSI(i);
        networkOpen[i] = WiFi.encryptionType(i) == WIFI_AUTH_OPEN;
        Serial.printf("[WIFI] %2d | %-22s | %4d dBm | %s\n",
            i + 1, networkNames[i].c_str(), networkSignals[i],
            networkOpen[i] ? "OPEN" : "SECURE");
    }

    Serial.printf("[WIFI] %d redes guardadas para a interface.\n", foundNetworks);
    WiFi.scanDelete();
    scanInProgress = false;
    return true;
}

int networkCount() { return foundNetworks; }
String networkName(int index) {
    if (index < 0 || index >= foundNetworks) return String();
    return networkNames[index];
}
int networkRssi(int index) {
    if (index < 0 || index >= foundNetworks) return 0;
    return networkSignals[index];
}
bool networkIsOpen(int index) {
    if (index < 0 || index >= foundNetworks) return false;
    return networkOpen[index];
}
bool isScanning() { return scanInProgress; }
}
