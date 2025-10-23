#include "Tactile.h"

Tactile::Tactile(int pin) {
  _pin = pin;
  _state = true;
  _lastState = true;
  _newState = false;
  pinMode(_pin, INPUT_PULLUP);
}

boolean Tactile::getRaw() {
  return digitalRead(_pin);
}

boolean Tactile::getEvent() {
  _state = digitalRead(_pin);
  _newState = (_state != _lastState);
  _lastState = _state;
  return _newState;
}

boolean Tactile::getState() {
  _newState = false;
  return _state;
}