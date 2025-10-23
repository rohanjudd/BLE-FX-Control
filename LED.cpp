// LED.cpp
#include "LED.h"

LED::LED(int pin) {
  ledPin   = pin;
  ledState = LOW;
  pinMode(ledPin, OUTPUT);
}

void LED::on() {
  ledState = HIGH;
  digitalWrite(ledPin, ledState);
}

void LED::off() {
  ledState = LOW;
  digitalWrite(ledPin, ledState);
}

int LED::getState() {
  return ledState;
}
