// LIST の中身を、図形と文字の並びにする
#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#define LIST_LEN 131072
#define MAXI 400000
#ifndef SKETCH_H
typedef struct { float cx, cy, ux, uy, vx, vy, kind, par; uint32_t color; } sketch_shape;
typedef struct { float x, y, size; uint32_t color, code; } sketch_char;
#endif
typedef sketch_shape inst_t;
typedef sketch_char chr_t;
static inst_t *insts;
typedef struct { float a, b, c, d, x, y; uint32_t fill, stroke; float weight; } st_t;
static chr_t chrs[2000]; static uint32_t nchrs;
static uint32_t swap32(uint32_t c) { return c >> 24 | (c >> 8 & 0xff00) | (c << 8 & 0xff0000) | c << 24; }
static float s16(uint64_t v) { return (float)(int16_t)(v & 65535) / 8.0f; }
static uint32_t render(uint64_t (*get)(uint32_t), uint32_t *size) {
  static st_t st = {1, 0, 0, 1, 0, 0, 0xffffffffu, 0xff000000u, 1}, stack[64];
  uint32_t n = 0, sp = 0; const uint32_t end = (uint32_t)get(0);
  static uint32_t wh = 720u << 16 | 400u;
  if (!insts) insts = malloc(sizeof(inst_t) * MAXI);
  nchrs = 0;
  float t0 = 0, t1 = 0, t2 = 0, t3 = 0; // 三角の、先に来た 2 点
  st.a = st.d = 1; st.b = st.c = st.x = st.y = 0;
  #define PUT(CX, CY, UX, UY, VX, VY, K, P, C) do { if (n < MAXI) { const float x_ = (CX), y_ = (CY), p_ = (UX), q_ = (UY), r_ = (VX), s_ = (VY); insts[n++] = (inst_t){st.a * x_ + st.c * y_ + st.x, st.b * x_ + st.d * y_ + st.y, st.a * p_ + st.c * q_, st.b * p_ + st.d * q_, st.a * r_ + st.c * s_, st.b * r_ + st.d * s_, (K), (P), (C)}; } } while (0)
  for (uint32_t i = 4; i + 1 < end && i + 1 < LIST_LEN; i += 2) {
    const uint64_t A = get(i), B = get(i + 1); const uint32_t low = (uint32_t)B;
    switch (B >> 32) {
    case 1: { const float x = s16(A >> 32), y = s16(A >> 16), w = s16(A) / 2, h = s16(B) / 2;
      if (st.fill & 0xff000000u) PUT(x, y, w, 0, 0, h, 1, 0, st.fill);
      if (st.stroke & 0xff000000u) PUT(x, y, w + st.weight / 2, 0, 0, h + st.weight / 2, 2, st.weight * hypotf(st.a, st.b), st.stroke);
      break; }
    case 2: { const float w = s16(A) / 2, h = s16(B) / 2, x = s16(A >> 32) + w, y = s16(A >> 16) + h;
      if (st.fill & 0xff000000u) PUT(x, y, w, 0, 0, h, 0, 0, st.fill);
      if (st.stroke & 0xff000000u) PUT(x, y, w + st.weight / 2, 0, 0, h + st.weight / 2, 3, st.weight * hypotf(st.a, st.b), st.stroke);
      break; }
    case 3: { const float x = s16(A >> 32), y = s16(A >> 16), a = s16(A), b = s16(B), dx = (a - x) / 2, dy = (b - y) / 2, l = sqrtf(dx * dx + dy * dy) + 1e-6f, k = st.weight / 2 / l;
      if (st.stroke & 0xff000000u) PUT((x + a) / 2, (y + b) / 2, dx, dy, -dy * k, dx * k, 0, 0, st.stroke);
      break; }
    case 4: st.fill = swap32(low); break;
    case 5: st.stroke = swap32(low); break;
    case 6: { st_t k = st; st.a = st.d = 1; st.b = st.c = st.x = st.y = 0; const float w = (wh >> 16) / 2.0f, h = (wh & 65535) / 2.0f; PUT(w, h, w, 0, 0, h, 0, 0, swap32(low)); st = k; break; }
    case 7: st.weight = (float)A / 8; break;
    case 8: if (sp < 64) stack[sp++] = st; break;
    case 9: if (sp) st = stack[--sp]; break;
    case 10: { const float x = s16(A >> 16), y = s16(A); st.x += st.a * x + st.c * y; st.y += st.b * x + st.d * y; break; }
    case 11: { const float t = (float)(uint32_t)A * 6.283185307f / 1048576.0f, c = cosf(t), s = sinf(t), a = st.a, b = st.b; st.a = a * c + st.c * s; st.b = b * c + st.d * s; st.c = -a * s + st.c * c; st.d = -b * s + st.d * c; break; }
    case 12: { const float k = (float)(int32_t)(uint32_t)A / 1000; st.a *= k; st.b *= k; st.c *= k; st.d *= k; break; }
    case 14: if (nchrs < 2000) chrs[nchrs++] = (chr_t){s16(A >> 32) + st.x, s16(A >> 16) + st.y, s16(A), st.fill, low}; break;
    case 15: t0 = s16(A >> 32); t1 = s16(A >> 16); t2 = s16(A); t3 = s16(B); break;
    case 16: { const float x = s16(B >> 16), y = s16(B), P[6] = {t0, t1, t2, t3, x, y}; // 平行四辺形の半分 (kind 4) と、3 本の線
      const float ux = (t2 - t0) / 2, uy = (t3 - t1) / 2, vx = (x - t0) / 2, vy = (y - t1) / 2;
      if (st.fill & 0xff000000u) PUT(t0 + ux + vx, t1 + uy + vy, ux, uy, vx, vy, 4, 0, st.fill);
      if (st.stroke & 0xff000000u) for (int j = 0; j < 3; j++) { const float a = P[2 * j], b = P[2 * j + 1], c = P[(2 * j + 2) % 6], d = P[(2 * j + 3) % 6], dx = (c - a) / 2, dy = (d - b) / 2, k = st.weight / 2 / (sqrtf(dx * dx + dy * dy) + 1e-6f);
        PUT((a + c) / 2, (b + d) / 2, dx, dy, -dy * k, dx * k, 0, 0, st.stroke); }
      break; }
    case 17: if (st.stroke & 0xff000000u) PUT(s16(A >> 16), s16(A), st.weight / 2, 0, 0, st.weight / 2, 1, 0, st.stroke); break;
    case 13: wh = (uint32_t)A; break;
    }
  }
  *size = wh;
  return n;
}
__attribute__((unused)) static uint32_t hash_list(uint64_t (*get)(uint32_t)) { uint32_t h = 7; const uint32_t end = (uint32_t)get(0); for (uint32_t i = 0; i < end && i < LIST_LEN; i++) { const uint64_t v = get(i); h = (h ^ (uint32_t)v ^ (uint32_t)(v >> 32)) * 16777619u + 1; } return h; }
