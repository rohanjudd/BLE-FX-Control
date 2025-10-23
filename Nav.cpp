#include "nav.h"
#define NONE 0
#define RIGHT 1
#define DOWN 2
#define LEFT 3
#define UP 4

Nav::Nav(int pin, int noneThresh, int rightThresh, int downThresh, int leftThresh, int upThresh)
{
    _pin = pin;
    _noneThresh = noneThresh;
    _rightThresh = rightThresh;
    _downThresh = downThresh;
    _leftThresh = leftThresh;
    _upThresh = upThresh;
    _raw = 0;
    _value = 0;
    _lastValue = 0;
    _newValue = false;
    //pinMode(_pin, INPUT_PULLUP);
}

boolean Nav::getEvent()
{
  _raw = analogRead(_pin);
  _value = check_value(_raw);
  _newValue = (_value != _lastValue) && (_value != NONE);
  _lastValue = _value;
  return _newValue;
}

byte Nav::check_value(int raw) {
  if(raw > _noneThresh)
  {
    return NONE;
  }
  if(raw > _rightThresh)
  {
    return RIGHT;
  }
  if(raw > _downThresh)
  {
    return DOWN;
  }
  if(raw > _leftThresh)
  {
    return LEFT;
  }
  return UP;
}

byte Nav::getValue() {
  _newValue = false;
  return _value;
}

int Nav::getRaw() {
  return _raw;
}
