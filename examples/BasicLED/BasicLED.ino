#include <LinkBridge.h>
LinkBridge Link;

void setup() {
  Serial.begin(115200);
  delay(1500);
  if (!Link.digitalOutput("Bench LED", 4) || !Link.begin("Workshop ESP32"))
    Serial.println("Check the output pin and device name.");
}

void loop() {
  Link.update();
  delay(2);
}
