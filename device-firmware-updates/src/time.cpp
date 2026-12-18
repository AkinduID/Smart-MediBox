#include "clock.h"

#include <Arduino.h>
#include <time.h>

#include "alarm.h"
#include "config.h"
#include "display.h"

long time_config::utc_offset = 19800;

int days = 0;
int hours = 0;
int minutes = 0;
int seconds = 0;

void update_time() {
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  char time_value[8];

  strftime(time_value, sizeof(time_value), "%H", &timeinfo);
  hours = atoi(time_value);
  strftime(time_value, sizeof(time_value), "%M", &timeinfo);
  minutes = atoi(time_value);
  strftime(time_value, sizeof(time_value), "%S", &timeinfo);
  seconds = atoi(time_value);
  strftime(time_value, sizeof(time_value), "%d", &timeinfo);
  days = atoi(time_value);
}

void update_time_with_check_alarm() {
  update_time();
  print_time_now();
  if (alarm_enabled) {
    for (int i = 0; i < n_alarms; ++i) {
      if (!alarm_triggered[i] && alarm_hours[i] == hours &&
          alarm_minutes[i] == minutes) {
        ring_alarm();
        alarm_triggered[i] = true;
      }
    }
  }
}
