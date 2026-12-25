#include <SPI.h>
#include <FS.h>
#include <SD.h>
#include <PNGdec.h>
#include <GxEPD2_BW.h>
#include <U8g2_for_Adafruit_GFX.h>
#include <WiFi.h>
#include <WiFiUDP.h>
#include <WiFiManager.h>
#include <MDNS_Generic.h>
#include <WebServer.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// Display pins (SPI + power)
#define PIN_SCK    12
#define PIN_MOSI   11
#define PIN_CS     45
#define PIN_DC     46
#define PIN_RST    47
#define PIN_BUSY   48
#define PIN_POWER  7

// SD Card pins (separate SPI bus + power/control pin)
#define SD_CS      10
#define SD_MOSI    40
#define SD_MISO    13
#define SD_SCK     39
#define SD_EN_PIN  42

#define PIN_BTN_THEME 2
#define PIN_BTN_UP    6
#define PIN_BTN_DOWN  4
#define PIN_BTN_PRESS 5

#define TEMP_ICON_X 755
#define TEMP_ICON_Y 215
#define TEMP_ICON_W 96
#define TEMP_ICON_H 96
#define TEMP_ICON_PATH "/temp32.png"

// Start-Logo .png
bool STARTSCREEN_pic_ENABLED = true;
bool showStartScreen = true;
#define Startpic_PATH "/"Wunschlogooo".png"
#define Startpic_W 356
#define Startpic_H 160
int16_t startPicX = 0;
int16_t startPicY = 0;

// kein netz
bool CUSTOM_ICON_N_ENABLED = false;
#define CUSTOM_ICON_N_PATH "/keinnetzicon.png"
#define CUSTOM_ICON_N_X 680
#define CUSTOM_ICON_N_Y 15
#define CUSTOM_ICON_N_W 30
#define CUSTOM_ICON_N_H 96

// 1 balken netz
bool CUSTOM_ICON_N1_ENABLED = false;
#define CUSTOM_ICON_N1_PATH "/1balkenicon.png"
#define CUSTOM_ICON_N1_X 680
#define CUSTOM_ICON_N1_Y 15
#define CUSTOM_ICON_N1_W 30
#define CUSTOM_ICON_N1_H 96

// 2 balken netz
bool CUSTOM_ICON_N2_ENABLED = false;
#define CUSTOM_ICON_N2_PATH "/2balkenicon.png"
#define CUSTOM_ICON_N2_X 680
#define CUSTOM_ICON_N2_Y 15
#define CUSTOM_ICON_N2_W 30
#define CUSTOM_ICON_N2_H 96

// 3 balken netz
bool CUSTOM_ICON_N3_ENABLED = false;
#define CUSTOM_ICON_N3_PATH "/3balkenicon.png"
#define CUSTOM_ICON_N3_X 680
#define CUSTOM_ICON_N3_Y 15
#define CUSTOM_ICON_N3_W 30
#define CUSTOM_ICON_N3_H 96

// batterie-Icon
#define CUSTOM_ICON_bat_ENABLED true
#define CUSTOM_ICON_bat_PATH "/charge-battery32.png"
#define CUSTOM_ICON_bat_X 760
#define CUSTOM_ICON_bat_Y 55
#define CUSTOM_ICON_bat_W 96
#define CUSTOM_ICON_bat_H 96

// config-Icon
#define CUSTOM_ICON_con_ENABLED true
#define CUSTOM_ICON_con_PATH "/cogwheel32.png"
#define CUSTOM_ICON_con_X 765
#define CUSTOM_ICON_con_Y 10
#define CUSTOM_ICON_con_W 96
#define CUSTOM_ICON_con_H 96

// 1. Person-Icon (oben)
#define CUSTOM_ICON_96_ENABLED true
#define CUSTOM_ICON_96_PATH "/person48.png"
#define CUSTOM_ICON_96_X 25
#define CUSTOM_ICON_96_Y 50
#define CUSTOM_ICON_96_W 96
#define CUSTOM_ICON_96_H 96

// 2. Person-Icon (weiter unten -> hoeherer Y-Wert)
#define CUSTOM_ICON_96_2_ENABLED true
#define CUSTOM_ICON_96_2_PATH "/person48.png"
#define CUSTOM_ICON_96_2_X 25
#define CUSTOM_ICON_96_2_Y 160
#define CUSTOM_ICON_96_2_W 96
#define CUSTOM_ICON_96_2_H 96

// 1. Zweigeteilter Pfeil ab (90, 95):
#define CUSTOM_ICON_500X10_X 90
#define CUSTOM_ICON_500X10_Y 95
#define CUSTOM_ICON_500X10_W 500
#define CUSTOM_ICON_500X10_H 35

#define ARROW_ENABLED true
#define ARROW_X CUSTOM_ICON_500X10_X
#define ARROW_Y CUSTOM_ICON_500X10_Y
#define ARROW_H CUSTOM_ICON_500X10_H

#define ARROW_PART1_PATH "/Pfeilteil1-250x33.png"
#define ARROW_PART1_W 250

#define ARROW_PART2_PATH "/Pfeilteil2-227,33.png"
#define ARROW_PART2_X (ARROW_X + ARROW_PART1_W)
#define ARROW_PART2_W 227

// 2. Zweigeteilter Pfeil (weiter unten -> hoeherer Y-Wert)
#define ARROW2_ENABLED true
#define ARROW2_X 90
#define ARROW2_Y 205
#define ARROW2_H 35

#define ARROW2_PART1_PATH "/Pfeilteil1-250x33.png"
#define ARROW2_PART1_W 250

#define ARROW2_PART2_PATH "/Pfeilteil2-227,33.png"
#define ARROW2_PART2_X (ARROW2_X + ARROW2_PART1_W)
#define ARROW2_PART2_W 227

// Train-Icon (96x96) zweimal an unterschiedlichen Positionen
#define TRAIN_ICON_PATH "/train-icon48.png"

#define TRAIN_ICON_1_ENABLED true
#define TRAIN_ICON_1_X 580
#define TRAIN_ICON_1_Y 95
#define TRAIN_ICON_1_W 96
#define TRAIN_ICON_1_H 96

#define TRAIN_ICON_2_ENABLED true
#define TRAIN_ICON_2_X 580
#define TRAIN_ICON_2_Y 205
#define TRAIN_ICON_2_W 96
#define TRAIN_ICON_2_H 96

