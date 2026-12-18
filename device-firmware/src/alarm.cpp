#include "device.h"

#include <Arduino.h>

#include "config.h"
#include "display.h"

bool alarm_enabled = true;
int n_alarms = 2;
int alarm_hours[2] = {0, 1};
int alarm_minutes[2] = {1, 10};
bool alarm_triggered[2] = {false, false};

namespace {
constexpr int notes[] = {262, 294, 330, 349, 392, 440, 494, 523};
}

void ring_alarm() {
  display.clearDisplay();
  print_line("Medicine Time", 0, 0, 2);
  digitalWrite(pins::led, HIGH);
  bool break_happened = false;
  while (!break_happened && digitalRead(pins::cancel_button) == HIGH) {
    for (int note : notes) {
      if (digitalRead(pins::cancel_button) == LOW) {
        delay(200);
        break_happened = true;
        break;
      }
      tone(pins::buzzer, note);
      delay(500);
      noTone(pins::buzzer);
      delay(500);
    }
  }
  digitalWrite(pins::led, LOW);
  display.clearDisplay();
}