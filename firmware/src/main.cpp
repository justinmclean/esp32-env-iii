// ENV III for the M5Stack CoreS3 SE with an M5Stack ENV III Unit on Port A.
//
// Shows the temperature and humidity (from the unit's SHT30) and the air pressure (from its
// QMP6988), read once a second with M5Stack's M5Unit-ENV library. If the unit isn't plugged
// in, or is unplugged, the screen says so, and the readings come back when it's plugged in.
//
// Serial: "env" prints the readings; "shot" sends the screen as RGB565 rows.

#include <M5Unified.h>
#include "M5UnitENV.h"

static const int W = 240, H = 320;
static const uint16_t GREY = 0x8410;

static SHT3X sht;
static QMP6988 qmp;
static M5Canvas frame(&M5.Display);

static bool plugged = false;
static float tempC, humidity, hPa;

// Port A's pins, from M5Unified's pin table.
static int sda() { return M5.getPin(m5::pin_name_t::port_a_sda); }
static int scl() { return M5.getPin(m5::pin_name_t::port_a_scl); }

// Both sensors answer at their addresses when the unit is plugged in. The pressure sensor
// needs setting up again each time, so this runs on every plug-in.
static bool connect() {
  return sht.begin(&Wire, SHT3X_I2C_ADDR, sda(), scl(), 400000U) &&
         qmp.begin(&Wire, QMP6988_SLAVE_ADDRESS_L, sda(), scl(), 400000U);
}

static void read() {
  if (!plugged) plugged = connect();
  if (plugged && !sht.update()) plugged = false;   // the SHT30 stops answering when unplugged
  if (!plugged) return;
  qmp.update();
  tempC = sht.cTemp;
  humidity = sht.humidity;
  hPa = qmp.pressure / 100;
}

static void reading(int y, const char *label, const char *value, const char *unit) {
  frame.setTextDatum(top_left);
  frame.setFont(&fonts::FreeSans9pt7b);
  frame.setTextColor(GREY);
  frame.drawString(label, 16, y);
  frame.setFont(&fonts::FreeSansBold24pt7b);
  frame.setTextColor(TFT_WHITE);
  frame.drawString(value, 16, y + 22);
  int x = 16 + frame.textWidth(value) + 6;
  frame.setFont(&fonts::FreeSans12pt7b);
  frame.setTextColor(GREY);
  frame.drawString(unit, x, y + 34);
}

static void draw() {
  frame.fillScreen(TFT_BLACK);
  frame.setTextDatum(top_center);
  frame.setFont(&fonts::FreeSansBold12pt7b);
  frame.setTextColor(TFT_WHITE);
  frame.drawString("ENV III", W / 2, 6);

  if (!plugged) {
    frame.setFont(&fonts::FreeSans9pt7b);
    frame.setTextColor(TFT_ORANGE);
    frame.drawString("Plug the ENV III Unit", W / 2, 140);
    frame.drawString("into Port A", W / 2, 162);
  } else {
    char s[16];
    snprintf(s, sizeof s, "%.1f", tempC);
    reading(50, "Temperature", s, "C");
    snprintf(s, sizeof s, "%.0f", humidity);
    reading(140, "Humidity", s, "%");
    snprintf(s, sizeof s, "%.1f", hPa);
    reading(230, "Pressure", s, "hPa");
  }
  frame.pushSprite(0, 0);                          // the whole frame at once, so nothing flickers
}

static void serial() {
  static char line[16];
  static int len;
  while (Serial.available()) {
    char c = Serial.read();
    if (c != '\n' && c != '\r') { if (len < 15) line[len++] = c; continue; }
    line[len] = 0;
    len = 0;
    if (!strcmp(line, "env")) {
      if (plugged) Serial.printf("env: %.2f C, %.1f %%, %.2f hPa\n", tempC, humidity, hPa);
      else Serial.println("env: unit not plugged in");
    }
    if (!strcmp(line, "shot")) {
      static uint16_t row[W];
      Serial.printf("SHOT %d %d\n", W, H);
      for (int y = 0; y < H; y++) {
        M5.Display.readRect(0, y, W, 1, row);
        Serial.write((const uint8_t *)row, W * 2);
      }
      Serial.flush();
    }
  }
}

void setup() {
  M5.begin();
  Serial.begin(115200);
  M5.Display.setRotation(1);                        // portrait, as the other CoreS3 apps
  frame.setPsram(true);
  frame.createSprite(W, H);
  read();
  draw();
}

void loop() {
  M5.update();
  serial();
  static uint32_t last;
  if (millis() - last > 1000) {
    last = millis();
    read();
    draw();
  }
  delay(10);
}