// Weather icon target box (96x96)
#define WEATHER_BOX_X 680
#define WEATHER_BOX_Y 110
#define WEATHER_BOX_W 96
#define WEATHER_BOX_H 96
#define WEATHER_INVERT_BW true
#define WEATHER_BW_THRESHOLD 140
#define WEATHER_SHOW_BOX_FRAME false

GxEPD2_BW<GxEPD2_579_GDEY0579T93, GxEPD2_579_GDEY0579T93::HEIGHT> display(
  GxEPD2_579_GDEY0579T93(PIN_CS, PIN_DC, PIN_RST, PIN_BUSY)
);

U8G2_FOR_ADAFRUIT_GFX u8g2Fonts;
SPIClass sdSPI(HSPI);
PNG pngDecoder;
File pngFile;

// =========================================================================
// VORWAERTSDEKLARATIONEN DISPLAY
// =========================================================================
enum ShapeType {
  SHAPE_RECT,
  SHAPE_FILL_RECT,
  SHAPE_HLINE,
  SHAPE_VLINE
};

struct TextWidget {
  const char* text;
  int16_t     x;
  int16_t     y;
  uint8_t     fontId;
  uint8_t     sizeId;
  bool        enabled;
};

struct ShapeWidget {
  ShapeType type;
  int16_t   x;
  int16_t   y;
  int16_t   w;
  int16_t   h;
  bool      enabled;
};

struct WeatherIconEntry {
  int         weatherId;
  const char* filePath;
};

static const WeatherIconEntry WEATHER_ICONS[] = {
  { 0,    "/sunny96.png" },
  { 2,    "/lightcloudy96.png" },
  { 3,    "/cloudy96.png" },
  { 45,   "/foggy96.png" },
  { 61,   "/rainy96.png" },
  { 71,   "/snowy96.png" },
  { 95,   "/stormy96.png" },
};
static const size_t WEATHER_ICON_COUNT = sizeof(WEATHER_ICONS) / sizeof(WEATHER_ICONS[0]);

extern TextWidget  TEXT_WIDGETS[];
extern TextWidget  BOOT_TEXT_WIDGETS[];
extern ShapeWidget SHAPE_WIDGETS[];
extern ShapeWidget BOOT_SHAPE_WIDGETS[];
extern const size_t TEXT_COUNT;
extern const size_t BOOT_TEXT_COUNT;
extern const size_t SHAPE_COUNT;
extern const size_t BOOT_SHAPE_COUNT;

void renderBootScreen(const char* statusText = nullptr, bool showLogo = true);
void renderScreen();
void renderWeatherIconOnly();
bool registerDeviceIfNeeded();
void fetchAndPrintDeviceData();

// =========================================================================
// WEB / CONFIG / PREFERENCES / BACKEND API / SD PNG
// =========================================================================
WebServer server(80);
WiFiUDP udp;
MDNS mdns(udp);
Preferences prefs;

const char* deviceName = "Zuganzeige";
const char* bgColor = "#8f032d";
const char* githubUrl = "https://github.com/Amins-designs";

const char* backendBaseUrl = "http://192.168.8.186:5000";
const unsigned long pollIntervalMs = 15000;

String wunschBahnhof = "Leipzig Hbf (Tief)";
int gehzeitMinuten = 10;
String deviceId = "";
bool redirectNachConfig = false;
String lastRenderedSignature = "";
bool sdReady = false;
bool lightMode = false;
int backendWeatherId = 0;
int currentWeatherId = 0;
int manualIconIndex = 0;
bool weatherDebugMode = false;
String currentWeatherIconPath = "/sunny96.png";

char bufLine1[112] = "19:43 S1 nach Leipzig Stötteritz";
char bufLine2[112] = "Von Leipzig Hbf (Tief) | Gl. 1 | +2 min";
char bufLine3[112] = "20:13 ICE 555 nach Frankfurt Hbf (Main)";
char bufLine4[112] = "Von Leipzig Hbf | Gl. 18 | Pünktlich";
char bufTemp[24]   = "25.3 °C";
char bufgotime1[24] = "--:--";
char bufgotime2[24] = "--:--";
char datetime[112] = "Freitag 13.12.2026 19:16";
char bufSTEXT[112] = "Test Super Text 123 !!";
char bufwt[24] = "";
char bufwt2[24] = "";
char bufbat[24] = "100%";

// Boot-Screen Texte (frei anpassbar)
char bufBootTitle[64]  = "Zug Anzeige";
char bufBootStatus[64] = "System wird initialisiert...";
char bufBootHint[64]   = "Bitte warten";

const char heartBild[] PROGMEM = "(BASE42 Platzhalter für bild)";
const char githubBild[] PROGMEM = "(BASE42 Platzhalter für bild)";

static inline uint16_t getBgColor() {
  return lightMode ? GxEPD_WHITE : GxEPD_BLACK;
}

static inline uint16_t getFgColor() {
  return lightMode ? GxEPD_BLACK : GxEPD_WHITE;
}

void logSdError(const char* context, const String& detail = "") {
  Serial.print("[SD-FEHLER] ");
  Serial.print(context);
  if (detail.length() > 0) {
    Serial.print(" | ");
    Serial.print(detail);
  }
  Serial.println();
}

void* pngOpenCallback(const char* filename, int32_t* size) {
  if (!sdReady) return nullptr;
  pngFile = SD.open(filename, FILE_READ);
  if (!pngFile) return nullptr;
  *size = pngFile.size();
  return &pngFile;
}

void pngCloseCallback(void* handle) {
  File* f = static_cast<File*>(handle);
  if (f && *f) {
    f->close();
  }
}

int32_t pngReadCallback(PNGFILE* pFile, uint8_t* buffer, int32_t length) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f)) return 0;
  return f->read(buffer, length);
}

int32_t pngSeekCallback(PNGFILE* pFile, int32_t position) {
  File* f = static_cast<File*>(pFile->fHandle);
  if (!f || !(*f)) return 0;
  return f->seek(position) ? position : -1;
}

