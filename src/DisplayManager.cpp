#include "DisplayManager.h"
#include "cranet_config.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1327.h>

namespace {
Adafruit_SSD1327 display(128, 128, &Wire, -1);
bool displayReady = false;
}

namespace DisplayManager {

bool begin() {
    Wire.begin(CranetConfig::PIN_I2C_SDA, CranetConfig::PIN_I2C_SCL);

    // SSD1327 I2C: muitos módulos usam 0x3D; confirmar a variante do módulo.
    displayReady = display.begin(CranetConfig::OLED_I2C_ADDRESS);
    if (!displayReady) {
        Serial.println(F("[OLED] Falha ao inicializar SSD1327."));
        return false;
    }

    display.clearDisplay();
    display.setTextColor(SSD1327_WHITE);
    display.setTextSize(1);
    display.setTextWrap(true);
    display.display();
    Serial.println(F("[OLED] SSD1327 inicializado."));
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
    display.println(F("ESP32-C6 edition"));
    display.drawLine(4, 54, 123, 54, SSD1327_WHITE);
    display.setCursor(4, 66);
    display.println(status);
    display.setCursor(4, 112);
    display.println(F("Firmware 0.1.0"));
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

} // namespace DisplayManager
