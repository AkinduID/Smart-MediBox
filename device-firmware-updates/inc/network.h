#pragma once

void connect_wifi();

void setup_mqtt();
void mqtt_loop();
void publish_temperature(float temperature, float humidity);
void publish_light_level(float light_level);