void drawPngBoxScanline(PNGDRAW* pDraw, int16_t boxX, int16_t boxY, int16_t boxW, int16_t boxH) {
  if (pDraw->iWidth <= 0 || pDraw->y < 0 || pDraw->y >= boxH) return;

  static uint16_t lineBuf[1024];
  int16_t widthToProcess = (pDraw->iWidth < 1024) ? pDraw->iWidth : 1024;

  const uint16_t transparentKey = 0xF81F;
  pngDecoder.getLineAsRGB565(pDraw, lineBuf, PNG_RGB565_LITTLE_ENDIAN, transparentKey);

  uint16_t lumaCutoff = (uint16_t)WEATHER_BW_THRESHOLD * 100;
  int16_t screenY = boxY + pDraw->y;
  int16_t maxX = (widthToProcess < boxW) ? widthToProcess : boxW;
  uint16_t iconStrokeColor = getFgColor();

  for (int16_t x = 0; x < maxX; x++) {
    uint16_t px = lineBuf[x];
    if (px == transparentKey) continue;

    uint8_t r = ((px >> 11) & 0x1F) << 3;
    uint8_t g = ((px >> 5) & 0x3F) << 2;
    uint8_t b = (px & 0x1F) << 3;
    uint16_t luma = (uint16_t)r * 30 + (uint16_t)g * 59 + (uint16_t)b * 11;

    bool isIconPixel = WEATHER_INVERT_BW ? (luma < lumaCutoff) : (luma >= lumaCutoff);
    if (isIconPixel) {
      display.drawPixel(boxX + x, screenY, iconStrokeColor);
    }
  }
}

int pngDrawStartPicCallback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, startPicX, startPicY, Startpic_W, Startpic_H);
  return 1;
}

int pngDrawTempCallback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, TEMP_ICON_X, TEMP_ICON_Y, TEMP_ICON_W, TEMP_ICON_H);
  return 1;
}

int pngDrawWeatherCallback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, WEATHER_BOX_X, WEATHER_BOX_Y, WEATHER_BOX_W, WEATHER_BOX_H);
  return 1;
}

int pngDrawCustom96Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_96_X, CUSTOM_ICON_96_Y, CUSTOM_ICON_96_W, CUSTOM_ICON_96_H);
  return 1;
}

int pngDrawCustom96_2Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_96_2_X, CUSTOM_ICON_96_2_Y, CUSTOM_ICON_96_2_W, CUSTOM_ICON_96_2_H);
  return 1;
}

int pngDrawCustombat_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_bat_X, CUSTOM_ICON_bat_Y, CUSTOM_ICON_bat_W, CUSTOM_ICON_bat_H);
  return 1;
}

int pngDrawCustomcon_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_con_X, CUSTOM_ICON_con_Y, CUSTOM_ICON_con_W, CUSTOM_ICON_con_H);
  return 1;
}

int pngDrawCustomN_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_N_X, CUSTOM_ICON_N_Y, CUSTOM_ICON_N_W, CUSTOM_ICON_N_H);
  return 1;
}
int pngDrawCustomN1_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_N1_X, CUSTOM_ICON_N1_Y, CUSTOM_ICON_N1_W, CUSTOM_ICON_N1_H);
  return 1;
}
int pngDrawCustomN2_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_N2_X, CUSTOM_ICON_N2_Y, CUSTOM_ICON_N2_W, CUSTOM_ICON_N2_H);
  return 1;
}
int pngDrawCustomN3_Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, CUSTOM_ICON_N3_X, CUSTOM_ICON_N3_Y, CUSTOM_ICON_N3_W, CUSTOM_ICON_N3_H);
  return 1;
}

int pngDrawArrowPart1Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, ARROW_X, ARROW_Y, ARROW_PART1_W, ARROW_H);
  return 1;
}

int pngDrawArrowPart2Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, ARROW_PART2_X, ARROW_Y, ARROW_PART2_W, ARROW_H);
  return 1;
}

int pngDrawArrow2Part1Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, ARROW2_X, ARROW2_Y, ARROW2_PART1_W, ARROW2_H);
  return 1;
}

int pngDrawArrow2Part2Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, ARROW2_PART2_X, ARROW2_Y, ARROW2_PART2_W, ARROW2_H);
  return 1;
}

int pngDrawTrainIcon1Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, TRAIN_ICON_1_X, TRAIN_ICON_1_Y, TRAIN_ICON_1_W, TRAIN_ICON_1_H);
  return 1;
}

int pngDrawTrainIcon2Callback(PNGDRAW* pDraw) {
  drawPngBoxScanline(pDraw, TRAIN_ICON_2_X, TRAIN_ICON_2_Y, TRAIN_ICON_2_W, TRAIN_ICON_2_H);
  return 1;
}

void drawSdPngToBox(const char* path, int16_t boxX, int16_t boxY, int16_t boxW, int16_t boxH, bool showFrame, PNG_DRAW_CALLBACK *cb) {
  display.fillRect(boxX, boxY, boxW, boxH, getBgColor());

  if (showFrame) {
    display.drawRect(boxX, boxY, boxW, boxH, getFgColor());
  }

  if (!sdReady) {
    logSdError("SD-Karte nicht bereit", String(path));
    return;
  }

  if (!SD.exists(path)) {
    logSdError("PNG fehlt auf SD-Karte", String(path));
    return;
  }

  int rc = pngDecoder.open(
    path,
    pngOpenCallback,
    pngCloseCallback,
    pngReadCallback,
    pngSeekCallback,
    cb
  );

  if (rc != PNG_SUCCESS) {
    logSdError("PNG open fehlgeschlagen", String(path) + " (" + String(rc) + ")");
    return;
  }

  int decodeRc = pngDecoder.decode(nullptr, 0);
  if (decodeRc != 0) {
    logSdError("PNG decode Fehler", String(path) + " (" + String(decodeRc) + ")");
  }
  pngDecoder.close();
}

void drawTempIcon() {
  drawSdPngToBox(TEMP_ICON_PATH, TEMP_ICON_X, TEMP_ICON_Y, TEMP_ICON_W, TEMP_ICON_H, false, pngDrawTempCallback);
}

