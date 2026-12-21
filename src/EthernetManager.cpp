#include "EthernetManager.h"
#include "cranet_config.h"
#include <SPI.h>
#include <Ethernet.h>

namespace {
bool ethernetReady = false;
bool ethernetLink = false;
uint32_t lastStatusReport = 0;
uint32_t lastRetry = 0;
byte deviceMac[] = { 0x02, 0xC6, 0xCA, 0x00, 0x00, 0x01 };

void printNetworkDetails() {
    Serial.print(F("[ETH] IP: "));
    Serial.println(Ethernet.localIP());
    Serial.print(F("[ETH] Gateway: "));
    Serial.println(Ethernet.gatewayIP());
    Serial.print(F("[ETH] Mascara: "));
    Serial.println(Ethernet.subnetMask());
    Serial.print(F("[ETH] DNS: "));
    Serial.println(Ethernet.dnsServerIP());
}

void runDnsTest() {
    IPAddress resolved;
    if (Ethernet.hostByName("example.com", resolved) == 1) {
        Serial.print(F("[ETH][DNS] example.com -> "));
        Serial.println(resolved);
    } else {
        Serial.println(F("[ETH][DNS] Falha ao resolver example.com."));
    }
}

bool acquireNetwork() {
    Serial.println(F("[ETH] A pedir endereco por DHCP..."));
    if (Ethernet.begin(deviceMac, 15000, 4000) == 0) {
        Serial.println(F("[ETH] DHCP falhou. Verificar router/servidor DHCP."));
        return false;
    }
    ethernetReady = true;
    ethernetLink = true;
    printNetworkDetails();
    runDnsTest();
    Serial.println(F("[ETH] Rede inicializada."));
    return true;
}
}

namespace EthernetManager {
bool begin() {
    ethernetReady = false;
    ethernetLink = false;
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

    // Reutiliza o bus SPI iniciado pelo StorageManager.
    Ethernet.init(CranetConfig::PIN_W5500_CS);

    Serial.println(F("[ETH] A verificar controlador W5500..."));
    if (Ethernet.hardwareStatus() == EthernetNoHardware) {
        Serial.println(F("[ETH] W5500 nao detetado. Verificar SPI, CS e alimentacao."));
        return false;
    }

    Serial.println(F("[ETH] W5500 detetado."));
    if (Ethernet.linkStatus() == LinkOFF) {
        Serial.println(F("[ETH] Sem link. O firmware vai voltar a tentar automaticamente."));
        return false;
    }
    return acquireNetwork();
}

void update() {
    if (!ethernetReady) {
        // Permite ligar o cabo depois do arranque sem reiniciar o CRANET.
        if (millis() - lastRetry >= 10000) {
            lastRetry = millis();
            if (Ethernet.hardwareStatus() != EthernetNoHardware &&
                Ethernet.linkStatus() == LinkON) {
                Serial.println(F("[ETH] Link detetado; a tentar DHCP novamente."));
                acquireNetwork();
            }
        }
        return;
    }

    Ethernet.maintain();
    const bool currentLink = Ethernet.linkStatus() == LinkON;
    if (currentLink != ethernetLink) {
        ethernetLink = currentLink;
        Serial.printf("[ETH] Link: %s\n", ethernetLink ? "UP" : "DOWN");
        if (ethernetLink) printNetworkDetails();
    }

    if (ethernetLink && millis() - lastStatusReport >= 15000) {
        lastStatusReport = millis();
        Serial.print(F("[ETH] IP atual: "));
        Serial.println(Ethernet.localIP());
    }
}

bool isReady() { return ethernetReady; }
bool hasLink() { return ethernetLink; }

String statusText() {
    if (!ethernetReady) return "ETH offline";
    return String("ETH ") + Ethernet.localIP().toString();
}
} // namespace EthernetManager
