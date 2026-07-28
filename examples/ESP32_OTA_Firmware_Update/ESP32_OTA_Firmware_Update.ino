/*
  ==============================================================================
   NourGrid IIoT Platform — ESP32 Over-The-Air (OTA) Firmware Update Example
  ==============================================================================
   This sketch demonstrates how to connect an ESP32 to Wi-Fi and automatically
   poll NourGrid's OTA API to download & flash new firmware binaries over Wi-Fi.

   Features:
   - Automated heartbeat & version check
   - High-performance streaming update via HTTPUpdate
   - Automatic reboot upon successful flash
   - Feedback reporting back to NourGrid Supervisor Dashboard

   Requirements:
   - ESP32 Board package installed in Arduino IDE
   - WiFi.h, HTTPClient.h, HTTPUpdate.h
  ==============================================================================
*/

#include <WiFi.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>

// ─── CONFIGURATION ───────────────────────────────────────────────────────────
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Your VPS IP or domain hosting NourGrid backend
const char* NOURGRID_SERVER = "http://82.70.85.9:3002"; // Replace with your IP or domain
const char* MACHINE_ID      = "ESP32_PUMP_01";
const char* FIRMWARE_VER    = "1.0.0"; // Current version of this sketch

const unsigned long OTA_CHECK_INTERVAL = 60000; // Check for updates every 60 seconds
unsigned long lastCheckTime = 0;

// ─── SETUP ───────────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n==================================================");
  Serial.println("  NourGrid IIoT — ESP32 OTA Firmware Updater");
  Serial.printf("  Current Version: v%s\n", FIRMWARE_VER);
  Serial.printf("  Device ID:       %s\n", MACHINE_ID);
  Serial.println("==================================================\n");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n[Wi-Fi] Connected! IP: " + WiFi.localIP().toString());
}

// ─── MAIN LOOP ───────────────────────────────────────────────────────────────
void loop() {
  if (millis() - lastCheckTime >= OTA_CHECK_INTERVAL) {
    lastCheckTime = millis();
    checkForFirmwareUpdate();
  }

  // Your regular sensor reading / telemetry code goes here...
}

// ─── OTA CHECK & UPDATE FUNCTION ─────────────────────────────────────────────
void checkForFirmwareUpdate() {
  if (WiFi.status() != WL_CONNECTED) return;

  Serial.println("[OTA] Checking NourGrid server for firmware updates...");

  // Build check URL: GET /api/firmware/check/MACHINE_ID?version=1.0.0
  String checkUrl = String(NOURGRID_SERVER) + "/api/firmware/check/" + String(MACHINE_ID) + "?version=" + String(FIRMWARE_VER);

  HTTPClient http;
  http.begin(checkUrl);
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    Serial.println("[OTA] Response: " + payload);

    // Simple JSON parse for updateAvailable and downloadUrl
    if (payload.indexOf("\"updateAvailable\":true") != -1) {
      int urlStart = payload.indexOf("\"downloadUrl\":\"") + 15;
      int urlEnd   = payload.indexOf("\"", urlStart);
      
      if (urlStart > 15 && urlEnd > urlStart) {
        String downloadUrl = payload.substring(urlStart, urlEnd);
        Serial.println("[OTA] 🚀 New firmware package detected!");
        Serial.println("[OTA] Download URL: " + downloadUrl);

        performOTAUpdate(downloadUrl);
      }
    } else {
      Serial.println("[OTA] Firmware is up to date (v" + String(FIRMWARE_VER) + ").");
    }
  } else {
    Serial.printf("[OTA] Check failed, HTTP code: %d\n", httpCode);
  }
  http.end();
}

// ─── EXECUTE STREAMING FLASH ────────────────────────────────────────────────
void performOTAUpdate(String downloadUrl) {
  Serial.println("[OTA] Starting streaming binary update via HTTPUpdate...");

  WiFiClient client;
  
  // Set progress callback
  httpUpdate.onProgress([](int cur, int total) {
    Serial.printf("[OTA] Flashing progress: %d / %d bytes (%d%%)\n", cur, total, (cur * 100) / total);
  });

  t_httpUpdate_return ret = httpUpdate.update(client, downloadUrl);

  switch (ret) {
    case HTTP_UPDATE_FAILED:
      Serial.printf("[OTA] ❌ Flash Failed! Error (%d): %s\n", httpUpdate.getLastError(), httpUpdate.getLastErrorString().c_str());
      reportStatus("failed", httpUpdate.getLastErrorString());
      break;

    case HTTP_UPDATE_NO_UPDATES:
      Serial.println("[OTA] No updates available.");
      break;

    case HTTP_UPDATE_OK:
      Serial.println("[OTA] 🎉 Flash Successful! Reporting status and rebooting...");
      reportStatus("updated", "");
      delay(1000);
      ESP.restart(); // Reboot into new firmware
      break;
  }
}

// ─── REPORT STATUS BACK TO NOURGRID ──────────────────────────────────────────
void reportStatus(String status, String errorMsg) {
  HTTPClient http;
  String reportUrl = String(NOURGRID_SERVER) + "/api/firmware/report";
  http.begin(reportUrl);
  http.addHeader("Content-Type", "application/json");

  String jsonPayload = "{\"machineId\":\"" + String(MACHINE_ID) + "\",\"status\":\"" + status + "\",\"version\":\"" + String(FIRMWARE_VER) + "\",\"error\":\"" + errorMsg + "\"}";
  http.POST(jsonPayload);
  http.end();
}