void drawCustomIcons() {
  if (CUSTOM_ICON_96_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_96_PATH, CUSTOM_ICON_96_X, CUSTOM_ICON_96_Y, CUSTOM_ICON_96_W, CUSTOM_ICON_96_H, false, pngDrawCustom96Callback);
  }
  if (CUSTOM_ICON_96_2_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_96_2_PATH, CUSTOM_ICON_96_2_X, CUSTOM_ICON_96_2_Y, CUSTOM_ICON_96_2_W, CUSTOM_ICON_96_2_H, false, pngDrawCustom96_2Callback);
  }
  if (ARROW_ENABLED) {
    drawSdPngToBox(ARROW_PART1_PATH, ARROW_X, ARROW_Y, ARROW_PART1_W, ARROW_H, false, pngDrawArrowPart1Callback);
    drawSdPngToBox(ARROW_PART2_PATH, ARROW_PART2_X, ARROW_Y, ARROW_PART2_W, ARROW_H, false, pngDrawArrowPart2Callback);
  }
  if (ARROW2_ENABLED) {
    drawSdPngToBox(ARROW2_PART1_PATH, ARROW2_X, ARROW2_Y, ARROW2_PART1_W, ARROW2_H, false, pngDrawArrow2Part1Callback);
    drawSdPngToBox(ARROW2_PART2_PATH, ARROW2_PART2_X, ARROW2_Y, ARROW2_PART2_W, ARROW2_H, false, pngDrawArrow2Part2Callback);
  }
  if (TRAIN_ICON_1_ENABLED) {
    drawSdPngToBox(TRAIN_ICON_PATH, TRAIN_ICON_1_X, TRAIN_ICON_1_Y, TRAIN_ICON_1_W, TRAIN_ICON_1_H, false, pngDrawTrainIcon1Callback);
  }
  if (TRAIN_ICON_2_ENABLED) {
    drawSdPngToBox(TRAIN_ICON_PATH, TRAIN_ICON_2_X, TRAIN_ICON_2_Y, TRAIN_ICON_2_W, TRAIN_ICON_2_H, false, pngDrawTrainIcon2Callback);
  }
  if (CUSTOM_ICON_bat_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_bat_PATH, CUSTOM_ICON_bat_X, CUSTOM_ICON_bat_Y, CUSTOM_ICON_bat_W, CUSTOM_ICON_bat_H, false, pngDrawCustombat_Callback);
  }
  if (CUSTOM_ICON_con_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_con_PATH, CUSTOM_ICON_con_X, CUSTOM_ICON_con_Y, CUSTOM_ICON_con_W, CUSTOM_ICON_con_H, false, pngDrawCustomcon_Callback);
  }

  int rssi = WiFi.RSSI();
  CUSTOM_ICON_N_ENABLED  = (rssi > -85);
  CUSTOM_ICON_N1_ENABLED = (rssi > -80);
  CUSTOM_ICON_N2_ENABLED = (rssi > -70);
  CUSTOM_ICON_N3_ENABLED = (rssi > -60);

  if (CUSTOM_ICON_N_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_N_PATH, CUSTOM_ICON_N_X, CUSTOM_ICON_N_Y, CUSTOM_ICON_N_W, CUSTOM_ICON_N_H, false, pngDrawCustomN_Callback);
  }
  if (CUSTOM_ICON_N1_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_N1_PATH, CUSTOM_ICON_N1_X, CUSTOM_ICON_N1_Y, CUSTOM_ICON_N1_W, CUSTOM_ICON_N1_H, false, pngDrawCustomN1_Callback);
  }
  if (CUSTOM_ICON_N2_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_N2_PATH, CUSTOM_ICON_N2_X, CUSTOM_ICON_N2_Y, CUSTOM_ICON_N2_W, CUSTOM_ICON_N2_H, false, pngDrawCustomN2_Callback);
  }
  if (CUSTOM_ICON_N3_ENABLED) {
    drawSdPngToBox(CUSTOM_ICON_N3_PATH, CUSTOM_ICON_N3_X, CUSTOM_ICON_N3_Y, CUSTOM_ICON_N3_W, CUSTOM_ICON_N3_H, false, pngDrawCustomN3_Callback);
  }
}

const char* getWeatherIconFilename(int weatherId) {
  switch (weatherId) {
    case 1:
      return "/sunny96.png";
    case 2:
      return "/lightcloudy96.png";
    case 3:
      return "/cloudy96.png";
    case 4:
      return "/foggy96.png";
    case 5:
      return "/snowy96.png";
    case 6:
    case 7:
      return "/rainy96.png";
    case 8:
      return "/stormy96.png";
    case 0:
    case 9:
    default:
      return "/cloudy96.png";
  }
}

void drawWeatherIconContent(int weatherId) {
  const char* iconPath = weatherDebugMode
    ? WEATHER_ICONS[manualIconIndex].filePath
    : getWeatherIconFilename(weatherId);

  Serial.print(weatherDebugMode ? "[DEBUG-MODUS] Icon: " : "Wetter-Icon: ");
  Serial.println(iconPath);

  drawSdPngToBox(iconPath, WEATHER_BOX_X, WEATHER_BOX_Y, WEATHER_BOX_W, WEATHER_BOX_H, WEATHER_SHOW_BOX_FRAME, pngDrawWeatherCallback);
}

void renderWeatherIconOnly() {
  display.setPartialWindow(WEATHER_BOX_X, WEATHER_BOX_Y, WEATHER_BOX_W, WEATHER_BOX_H);
  display.firstPage();
  do {
    drawWeatherIconContent(currentWeatherId);
  } while (display.nextPage());
  display.hibernate();
}

void toggleLightMode() {
  lightMode = !lightMode;
  lastRenderedSignature = "";
  Serial.print("Theme -> ");
  Serial.println(lightMode ? "HELL (Light Mode)" : "DUNKEL (Dark Mode)");
  renderScreen();
}

void toggleWeatherDebugMode() {
  weatherDebugMode = !weatherDebugMode;
  lastRenderedSignature = "";

  if (weatherDebugMode) {
    currentWeatherId = WEATHER_ICONS[manualIconIndex].weatherId;
    currentWeatherIconPath = String(WEATHER_ICONS[manualIconIndex].filePath);
    Serial.print("Debug-Modus AN -> Rad hoch/runter wechselt Icons. Aktuell: ");
    Serial.println(currentWeatherIconPath);
  } else {
    currentWeatherId = backendWeatherId;
    currentWeatherIconPath = String(getWeatherIconFilename(currentWeatherId));
    Serial.print("Debug-Modus AUS -> Zurueck auf Backend-Icon: ");
    Serial.println(currentWeatherIconPath);
  }

  renderWeatherIconOnly();
}

