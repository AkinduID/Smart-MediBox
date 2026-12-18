#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

// Menu controls
int wait_for_button_press();
void goto_menu();
void run_mode(int mode);
void set_alarm(int alarm);
void set_time();

// Clock state and updates
extern int days;
extern int hours;
extern int minutes;
extern int seconds;

void update_time();
void update_time_with_check_alarm();

// Alarm state and control
extern bool alarm_enabled;
extern int n_alarms;
extern int alarm_hours[2];
extern int alarm_minutes[2];
extern bool alarm_triggered[2];

void ring_alarm();

// Temperature sensor
void initialize_temperature_sensor();
void check_temp();

// Display
extern Adafruit_SSD1306 display;

void print_line(String text, int row, int column, int text_size);
void print_time_now();
