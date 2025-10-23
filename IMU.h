// IMU.h
// Class for handling input from an IMU (LSM6DS3)
// Supports accelerometer and gyroscope modes, mapping to 0-127 and inversion
// Includes calibration routine to zero gyro drift

#ifndef IMU_h
#define IMU_h

#include <Arduino.h>
#include "LSM6DS3.h"
#include "Wire.h"

class IMU {
  private:
    // Sensor data
    float _accelX, _accelY, _accelZ;
    float _gyroX, _gyroY, _gyroZ;
    float _gyroDriftX, _gyroDriftY, _gyroDriftZ;
    float _gyroRollX, _gyroPitchY, _gyroYaw;
    float _accPitch, _gyroCorrectedPitch;

    // Timing
    long _lastTime;
    long _lastInterval;

    // State
    byte _value, _lastValue;
    bool _newValue, _invert, _triggered;
    byte _mode;

    LSM6DS3* _LSM; // Pointer LSM6DS3 instance of library objecy

    // Internal data read
    void read_data();

  public: 
    IMU(); 
    void calibrate(int samples, int delayMs);
    void begin();
    bool getEvent();
    byte getValue();
    void set_invert(bool invert);
    void set_mode(byte mode);
};

#endif