void stepWeatherIcon(int delta) {
  if (!weatherDebugMode) return;

  int nextIdx = (manualIconIndex + delta) % (int)WEATHER_ICON_COUNT;
  if (nextIdx < 0) nextIdx += (int)WEATHER_ICON_COUNT;
  manualIconIndex = nextIdx;
  currentWeatherId = WEATHER_ICONS[manualIconIndex].weatherId;
  currentWeatherIconPath = String(WEATHER_ICONS[manualIconIndex].filePath);
  lastRenderedSignature = "";

  Serial.print("Icon gewechselt (96x96 Partial) -> ");
  Serial.println(currentWeatherIconPath);
  renderWeatherIconOnly();
}

void handleSwitchButtons() {
  static unsigned long lastBtnMs = 0;
  static bool prevTheme = HIGH;
  static bool prevPress = HIGH;
  static bool prevUp = HIGH;
  static bool prevDown = HIGH;

  unsigned long nowMs = millis();
  if (nowMs - lastBtnMs < 180) return;

  bool curTheme = digitalRead(PIN_BTN_THEME);
  bool curPress = digitalRead(PIN_BTN_PRESS);
  bool curUp = digitalRead(PIN_BTN_UP);
  bool curDown = digitalRead(PIN_BTN_DOWN);

  if (prevTheme == HIGH && curTheme == LOW) {
    lastBtnMs = nowMs;
    toggleLightMode();
  } else if (prevPress == HIGH && curPress == LOW) {
    lastBtnMs = nowMs;
    toggleWeatherDebugMode();
  } else if (weatherDebugMode && prevUp == HIGH && curUp == LOW) {
    lastBtnMs = nowMs;
    stepWeatherIcon(-1);
  } else if (weatherDebugMode && prevDown == HIGH && curDown == LOW) {
    lastBtnMs = nowMs;
    stepWeatherIcon(+1);
  }

  prevTheme = curTheme;
  prevPress = curPress;
  prevUp = curUp;
  prevDown = curDown;
}

bool initSdCard() {
  pinMode(SD_EN_PIN, OUTPUT);
  digitalWrite(SD_EN_PIN, HIGH);
  delay(10);

  sdSPI.begin(SD_SCK, SD_MISO, SD_MOSI, SD_CS);
  if (!SD.begin(SD_CS, sdSPI, 4000000)) {
    sdReady = false;
    logSdError("SD.begin() fehlgeschlagen");
    return false;
  }

  if (SD.cardType() == CARD_NONE) {
    sdReady = false;
    logSdError("Keine SD-Karte erkannt");
    return false;
  }

  sdReady = true;
  return true;
}

void loadSettings() {
  prefs.begin("zuganzeige", true);
  wunschBahnhof = prefs.getString("bahnhof", "Leipzig Hbf (Tief)");
  gehzeitMinuten = prefs.getInt("gehzeit", 10);
  deviceId = prefs.getString("device_id", "");
  prefs.end();
}

void saveSettings(const String& bahnhof, int gehzeit) {
  prefs.begin("zuganzeige", false);
  prefs.putString("bahnhof", bahnhof);
  prefs.putInt("gehzeit", gehzeit);
  prefs.end();

  wunschBahnhof = bahnhof;
  gehzeitMinuten = gehzeit;
}

void saveDeviceId(const String& newId) {
  prefs.begin("zuganzeige", false);
  prefs.putString("device_id", newId);
  prefs.end();
  deviceId = newId;
}

String escapeJsonString(const String& input) {
  String out = input;
  out.replace("\\", "\\\\");
  out.replace("\"", "\\\"");
  out.replace("\n", "\\n");
  out.replace("\r", "");
  return out;
}

bool syncSettingsToBackend() {
  if (WiFi.status() != WL_CONNECTED) return false;
  if (deviceId.length() == 0) {
    return registerDeviceIfNeeded();
  }

  HTTPClient http;
  String url = String(backendBaseUrl) + "/api/update/" + deviceId;
  http.begin(url);
  http.setTimeout(8000);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"station_name\":\"" + escapeJsonString(wunschBahnhof) +
                   "\",\"walktime\":" + String(gehzeitMinuten) + "}";

  int httpCode = http.POST(payload);
  http.end();

  if (httpCode == 404) {
    saveDeviceId("");
    return registerDeviceIfNeeded();
  }

  return (httpCode == 200);
}

String htmlEscape(const String& input) {
  String out = input;
  out.replace("&", "&amp;");
  out.replace("<", "&lt;");
  out.replace(">", "&gt;");
  out.replace("\"", "&quot;");
  return out;
}

void handleRoot() {
  if (redirectNachConfig) {
    redirectNachConfig = false;
    server.sendHeader("Location", "/config", true);
    server.send(302, "text/plain", "");
    return;
  }

  server.setContentLength(CONTENT_LENGTH_UNKNOWN);
  server.send(200, "text/html", "");

  server.sendContent(
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>Zuganzeige</title>"
    "<style>"
    "body{margin:0;padding:20px;box-sizing:border-box;display:flex;flex-direction:column;justify-content:center;align-items:center;min-height:100vh;background:" + String(bgColor) + ";color:#eee;font-family:sans-serif;gap:16px;text-align:center;}"
    "img.main-img{max-width:90%;max-height:55vh;border-radius:10px;}"
    ".info{background:rgba(20,20,20,0.82);padding:16px 22px;border-radius:12px;max-width:420px;width:100%;box-sizing:border-box;}"
    ".bahnhof{font-size:22px;font-weight:bold;margin-bottom:6px;}"
    ".gehzeit{font-size:16px;color:#e2e8f0;}"
    "a.cfg{color:#fff;background:rgba(20,20,20,0.75);padding:8px 14px;border-radius:8px;text-decoration:none;font-size:15px;}"
    ".gh-link{position:fixed;right:16px;bottom:16px;width:44px;height:44px;border-radius:50%;background:rgba(20,20,20,0.85);display:flex;align-items:center;justify-content:center;text-decoration:none;box-shadow:0 4px 12px rgba(0,0,0,0.35);overflow:hidden;}"
    ".gh-link:hover{background:#111;}"
    ".gh-link img{width:24px;height:24px;object-fit:contain;display:block;}"
    "</style></head><body>"
    "<img class='main-img' src='data:image/png;base64,"
  );

  server.sendContent_P(heartBild);

  server.sendContent(
    "' alt='Anzeige' />"
    "<div class='info'>"
    "<div class='bahnhof'>" + htmlEscape(wunschBahnhof) + "</div>"
    "<div class='gehzeit'>Gehzeit zum Bahnhof: " + String(gehzeitMinuten) + " Min.</div>"
    "</div>"
    "<a class='cfg' href='/config'>Einstellungen</a>"
    "<a class='gh-link' href='" + htmlEscape(String(githubUrl)) + "' target='_blank' rel='noopener noreferrer' aria-label='GitHub' title='GitHub'>"
    "<img src='data:image/png;base64,"
  );

  server.sendContent_P(githubBild);

  server.sendContent(
    "' alt='GitHub' />"
    "</a>"
    "</body></html>"
  );

  server.sendContent("");
}

