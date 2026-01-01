#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <ESPAsyncWebServer.h>
#include "sd_manager.h"
#include "audio_player.h"

AsyncWebServer server(80);

void setupWebServer() {

  // MAIN PAGE
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request) {
    String page =
      "<html><head><meta name='viewport' content='width=device-width, initial-scale=1'>"
      "<style>body{font-family:Arial;}button{padding:6px;margin:4px;}</style>"
      "</head><body>"
      "<h2>🐦 Bird Scaring Device</h2>"

      "<h3>Upload MP3</h3>"
      "<form method='POST' action='/upload' enctype='multipart/form-data'>"
      "<input type='file' name='file'>"
      "<input type='submit' value='Upload'>"
      "</form>"

      "<h3>Volume</h3>"
      "<input type='range' min='0' max='21' value='" + String(currentVolume) + "' "
      "onchange=\"location.href='/volume?level='+this.value\">"

      "<h3>Sound Files</h3>" +
      listSoundFilesHTML() +

      "</body></html>";

    request->send(200, "text/html", page);
  });

  // UPLOAD
  server.on("/upload", HTTP_POST,
    [](AsyncWebServerRequest *request) {
      request->redirect("/");
    },
    [](AsyncWebServerRequest *request, String filename,
       size_t index, uint8_t *data, size_t len, bool final) {

      static File uploadFile;
      if (!index) {
        uploadFile = SD_MMC.open("/sounds/" + filename, FILE_WRITE);
      }
      uploadFile.write(data, len);
      if (final) uploadFile.close();
    });

  // PLAY
  server.on("/play", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("file")) {
      String file = request->getParam("file")->value();
      playFile(file);
    }
    request->redirect("/");
  });

  // DELETE
  server.on("/delete", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("file")) {
      String file = request->getParam("file")->value();
      SD_MMC.remove(file);
    }
    request->redirect("/");
  });

  // VOLUME
  server.on("/volume", HTTP_GET, [](AsyncWebServerRequest *request) {
    if (request->hasParam("level")) {
      int vol = request->getParam("level")->value().toInt();
      setVolume(vol);
    }
    request->redirect("/");
  });

  server.begin();
  Serial.println("🌐 Web Server Started");
}

#endif
