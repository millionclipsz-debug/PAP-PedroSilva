#include "EthernetManager.h"
#include "cranet_config.h"
#include <SPI.h>
#include <Ethernet.h>

namespace {
bool ethernetReady = false;
bool ethernetLink = false;
uint32_t lastStatusReport = 0;
uint32_t lastRetry = 0;
uint32_t lastLinkPoll = 0;
uint32_t lastDhcpMaintain = 0;
bool dnsResolved = false;
byte deviceMac[] = { 0x02, 0xC6, 0xCA, 0x00, 0x00, 0x01 };

void printNetworkDetails() {
    Serial.print(F("[ETH] IP: "));      Serial.println(Ethernet.localIP());
    Serial.print(F("[ETH] Gateway: ")); Serial.println(Ethernet.gatewayIP());
    Serial.print(F("[ETH] Mask: "));    Serial.println(Ethernet.subnetMask());
    Serial.print(F("[ETH] DNS: "));     Serial.println(Ethernet.dnsServerIP());
}

void runDnsTest() {
    IPAddress resolved;
    dnsResolved = Ethernet.hostByName("example.com", resolved) == 1;
    if (dnsResolved) {
        Serial.print(F("[ETH][DNS] example.com -> "));
        Serial.println(resolved);
    } else {
        Serial.println(F("[ETH][DNS] Falha ao resolver example.com."));
    }
}

bool acquireNetwork() {
    lastRetry = millis();
    Serial.println(F("[ETH] DHCP: a solicitar endereco..."));
    if (Ethernet.begin(deviceMac, 15000, 4000) == 0) {
        ethernetReady = false;
        Serial.println(F("[ETH] DHCP falhou. Verificar router e servidor DHCP."));
        return false;
    }
    ethernetReady = true;
    ethernetLink = Ethernet.linkStatus() == LinkON;
    printNetworkDetails();
    runDnsTest();
    Serial.println(F("[ETH] Interface inicializada."));
    return true;
}
}

namespace EthernetManager {
bool begin() {
    ethernetReady = false;
    ethernetLink = false;
    dnsResolved = false;
    lastRetry = millis();

    pinMode(CranetConfig::PIN_W5500_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_W5500_CS, HIGH);
    pinMode(CranetConfig::PIN_SD_CS, OUTPUT);
    digitalWrite(CranetConfig::PIN_SD_CS, HIGH);

    pinMode(CranetConfig::PIN_W5500_RST, OUTPUT);
    digitalWrite(CranetConfig::PIN_W5500_RST, LOW);
    delay(50);
    digitalWrite(CranetConfig::PIN_W5500_RST, HIGH);
    delay(250);

    // SPI foi iniciado pelo StorageManager; o W5500 usa o mesmo bus.
    Ethernet.init(CranetConfig::PIN_W5500_CS);

    Serial.println(F("[ETH] A verificar W5500..."));
    if (Ethernet.hardwareStatus() == EthernetNoHardware) {
        Serial.println(F("[ETH] W5500 nao detetado. Verificar SPI, CS e 3V3."));
        return false;
    }
    Serial.println(F("[ETH] W5500 detetado."));
    if (Ethernet.linkStatus() != LinkON) {
        Serial.println(F("[ETH] Sem cabo/link. A aguardar ligacao."));
        return false;
    }
    return acquireNetwork();
}

void update() {
    if (millis() - lastLinkPoll < 500) return;
    lastLinkPoll = millis();

    if (Ethernet.hardwareStatus() == EthernetNoHardware) {
        ethernetReady = false;
        ethernetLink = false;
        return;
    }

    const bool linkNow = Ethernet.linkStatus() == LinkON;
    if (linkNow != ethernetLink) {
        ethernetLink = linkNow;
        Serial.printf("[ETH] Link %s\n", ethernetLink ? "UP" : "DOWN");
        if (!ethernetLink) ethernetReady = false;
        else {
            Serial.println(F("[ETH] Link restabelecido; a renovar DHCP."));
            acquireNetwork();
        }
    }

    if (!ethernetReady) {
        if (ethernetLink && millis() - lastRetry >= 10000) {
            lastRetry = millis();
            acquireNetwork();
        }
        return;
    }

    if (millis() - lastDhcpMaintain >= 1000) {
        lastDhcpMaintain = millis();
        Ethernet.maintain();
    }
    if (millis() - lastStatusReport >= 30000) {
        lastStatusReport = millis();
        Serial.print(F("[ETH] IP: "));
        Serial.println(Ethernet.localIP());
    }
}

bool isReady() { return ethernetReady; }
bool hasLink() { return ethernetLink; }

String statusText() {
    if (!ethernetReady) return "OFFLINE";
    return Ethernet.localIP().toString();
}
String ipText() {
    return ethernetReady ? Ethernet.localIP().toString() : String("0.0.0.0");
}
String gatewayText() {
    return ethernetReady ? Ethernet.gatewayIP().toString() : String("--");
}
String subnetText() {
    return ethernetReady ? Ethernet.subnetMask().toString() : String("--");
}
String dnsText() {
    return ethernetReady ? Ethernet.dnsServerIP().toString() : String("--");
}
}
