#include <LinkBridge.h>
LinkBridge Link;
constexpr int LED_PIN = 4;

void turnOff() {
  digitalWrite(LED_PIN, LOW);
  Link.setState(false);
}

void setup() {
  Serial.begin(115200);
  delay(1500);
  pinMode(LED_PIN, OUTPUT);
  turnOff();
  Link.on("OFF", turnOff);
  Link.on("ON", []() {
    digitalWrite(LED_PIN, HIGH);
    Link.setState(true);
  });
  Link.on("RESET_LED", turnOff);
  Link.onDisconnect(turnOff);
  Link.begin("Custom LED");
}

void loop() {
  Link.update();
  delay(2);
}
