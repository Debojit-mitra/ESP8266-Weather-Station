#ifndef SAFETY_MANAGER_H
#define SAFETY_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include "config.h"

class SafetyManager {
public:
  void begin();
  void update();

  void triggerCritical(const String& reason);

  // Checks (can be called from other modules)
  bool checkADC(int adcValue);
  bool checkHeap();
  bool checkWiFi();

  bool isInSafeMode();

private:
  bool safeMode;
  unsigned long lastCheck;

  void enterSafeShutdown(const String& reason);
};

#endif
