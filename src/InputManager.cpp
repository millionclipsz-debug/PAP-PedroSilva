#include "InputManager.h"

namespace InputManager {
void begin() {
    Serial.println(F("[INPUT] Interface de teste serie ativa."));
    Serial.println(F("[INPUT] 1=Dashboard 2=Ethernet 3=Wi-Fi"));
    Serial.println(F("[INPUT] 4=Bluetooth LE 5=microSD 6=Sistema"));
    Serial.println(F("[INPUT] n=seguinte | p=anterior | w=scan Wi-Fi | b=scan BLE"));
    Serial.println(F("[INPUT] O teclado fisico sera ativado quando o modelo/pinout for confirmado."));
}

char poll() {
    if (!Serial.available()) return 0;
    return static_cast<char>(Serial.read());
}
}
