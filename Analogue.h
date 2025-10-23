// Analogue.h
// Class for handling input from a analogue devices such as potentiometers
// Supports mapping custom input range to 0-127 and inversion

#ifndef Analogue_h
#define Analogue_h

#include <Arduino.h>

class Analogue {
  private:
    int _pin;
    int _mapLow;
    int _mapHigh;
    int _raw;
    int _lastRaw;
    byte _value;
    byte _lastValue;
    bool _newValue;
    bool _invert;

  public: 
    Analogue(int pin, int mapLow, int mapHigh); 
    bool getEvent();
    byte getValue();
    void set_invert(bool invert);
};

#endif
