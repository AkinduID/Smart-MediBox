#pragma once

#include <Arduino.h>
#include <Adafruit_SSD1306.h>

// Menu controls
void goto_menu();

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
void update_temperature();

// Servo and light control
void initialize_servo_control();
float update_light_level();
void set_min_angle(float angle);
void set_control_factor(float factor);
float get_min_angle();
float get_control_factor();

// Display
extern Adafruit_SSD1306 display;

bool initialize_display();
void print_line(String text, int row, int column, int text_size);
void print_time_now();

// Wi-Fi
void connect_wifi();

// MQTT
void setup_mqtt();
void mqtt_loop();
void publish_temperature(float temperature, float humidity);
void publish_light_level(float light_level);
