#pragma once

// Menu controls
void goto_menu();

// Clock and alarms
extern int days;
extern int hours;
extern int minutes;
extern int seconds;
extern bool alarm_enabled;
extern int n_alarms;
extern int alarm_hours[2];
extern int alarm_minutes[2];
extern bool alarm_triggered[2];

void update_time();
void update_time_with_check_alarm();
void ring_alarm();

// Temperature and light control
void initialize_temperature_sensor();
void update_temperature();
void initialize_servo_control();
float update_light_level();
void set_min_angle(float angle);
void set_control_factor(float factor);
float get_min_angle();
float get_control_factor();
