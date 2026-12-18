#include "mqtt.h"

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <cstring>

#include "alarm.h"
#include "config.h"
#include "servo_control.h"

namespace {
WiFiClient wifi_client;
PubSubClient mqtt_client(wifi_client);

void receive_callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message Received [");
  Serial.print(topic);
  Serial.print("] ");
  String message;
  message.reserve(length);
  for (unsigned int i = 0; i < length; ++i) {
    message += static_cast<char>(payload[i]);
  }
  Serial.println(message);

  if (strcmp(topic, "MEDIBOX-ANGLE") == 0) {
    set_min_angle(message.toFloat());
  } else if (strcmp(topic, "MEDIBOX-CTRLFACTOR") == 0) {
    set_control_factor(message.toFloat());
  } else if (strcmp(topic, "MEDIBOX-ALARM1") == 0 && message.length() > 0) {
    alarm_triggered[0] = message[0] == '1';
    if (alarm_triggered[0]) {
      alarm_enabled = true;
    }
  } else if (strcmp(topic, "MEDIBOX-ALARM2") == 0 && message.length() > 0) {
    alarm_triggered[1] = message[0] == '1';
    if (alarm_triggered[1]) {
      alarm_enabled = true;
    }
  }
}

void connect_to_broker() {
  while (!mqtt_client.connected()) {
    Serial.println("Attempting MQTT Connection");
    if (mqtt_client.connect("ESP-123456789")) {
      Serial.println("Connected to MQTT Broker");
      mqtt_client.subscribe("MEDIBOX-ANGLE");
      mqtt_client.subscribe("MEDIBOX-CTRLFACTOR");
      mqtt_client.subscribe("MEDIBOX-ALARM1");
      mqtt_client.subscribe("MEDIBOX-ALARM2");
      mqtt_client.subscribe("MEDIBOX-ALARM3");
      mqtt_client.publish("MEDIBOX-CTRLFACTOR",
                          String(get_control_factor(), 2).c_str());
      mqtt_client.publish("MEDIBOX-ANGLE", String(get_min_angle(), 2).c_str());
    } else {
      Serial.print("Failure! Code ");
      Serial.println(mqtt_client.state());
      delay(5000);
    }
  }
}
}

void setup_mqtt() {
  mqtt_client.setServer(mqtt_config::broker, mqtt_config::port);
  mqtt_client.setCallback(receive_callback);
}

void mqtt_loop() {
  if (!mqtt_client.connected()) {
    connect_to_broker();
  }
  mqtt_client.loop();
}

void publish_temperature(float temperature, float humidity) {
  char temperature_value[8];
  char humidity_value[8];
  String(temperature, 2).toCharArray(temperature_value,
                                     sizeof(temperature_value));
  String(humidity, 2).toCharArray(humidity_value, sizeof(humidity_value));
  Serial.print("Temperature ");
  Serial.println(temperature_value);
  Serial.print("Humidity ");
  Serial.println(humidity_value);
  mqtt_client.publish("MEDIBOX-TEMP", temperature_value);
  mqtt_client.publish("MEDIBOX-HUMIDITY", humidity_value);
}

void publish_light_level(float light_level) {
  char light_value[8];
  String(light_level, 2).toCharArray(light_value, sizeof(light_value));
  Serial.print("luxAr ");
  Serial.println(light_value);
  mqtt_client.publish("MEDIBOX-LUX", light_value);
}
