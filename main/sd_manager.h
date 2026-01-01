String listSoundFilesHTML() {
  if (!sdReady) return "<p>SD not ready</p>";

  String html = "<ul>";
  File dir = SD_MMC.open(SOUND_DIR);

  while (true) {
    File file = dir.openNextFile();
    if (!file) break;

    if (!file.isDirectory()) {
      String name = file.name();
      html += "<li>" + name;
      html += " <a href='/play?file=" + name + "'>▶ Play</a>";
      html += " <a href='/delete?file=" + name + "' onclick=\"return confirm('Delete?')\">❌ Delete</a>";
      html += "</li>";
    }
    file.close();
  }
  dir.close();
  html += "</ul>";
  return html;
}
