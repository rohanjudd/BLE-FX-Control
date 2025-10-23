// AmpControl.h
// Manages BLE MIDI conection to BOSS KATANA:GO
// Supports sending pedal modes, volume, fx expression and solo toggle

#ifndef AmpControl_h
#define AmpControl_h

#include <Arduino.h>
#include <ArduinoBLE.h>

class AmpControl {
  private:
    BLECharacteristic _characteristic; // BLE characteristic for MIDI data
    BLEDevice _peripheral; // Connected peripheral device
    bool _connected;
    bool _soloActive;
    bool _pedalFXactive;

    void send_sysex(byte cmd[], byte cmd_len, byte val);
    void send_raw_sysex(byte cmd[], byte cmd_len);

  public: 
    AmpControl(); 
    void begin();
    void connect();
    bool connected();
    bool peripheral_found();
    void start_scan();
    void send_setup();
    bool bind_to_characteristic();

    void toggle_solo();
    void toggle_pedalfx();
    void set_volume(byte val);
    void set_pedal_mode(byte val);
    void send_exp(byte val);
    void send_cc(byte cc_num, byte val);
};

#endif
