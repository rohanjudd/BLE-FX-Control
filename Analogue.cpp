// Analogue.cpp
// Class for handling input from a analogue devices such as potentiometers
// Supports mapping custom input range to 0-127 and inversion

#include "Analogue.h"

#define MIN_CHANGE 50 // Minimum change in raw value to register as a new event

// Constructor, specify pin and input range to map from
Analogue::Analogue(int pin, int mapLow, int mapHigh) {
    _pin = pin;
    _mapLow = mapLow;
    _mapHigh = mapHigh;
    _raw = 0;
    _lastRaw = 0;
    _value = 0;
    _lastValue = 0;
    _newValue = false;
    _invert = false;
}

// Check for new event, returns true if value is new
boolean Analogue::getEvent() {
  _raw = analogRead(_pin);
  if (abs(_raw - _lastRaw) > MIN_CHANGE)
  {
    _value = constrain(map(_raw, _mapLow, _mapHigh, 0, 127), 0, 127);
    if(_invert)
    {
      _value = 127 - _value;
    }
    _newValue = (_value != _lastValue);
    _lastValue = _value;
  }
  _lastRaw = _raw;
  return _newValue;
}

// Returns the last read value 0-127
byte Analogue::getValue() {
  _newValue = false;
  return _value;
}

// Set inversion on/off
void Analogue::set_invert(bool invert)
{
  _invert = invert;
}