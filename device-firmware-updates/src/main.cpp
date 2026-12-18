#include <Arduino.h>
#include <WiFi.h>

#include "alarm.h"
#include "clock.h"
#include "config.h"
#include "display.h"
#include "menu.h"
#include "mqtt.h"
#include "servo_control.h"
#include "temperature.h"
#include "wifi.h"

void setup() {
  Serial.begin(115200);
  pinMode(pins::buzzer, OUTPUT);
  pinMode(pins::led, OUTPUT);
  pinMode(pins::cancel_button, INPUT);
  pinMode(pins::ok_button, INPUT);
  pinMode(pins::up_button, INPUT);
  pinMode(pins::down_button, INPUT);

  initialize_servo_control();
  initialize_temperature_sensor();
  if (!initialize_display()) {
    for (;;) {
    }
  }

  connect_wifi();
  display.clearDisplay();
  print_line("Connected to WiFi", 0, 0, 2);

  configTime(time_config::utc_offset, time_config::utc_offset_dst,
             time_config::ntp_server);

  display.clearDisplay();
  print_line("Welcome to MediBox!", 0, 0, 2);
  delay(2000);
  display.clearDisplay();
  setup_mqtt();
}

void loop() {
  update_time_with_check_alarm();
  if (digitalRead(pins::ok_button) == LOW) {
    delay(200);
    goto_menu();
  }

  mqtt_loop();
  update_temperature();
  publish_light_level(update_light_level());
  delay(1000);
}
