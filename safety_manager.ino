#include "safety_manager.h"

void SafetyManager::begin() {
  safeMode = false;
  lastCheck = 0;
}

void SafetyManager::update() {
  if (safeMode) return;

  if (!checkHeap()) {
    triggerCritical("LOW HEAP");
    return;
  }

  if (!checkWiFi()) {
    triggerCritical("WIFI FAILURE LOOP");
    return;
  }

  float temp = temperatureRead();
  if (temp > 80.0) {
    triggerCritical("CPU OVERHEAT");
  }
}

bool SafetyManager::checkADC(int adcValue) {
  if (adcValue < 10 || adcValue > 4090) {
    triggerCritical("ADC SHORT / OVERVOLTAGE");
    return false;
  }
  return true;
}

bool SafetyManager::checkHeap() {
  return ESP.getFreeHeap() > 15000;
}

bool SafetyManager::checkWiFi() {
  static int failCount = 0;

  if (WiFi.status() != WL_CONNECTED) {
    failCount++;
    if (failCount > 10) return false;
  } else {
    failCount = 0;
  }
  return true;
}

void SafetyManager::triggerCritical(const String& reason) {
  Serial.println("🚨 SAFETY TRIGGERED: " + reason);
  enterSafeShutdown(reason);
}

void SafetyManager::enterSafeShutdown(const String& reason) {
  safeMode = true;

  Serial.println("ENTERING SAFE SHUTDOWN");
  Serial.println("Reason: " + reason);

  // LED state
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(RED_LED_PIN, OUTPUT);
  digitalWrite(GREEN_LED_PIN, LOW);
  digitalWrite(RED_LED_PIN, HIGH);

  // Disable WiFi completely
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  delay(2000);

  // Deep sleep forever
  esp_deep_sleep_start();
}

bool SafetyManager::isInSafeMode() {
  return safeMode;
}