void handleConfig() {
  String page =
    "<!DOCTYPE html><html><head>"
    "<meta name='viewport' content='width=device-width, initial-scale=1'>"
    "<title>Zuganzeige Einstellen</title>"
    "<style>"
    "body{font-family:sans-serif;background:" + String(bgColor) + ";color:#eee;display:flex;justify-content:center;align-items:center;min-height:100vh;margin:0;padding:16px;box-sizing:border-box;}"
    "form{background:#1e1e1e;padding:24px;border-radius:12px;width:100%;max-width:380px;display:flex;flex-direction:column;gap:14px;}"
    "label{font-size:14px;color:#bbb;}"
    "input{padding:12px;font-size:16px;border-radius:8px;border:1px solid #444;background:#121212;color:#fff;}"
    "button{padding:14px;font-size:16px;font-weight:bold;border:none;border-radius:8px;background:#eb2525;color:#fff;cursor:pointer;}"
    "a{color:#eb2525;text-align:center;text-decoration:none;font-size:14px;}"
    "</style></head><body>"
    "<form method='POST' action='/save'>"
    "<h2>Bahnhof &amp; Gehzeit</h2>"
    "<label for='bahnhof'>IBRN Nummer ( Bahnhofs kennung ) </label>"
    "<input id='bahnhof' name='bahnhof' type='text' value='" + htmlEscape(wunschBahnhof) + "' required>"
    "<label for='gehzeit'>Gehzeit zum Bahnhof in Minuten</label>"
    "<input id='gehzeit' name='gehzeit' type='number' min='0' max='240' value='" + String(gehzeitMinuten) + "' required>"
    "<button type='submit'>Speichern</button>"
    "<a href='/'>Abbrechen</a>"
    "</form></body></html>";

  server.send(200, "text/html", page);
}

void handleSave() {
  if (server.hasArg("bahnhof") && server.hasArg("gehzeit")) {
    String bahnhof = server.arg("bahnhof");
    bahnhof.trim();
    int gehzeit = server.arg("gehzeit").toInt();

    if (bahnhof.length() > 0 && gehzeit >= 0) {
      saveSettings(bahnhof, gehzeit);
      lastRenderedSignature = "";
      fetchAndPrintDeviceData();
    }
  }

  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}

String formatDelayLabel(const char* delayRaw) {
  if (!delayRaw || strlen(delayRaw) == 0) return "";
  String d(delayRaw);
  d.trim();
  if (d == "A") return "Ausfall";
  if (d == "0") return "Pünktlich";
  return "+" + d + " min";
}

String extractTimeAndTrain(const char* fromRaw) {
  String raw(fromRaw);
  raw.trim();
  int openIdx = raw.lastIndexOf('(');
  int closeIdx = raw.lastIndexOf(')');
  if (openIdx >= 0 && closeIdx > openIdx) {
    String inside = raw.substring(openIdx + 1, closeIdx);
    inside.trim();
    if (inside.length() > 0) return inside;
  }
  raw.replace("(", "");
  raw.replace(")", "");
  raw.trim();
  return raw;
}

String extractStationName(const char* fromRaw) {
  String raw(fromRaw);
  raw.trim();
  int openIdx = raw.lastIndexOf('(');
  if (openIdx > 0) {
    String station = raw.substring(0, openIdx);
    station.trim();
    if (station.length() > 0) return station;
  }
  return raw;
}

String buildTopTrainLine(const char* fromRaw, const char* toRaw) {
  String timeAndTrain = extractTimeAndTrain(fromRaw);
  String dest(toRaw);
  dest.trim();

  String line = timeAndTrain;
  if (dest.length() > 0) {
    if (line.length() > 0) line += " nach " + dest;
    else line = "nach " + dest;
  }
  return line;
}

String buildBottomTrainLine(const char* fromRaw, const char* trackRaw, const char* delayRaw) {
  String station = extractStationName(fromRaw);
  String track(trackRaw);
  track.trim();
  String delayLabel = formatDelayLabel(delayRaw);

  String line = "";
  if (station.length() > 0) line = "Von " + station;
  if (track.length() > 0) {
    if (line.length() > 0) line += " | Gl. " + track;
    else line = "Gl. " + track;
  }
  if (delayLabel.length() > 0) {
    if (line.length() > 0) line += " | " + delayLabel;
    else line = delayLabel;
  }
  return line;
}

