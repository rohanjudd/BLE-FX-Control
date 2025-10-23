#ifndef OLED_h
#define OLED_h

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

class OLED 
{
  private:
    Adafruit_SSD1306* _display;
    char _buffer[30];


  public: 
    OLED(); 
    void begin();
    void draw_mode();
    void display_message(); 
    void display_string(String s);
    void display_int(int val);
    void enable(bool on);
    void invert(bool invert);
};

#endif
