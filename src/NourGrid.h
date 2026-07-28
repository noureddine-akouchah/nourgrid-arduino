/*
  NourGrid.h - NourGrid IoT Platform Library
  Simplifies connecting Arduino/ESP boards to NourGrid.
  
  Supports:
  - ESP32 (WiFi webhook)
  - ESP8266 (WiFi webhook)
  - Arduino (USB serial)

  Created by NourGrid Team
  License: MIT
*/

#ifndef NOURGRID_H
#define NOURGRID_H

#include <Arduino.h>
#include <ArduinoJson.h>

// ============ AUTO-DETECT BOARD ============
#if defined(ESP32)
  #include <WiFi.h>
  #include <HTTPClient.h>
  #define NOURGRID_BOARD "ESP32"
  #define NOURGRID_WIFI 1
#elif defined(ESP8266)
  #include <ESP8266WiFi.h>
  #include <ESP8266HTTPClient.h>
  #include <WiFiClient.h>
  #define NOURGRID_BOARD "ESP8266"
  #define NOURGRID_WIFI 1
#else
  #define NOURGRID_BOARD "Arduino"
  #define NOURGRID_WIFI 0
#endif

// ============ NOURGRID CLASS ============

class NourGrid {
public:
  // Constructor
  NourGrid();

  // --- Configuration ---
  void setDeviceId(const char* id);
  void setApiKey(const char* key);
  void setServerUrl(const char* url);
  void setInterval(unsigned long ms);

  // --- WiFi (ESP32/ESP8266 only) ---
  bool connectWiFi(const char* ssid, const char* password, int timeoutMs = 15000);
  bool isWiFiConnected();

  // --- Sensor Data ---
  void clearData();
  void addFloat(const char* key, float value);
  void addInt(const char* key, int value);
  void addString(const char* key, const char* value);
  void addBool(const char* key, bool value);

  // --- Send Data ---
  // For WiFi: sends HTTP POST to server
  // For Arduino USB: prints JSON to Serial (NourGrid reads via Web Serial)
  int send();

  // --- Automatic Loop ---
  // Call this in loop() — it handles timing and sending automatically
  bool update();

  // --- Status ---
  const char* getBoardType();
  int getLastResponseCode();
  unsigned long getUptime();

private:
  char _deviceId[64];
  char _apiKey[128];
  char _serverUrl[256];
  unsigned long _interval;
  unsigned long _lastSend;
  int _lastResponseCode;

#if ARDUINOJSON_VERSION_MAJOR >= 7
  JsonDocument _doc;
#else
  StaticJsonDocument<512> _doc;
#endif

#if NOURGRID_WIFI && defined(ESP8266)
  WiFiClient _wifiClient;
#endif
};

#endif // NOURGRID_H
