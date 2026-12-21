#pragma once
#include <Arduino.h>

// CRANET-C6 — Waveshare ESP32-C6-DEV-KIT-N8-M.
// GPIO do ESP32-C6 trabalham a 3,3 V; nunca aplicar 5 V nos sinais.

namespace CranetConfig {
static constexpr int PIN_I2C_SDA = 18;
static constexpr int PIN_I2C_SCL = 19;
static constexpr uint8_t OLED_I2C_ADDRESS = 0x3D; // confirmar no scanner

// SPI partilhado pelo W5500 e microSD
static constexpr int PIN_SPI_SCK  = 6;
static constexpr int PIN_SPI_MISO = 2;
static constexpr int PIN_SPI_MOSI = 7;

static constexpr int PIN_W5500_CS  = 3;
static constexpr int PIN_W5500_INT = 1; // reservado nesta versao
static constexpr int PIN_W5500_RST = 10;
static constexpr int PIN_SD_CS = 11;

static constexpr uint32_t SERIAL_BAUD = 115200;
static constexpr uint32_t SPI_FREQUENCY_HZ = 10000000;
static constexpr uint32_t SD_FREQUENCY_HZ = 4000000;
} // namespace CranetConfig
