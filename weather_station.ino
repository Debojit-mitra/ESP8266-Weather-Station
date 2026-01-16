// =============================================================================
// main - Main application file
// =============================================================================
#include "config.h"
#include "wifi_manager.h"
#include "sensor_manager.h" 
#include "weather_manager.h"
#include "web_server.h"
#include "system_status.h"
#include "safety_manager.h"

// Global instances
MyWiFiManager wifiManager;
SensorManager sensorManager;
WeatherManager weatherManager;
WebServerManager webServer;
SafetyManager safetyManager;

void setup() {
  Serial.begin(115200);
  Serial.println("Starting Weather Station...");

  // Initialize safety manager
  safetyManager.begin();
  
  // Initialize WiFi
  wifiManager.begin();
  
  // Initialize sensors
  sensorManager.begin(&safetyManager);
  
  // Initialize weather manager
  weatherManager.begin();
  
  // Initialize web server
  webServer.begin(&sensorManager, &weatherManager);
  
  Serial.println("Weather Station initialized successfully!");
}

void loop() {
  // Update sensors periodically (includes LED status updates)
  sensorManager.update();
  
  // Handle web server requests
  webServer.handleClient();

  // Update safety checks
  safetyManager.update();
}
