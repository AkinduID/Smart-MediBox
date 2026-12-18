#include "display.h"

#include <Wire.h>

#include "config.h"
#include "device.h"

Adafruit_SSD1306 display(display_config::width, display_config::height, &Wire,
                         display_config::reset_pin);

void print_line(String text, int row, int column, int text_size) {
  display.setTextSize(text_size);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(row, column);
  display.println(text);
  display.display();
}

void print_time_now() {
  display.clearDisplay();
  print_line(String(days), 0, 0, 2);
  print_line(":", 20, 0, 2);
  print_line(String(hours), 30, 0, 2);
  print_line(":", 50, 0, 2);
  print_line(String(minutes), 60, 0, 2);
  print_line(":", 80, 0, 2);
  print_line(String(seconds), 90, 0, 2);
}
