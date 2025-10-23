#include "OLED.h"

// Configuration Settings ---------------------->
#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 32 // OLED display height, in pixels
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32

OLED::OLED() 
{
}

void OLED::begin()
{
  _display = new Adafruit_SSD1306(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
  _display->begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
  _display->setTextSize(2);      // Normal 1:1 pixel scale
  _display->setTextColor(SSD1306_WHITE); // Draw white text
  _display->cp437(true);         // Use full 256 char 'Code Page 437' font
  sprintf(_buffer, "Ready");
  display_message();
}

void OLED::enable(bool on)
{
  if(on)
  {
      _display->ssd1306_command(SSD1306_DISPLAYON);
  }
  else
  {
      _display->ssd1306_command(SSD1306_DISPLAYOFF);
  }
}

void OLED::invert(bool invert)
{
  _display->invertDisplay(invert);
}

void OLED::draw_mode() 
{
  sprintf(_buffer, "MODE:");
  _display->clearDisplay();
  _display->setCursor(0, 0);     // Start at top-left corner
  _display->println(_buffer);
  _display->display();
}


void OLED::display_message() 
{
  _display->clearDisplay();
  _display->setCursor(0, 0);     // Start at top-left corner
  _display->println(_buffer);
  _display->display();
}

void OLED::display_string(String s) 
{
  enable(true);
  _display->clearDisplay();
  _display->setCursor(0, 0);     // Start at top-left corner
  _display->println(s);
  _display->display();
}


void OLED::display_int(int val) 
{
  sprintf(_buffer, "CC:%d", val);
  display_message();
}
