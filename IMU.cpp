// IMU.cpp

#include "IMU.h"
enum : byte {ANGLE, ACC, SWITCH};

// Constructor
IMU::IMU() 
{
  _lastTime = 0;
  _lastInterval = 0;

  _mode = ANGLE;
  _value = 0;
  _lastValue = 0;
  _triggered = false;
  _newValue = false;
  _invert = false;
}

// Initialize the IMU and perform calibration
void IMU::begin()
{
  _LSM = new LSM6DS3(I2C_MODE, 0x6A); 
  _LSM->begin();
  calibrate(250, 250);
  _lastTime = micros();
}

boolean IMU::getEvent() {
  read_data();
  long currentTime = micros();
  _lastInterval = currentTime - _lastTime;
  _lastTime = currentTime;
  float lastFrequency = (float) 1000000.0 / _lastInterval;

  if(_mode == ACC)
  {
    int scaled_acc = int(_gyroY * 1000); // Scale to avoid floating point
    _value = constrain(map(scaled_acc, -100000, 100000, 0, 127), 0, 127); // Map to 0-127
  }
  if(_mode == ANGLE)
  {
    _gyroCorrectedPitch = _gyroCorrectedPitch + ((_gyroY - _gyroDriftY) / lastFrequency); // Integrate gyro to get pitch angle
    uint scaled_value = uint(_gyroCorrectedPitch * 1000); // Scale to avoid floating point
    _value = constrain(map(scaled_value, 0, 45000, 0, 127), 0, 127); // Map to 0-127
  }
  if(_mode == SWITCH)
  {
    _value = 0;
    if(!_triggered && _gyroY > 120.0) // large positive spike on gyroY axis
    {
      _triggered = true;
      _value = 127;
    }
    if(_triggered && _gyroY < 40.0) // wait for gyroY to return to near zero to prevent re-triggering
    {
      _triggered = false;
    }
  }

  if(_invert)
  {
    _value = 127 - _value;
  }
  
  _newValue = (_value != _lastValue);
  _lastValue = _value;
  return _newValue;
}

void IMU::read_data()
{
  // Z and Y swapped due to device orientation
  _accelX = _LSM->readFloatAccelX();
  _accelZ = _LSM->readFloatAccelY();
  _accelY = _LSM->readFloatAccelZ();
  _gyroX = _LSM->readFloatGyroX();
  _gyroZ = _LSM->readFloatGyroY();
  _gyroY = _LSM->readFloatGyroZ();
}

void IMU::calibrate(int delayMillis, int calibrationMillis) {

  int calibrationCount = 0;
  delay(delayMillis); // to avoid the disturbance of button press

  float sumX, sumY, sumZ;
  int startTime = millis();
  while (millis() < startTime + calibrationMillis)
  {
    read_data();
    // ideally gyroX/Y/Z == 0, anything else is drift
    sumX += _gyroX;
    sumY += _gyroY;
    sumZ += _gyroZ;
    calibrationCount++;
  }

  if (calibrationCount == 0) {
    Serial.println("Failed to calibrate");
  }
  _gyroDriftX = sumX / calibrationCount;
  _gyroDriftY = sumY / calibrationCount;
  _gyroDriftZ = sumZ / calibrationCount;
}

// Returns the last read value 0-127
byte IMU::getValue() 
{
  _newValue = false;
  return _value;
}

// Set inversion on/off
void IMU::set_invert(bool invert)
{
  _invert = invert;
}

// Set the mode of operation: ANGLE, ACC or SWITCH
void IMU::set_mode(byte mode)
{
  _mode = mode;
}
