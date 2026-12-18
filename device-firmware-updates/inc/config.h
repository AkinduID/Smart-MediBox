#pragma once

#include <stdint.h>

namespace pins {
constexpr uint8_t buzzer = 5;
constexpr uint8_t led = 15;
constexpr uint8_t cancel_button = 34;
constexpr uint8_t ok_button = 25;
constexpr uint8_t up_button = 26;
constexpr uint8_t down_button = 35;
constexpr uint8_t temperature_sensor = 12;
constexpr uint8_t servo = 27;
constexpr uint8_t ldr_right = 32;
constexpr uint8_t ldr_left = 33;
}

namespace display_config {
constexpr int width = 128;
constexpr int height = 64;
constexpr int reset_pin = -1;
constexpr uint8_t address = 0x3C;
}

namespace time_config {
extern long utc_offset;
constexpr int utc_offset_dst = 0;
constexpr char ntp_server[] = "pool.ntp.org";
}

namespace mqtt_config {
constexpr char broker[] = "test.mosquitto.org";
constexpr uint16_t port = 1883;
}
