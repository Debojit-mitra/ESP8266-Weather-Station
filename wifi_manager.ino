// =============================================================================
// wifi_manager.cpp - WiFi management implementation
// =============================================================================
#include "wifi_manager.h"

void MyWiFiManager::begin() {
  Serial.println("Initializing WiFi...");
  
  configureStaticIP();
  connectToWiFi();
  
  Serial.println("WiFi initialization complete!");
  printStatus();
}

void MyWiFiManager::configureStaticIP() {
  if (!WiFi.config(STATIC_IP, GATEWAY_IP, SUBNET_MASK, PRIMARY_DNS, SECONDARY_DNS)) {
    Serial.println("ERROR: Failed to configure static IP");
  } else {
    Serial.println("Static IP configured successfully");
  }
}

void MyWiFiManager::connectToWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  
  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 15000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("\nWiFi connection FAILED");
    return;
  }

  Serial.println("\nWiFi connected successfully!");
}

bool MyWiFiManager::isConnected() {
  return WiFi.status() == WL_CONNECTED;
}

String MyWiFiManager::getIP() {
  return WiFi.localIP().toString();
}

String MyWiFiManager::getSSID() {
  return WiFi.SSID();
}

int MyWiFiManager::getRSSI() {
  return WiFi.RSSI();
}

String MyWiFiManager::getMacAddress() {
  return WiFi.macAddress();
}

void MyWiFiManager::printStatus() {
  Serial.println("=== WiFi Status ===");
  Serial.println("SSID: " + getSSID());
  Serial.println("IP Address: " + getIP());
  Serial.println("RSSI: " + String(getRSSI()) + " dBm");
  Serial.println("MAC: " + getMacAddress());
  Serial.println("==================");
}
