#include "BleManager.h"
#include <NimBLEDevice.h>

namespace {
NimBLEScan* scanner = nullptr;
int discoveredDevices = 0;
String deviceNames[20];
int deviceSignal[20];
}

namespace BleManager {
void begin() {
    NimBLEDevice::init("CRANET-C6");
    scanner = NimBLEDevice::getScan();
    scanner->setActiveScan(true);
    scanner->setInterval(100);
    scanner->setWindow(90);
    Serial.println(F("[BLE] Bluetooth Low Energy inicializado."));
}

bool scan(uint32_t durationMs) {
    if (!scanner) return false;
    Serial.println(F("[BLE] A procurar dispositivos proximos..."));
    NimBLEScanResults results = scanner->getResults(durationMs, false);
    discoveredDevices = 0;

    const int total = results.getCount();
    for (int i = 0; i < total && discoveredDevices < 20; ++i) {
        const NimBLEAdvertisedDevice* device = results.getDevice(i);
        if (!device) continue;
        deviceNames[discoveredDevices] = device->haveName()
            ? String(device->getName().c_str()) : String("(sem nome)");
        deviceSignal[discoveredDevices] = device->getRSSI();
        Serial.printf("[BLE] %s | %d dBm\n",
            deviceNames[discoveredDevices].c_str(),
            deviceSignal[discoveredDevices]);
        ++discoveredDevices;
    }
    scanner->clearResults();
    Serial.printf("[BLE] Encontrados %d dispositivos.\n", discoveredDevices);
    return true;
}

int deviceCount() { return discoveredDevices; }
String deviceName(int index) {
    if (index < 0 || index >= discoveredDevices) return String();
    return deviceNames[index];
}
int deviceRssi(int index) {
    if (index < 0 || index >= discoveredDevices) return 0;
    return deviceSignal[index];
}
}
