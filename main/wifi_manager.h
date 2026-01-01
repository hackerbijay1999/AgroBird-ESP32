#include <WiFiManager.h>

void setupWiFi() {
  WiFiManager wm;
  wm.setTimeout(180);
  if (!wm.autoConnect("Bird-Scarer-Setup")) {
    ESP.restart();
  }
}
