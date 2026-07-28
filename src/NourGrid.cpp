/*
  NourGrid.cpp - NourGrid IoT Platform Library
  Implementation file for NourGrid Arduino Library.
  
  Created by NourGrid Team
  License: MIT
*/

#include "NourGrid.h"

NourGrid::NourGrid() {
  strcpy(_deviceId, "nourgrid-device");
  strcpy(_apiKey, "");
  strcpy(_serverUrl, "");
  _interval = 5000;
  _lastSend = 0;
  _lastResponseCode = 0;
}

void NourGrid::setDeviceId(const char* id) {
  strncpy(_deviceId, id, sizeof(_deviceId) - 1);
  _deviceId[sizeof(_deviceId) - 1] = '\0';
}

void NourGrid::setApiKey(const char* key) {
  strncpy(_apiKey, key, sizeof(_apiKey) - 1);
  _apiKey[sizeof(_apiKey) - 1] = '\0';
}

void NourGrid::setServerUrl(const char* url) {
  strncpy(_serverUrl, url, sizeof(_serverUrl) - 1);
  _serverUrl[sizeof(_serverUrl) - 1] = '\0';
}

void NourGrid::setInterval(unsigned long ms) {
  _interval = ms;
}

const char* NourGrid::getBoardType() {
  return NOURGRID_BOARD;
}

int NourGrid::getLastResponseCode() {
  return _lastResponseCode;
}

unsigned long NourGrid::getUptime() {
  return millis() / 1000;
}

// --- WiFi Connection ---
bool NourGrid::connectWiFi(const char* ssid, const char* password, int timeoutMs) {
#if NOURGRID_WIFI
  Serial.print("[NourGrid] Connecting to WiFi: ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < (unsigned long)timeoutMs) {
    delay(500);
    Serial.print(".");
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println();
    Serial.print("[NourGrid] Connected! IP: ");
    Serial.println(WiFi.localIP());
    return true;
  } else {
    Serial.println();
    Serial.println("[NourGrid] WiFi connection failed!");
    return false;
  }
#else
  (void)ssid;
  (void)password;
  (void)timeoutMs;
  Serial.println("[NourGrid] WiFi not available on this board. Use USB serial mode.");
  return false;
#endif
}

bool NourGrid::isWiFiConnected() {
#if NOURGRID_WIFI
  return WiFi.status() == WL_CONNECTED;
#else
  return false;
#endif
}

// --- Sensor Data Operations ---
void NourGrid::clearData() {
  _doc.clear();
}

void NourGrid::addFloat(const char* key, float value) {
  _doc[key] = round(value * 100.0) / 100.0;  // 2 decimal places
}

void NourGrid::addInt(const char* key, int value) {
  _doc[key] = value;
}

void NourGrid::addString(const char* key, const char* value) {
  _doc[key] = value;
}

void NourGrid::addBool(const char* key, bool value) {
  _doc[key] = value;
}

// --- Send Data ---
int NourGrid::send() {
  // Always add machineId / deviceId
  _doc["machineId"] = _deviceId;
  _doc["deviceId"] = _deviceId;

#if NOURGRID_WIFI
  // ---- WiFi Mode: HTTP POST ----
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[NourGrid] WiFi disconnected, reconnecting...");
    WiFi.reconnect();
    delay(2000);
    if (WiFi.status() != WL_CONNECTED) {
      _lastResponseCode = -1;
      return -1;
    }
  }

  HTTPClient http;
  
  #if defined(ESP8266)
    http.begin(_wifiClient, _serverUrl);
  #else
    http.begin(_serverUrl);
  #endif
  
  http.addHeader("Content-Type", "application/json");
  if (strlen(_apiKey) > 0) {
    http.addHeader("Authorization", String("Bearer ") + _apiKey);
  }

  String body;
  serializeJson(_doc, body);

  _lastResponseCode = http.POST(body);
  
  if (_lastResponseCode == 200) {
    Serial.println("[NourGrid] ✓ Data sent successfully");
  } else {
    Serial.print("[NourGrid] ✗ Error: ");
    Serial.println(_lastResponseCode);
  }
  
  http.end();

#else
  // ---- USB Serial Mode: Print JSON ----
  // NourGrid dashboard reads this via Web Serial API
  String output;
  serializeJson(_doc, output);
  Serial.println(output);
  _lastResponseCode = 200;  // Always "success" for serial
#endif

  clearData();
  return _lastResponseCode;
}

// --- Automatic Update ---
bool NourGrid::update() {
  unsigned long now = millis();
  if (now - _lastSend >= _interval) {
    _lastSend = now;
    return true;  // Caller should add data and call send()
  }
  return false;
}
