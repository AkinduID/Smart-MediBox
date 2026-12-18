#include "temperature.h"

#include <Arduino.h>
#include <DHTesp.h>

#include "config.h"
#include "display.h"
#include "mqtt.h"

namespace {
DHTesp dht_sensor;
}

void initialize_temperature_sensor() {
  dht_sensor.setup(pins::temperature_sensor, DHTesp::DHT22);
}

void update_temperature() {
  TempAndHumidity data = dht_sensor.getTempAndHumidity();
  publish_temperature(data.temperature, data.humidity);
  if (data.temperature > 35) {
    display.clearDisplay();
    print_line("TEMP HIGH", 0, 40, 1);
    delay(200);
  } else if (data.temperature < 25) {
    display.clearDisplay();
    print_line("TEMP LOW", 0, 40, 1);
    delay(200);
  }
  if (data.humidity > 40) {
    display.clearDisplay();
    print_line("HUMIDITY HIGH", 0, 50, 1);
    delay(200);
  } else if (data.humidity < 20) {
    display.clearDisplay();
    print_line("HUMIDITY LOW", 0, 50, 1);
    delay(200);
  }
}
