#include "InputManager.h"

namespace InputManager {
void begin() {
    Serial.println(F("[INPUT] Interface de teste serie ativa."));
    Serial.println(F("[INPUT] 1=Dashboard 2=Ethernet 3=WiFi 4=SD 5=Sistema"));
    Serial.println(F("[INPUT] n=seguinte p=anterior w=scan WiFi r=refresh"));
}

char poll() {
    if (!Serial.available()) return 0;
    return static_cast<char>(Serial.read());
}
}
