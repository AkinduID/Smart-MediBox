#include <Arduino.h>
#include <WiFi.h>

#include "clock.h"
#include "config.h"
#include "display.h"
#include "menu.h"
#include "temperature.h"

void setup() {
  pinMode(pins::buzzer, OUTPUT);
  pinMode(pins::led, OUTPUT);
  pinMode(pins::cancel_button, INPUT);
  pinMode(pins::ok_button, INPUT);
  pinMode(pins::up_button, INPUT);
  pinMode(pins::down_button, INPUT);
  initialize_temperature_sensor();

  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, display_config::address)) {
    Serial.println("SSD1306 Allocation Failed");
    for (;;) {
    }
  }
  display.display();
  delay(500);

  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    display.clearDisplay();
    print_line("Connecting to WiFi...", 0, 0, 2);
  }

  display.clearDisplay();
  print_line("Connected to WiFi", 0, 0, 2);

  configTime(time_config::utc_offset, time_config::utc_offset_dst,
             time_config::ntp_server);

  display.clearDisplay();
  print_line("Welcome to MediBox!", 0, 0, 2);
  delay(2000);
  display.clearDisplay();
}

void loop() {
  update_time_with_check_alarm();
  if (digitalRead(pins::ok_button) == LOW) {
    delay(200);
    goto_menu();
  }
  check_temp();
}
