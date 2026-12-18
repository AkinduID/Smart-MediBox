#pragma once

extern bool alarm_enabled;
extern int n_alarms;
extern int alarm_hours[2];
extern int alarm_minutes[2];
extern bool alarm_triggered[2];

void ring_alarm();
