// PULPY tracker vidéo - version SERVO - carte PULPY (ESP32-C3) ou ESP32-S3
// Copyright (c) 2027 Nayel KHOUATRA - licence PolyForm Noncommercial 1.0.0 (voir LICENSE-CODE.md)
// Lit Betaflight en MSP et garde l'antenne pointée vers le point d'armement (Home).
// Arduino IDE, cœur "esp32" d'Espressif 2.x ou 3.x, carte "ESP32C3 Dev Module" (ou "ESP32S3 Dev Module"),
// USB CDC On Boot : Enabled.
#include <Arduino.h>
#include <Preferences.h>
#include "tracker_core.h"

// ---- Câblage (à adapter à ta carte) ----
static const int PIN_RX = 5;         // vers TX de l'UART du FC
static const int PIN_TX = 4;         // vers RX de l'UART du FC
static const int PIN_SERVO_PAN = 6;
static const int PIN_SERVO_TILT = 7;
static const int PIN_LED = 10;       // fixe : suivi, lent : pas de GPS, rapide : pas de FC
// ----------------------------------------
static const float TILT_GEAR = 27.0f / 34.0f;  // rapport des engrenages du modèle
static const float SLEW = 300;                 // vitesse max commandée, deg/s
static const float MIN_DIST = 8;               // m : plus près, le cap GPS n'est plus fiable
static const uint32_t LOST_MS = 1000, PARK_MS = 10000;
static const Aim PARK = { 0, 90 };             // repos : antenne vers le bas

struct Config {
  uint32_t magic = 0x50545231;
  int panCenter = 1500, tiltCenter = 1500;     // us à pan = 0 et tilt = 90
  float usPerDeg = 11.1f;                      // 2000 us pour 180 deg
  int panDir = 1, tiltDir = 1;
  float mountYaw = 0;                          // avant du tracker par rapport au nez du drone
} cfg;

Preferences prefs;
HardwareSerial Fc(1);
MspParser msp;
Attitude att;
float homeDir = 0, homeDist = 0, height = 0;
uint8_t gpsFix = 0, sats = 0;
uint32_t tAtt = 0, tHome = 0, tAlt = 0, tGps = 0, tGood = 0;
Aim want = PARK, now_ = PARK;
bool manual = false, sim = false;
int manPan = 1500, manTilt = 1500;

#if ESP_ARDUINO_VERSION_MAJOR >= 3
void attachServo(int pin) { ledcAttach(pin, 50, 14); }
int servoOut(int pin) { return pin; }
#else
int servoOut(int pin) { return pin == PIN_SERVO_PAN ? 0 : 1; }   // canaux LEDC, même minuterie 50 Hz
void attachServo(int pin) { ledcSetup(servoOut(pin), 50, 14); ledcAttachPin(pin, servoOut(pin)); }
#endif
void writeUs(int pin, int us) {
  us = constrain(us, 500, 2500);
  ledcWrite(servoOut(pin), (uint32_t)us * 16384UL / 20000UL);   // 50 Hz, 14 bits
}
int panUs(float d) { return cfg.panCenter + lroundf(cfg.panDir * d * cfg.usPerDeg); }
int tiltUs(float d) { return cfg.tiltCenter + lroundf(cfg.tiltDir * (d - 90) * TILT_GEAR * cfg.usPerDeg); }

void ask(uint8_t cmd) { uint8_t f[6]; mspRequest(cmd, f); Fc.write(f, 6); }

void readFc() {
  while (Fc.available()) {
    if (!msp.feed(Fc.read())) continue;
    uint32_t t = millis();
    if (msp.cmd == MSP_ATTITUDE && msp.len >= 6) {
      att.roll = msp.s16(0) / 10.0f; att.pitchDown = msp.s16(2) / 10.0f; att.yaw = msp.s16(4); tAtt = t;
    } else if (msp.cmd == MSP_COMP_GPS && msp.len >= 4 && !sim) {
      homeDist = msp.u16(0); homeDir = msp.s16(2); tHome = t;
    } else if (msp.cmd == MSP_ALTITUDE && msp.len >= 4 && !sim) {
      height = msp.s32(0) / 100.0f; tAlt = t;
    } else if (msp.cmd == MSP_RAW_GPS && msp.len >= 2) {
      gpsFix = msp.buf[0]; sats = msp.buf[1]; tGps = t;
    }
  }
}

bool fresh(uint32_t t) { return t && millis() - t < LOST_MS; }

void help() {
  Serial.println("s                    etat");
  Serial.println("p <us> / t <us>      position manuelle pan / tilt");
  Serial.println("pc / tc              enregistre la position manuelle comme centre");
  Serial.println("pi / ti              inverse le sens");
  Serial.println("k <us/deg>           echelle servo (11.1 par defaut)");
  Serial.println("y <deg>              avant du tracker / nez du drone (0 ou 180)");
  Serial.println("sim <cap> <m> <haut> vise un pilote fictif");
  Serial.println("auto                 retour au suivi GPS");
}

