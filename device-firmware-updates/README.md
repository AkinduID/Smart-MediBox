# device-firmware-updates

Production firmware for the Smart MediBox. This version extends the base firmware with MQTT connectivity, servo motor control driven by dual LDR sensors, and remote alarm management via a Node-RED dashboard.

## Features

- All features of the base firmware (time display, alarms, DHT22 monitoring)
- MQTT client connected to `test.mosquitto.org`
- Publishes temperature, humidity, and light-intensity readings to the dashboard
- Subscribes to servo control parameters (`MEDIBOX-ANGLE`, `MEDIBOX-CTRLFACTOR`)
- Subscribes to alarm toggle commands (`MEDIBOX-ALARM1`, `MEDIBOX-ALARM2`, `MEDIBOX-ALARM3`)
- Servo position calculated from dual-LDR light-direction detection
- UTC offset adjustable at runtime via the on-device menu

## Build & Flash

1. Open this folder (`device-firmware-updates/`) in VS Code with PlatformIO installed.
2. PlatformIO will automatically resolve all library dependencies.
3. Click **Build** (✓) to verify compilation, then **Upload** (→) to flash to the ESP32.
4. Open the **Serial Monitor** at **115200 baud** to view startup and MQTT debug output.

## Configuration

### Wi-Fi

Edit `connect_wifi()` in `src/wifi.cpp`:

```cpp
WiFi.begin("YOUR_SSID", "YOUR_PASSWORD");
```

### Timezone

Adjust the initial value of `utc_offset` (in seconds) in `src/time.cpp`:

```cpp
long time_config::utc_offset = 19800;  // UTC+5:30; use 0 for UTC
```

### MQTT Broker

Update the broker values in `inc/config.h`:

```cpp
constexpr char broker[] = "your.broker.host";
```

### Servo Defaults

Initial servo parameters are set in `src/servo_control.cpp`:

```cpp
float min_angle = 30;         // minimum servo angle (degrees)
float control_factor = 0.75;  // control factor (0.0–1.0)
```

These are also published to the MQTT broker on first connection so the dashboard sliders update to match.

## Source Layout

- `src/main.cpp` coordinates hardware setup and the main loop.
- `inc/config.h` contains pin, display, time, and MQTT configuration.
- Display, clock, alarms, menu, Wi-Fi, MQTT, temperature, and servo logic each live in their own `src/*.cpp` module with a matching public header in `inc/`.

## Pin Assignments

See [`../docs/hardware.md`](../docs/hardware.md) for the full pin table.

## MQTT Topics

See [`../docs/nodered-dashboard.md`](../docs/nodered-dashboard.md) for the complete list of MQTT topics.

## Dependencies

| Library | Purpose |
|---------|---------|
| Adafruit GFX Library | OLED graphics |
| Adafruit SSD1306 | OLED driver |
| Adafruit BusIO | I²C/SPI bus abstraction |
| DHTesp | DHT22 sensor |
| PubSubClient | MQTT client |
| ESP32Servo | Servo PWM control |
