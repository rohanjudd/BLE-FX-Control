// Project Libraries ------------------------------------>
#include "LED.h"
#include "Tactile.h"
#include "Analogue.h"
#include "Nav.h"
#include "Hall.h"
#include "IMU.h"
#include "OLED.h"
#include "AmpControl.h"

#define EXP_CC 11

//#define TIMING  // Uncomment to enable timing reports
// Timing Macros ------------------------------------>

#ifdef TIMING
#define REPORT_TIMING() print_stopwatch()
#else
#define REPORT_TIMING()
#endif

// Mode Struct ------------------------------------>
enum : byte { POT,
              HALL,
              TILT,
              LATENCY };
enum : byte { ANGLE,
              ACC,
              SWITCH };
struct ModeStruct {
  char name[10];
  byte device;
  bool invert;
  byte imu_mode;
};

ModeStruct modes[7] = {
  { "HALL STD", HALL, false, 0 },
  { "HALL INV", HALL, true, 0 },
  { "IMU ANG", TILT, false, ANGLE },
  { "IMU ACC", TILT, false, ACC },
  { "IMU SWI", TILT, false, SWITCH },
  { "POT", POT, false, 0 },
  { "LATENCY", LATENCY, false, 0 }

};

byte mode_index = 1;
byte num_modes = 7;


bool force_update = false; // Set to true to force continuous updates regardless of event detection

// Construct Interface Objects ------------------------------------>
LED led1(LED_BUILTIN);
Tactile button = Tactile(9);
byte tact_cc[] = { 0, 80, 81, 82, 85, 86 };
Analogue pot(A0, 0, 16300);
Hall hall(A1);
Nav nav(A2, 12000, 8000, 5000, 2000, 0);
IMU imu;
AmpControl amp;
OLED oled;

// Timing Variables ------------------------------------>
unsigned long loop_start;         // Time at start of loop
unsigned long stopwatch[5]; // Array to hold timing intervals
size_t num_intervals = 5; // Number of timing intervals to report


// Setup Function ------------------------------------>
void setup() {

  pinMode (P0_13, OUTPUT); 
  digitalWrite(P0_13, LOW); // Sets the battery charging to 100mA mode
  analogReadResolution(14);
  Serial.begin(115200);
  //while (!Serial); // Remove comment to pause until serial connected
  imu.begin();
  led1.on();
  oled.begin();
  delay(500);

  amp.begin();
  amp.start_scan();
  delay(500);
}

//  Main Loop ------------------------------------>
void loop() {
  amp.connect();
  if (amp.connected()) {
    oled.display_string("Connected");
    delay(300);
    oled.enable(false); // Disable display to reduce Vcc noise
    amp.send_setup();
    amp.set_pedal_mode(1);
    while (amp.connected()) {
      loop_start = micros();
      control_loop();
      stopwatch[4] = micros();
      REPORT_TIMING();
    }
    Serial.println("Peripheral disconnected");
  }
}

// Timing Report Function ------------------------------------>
void print_stopwatch() {
  Serial.print(modes[mode_index].name);
  Serial.print(",");
  Serial.print(loop_start);
  Serial.print(",");
  for (int i = 0; i < num_intervals; i++) {
    if (stopwatch[i] >= loop_start) {
      Serial.print(stopwatch[i] - loop_start);
    } else {
      Serial.print(-1); // Indicator that this interval was not recorded
    }
    Serial.print(",");
  }
  Serial.println();
  memset(stopwatch, 0, sizeof(stopwatch)); // Clear stopwatch array for next use
}

// Mode Management ------------------------------------>
void next_mode() {
  mode_index += 1;
  if (mode_index >= num_modes) {
    mode_index = 0; // Wrap around to first mode
  }
  if (modes[mode_index].device == HALL) {
    hall.set_invert(modes[mode_index].invert);
  }
  if (modes[mode_index].device == TILT) {
    imu.set_invert(modes[mode_index].invert);
  }
  if (modes[mode_index].device == POT) {
    pot.set_invert(modes[mode_index].invert);
  }
  imu.set_mode(modes[mode_index].imu_mode);
  Serial.println(modes[mode_index].name);
  oled.display_string(modes[mode_index].name);
  delay(300);

  // Special display modes for power consumption testing
  if (modes[mode_index].device == TILT){
    oled.display_string("");
    oled.invert(true); // Sets display to full white
  }
  else
  {
    oled.invert(false);
    if (modes[mode_index].device != POT) { // Keep display on for dynamic OLED update tet
      oled.enable(false); // Disable display to reduce Vcc noise
    }
  }

}

// Main Control Loop ------------------------------------>
void control_loop() {
  stopwatch[0] = micros();

  if (modes[mode_index].device == LATENCY) {
    if (button.getEvent()) {
      stopwatch[1] = micros();
      if (button.getState())
      {
        amp.send_exp(0);
      }
      else
      {
        amp.send_exp(127);
      }
      stopwatch[2] = micros();
    }
  }
  else{
    if(button.getEvent()) {
      if (button.getState()) {
        amp.toggle_pedalfx();
      }
    }
  }

  if (modes[mode_index].device == TILT) {
    if (modes[mode_index].imu_mode == SWITCH) {
      if (imu.getEvent()) {
        if (imu.getValue() == 127) {
          amp.toggle_solo();
        }
      }
    } else {
      if (imu.getEvent() || force_update)
      //if(true)
      {
        stopwatch[1] = micros();
        byte val = imu.getValue();
        stopwatch[2] = micros();
        amp.send_exp(val);
        stopwatch[3] = micros();
      }
    }
  }

  if (modes[mode_index].device == HALL) {
    //if (hall.getEvent() || force_update)
    if(true)
    {
      hall.getEvent();
      stopwatch[1] = micros();
      byte val = hall.getValue();
      stopwatch[2] = micros();
      amp.send_exp(val);
      stopwatch[3] = micros();
    }
  }


  if (modes[mode_index].device == POT) {
    oled.display_int(random(10000000)); // Dynamic display content for power consumption tests
    if (pot.getEvent() || force_update)
    {
      stopwatch[1] = micros();
      byte val = pot.getValue();
      stopwatch[2] = micros();
      amp.send_exp(val);
      stopwatch[3] = micros();
    }
  }

  // Check nav switch events in all modes
  if (nav.getEvent()) {
    byte tact_val = nav.getValue();
    if (tact_val == 1) {
      next_mode();
    } else {
      byte cc = tact_cc[tact_val]; // Map nav value to CC
      amp.send_cc(cc, 127); // Triggers CC switch press
      amp.send_cc(cc, 0); // Send CC off message immediately after
    }
  }
}