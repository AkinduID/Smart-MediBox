#include "menu.h"

#include <Arduino.h>

#include "alarm.h"
#include "clock.h"
#include "config.h"
#include "display.h"

namespace {
int current_mode = 0;
constexpr int max_modes = 4;
String mode_list[] = {"1-Set Time", "2-Set Alarm 1", "3-Set Alarm 2",
                      "4-Disable Alarms"};

int wait_for_button_press() {
  while (true) {
    if (digitalRead(pins::up_button) == LOW) {
      delay(200);
      return pins::up_button;
    }
    if (digitalRead(pins::down_button) == LOW) {
      delay(200);
      return pins::down_button;
    }
    if (digitalRead(pins::ok_button) == LOW) {
      delay(200);
      return pins::ok_button;
    }
    if (digitalRead(pins::cancel_button) == LOW) {
      delay(200);
      return pins::cancel_button;
    }
    update_time();
  }
}

void set_alarm(int alarm) {
  int temp_hour = alarm_hours[alarm];
  while (true) {
    display.clearDisplay();
    print_line("Enter alarm hour: " + String(temp_hour), 0, 0, 2);
    int pressed = wait_for_button_press();
    if (pressed == pins::up_button) {
      delay(200);
      temp_hour = (temp_hour + 1) % 24;
    } else if (pressed == pins::down_button) {
      delay(200);
      temp_hour = (temp_hour + 23) % 24;
    } else if (pressed == pins::ok_button) {
      delay(200);
      alarm_hours[alarm] = temp_hour;
      break;
    } else if (pressed == pins::cancel_button) {
      delay(200);
      break;
    }
  }

  int temp_minute = alarm_minutes[alarm];
  while (true) {
    display.clearDisplay();
    print_line("Enter alarm_minutes: " + String(temp_minute), 0, 0, 2);
    int pressed = wait_for_button_press();
    if (pressed == pins::up_button) {
      delay(200);
      temp_minute = (temp_minute + 1) % 60;
    } else if (pressed == pins::down_button) {
      delay(200);
      temp_minute = (temp_minute + 59) % 60;
    } else if (pressed == pins::ok_button) {
      delay(200);
      alarm_minutes[alarm] = temp_minute;
      break;
    } else if (pressed == pins::cancel_button) {
      delay(200);
      break;
    }
  }
  display.clearDisplay();
  print_line("Alarm is set", 0, 0, 2);
  delay(1000);
}

void set_time() {
  int temp_hour = hours;
  while (true) {
    display.clearDisplay();
    print_line("Enter hour: " + String(temp_hour), 0, 0, 2);
    int pressed = wait_for_button_press();
    if (pressed == pins::up_button) {
      delay(200);
      temp_hour = (temp_hour + 1) % 24;
      time_config::utc_offset += 3600;
    } else if (pressed == pins::down_button) {
      delay(200);
      temp_hour = (temp_hour + 23) % 24;
      time_config::utc_offset -= 3600;
    } else if (pressed == pins::ok_button) {
      delay(200);
      hours = temp_hour;
      break;
    } else if (pressed == pins::cancel_button) {
      delay(200);
      break;
    }
  }

  int temp_minute = minutes;
  while (true) {
    display.clearDisplay();
    print_line("Enter minutes: " + String(temp_minute), 0, 0, 2);
    int pressed = wait_for_button_press();
    if (pressed == pins::up_button) {
      delay(200);
      temp_minute = (temp_minute + 1) % 60;
      time_config::utc_offset += 60;
    } else if (pressed == pins::down_button) {
      delay(200);
      temp_minute = (temp_minute + 59) % 60;
      time_config::utc_offset -= 60;
    } else if (pressed == pins::ok_button) {
      delay(200);
      minutes = temp_minute;
      break;
    } else if (pressed == pins::cancel_button) {
      delay(200);
      break;
    }
  }
  configTime(time_config::utc_offset, time_config::utc_offset_dst,
             time_config::ntp_server);
  display.clearDisplay();
  print_line("Time is set", 0, 0, 2);
  delay(1000);
}
}

void goto_menu() {
  while (digitalRead(pins::cancel_button) == HIGH) {
    display.clearDisplay();
    print_line(mode_list[current_mode], 0, 0, 2);
    int pressed = wait_for_button_press();

    if (pressed == pins::up_button) {
      delay(200);
      current_mode = (current_mode + 1) % max_modes;
    } else if (pressed == pins::down_button) {
      delay(200);
      current_mode = (current_mode + max_modes - 1) % max_modes;
    } else if (pressed == pins::ok_button) {
      delay(200);
      if (current_mode == 0) {
        set_time();
      } else if (current_mode == 1 || current_mode == 2) {
        set_alarm(current_mode - 1);
      } else if (current_mode == 3) {
        alarm_enabled = false;
      }
      Serial.println(current_mode);
    } else if (pressed == pins::cancel_button) {
      delay(200);
      break;
    }
  }
}
