// AmpControl.cpp

#include "AmpControl.h"

#define DEBUG // Uncomment to enable debug prints
//#define PRINT_BYTES // Uncomment to enable hex byte printing of all sent data

// Debug Macros ------------------------------------>
#ifdef DEBUG
  #define DEBUG_PRINT(x) Serial.print(x)
  #define DEBUG_PRINTLN(x) Serial.println(x)
#else
  #define DEBUG_PRINT(x)
  #define DEBUG_PRINTLN(x)
#endif

#ifdef PRINT_BYTES
  #define PRINT_BYTES(buf, len) printHexBuffer(buf, len)
#else
  #define PRINT_BYTES(buf, len)
#endif

// BLE MIDI GATT INFO ----------------------------->
#define UUID "03b80e5a-ede8-4b33-a751-6ce34ec4c700"
#define CHARACTERISTIC "7772e5db-3868-4112-a1a9-f2669d106bf3"
#define EXP_CC 11

// BLE MIDI DATA ------------------------------------>
static byte SYSEX_START = 0xF0;
static byte SYSEX_END = 0xF7;
static byte device[] = {0x41,0x10,0x01};
static byte prefix[] = {0x05,0x0D,0x12};
static byte pedalfx_enable[] = {0x20,0x02,0x40,0x01};
static byte volume[] = {0x20,0x00,0x20,0x01};
static byte solo[] = {0x20,0x01,0x50,0x00};
static byte pedal_mode[] = {0x10,0x01,0x20,0x00};

// Raw sysex commands for initial setup
static byte wl_raw0[] = {0x80,0x80,0xf0,0x41,0x10,0x00,0x00,0x00,0x00,0x10,0x12,0x10,0x00,0x00,0x00,0x00,0x01,0x00};
static byte wl_raw1[] = {0x80,0x08,0x00,0x01,0x01,0x01,0x00,0x01,0x01,0x01,0x61,0x80,0xf7,0x80,0xf0,0x41,0x10,0x00};
static byte wl_raw2[] = {0x80,0x00,0x00,0x00,0x10,0x12,0x10,0x01,0x00,0x00,0x0b,0x00,0x7f,0x01,0x00,0x7f,0x32,0x00};
static byte wl_raw3[] = {0x80,0x7f,0x30,0x00,0x7f,0x31,0x00,0x7f,0x32,0x00,0x7f,0x35,0x00,0x7f,0x36,0x00,0x7f,0x3b};
static byte wl_raw4[] = {0x80,0x80,0xf7,0x80,0xf0,0x41,0x10,0x00,0x00,0x00,0x00,0x10,0x12,0x10,0x02,0x00,0x00,0x0b};
static byte wl_raw5[] = {0x80,0x00,0x7f,0x01,0x00,0x7f,0x32,0x00,0x7f,0x30,0x00,0x7f,0x31,0x00,0x7f,0x32,0x00,0x7f};
static byte wl_raw6[] = {0x80,0x35,0x00,0x7f,0x36,0x00,0x7f,0x3a,0x80,0xf7,0x80,0xf0,0x41,0x10,0x00,0x00,0x00,0x00};
static byte wl_raw7[] = {0x80,0x10,0x12,0x10,0x03,0x00,0x00,0x0b,0x00,0x7f,0x01,0x00,0x7f,0x32,0x00,0x7f,0x30,0x00};
static byte wl_raw8[] = {0x80,0x7f,0x31,0x00,0x7f,0x32,0x00,0x7f,0x35,0x00,0x7f,0x36,0x00,0x7f,0x39,0x80,0xf7};

// Helper Functions ------------------------------------>
void printHex(uint8_t num) 
{
  char hexCar[2];
  sprintf(hexCar, "%02X ", num);
  DEBUG_PRINT(hexCar);
}

void printHexBuffer(byte buf[], size_t len) 
{
  char hex[2];
  for(int i=0; i<len; i++)
  {
    sprintf(hex, "%02X ", buf[i]);
    Serial.print(hex);
  }
  Serial.println();
}

// AmpControl Class Methods ------------------------------------>
AmpControl::AmpControl() 
{
  // Don't initialize BLE here, call begin() in main sketch, prevents runtime crash
  _connected = false;
  _soloActive = false;
  _pedalFXactive = false;
}

// Initialize BLE and set connection parameters
void AmpControl::connect() 
{
  Serial.println("Searching....");
  _peripheral = BLE.available();
  if(_peripheral)
  {
    Serial.print("Found ");
    Serial.print(_peripheral.address());
    Serial.print(" '");
    Serial.print(_peripheral.localName());
    Serial.print("' ");
    Serial.println(_peripheral.advertisedServiceUuid());
    BLE.stopScan();
    delay(500);
    _connected = bind_to_characteristic();
  }
}

// Returns true if connected to a peripheral
bool AmpControl::connected()
{
  return _connected;
}

// Returns true if a peripheral has been found
bool AmpControl::peripheral_found()
{
  if (_peripheral);
  {
    return true;
  }
  return false;
}

// Sends raw setup sysex commands to configure amp for foot controls
void AmpControl::send_setup()
{
  DEBUG_PRINTLN("Sending raw setup sysex");
  send_raw_sysex(wl_raw0, sizeof(wl_raw0));
  send_raw_sysex(wl_raw1, sizeof(wl_raw1));
  send_raw_sysex(wl_raw2, sizeof(wl_raw2));
  send_raw_sysex(wl_raw3, sizeof(wl_raw3));
  send_raw_sysex(wl_raw4, sizeof(wl_raw4));
  send_raw_sysex(wl_raw5, sizeof(wl_raw5));
  send_raw_sysex(wl_raw6, sizeof(wl_raw6));
  send_raw_sysex(wl_raw7, sizeof(wl_raw7));
  send_raw_sysex(wl_raw8, sizeof(wl_raw8));
  delay(100);
}

