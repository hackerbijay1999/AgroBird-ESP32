#include "wifi_manager.h"
#include "sd_manager.h"
#include "audio_player.h"
#include "web_server.h"

void setup() {
  Serial.begin(115200);

  setupWiFi();

  if (!setupSD()) return;

  setupAudio();
  setupWebServer();

  randomSeed(millis());
}

unsigned long lastPlay = 0;

void loop() {
  audioLoop();

  if (millis() - lastPlay > 20000) {
    playRandomSound();
    lastPlay = millis();
  }
}