void command(String c) {
  c.trim();
  if (c == "s") {
    Serial.printf("FC %s | fix %d sats %d | roll %.1f pitch %.1f cap %.0f | home %.0f deg %.0f m, haut %.1f m | pan %.0f tilt %.0f | %s\n",
      fresh(tAtt) ? "OK" : "ABSENT", gpsFix, sats, att.roll, att.pitchDown, att.yaw,
      homeDir, homeDist, height, now_.pan, now_.tilt, manual ? "MANUEL" : sim ? "SIM" : "AUTO");
    Serial.printf("centres %d / %d, sens %d / %d, %.2f us/deg, montage %.0f deg\n",
      cfg.panCenter, cfg.tiltCenter, cfg.panDir, cfg.tiltDir, cfg.usPerDeg, cfg.mountYaw);
    return;
  }
  bool save = false;
  float a, b, h;
  if (c == "auto") { manual = sim = false; tHome = tAlt = 0; }
  else if (sscanf(c.c_str(), "sim %f %f %f", &a, &b, &h) == 3) { homeDir = a; homeDist = b; height = h; sim = true; manual = false; }
  else if (c == "pc" || c == "tc") {
    if (!manual) { Serial.println("Place d'abord l'axe avec p ou t"); return; }
    if (c == "pc") cfg.panCenter = manPan; else cfg.tiltCenter = manTilt;
    save = true;
  }
  else if (c == "pi") { cfg.panDir = -cfg.panDir; save = true; }
  else if (c == "ti") { cfg.tiltDir = -cfg.tiltDir; save = true; }
  else if (c.startsWith("p ") || c.startsWith("t ")) {
    if (!manual) { manPan = panUs(now_.pan); manTilt = tiltUs(now_.tilt); manual = true; }
    (c[0] == 'p' ? manPan : manTilt) = constrain((int)c.substring(2).toInt(), 500, 2500);
  }
  else if (c.startsWith("k ")) { cfg.usPerDeg = constrain(c.substring(2).toFloat(), 5.0f, 20.0f); save = true; }
  else if (c.startsWith("y ")) { cfg.mountYaw = wrap180(constrain(c.substring(2).toFloat(), -360.0f, 360.0f)); save = true; }
  else { help(); return; }
  if (save) prefs.putBytes("cfg", &cfg, sizeof cfg);
  Serial.println("ok");
}

void setup() {
  Serial.begin(115200);
  prefs.begin("tracker");
  Config c;
  if (prefs.getBytes("cfg", &c, sizeof c) == sizeof c && c.magic == cfg.magic) cfg = c;
  Fc.begin(115200, SERIAL_8N1, PIN_RX, PIN_TX);
  pinMode(PIN_LED, OUTPUT);
  attachServo(PIN_SERVO_PAN);
  attachServo(PIN_SERVO_TILT);
  writeUs(PIN_SERVO_PAN, panUs(PARK.pan));
  writeUs(PIN_SERVO_TILT, tiltUs(PARK.tilt));
}

void loop() {
  static uint32_t last = 0;
  static uint8_t tick = 0;
  static String line;
  readFc();
  while (Serial.available()) {
    char ch = Serial.read();
    if (ch == '\n' || ch == '\r') { if (line.length()) command(line); line = ""; }
    else if (line.length() < 60) line += ch;
  }
  if (millis() - last < 20) return;      // 50 Hz
  last = millis();

  ask(MSP_ATTITUDE);
  switch (tick++ % 5) {                  // 10 Hz chacun
    case 0: ask(MSP_COMP_GPS); break;
    case 2: ask(MSP_ALTITUDE); break;
    case 4: ask(MSP_RAW_GPS); break;
  }
  bool gpsOk = sim || (fresh(tHome) && fresh(tAlt) && fresh(tGps) && gpsFix);
  digitalWrite(PIN_LED, !fresh(tAtt) ? (millis() / 100) % 2 : !gpsOk ? (millis() / 500) % 2 : 1);
  if (manual) { writeUs(PIN_SERVO_PAN, manPan); writeUs(PIN_SERVO_TILT, manTilt); return; }

  bool link = fresh(tAtt);
  if (link && gpsOk) {
    tGood = millis();
    // Tout près du départ le cap GPS saute : on garde la pose, sauf si le drone est nettement au-dessus.
    if (homeDist >= MIN_DIST || height >= 2 * MIN_DIST)
      want = solveAim(targetInBody(homeDir, homeDist, height, att), cfg.mountYaw, want);
  } else if (millis() - tGood > PARK_MS) want = PARK;   // perte : garde la pose 10 s, puis repos

  float step = SLEW * 0.02f;
  now_.pan += clampf(want.pan - now_.pan, -step, step);
  now_.tilt += clampf(want.tilt - now_.tilt, -step, step);
  writeUs(PIN_SERVO_PAN, panUs(now_.pan));
  writeUs(PIN_SERVO_TILT, tiltUs(now_.tilt));
}
