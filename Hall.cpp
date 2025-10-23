#include "Hall.h"

const double a = -0.000000000003f;
const double b = 0.00000005f;
const double c = -0.0004f;
const double d = 4.3491f;
const float scale = 34.048f;

Hall::Hall(int pin) {
    _pin = pin;
    _raw = 0;
    _value = 0;
    _lastValue = 0;
    _distance = 0.00;
    _invert = false;
    _newValue = false;
}

boolean Hall::getEvent() {
  _raw = analogRead(_pin);
  _distance = a*(pow(_raw,3))+b*(pow(_raw,2))+c*(_raw)+d;
  _value = constrain(byte(_distance * scale), 0, 127);
  if(_invert)
  {
    _value = 127 - _value;
  }
  _newValue = (_value != _lastValue);
  _lastValue = _value;
  return _newValue;
}

byte Hall::getValue() {
  _newValue = false;
  return _value;
}

void Hall::set_invert(bool invert)
{
  _invert = invert;
}