void applyJsonToDisplay(JsonObject dataObj) {
  const char* t1From  = dataObj["first_departure_from"] | "";
  const char* t1To    = dataObj["first_traveling_to"] | "";
  const char* t1Track = dataObj["first_track_departure"] | "";
  const char* t1Delay = dataObj["first_delay"] | "";
  const char* go1     = dataObj["first_gotime"] | "--:--";
  const char* timeFromJson = dataObj["time"] | "";
  if (strlen(timeFromJson) > 0) {
    strlcpy(datetime, timeFromJson, sizeof(datetime));
  }

  const char* t2From  = dataObj["second_departure_from"] | "";
  const char* t2To    = dataObj["second_traveling_to"] | "";
  const char* t2Track = dataObj["second_track_departure"] | "";
  const char* t2Delay = dataObj["second_delay"] | "";
  const char* go2     = dataObj["second_gotime"] | "--:--";
  const char* STEXT   = dataObj["super_text"] | "";
  const char* degStr  = dataObj["degrees"] | "";
  backendWeatherId = dataObj["weather_id"] | 0;
  const char* wt = dataObj["walktime"] | "";

  if (!weatherDebugMode) {
    currentWeatherId = backendWeatherId;
    currentWeatherIconPath = String(getWeatherIconFilename(currentWeatherId));
  }

  String l1 = buildTopTrainLine(t1From, t1To);
  String l2 = buildBottomTrainLine(t1From, t1Track, t1Delay);
  String l3 = buildTopTrainLine(t2From, t2To);
  String l4 = buildBottomTrainLine(t2From, t2Track, t2Delay);

  String tempOut = (strlen(degStr) > 0) ? (String(degStr) + " °C") : "-- °C";
  String wtOut = (strlen(wt) > 0) ? (String(wt) + " min") : " min";

  String signature = l1 + "||" + l2 + "||" + l3 + "||" + l4 + "||" + String(STEXT) + "||" + tempOut + "||" + String(datetime) + "||" + String(go1) + "||" + String(go2) + "||" + currentWeatherIconPath + "||" + String(weatherDebugMode ? 1 : 0) + "||" + String(lightMode ? 1 : 0);
  if (signature == lastRenderedSignature && !showStartScreen) {
    return;
  }
  lastRenderedSignature = signature;

  l1.toCharArray(bufLine1, sizeof(bufLine1));
  l2.toCharArray(bufLine2, sizeof(bufLine2));
  l3.toCharArray(bufLine3, sizeof(bufLine3));
  l4.toCharArray(bufLine4, sizeof(bufLine4));
  strlcpy(bufSTEXT, STEXT, sizeof(bufSTEXT));
  strlcpy(bufgotime1, go1, sizeof(bufgotime1));
  strlcpy(bufgotime2, go2, sizeof(bufgotime2));
  tempOut.toCharArray(bufTemp, sizeof(bufTemp));
  wtOut.toCharArray(bufwt, sizeof(bufwt));
  wtOut.toCharArray(bufwt2, sizeof(bufwt2));

  showStartScreen = false;
  renderScreen();
}

bool registerDeviceIfNeeded() {
  if (deviceId.length() > 0) return true;
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  String url = String(backendBaseUrl) + "/api/register";
  http.begin(url);
  http.setTimeout(8000);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"station_name\":\"" + escapeJsonString(wunschBahnhof) +
                   "\",\"traveling_to\":\"\","
                   "\"departure_id\":\"\","
                   "\"walktime\":" + String(gehzeitMinuten) + "}";

  int httpCode = http.POST(payload);
  if (httpCode <= 0) {
    http.end();
    return false;
  }

  String body = http.getString();
  http.end();

  if (httpCode != 200 && httpCode != 201) return false;

  JsonDocument doc;
  if (deserializeJson(doc, body)) return false;

  const char* receivedId = doc["id"];
  if (!receivedId || strlen(receivedId) == 0) return false;

  saveDeviceId(String(receivedId));
  return true;
}

void fetchAndPrintDeviceData() {
  if (WiFi.status() != WL_CONNECTED) return;
  if (!registerDeviceIfNeeded()) return;

  bool synced = syncSettingsToBackend();
  Serial.print("Pre-GET Sync: ");
  Serial.println(synced ? "OK" : "FEHLGESCHLAGEN");

  HTTPClient http;
  String url = String(backendBaseUrl) + "/api/data/" + deviceId;
  http.begin(url);
  http.setTimeout(8000);

  int httpCode = http.GET();
  if (httpCode <= 0) {
    http.end();
    return;
  }

  String body = http.getString();
  http.end();

  if (httpCode == 404) {
    saveDeviceId("");
    registerDeviceIfNeeded();
    return;
  }

  if (httpCode != 200) return;

  JsonDocument doc;
  if (deserializeJson(doc, body)) return;

  JsonObject dataObj = doc["data"];
  applyJsonToDisplay(dataObj);
}

// =========================================================================
// SETUP & LOOP
// =========================================================================
unsigned long lastPollMs = 0;
unsigned long lastTickMs = 0;
int counterSekunden = 0;
String letzterBahnhof = "";
int letzteGehzeit = -1;

