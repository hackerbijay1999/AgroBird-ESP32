#ifndef AUDIO_PLAYER_H
#define AUDIO_PLAYER_H

#include "Audio.h"
#include "sd_manager.h"

Audio audio;
int currentVolume = 18;

void setupAudio() {
  audio.setPinout(14, 15, 13);
  audio.setVolume(currentVolume);
}

void setVolume(int vol) {
  if (vol < 0) vol = 0;
  if (vol > 21) vol = 21;
  currentVolume = vol;
  audio.setVolume(vol);
  Serial.printf("🔊 Volume set to %d\n", vol);
}

void playFile(String filename) {
  if (!sdReady) return;
  audio.stopSong();
  audio.connecttoFS(SD_MMC, filename.c_str());
}

void playRandomSound() {
  String file = getRandomSoundFile();
  if (file == "") return;
  playFile(file);
}

void audioLoop() {
  audio.loop();
}

#endif
