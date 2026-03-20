/**
 * ESP32 IoT Distance Logger
 * 
 * Hardware : ESP32 DevKit + VL53L0X ToF Distance Sensor
 * Protocol : I2C (SDA=GPIO21, SCL=GPIO22)
 * Cloud    : Ambient (ambidata.io)
 * Author   : Your Name
 */

#include <Wire.h>
#include <VL53L0X.h>
#include <WiFi.h>
#include "Ambient.h"

// --- Configuration ---
const char* WIFI_SSID     = "YOUR_SSID";
const char* WIFI_PASSWORD = "YOUR_PASSWORD";
const int   CHANNEL_ID    = 99640;
const char* WRITE_KEY     = "65e47103966cea26";

const int SEND_INTERVAL_MS  = 10000;  // 10 seconds
const int INVALID_DISTANCE  = 8000;   // mm (out of range threshold)

// --- Objects ---
VL53L0X  sensor;
WiFiClient client;
Ambient  ambient;

void connectWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Connected!");
  Serial.printf("IP Address: %s\n", WiFi.localIP().toString().c_str());
}

void setup() {
  Serial.begin(115200);
  Wire.begin();

  // Initialize VL53L0X
  sensor.setTimeout(500);
  if (!sensor.init()) {
    Serial.println("[ERROR] VL53L0X not found. Check wiring.");
    while (1);
  }
  sensor.startContinuous();
  Serial.println("[OK] VL53L0X initialized.");

  // Connect WiFi
  connectWiFi();

  // Initialize Ambient
  ambient.begin(CHANNEL_ID, WRITE_KEY, &client);
  Serial.println("[OK] Ambient initialized.");
}

void loop() {
  int distance = sensor.readRangeContinuousMillimeters();

  if (sensor.timeoutOccurred()) {
    Serial.println("[WARN] Sensor timeout.");
    return;
  }

  if (distance < INVALID_DISTANCE) {
    Serial.printf("[DATA] Distance: %d mm\n", distance);
  } else {
    Serial.printf("[DATA] Distance: out of range (%d mm)\n", distance);
  }

  ambient.set(1, distance);
  int result = ambient.send();
  Serial.printf("[AMBIENT] Send %s\n", result == 1 ? "OK" : "FAILED");

  delay(SEND_INTERVAL_MS);
}