void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(PIN_BTN_THEME, INPUT_PULLUP);
  pinMode(PIN_BTN_UP, INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
  pinMode(PIN_BTN_PRESS, INPUT_PULLUP);

  pinMode(PIN_POWER, OUTPUT);
  digitalWrite(PIN_POWER, HIGH);
  delay(100);

  SPI.begin(PIN_SCK, -1, PIN_MOSI, PIN_CS);
  display.init(115200, true, 50, false);
  display.setRotation(0);

  u8g2Fonts.begin(display);
  u8g2Fonts.setFontMode(1);
  u8g2Fonts.setFontDirection(0);
  u8g2Fonts.setForegroundColor(getFgColor());
  u8g2Fonts.setBackgroundColor(getBgColor());

  initSdCard();
  renderBootScreen("Initialisiere WLAN...", true);
  delay(2000);

  loadSettings();
  WiFi.setHostname(deviceName);

  WiFiManager wm;
  wm.setSaveConfigCallback([]() {
    redirectNachConfig = true;
  });

  if (!wm.autoConnect("ESP32-Setup")) {
    renderBootScreen("WLAN-Setup fehlgeschlagen!", true);
    delay(2000);
    ESP.restart();
  }

  renderBootScreen("WLAN OK - lade Abfahrten...", true);

  if (mdns.begin(WiFi.localIP(), deviceName)) {
    mdns.addServiceRecord("ESP32 Webserver._http", 80, MDNSServiceTCP);
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/config", HTTP_GET, handleConfig);
  server.on("/save", HTTP_POST, handleSave);
  server.begin();

  letzterBahnhof = wunschBahnhof;
  letzteGehzeit = gehzeitMinuten;

  fetchAndPrintDeviceData();
  lastPollMs = millis();
}

void loop() {
  handleSwitchButtons();
  mdns.run();
  server.handleClient();

  bool settingsChanged = false;

  if (wunschBahnhof != letzterBahnhof) {
    letzterBahnhof = wunschBahnhof;
    Serial.println("Neuer Bahnhof: " + wunschBahnhof);
    settingsChanged = true;
  }

  if (gehzeitMinuten != letzteGehzeit) {
    letzteGehzeit = gehzeitMinuten;
    Serial.println("Neue Gehzeit: " + String(gehzeitMinuten));
    settingsChanged = true;
  }

  if (settingsChanged) {
    lastRenderedSignature = "";
    fetchAndPrintDeviceData();
    lastPollMs = millis();
  }

  unsigned long nowMs = millis();

  if (nowMs - lastPollMs >= pollIntervalMs) {
    lastPollMs = nowMs;
    fetchAndPrintDeviceData();
  }

  if (nowMs - lastTickMs >= 1000) {
    lastTickMs = nowMs;
    counterSekunden++;
    Serial.println(counterSekunden);
  }
  if (counterSekunden == 60) {
    counterSekunden = 0;
  }
}

// =========================================================================
// LAYOUT-DATEN & RENDER-LOGIK
// =========================================================================
TextWidget TEXT_WIDGETS[] = {
  { bufLine1,      127,    83,   1,      2,       true },
  { bufLine2,      180,   145,   1,      1,       true },
  { bufLine3,      127,   195,   1,      2,       true },
  { bufLine4,      180,   255,   1,      1,       true },
  { bufTemp,       680,   240,   1,      2,       true },
  { bufgotime1,     20,   125,   1,      2,       true },
  { bufgotime2,     20,   235,   1,      2,       true },
  { datetime,       25,    25,   1,      1,       true },
  { bufSTEXT,      290,    25,   1,      1,       true },
  { bufwt,         100,   255,   0,      0,       true },
  { bufwt2,        100,   145,   0,      0,       true },
  { bufbat,        675,    80,   1,      2,       true },
};

TextWidget BOOT_TEXT_WIDGETS[] = {
  { bufBootTitle,  50,   250,   1,      2,       true },
  { bufBootStatus, 300,   220,   1,      1,       false },
  { bufBootHint,   250,   220,   0,      1,       false },
};

ShapeWidget SHAPE_WIDGETS[] = {
  { SHAPE_RECT,         16,     16,    760,    240,       false },
  { SHAPE_FILL_RECT,   660,     35,      5,    400,       true  },
  { SHAPE_FILL_RECT,     0,     35,    660,      5,       true  },
  { SHAPE_FILL_RECT,   100,    120,    470,     10,       false },
  { SHAPE_VLINE,       662,      5,      0,     25,       true  },
  { SHAPE_VLINE,       270,      5,      0,     25,       true  },
  { SHAPE_HLINE,       675,    100,    110,      0,       true  },
  { SHAPE_HLINE,       675,     37,    110,      0,       true  },
};

ShapeWidget BOOT_SHAPE_WIDGETS[] = {
  { SHAPE_RECT,         50,     10,    720,    180,       true  },
  { SHAPE_HLINE,        60,    150,    680,      0,       false  },
  { SHAPE_FILL_RECT,    60,    235,    400,      6,       false },
  { SHAPE_VLINE,       220,     60,      0,     80,       false },
};

const size_t TEXT_COUNT       = sizeof(TEXT_WIDGETS) / sizeof(TEXT_WIDGETS[0]);
const size_t BOOT_TEXT_COUNT  = sizeof(BOOT_TEXT_WIDGETS) / sizeof(BOOT_TEXT_WIDGETS[0]);
const size_t SHAPE_COUNT      = sizeof(SHAPE_WIDGETS) / sizeof(SHAPE_WIDGETS[0]);
const size_t BOOT_SHAPE_COUNT = sizeof(BOOT_SHAPE_WIDGETS) / sizeof(BOOT_SHAPE_WIDGETS[0]);

const uint8_t* pickFont(uint8_t fontId, uint8_t sizeId) {
  if (fontId == 1) {
    if (sizeId >= 3) return u8g2_font_helvB24_tf;
    if (sizeId == 2) return u8g2_font_helvB18_tf;
    return u8g2_font_helvB12_tf;
  }
  if (fontId == 2) {
    if (sizeId >= 2) return u8g2_font_10x20_tf;
    return u8g2_font_7x13_tf;
  }
  if (sizeId >= 3) return u8g2_font_helvR24_tf;
  if (sizeId == 2) return u8g2_font_helvR18_tf;
  return u8g2_font_helvR12_tf;
}

void drawShapeList(const ShapeWidget* list, size_t count) {
  uint16_t fg = getFgColor();
  for (size_t i = 0; i < count; i++) {
    const ShapeWidget& s = list[i];
    if (!s.enabled) continue;

    switch (s.type) {
      case SHAPE_RECT:
        display.drawRect(s.x, s.y, s.w, s.h, fg);
        break;
      case SHAPE_FILL_RECT:
        display.fillRect(s.x, s.y, s.w, s.h, fg);
        break;
      case SHAPE_HLINE:
        display.drawFastHLine(s.x, s.y, s.w, fg);
        break;
      case SHAPE_VLINE:
        display.drawFastVLine(s.x, s.y, s.h, fg);
        break;
    }
  }
}

void drawShapes() {
  drawShapeList(SHAPE_WIDGETS, SHAPE_COUNT);
}

void drawTextList(const TextWidget* list, size_t count) {
  u8g2Fonts.setForegroundColor(getFgColor());
  u8g2Fonts.setBackgroundColor(getBgColor());

  for (size_t i = 0; i < count; i++) {
    const TextWidget& tw = list[i];
    if (!tw.enabled || !tw.text) continue;

    const uint8_t* f = pickFont(tw.fontId, tw.sizeId);
    if (!f) continue;

    u8g2Fonts.setFont(f);
    u8g2Fonts.setCursor(tw.x, tw.y);
    u8g2Fonts.print(tw.text);
  }
}

void drawTexts() {
  drawTextList(TEXT_WIDGETS, TEXT_COUNT);
}

void renderBootScreen(const char* statusText, bool showLogo) {
  if (statusText != nullptr) {
    strlcpy(bufBootStatus, statusText, sizeof(bufBootStatus));
  }

  startPicX = (display.width() - Startpic_W) / 2;
  startPicY = 20;
  if (startPicX < 0) startPicX = 0;

  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(getBgColor());
    drawShapeList(BOOT_SHAPE_WIDGETS, BOOT_SHAPE_COUNT);
    if (showLogo && STARTSCREEN_pic_ENABLED) {
      drawSdPngToBox(Startpic_PATH, startPicX, startPicY, Startpic_W, Startpic_H, false, pngDrawStartPicCallback);
    }
    drawTextList(BOOT_TEXT_WIDGETS, BOOT_TEXT_COUNT);
  } while (display.nextPage());
  display.hibernate();
}

void renderScreen() {
  display.setFullWindow();
  display.firstPage();
  do {
    display.fillScreen(getBgColor());
    drawCustomIcons();
    drawShapes();
    drawTexts();
    drawTempIcon();
    drawWeatherIconContent(currentWeatherId);
  } while (display.nextPage());
  display.hibernate();
}