// Start scanning for peripherals advertising the MIDI service
void AmpControl::start_scan()
{
  BLE.scanForUuid(UUID);
}

// Initialize the BLE service
void AmpControl::begin()
{
  BLE.begin();
  BLE.setConnectionInterval(8, 8); // set interval to lowest setting (Every 7.5ms)
}

// Attempts to bind to the MIDI characteristic of the connected peripheral
bool AmpControl::bind_to_characteristic()
{
  Serial.print("Connecting ...");

  if (_peripheral.connect()) 
  {
    Serial.println("Connected");
  } else {
    Serial.println("Failed to connect!");
    return false;
  }

  Serial.print("Discovering attributes ...");
  if (_peripheral.discoverAttributes()) 
  {
    Serial.println("Attributes discovered");
  } else {
    Serial.println("Attribute discovery failed!");
    _peripheral.disconnect();
    return false;
  }

  _characteristic = _peripheral.characteristic(CHARACTERISTIC);

  if (!_characteristic) 
  {
    Serial.println("Peripheral does not have Midi characteristic");
    _peripheral.disconnect();
    return false;
  } 
  else if (_characteristic.canWrite()) 
  {
    return true;
  }
  else
  {
    Serial.println("Peripheral does not have a writable Midi characteristic");
    _peripheral.disconnect();
    return false;
  }
}

// Send a sysex command with checksum and timestamp
void AmpControl::send_sysex(byte cmd[], byte cmd_len, byte val){
  int buffer_len = cmd_len + 13;
  byte buffer[buffer_len];
  auto currentTimeStamp = millis() & 0x01FFF;
  buffer[0] = ((currentTimeStamp >> 7) & 0x3F) | 0x80; // 6 bits plus MSB
  buffer[1] = (currentTimeStamp & 0x7F) | 0x80;     // 7 bits plus MSB
  buffer[2] = SYSEX_START;
  buffer[3] = device[0];
  buffer[4] = device[1];
  buffer[5] = device[2];
  buffer[6] = prefix[0];
  buffer[7] = prefix[1];
  buffer[8] = prefix[2];
  int total = 0;
  for(int p = 9; p<cmd_len+9; p++){
    buffer[p] = cmd[p-9];
    total += cmd[p-9];
  }
  buffer[buffer_len - 4] = val;
  total += byte(val);
  byte checksum = 128 - (total % 128);
  buffer[buffer_len - 3] = checksum;
  buffer[buffer_len - 2] = buffer[1];
  buffer[buffer_len - 1] = SYSEX_END;

  PRINT_BYTES(buffer, sizeof(buffer));
  _characteristic.writeValue(buffer, buffer_len);
}

// Send raw sysex commands without modification
void AmpControl::send_raw_sysex(byte cmd[], byte cmd_len){
  byte buffer[cmd_len];
  for(int p = 0; p<cmd_len; p++){
    buffer[p] = cmd[p];
  }

  PRINT_BYTES(buffer, sizeof(buffer));
  _characteristic.writeValue(buffer, cmd_len);
}

// Send a control change CC message to a channel with a value 0-127
void AmpControl::send_cc(byte cc_num, byte val) {
  DEBUG_PRINT("CC:");
  DEBUG_PRINTLN(val);
  int buffer_len = 5;
  byte buffer[buffer_len];
  auto currentTimeStamp = millis() & 0x01FFF;
  buffer[0] = ((currentTimeStamp >> 7) & 0x3F) | 0x80; // 6 bits plus MSB
  buffer[1] = (currentTimeStamp & 0x7F) | 0x80;     // 7 bits plus MSB
  buffer[2] = 0xB0;
  buffer[3] = byte(cc_num);
  buffer[4] = byte(val);

  PRINT_BYTES(buffer, sizeof(buffer));
  _characteristic.writeValue(buffer, buffer_len);
}

// Send an expression value 0-127
void AmpControl::send_exp(byte val)
{
  send_cc(EXP_CC, val);
}

// Toggle between pedal fx mode and volume mode
void AmpControl::toggle_pedalfx() 
{
  if(!_pedalFXactive)
  {
    DEBUG_PRINTLN("sending pedalfx on");
    set_pedal_mode(2); // Set to pedal fx mode
    send_sysex(pedalfx_enable, sizeof(pedalfx_enable), 1);
    _pedalFXactive = true;
  }
  else
  {
    DEBUG_PRINTLN("sending pedalfx off");
    set_pedal_mode(1); // Set to volume mode
    send_sysex(pedalfx_enable, sizeof(pedalfx_enable), 0);
    _pedalFXactive = false;
  }
}

// Toggle solo mode on/off
void AmpControl::toggle_solo() 
{
  if(!_soloActive)
  {
    DEBUG_PRINTLN("sending solo on");
    send_sysex(solo, sizeof(solo), 1);
    _soloActive = true;
  }
  else
  {
    DEBUG_PRINTLN("sending solo off");
    send_sysex(solo, sizeof(solo), 0);
    _soloActive = false;
  }
}

// Set volume level 0-100, not used as it breaks the BLE midi control
void AmpControl::set_volume(byte val) 
{
  val = constrain(val, 0, 100);
  DEBUG_PRINT("sending volume: ");
  DEBUG_PRINTLN(val);
  send_sysex(volume, sizeof(volume), val);
}

// Set pedal mode, 1=volume, 2=pedal fx
void AmpControl::set_pedal_mode(byte val) 
{
  val = constrain(val,1,2);
  DEBUG_PRINT("sending pedal mode: ");
  DEBUG_PRINTLN(val);
  send_sysex(pedal_mode, sizeof(pedal_mode), val);
}