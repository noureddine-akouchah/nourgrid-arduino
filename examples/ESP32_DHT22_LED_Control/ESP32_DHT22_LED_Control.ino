/*
  NourGrid ESP32 DHT22 + LED Control
  -----------------------------------
  Reads temperature & humidity from a DHT22 sensor every 5 seconds
  and sends data to NourGrid via webhook. Checks response for
  pending commands to turn an LED (or relay) on/off in real time.

  Wiring:
    - DHT22 data pin -> GPIO 4
    - LED anode      -> GPIO 2 (built-in LED on most ESP32 dev boards)
    - LED cathode     -> GND (via 220Ω resistor)

  Required libraries (install via Library Manager):
    - ArduinoJson              (by Benoit Blanchon)
    - DHT sensor library       (by Adafruit)
    - Adafruit Unified Sensor  (dependency of DHT library)
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <DHT.h>

// ============ WIFI ============
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ============ NOURGRID ============
const char* SERVER_URL = "http://YOUR_IP:3002/api/webhook/esp32-dht22";
const char* API_KEY    = "ngk_YOUR_API_KEY";
const char* DEVICE_ID  = "esp32-dht22";

// ============ HARDWARE PINS ============
#define DHTPIN     4
#define DHTTYPE    DHT22
#define LED_PIN    2

DHT dht(DHTPIN, DHTTYPE);

// ============ SEND INTERVAL ============
unsigned long lastSend = 0;
const unsigned long SEND_INTERVAL = 5000; // 5 seconds

void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  dht.begin();

  Serial.println("=== NourGrid DHT22 + LED Control ===");

  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.print("Connected! IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  unsigned long now = millis();
  if (now - lastSend >= SEND_INTERVAL) {
    lastSend = now;
    sendSensorData();
  }
}

void sendSensorData() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[NourGrid] WiFi disconnected");
    return;
  }

  // Read DHT22
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp) || isnan(hum)) {
    Serial.println("[DHT] Failed to read sensor");
    return;
  }

  Serial.printf("[DHT] Temp: %.1f°C  Humidity: %.1f%%\n", temp, hum);

  // Build JSON payload
  StaticJsonDocument<256> doc;
  doc["temperature"] = round(temp * 10.0) / 10.0;
  doc["humidity"]    = round(hum * 10.0) / 10.0;
  doc["ledStatus"]   = digitalRead(LED_PIN) ? "ON" : "OFF";

  String body;
  serializeJson(doc, body);

  // Send HTTP POST
  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  http.addHeader("Authorization", String("Bearer ") + API_KEY);

  int httpCode = http.POST(body);

  if (httpCode == 200) {
    String response = http.getString();
    Serial.println("[NourGrid] Data sent, checking for commands...");

    // Parse response for pending command
    StaticJsonDocument<512> resDoc;
    DeserializationError err = deserializeJson(resDoc, response);

    if (!err && resDoc.containsKey("command") && !resDoc["command"].isNull()) {
      const char* action = resDoc["command"]["action"];
      const char* value  = resDoc["command"]["value"];

      Serial.printf("[Command] Received: %s = %s\n", action, value);

      if (strcmp(action, "led") == 0) {
        if (strcmp(value, "ON") == 0 || strcmp(value, "1") == 0) {
          digitalWrite(LED_PIN, HIGH);
          Serial.println("[LED] Turned ON");
        } else if (strcmp(value, "OFF") == 0 || strcmp(value, "0") == 0) {
          digitalWrite(LED_PIN, LOW);
          Serial.println("[LED] Turned OFF");
        }
      }
    } else {
      Serial.println("[NourGrid] No pending command");
    }
  } else {
    Serial.printf("[NourGrid] HTTP error: %d\n", httpCode);
    String response = http.getString();
    Serial.println(response);
  }

  http.end();
}
