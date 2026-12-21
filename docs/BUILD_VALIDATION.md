# Firmware validation

The CRANET-C6 firmware is built with PlatformIO for the ESP32-C6 Arduino environment.

Build command: pio run -e esp32-c6-devkitc-1

CI verifies source compilation. It does not replace electrical checks or tests on the physical ESP32-C6, OLED, W5500 and microSD hardware.
