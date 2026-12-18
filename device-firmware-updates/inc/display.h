#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

extern Adafruit_SSD1306 display;

bool initialize_display();
void print_line(String text, int row, int column, int text_size);
void print_time_now();
