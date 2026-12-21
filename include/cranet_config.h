#pragma once
#include <Arduino.h>

// -----------------------------------------------------------------------------
// CRANET-C6 hardware configuration
// ATENÇÃO: confirmar estes GPIO no pinout exato da ESP32-C6-DEV-KIT-N8-M
// antes de ligar os módulos. Estes valores são placeholders, não um pinout
// certificado.
// -----------------------------------------------------------------------------

namespace CranetConfig {

// I2C OLED SSD1327
static constexpr int PIN_I2C_SDA = 18;   // PLACEHOLDER — confirmar
static constexpr int PIN_I2C_SCL = 19;   // PLACEHOLDER — confirmar
static constexpr uint8_t OLED_I2C_ADDRESS = 0x3D;

// SPI bus shared by W5500 and microSD
static constexpr int PIN_SPI_SCK  = 6;   // PLACEHOLDER — confirmar
static constexpr int PIN_SPI_MISO = 2;   // PLACEHOLDER — confirmar
static constexpr int PIN_SPI_MOSI = 7;   // PLACEHOLDER — confirmar

// Independent chip-select lines
static constexpr int PIN_W5500_CS = 3;   // PLACEHOLDER — confirmar
static constexpr int PIN_W5500_INT = 1;  // PLACEHOLDER — confirmar
static constexpr int PIN_W5500_RST = 14; // PLACEHOLDER — confirmar
static constexpr int PIN_SD_CS = 4;      // PLACEHOLDER — confirmar

static constexpr uint32_t SERIAL_BAUD = 115200;
static constexpr uint32_t SPI_FREQUENCY_HZ = 10000000;
static constexpr uint32_t SD_FREQUENCY_HZ = 4000000;

} // namespace CranetConfig
