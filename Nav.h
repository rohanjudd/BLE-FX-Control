#ifndef Nav_h
#define Nav_h

#include <Arduino.h>

class Nav {
  private:
    int _pin;
    int _noneThresh;
    int _rightThresh;
    int _downThresh;
    int _leftThresh;
    int _upThresh;
    int _raw;
    byte _value;
    byte _lastValue;
    bool _newValue;
    byte check_value(int raw);

  public: 
    Nav(int pin, int noneThresh, int rightThresh, int downThresh, int leftThresh, int upThresh); 
    bool getEvent();
    byte getValue();
    int getRaw();
};

#endif
