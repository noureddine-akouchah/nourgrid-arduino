/*
  NourGrid ESP32 WiFi Example
  
  This example connects an ESP32 to NourGrid via WiFi webhook.
  Install: Copy the NourGrid folder to your Arduino/libraries/ directory.
  
  Required Library: ArduinoJson (install via Library Manager)
*/

#include <NourGrid.h>

// ============ CONFIGURATION ============
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SERVER_URL    = "http://YOUR_IP:3002/api/webhook/esp32-sensor";
const char* API_KEY       = "ngk_YOUR_API_KEY";
const char* DEVICE_ID     = "esp32-sensor";
// =======================================

NourGrid nourgrid;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== NourGrid ESP32 Example ===");
  Serial.print("Board: ");
  Serial.println(nourgrid.getBoardType());

  // Configure NourGrid
  nourgrid.setDeviceId(DEVICE_ID);
  nourgrid.setApiKey(API_KEY);
  nourgrid.setServerUrl(SERVER_URL);
  nourgrid.setInterval(5000);  // Send every 5 seconds

  // Connect WiFi
  if (!nourgrid.connectWiFi(WIFI_SSID, WIFI_PASSWORD)) {
    Serial.println("WiFi failed! Check credentials.");
    while (true) delay(1000);
  }
}

void loop() {
  // update() returns true when it's time to send
  if (nourgrid.update()) {
    // Read your sensors here
    float temperature = 20.0 + random(0, 100) / 10.0;
    float humidity    = 45.0 + random(0, 50)  / 2.0;
    float pressure    = 1010.0 + random(0, 200) / 10.0;

    // Add data
    nourgrid.addFloat("temperature", temperature);
    nourgrid.addFloat("humidity", humidity);
    nourgrid.addFloat("pressure", pressure);

    // Send to NourGrid
    nourgrid.send();
  }
}
