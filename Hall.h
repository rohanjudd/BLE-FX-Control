// Hall.h
// Class for handling input from a Hall effect sensor
// Supports linearising sensor response, mapping to 0-127 and inversion

#ifndef Hall_h
#define Hall_h

#include <Arduino.h>

class Hall {
  private:
    int _pin;
    int _raw;
    double _distance = 0.00;
    byte _value;
    byte _lastValue;

    bool _invert;
    bool _newValue;

  public: 
    Hall(int pin); 
    bool getEvent();
    byte getValue();
    void set_invert(bool invert);
};

#endif
