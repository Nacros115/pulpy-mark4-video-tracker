// PULPY tracker vidéo - calculs et protocole MSP (sans dépendance Arduino)
// Copyright (c) 2027 Nayel KHOUATRA - licence PolyForm Noncommercial 1.0.0
#pragma once
#include <math.h>
#include <stdint.h>
#include <string.h>

static const float DEG = 57.29577951f;
inline float clampf(float v, float a, float b) { return v < a ? a : (v > b ? b : v); }
inline float wrap180(float a) { while (a > 180) a -= 360; while (a <= -180) a += 360; return a; }

// ---------- MSP v1 ----------
enum { MSP_RAW_GPS = 106, MSP_COMP_GPS = 107, MSP_ATTITUDE = 108, MSP_ALTITUDE = 109 };

// Écrit une requête sans données dans out[6].
inline void mspRequest(uint8_t cmd, uint8_t *out) {
  out[0] = '$'; out[1] = 'M'; out[2] = '<'; out[3] = 0; out[4] = cmd; out[5] = cmd;
}

struct MspParser {
  uint8_t st = 0, len = 0, cmd = 0, sum = 0, pos = 0;
  bool err = false;
  uint8_t buf[255];
  // Renvoie true quand une réponse complète et valide est dans cmd / buf / len.
  bool feed(uint8_t c) {
    switch (st) {
      case 0: st = (c == '$') ? 1 : 0; break;
      case 1: st = (c == 'M') ? 2 : 0; break;
      case 2: err = (c == '!'); st = (c == '>' || c == '!') ? 3 : 0; break;
      case 3: len = c; sum = c; pos = 0; st = 4; break;
      case 4: cmd = c; sum ^= c; st = len ? 5 : 6; break;
      case 5: buf[pos++] = c; sum ^= c; if (pos == len) st = 6; break;
      case 6: st = 0; return c == sum && !err;
    }
    return false;
  }
  uint16_t u16(int i) const { return buf[i] | (buf[i + 1] << 8); }
  int16_t s16(int i) const { return (int16_t)u16(i); }
  int32_t s32(int i) const { return (int32_t)((uint32_t)u16(i) | ((uint32_t)u16(i + 2) << 16)); }
};

// ---------- Visée ----------
// Attitude en degrés. pitchDown : positif = nez vers le bas (convention Betaflight).
struct Attitude { float roll = 0, pitchDown = 0, yaw = 0; };
struct Vec { float x, y, z; };

// Direction du pilote (nord, est, bas) ramenée dans le repère du drone (avant, droite, bas).
inline Vec targetInBody(float bearing, float dist, float height, const Attitude &a) {
  float b = bearing / DEG;
  Vec n = { dist * cosf(b), dist * sinf(b), height };
  float y = a.yaw / DEG, p = -a.pitchDown / DEG, r = a.roll / DEG;
  Vec h = { cosf(y) * n.x + sinf(y) * n.y, -sinf(y) * n.x + cosf(y) * n.y, n.z };
  Vec q = { cosf(p) * h.x - sinf(p) * h.z, h.y, sinf(p) * h.x + cosf(p) * h.z };
  return { q.x, cosf(r) * q.y + sinf(r) * q.z, -sinf(r) * q.y + cosf(r) * q.z };
}

struct Aim { float pan, tilt; };
static const float PAN_MAX = 90, TILT_MIN = -10, TILT_MAX = 190;
static const float HYST = 8;  // deg d'erreur tolérés en butée avant de retourner la tete

// Tracker pendu sous le drone. pan : 0 = avant du tracker, positif vers la droite du drone.
// tilt : 0 = horizon, 90 = droit vers le bas, 180 = horizon opposé.
// Deux poses visent le même point : on garde la plus proche de la pose actuelle.
inline Aim solveAim(Vec v, float mountYaw, Aim cur) {
  float horiz = sqrtf(v.x * v.x + v.y * v.y);
  float tilt = atan2f(v.z, horiz) * DEG;
  float pan = horiz < 1e-3f ? cur.pan : wrap180(atan2f(v.y, v.x) * DEG - mountYaw);
  Aim c[2] = { { pan, tilt }, { wrap180(pan + 180), 180 - tilt } };
  int best = 0; float bestCost = 1e9f;
  for (int i = 0; i < 2; i++) {
    float ps = clampf(c[i].pan, -PAN_MAX, PAN_MAX), ts = clampf(c[i].tilt, TILT_MIN, TILT_MAX);
    float over = fabsf(c[i].pan - ps) + fabsf(c[i].tilt - ts);
    float cost = 1000 * fmaxf(0, over - HYST) + over + fabsf(ps - cur.pan) + fabsf(ts - cur.tilt);
    c[i] = { ps, ts };
    if (cost < bestCost) { bestCost = cost; best = i; }
  }
  return c[best];
}
