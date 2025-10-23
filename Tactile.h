// Tactile.h
// Class for handling input from a tactile button (momentary switch)
// Returns state as boolean, with event detection for state changes

#ifndef Tactile_h
#define Tactile_h

#include <Arduino.h>

class Tactile {
  private:
    int _pin;
    bool _state;
    bool _lastState;
    bool _newState;

  public: 
    Tactile(int pin);
    bool getRaw();
    bool getEvent();
    bool getState();
};

#endif
