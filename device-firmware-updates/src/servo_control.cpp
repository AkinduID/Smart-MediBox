#include "servo_control.h"

#include <Arduino.h>
#include <ESP32Servo.h>

#include "config.h"

namespace {
Servo servo;
float min_angle = 30;
float control_factor = 0.75;
float value_right = 0;
float value_left = 0;

void update_servo_position() {
  float direction = value_left >= value_right ? 1.5 : 0.5;
  int angle = min(
      static_cast<int>(min_angle * direction +
                       (180 - min_angle) * max(value_right, value_left) *
                           control_factor),
      180);
  servo.write(angle);
}
}

void initialize_servo_control() {
  pinMode(pins::ldr_left, INPUT);
  pinMode(pins::ldr_right, INPUT);
  servo.attach(pins::servo);
  analogReadResolution(10);
}

float update_light_level() {
  value_left = 1 - (analogRead(pins::ldr_left) / 1023.0f);
  value_right = 1 - (analogRead(pins::ldr_right) / 1023.0f);
  update_servo_position();
  return max(value_left, value_right);
}

void set_min_angle(float angle) {
  min_angle = angle;
  update_servo_position();
}

void set_control_factor(float factor) {
  control_factor = factor;
  update_servo_position();
}

float get_min_angle() {
  return min_angle;
}

float get_control_factor() {
  return control_factor;
}
