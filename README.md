# NourGrid Arduino Library

[![Arduino Library Manager](https://img.shields.io/badge/Arduino-Library%20Manager-blue.svg)](https://www.arduino.cc/reference/en/libraries/)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Official C++ client library for connecting microcontrollers to the **NourGrid IoT Platform**. Supports direct HTTP Webhooks (ESP32 / ESP8266) and USB Serial communication (Arduino Uno, Nano, Mega) with zero hassle.

---

## Features

- ⚡ **Auto-board detection**: Automatically switches between WiFi HTTP POST and USB Serial modes.
- 📡 **WiFi Webhooks**: Multi-protocol data transmission for ESP32 and ESP8266.
- 🔌 **USB Serial Bridge**: Directly stream sensor data to NourGrid's Web Serial dashboard without WiFi hardware.
- 🛠️ **ArduinoJson 6 & 7 compatible**: High efficiency serialization with zero effort.
- ⏱️ **Non-blocking timing**: Built-in timer engine (`update()`) to replace blocking `delay()`.

---

## Supported Hardware

| Hardware | Protocol | Requirements |
| :--- | :--- | :--- |
| **ESP32** (DevKit, NodeMCU-32S, S2, S3, C3) | WiFi (HTTP Webhook) | WiFi network connection |
| **ESP8266** (NodeMCU, Wemos D1 Mini) | WiFi (HTTP Webhook) | WiFi network connection |
| **Arduino** (Uno, Nano, Mega, Leonardo) | USB Serial | Web Serial browser (Chrome/Edge) |

---

## Installation

### Method 1: Arduino Library Manager (Recommended)
1. Open Arduino IDE.
2. Go to **Sketch** > **Include Library** > **Manage Libraries...** (or press `Ctrl+Shift+I` / `Cmd+Shift+I`).
3. Search for **NourGrid**.
4. Click **Install**.

### Method 2: Manual Installation
1. Download or clone this repository.
2. Move the `NourGrid` folder into your Arduino libraries directory:
   - **Windows**: `Documents\Arduino\libraries\`
   - **macOS**: `~/Documents/Arduino/libraries/`
   - **Linux**: `~/Arduino/libraries/`
3. Install the **ArduinoJson** library via Library Manager.
4. Restart the Arduino IDE.

---

## Quick Start Examples

### ESP32 WiFi Webhook

```cpp
#include <NourGrid.h>

NourGrid nourgrid;

void setup() {
  Serial.begin(115200);

  // Configure NourGrid client
  nourgrid.setDeviceId("esp32-sensor-01");
  nourgrid.setApiKey("ngk_your_api_key");
  nourgrid.setServerUrl("https://your-nourgrid-instance.com/api/webhook/esp32-sensor-01");
  nourgrid.setInterval(5000); // Transmit every 5 seconds

  // Connect to WiFi network
  if (!nourgrid.connectWiFi("YOUR_WIFI_SSID", "YOUR_WIFI_PASS")) {
    Serial.println("WiFi connection failed!");
  }
}

void loop() {
  // Non-blocking timer check
  if (nourgrid.update()) {
    float temp = 24.5;
    float humidity = 58.2;

    nourgrid.addFloat("temperature", temp);
    nourgrid.addFloat("humidity", humidity);
    
    // Transmit data to NourGrid server
    nourgrid.send();
  }
}
```

### Arduino Uno/Nano (USB Serial Mode)

```cpp
#include <NourGrid.h>

NourGrid nourgrid;

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }

  nourgrid.setDeviceId("arduino-uno-01");
  nourgrid.setInterval(1000); // 1 second intervals
}

void loop() {
  if (nourgrid.update()) {
    int sensorValue = analogRead(A0);
    
    nourgrid.addInt("light_level", sensorValue);
    nourgrid.send(); // Prints JSON payload to Serial for NourGrid Web Serial
  }
}
```

---

## API Documentation

| Function | Parameters | Description |
| :--- | :--- | :--- |
| `setDeviceId` | `const char* id` | Set the unique device identifier. |
| `setApiKey` | `const char* key` | Set API Key for webhook authentication. |
| `setServerUrl` | `const char* url` | Set the target HTTP endpoint. |
| `setInterval` | `unsigned long ms` | Set automatic update transmission interval in ms. |
| `connectWiFi` | `const char* ssid, const char* pass` | Connect to WiFi network (ESP32/ESP8266). |
| `addFloat` | `const char* key, float value` | Add float sensor reading (rounded to 2 decimals). |
| `addInt` | `const char* key, int value` | Add integer sensor reading. |
| `addString` | `const char* key, const char* value` | Add string data. |
| `addBool` | `const char* key, bool value` | Add boolean flag. |
| `send` | *none* | Packages JSON and sends data via HTTP or Serial. |
| `update` | *none* | Call inside `loop()`; returns `true` when interval elapsed. |
| `getBoardType` | *none* | Returns board identification (`"ESP32"`, `"ESP8266"`, or `"Arduino"`). |
| `getUptime` | *none* | Returns system uptime in seconds. |

---

## Included Examples

You can access these directly from Arduino IDE under **File > Examples > NourGrid**:

1. `ESP32_WiFi_Example` - Basic telemetry over WiFi using ESP32.
2. `ESP8266_WiFi_Example` - Telemetry over WiFi using ESP8266 NodeMCU.
3. `Arduino_USB_Example` - Serial data streaming for Arduino Uno / Nano / Mega.
4. `ESP32_DHT22_LED_Control` - Real-world temperature/humidity sensing and remote actuation.
5. `ESP32_OTA_Firmware_Update` - Over-the-air firmware updates via NourGrid.

---

## License

This project is licensed under the [MIT License](LICENSE).
