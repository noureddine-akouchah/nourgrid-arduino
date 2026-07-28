/*
  NourGrid ESP8266 WiFi Example
  
  This example connects an ESP8266 (NodeMCU, Wemos D1, etc.)
  to NourGrid via WiFi webhook.
  
  Install: Copy the NourGrid folder to your Arduino/libraries/ directory.
  Required Library: ArduinoJson (install via Library Manager)
*/

#include <NourGrid.h>

// ============ CONFIGURATION ============
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SERVER_URL    = "http://YOUR_IP:3002/api/webhook/esp8266-sensor";
const char* API_KEY       = "ngk_YOUR_API_KEY";
const char* DEVICE_ID     = "esp8266-sensor";
// =======================================

NourGrid nourgrid;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== NourGrid ESP8266 Example ===");

  nourgrid.setDeviceId(DEVICE_ID);
  nourgrid.setApiKey(API_KEY);
  nourgrid.setServerUrl(SERVER_URL);
  nourgrid.setInterval(5000);

  if (!nourgrid.connectWiFi(WIFI_SSID, WIFI_PASSWORD)) {
    Serial.println("WiFi failed!");
    while (true) delay(1000);
  }
}

void loop() {
  if (nourgrid.update()) {
    float temperature = 20.0 + random(0, 100) / 10.0;
    float humidity    = 45.0 + random(0, 50)  / 2.0;

    nourgrid.addFloat("temperature", temperature);
    nourgrid.addFloat("humidity", humidity);
    nourgrid.addString("status", "online");

    nourgrid.send();
  }
}
