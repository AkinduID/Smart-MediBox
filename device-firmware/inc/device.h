#pragma once

// Menu controls
int wait_for_button_press();
void goto_menu();
void run_mode(int mode);
void set_alarm(int alarm);
void set_time();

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

// Temperature
void initialize_temperature_sensor();
void check_temp();
