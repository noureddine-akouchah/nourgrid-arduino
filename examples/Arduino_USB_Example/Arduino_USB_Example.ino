/*
  NourGrid Arduino USB Serial Example
  
  This example sends sensor data from an Arduino (Uno, Nano, Mega)
  to NourGrid via USB Serial. The NourGrid dashboard reads this
  data using the Web Serial API (Chrome/Edge browser required).
  
  No WiFi needed — just plug in the USB cable!
  
  Install: Copy the NourGrid folder to your Arduino/libraries/ directory.
  Required Library: ArduinoJson (install via Library Manager)
*/

#include <NourGrid.h>

NourGrid nourgrid;

// Pins for HC-SR04 Ultrasonic Sensor (example)
const int trigPin = 9;
const int echoPin = 10;

void setup() {
  Serial.begin(115200);
  while (!Serial) { ; }  // Wait for serial connection
  delay(1000);

  // Configure NourGrid (USB mode — no WiFi needed)
  nourgrid.setDeviceId("my-arduino-01");
  nourgrid.setInterval(500);  // Send every 500ms

  // Setup sensor pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

void loop() {
  if (nourgrid.update()) {
    // Read ultrasonic sensor
    float distance = readUltrasonic();

    // Add data
    nourgrid.addFloat("distance", distance);

    // Send (prints JSON to Serial for NourGrid to read)
    nourgrid.send();
  }
}

float readUltrasonic() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH);
  return (duration * 0.0343) / 2.0;  // Distance in cm
}
