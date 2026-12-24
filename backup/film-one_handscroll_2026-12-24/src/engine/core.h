// A Tale of Two Miracles - core maths, seeded noise, colour. Deterministic: no clocks, no global RNG.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <memory>
#include <string>
#include <vector>
namespace sumi {
constexpr float PI = 3.14159265358979f;
constexpr uint32_t FILM_SEED = 20481225u;

struct V2 { float x = 0, y = 0; };
inline V2 operator+(V2 a, V2 b) { return {a.x + b.x, a.y + b.y}; }
inline V2 operator-(V2 a, V2 b) { return {a.x - b.x, a.y - b.y}; }
inline V2 operator*(V2 a, float s) { return {a.x * s, a.y * s}; }
inline V2 operator*(float s, V2 a) { return {a.x * s, a.y * s}; }
inline float dot(V2 a, V2 b) { return a.x * b.x + a.y * b.y; }
inline float cross(V2 a, V2 b) { return a.x * b.y - a.y * b.x; }
inline float len(V2 a) { return std::sqrt(dot(a, a)); }
inline V2 norm(V2 a) { float l = len(a); return l > 1e-12f ? a * (1 / l) : V2{1, 0}; }
inline V2 perp(V2 a) { return {-a.y, a.x}; }
inline V2 rot(V2 a, float r) { float c = std::cos(r), s = std::sin(r); return {a.x * c - a.y * s, a.x * s + a.y * c}; }

struct V3 { float x = 0, y = 0, z = 0; };
inline V3 operator+(V3 a, V3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline V3 operator-(V3 a, V3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline V3 operator-(V3 a) { return {-a.x, -a.y, -a.z}; }
inline V3 operator*(V3 a, float s) { return {a.x * s, a.y * s, a.z * s}; }
inline V3 operator*(float s, V3 a) { return a * s; }
inline V3 operator*(V3 a, V3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-12f ? a * (1 / l) : V3{0, 0, 1}; }

inline float clampf(float x, float a = 0, float b = 1) { return x < a ? a : x > b ? b : x; }
inline float lerp(float a, float b, float t) { return a + (b - a) * t; }
inline V2 lerp(V2 a, V2 b, float t) { return a + (b - a) * t; }
inline V3 lerp(V3 a, V3 b, float t) { return a + (b - a) * t; }
// smoothstep from a to b (a may exceed b for a falling ramp)
inline float smooth(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return t * t * (3 - 2 * t); }
inline float smoother(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return t * t * t * (t * (t * 6 - 15) + 10); }
inline float bump(float a, float b, float x) { float t = clampf((x - a) / (b - a)); return 16 * t * t * (1 - t) * (1 - t); }
inline float easeOut(float t, float p = 3) { t = clampf(t); return 1 - std::pow(1 - t, p); }
inline float easeIn(float t, float p = 3) { return std::pow(clampf(t), p); }
inline float fract(float x) { return x - std::floor(x); }

// ---- hashing / RNG -------------------------------------------------------------------------
inline uint32_t mix32(uint32_t h) { h ^= h >> 16; h *= 0x7feb352du; h ^= h >> 15; h *= 0x846ca68bu; h ^= h >> 16; return h; }
inline uint32_t hashu(uint32_t a, uint32_t b = 0, uint32_t c = 0) { return mix32(a * 0x9E3779B1u ^ mix32(b * 0x85EBCA77u + 0x1234567u ^ mix32(c * 0xC2B2AE3Du + 0x89abcdeu))); }
inline float hashf(uint32_t a, uint32_t b = 0, uint32_t c = 0) { return (hashu(a, b, c) >> 8) * (1.f / 16777216.f); }
struct Rng {
  uint64_t s;
  explicit Rng(uint32_t seed = 1) : s((uint64_t(hashu(seed, FILM_SEED)) << 32) | hashu(seed, 77)) {}
  uint32_t u() { s = s * 6364136223846793005ull + 1442695040888963407ull; uint32_t x = uint32_t(((s >> 18) ^ s) >> 27), r = uint32_t(s >> 59); return (x >> r) | (x << ((32 - r) & 31)); }
  float f() { return (u() >> 8) * (1.f / 16777216.f); }
  float r(float a, float b) { return a + (b - a) * f(); }
  int i(int a, int b) { return a + int(f() * float(b - a + 1)); }           // inclusive
  float g() { float a = f() + f() + f() + f() - 2; return a * 0.9f; }            // roughly gaussian, sd ~0.5
  bool chance(float p) { return f() < p; }
};

// ---- noise -----------------------------------------------------------------------------------
inline float gradDot(uint32_t h, float x, float y) {
  static const float G[16][2] = {{1, 0}, {.924f, .383f}, {.707f, .707f}, {.383f, .924f}, {0, 1}, {-.383f, .924f}, {-.707f, .707f}, {-.924f, .383f},
                                 {-1, 0}, {-.924f, -.383f}, {-.707f, -.707f}, {-.383f, -.924f}, {0, -1}, {.383f, -.924f}, {.707f, -.707f}, {.924f, -.383f}};
  const float* g = G[h & 15]; return g[0] * x + g[1] * y;
}
inline uint32_t lat(int x, int y, uint32_t s) { uint32_t h = uint32_t(x) * 0x27d4eb2du ^ uint32_t(y) * 0x165667b1u ^ s * 0x9E3779B1u; h ^= h >> 15; h *= 0x85ebca77u; h ^= h >> 13; return h; }
// gradient noise, about -0.7..0.7
inline float gn(float x, float y, uint32_t seed = 0) {
  float fx = std::floor(x), fy = std::floor(y); int ix = int(fx), iy = int(fy); x -= fx; y -= fy;
  float u = x * x * x * (x * (x * 6 - 15) + 10), v = y * y * y * (y * (y * 6 - 15) + 10);
  float a = gradDot(lat(ix, iy, seed), x, y), b = gradDot(lat(ix + 1, iy, seed), x - 1, y);
  float c = gradDot(lat(ix, iy + 1, seed), x, y - 1), d = gradDot(lat(ix + 1, iy + 1, seed), x - 1, y - 1);
  return lerp(lerp(a, b, u), lerp(c, d, u), v);
}
inline float n01(float x, float y, uint32_t seed = 0) { return clampf(gn(x, y, seed) * .85f + .5f); }  // 0..1
inline float fbm(float x, float y, int oct, uint32_t seed = 0, float gain = .5f, float lac = 2.03f) {
  float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { s += a * gn(x, y, seed + i * 131u); n += a; a *= gain; x = x * lac + 17.3f; y = y * lac - 9.1f; } return s / n;
}
inline float fbm01(float x, float y, int oct, uint32_t seed = 0, float gain = .5f) { return clampf(fbm(x, y, oct, seed, gain) * 1.15f + .5f); }
inline float ridged(float x, float y, int oct, uint32_t seed = 0) {
  float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { float v = 1 - std::fabs(gn(x, y, seed + i * 77u)) * 1.9f; s += a * v * v; n += a; a *= .5f; x = x * 2.07f + 3.1f; y = y * 2.07f + 8.7f; } return clampf(s / n);
}
inline float gn1(float x, uint32_t seed = 0) { return gn(x, seed * .371f + .37f, seed); }
// cellular: returns F1 distance, id of nearest cell and F2
inline float worley(float x, float y, uint32_t seed, uint32_t* id = nullptr, float* f2 = nullptr) {
  int ix = int(std::floor(x)), iy = int(std::floor(y)); float d1 = 9, d2 = 9; uint32_t bid = 0;
  for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) {
    uint32_t h = lat(ix + i, iy + j, seed); float px = ix + i + (h & 1023) / 1023.f, py = iy + j + ((h >> 10) & 1023) / 1023.f;
    float d = std::hypot(px - x, py - y); if (d < d1) { d2 = d1; d1 = d; bid = h; } else if (d < d2) d2 = d;
  }
  if (id) *id = bid; if (f2) *f2 = d2; return d1;
}

// ---- colour ---------------------------------------------------------------------------------
struct Pig { float r, g, b; };
inline Pig mix(Pig a, Pig b, float t) { return {lerp(a.r, b.r, t), lerp(a.g, b.g, t), lerp(a.b, b.b, t)}; }
inline Pig operator*(Pig a, float s) { return {a.r * s, a.g * s, a.b * s}; }
inline Pig hex(uint32_t h) { return {((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f}; }
namespace pal {
const Pig PAPER = hex(0xF2E5CC), INK = hex(0x211E1C), INKV = hex(0x3A2E2E), SEPIA = hex(0x5A4636), UMBER = hex(0x7A604A), BARK = hex(0x8C7A66),
          MIST = hex(0x838C92), MISTL = hex(0xB9BDB8), JADE = hex(0x487C61), JADED = hex(0x2C5443), JADEL = hex(0x8DB08F), SAGE = hex(0xA9B99A), MOSS = hex(0x5E7146),
          VERM = hex(0xB4402E), VERMD = hex(0x7E2A20), VERML = hex(0xD9775C), ROSE = hex(0xE3A790), GOLD = hex(0xBE9044), GOLDD = hex(0x8A6226), GOLDHI = hex(0xF8DB89),
          AMBER = hex(0xE2A85A), LAMP = hex(0xFBE3AE), GOFUN = hex(0xF8F2E6), SKIN = hex(0xF0CFB2), SKIND = hex(0xD79F80), HAIR = hex(0x2A2321), WOOD = hex(0x9A7450), THATCH = hex(0xB09A78);
}
inline float srgb2lin(float c) { return c <= .04045f ? c / 12.92f : std::pow((c + .055f) / 1.055f, 2.4f); }
inline float lin2srgb(float c) { return c <= .0031308f ? c * 12.92f : 1.055f * std::pow(c, 1 / 2.4f) - .055f; }

// ---- keyframes ------------------------------------------------------------------------------
// Monotone-friendly cubic (Catmull-Rom with non-uniform time) through keys; velocity continuous.
struct Key { float t, v; };
inline float curve(const std::vector<Key>& k, float t) {
  int n = int(k.size()); if (t <= k[0].t) return k[0].v; if (t >= k[n - 1].t) return k[n - 1].v;
  int i = 0; while (i < n - 2 && t > k[i + 1].t) i++;
  auto slope = [&](int j) -> float {
    if (j == 0 || j == n - 1) return 0;
    float a = (k[j].v - k[j - 1].v) / (k[j].t - k[j - 1].t), b = (k[j + 1].v - k[j].v) / (k[j + 1].t - k[j].t);
    if (a * b <= 0) return 0; float h0 = k[j].t - k[j - 1].t, h1 = k[j + 1].t - k[j].t; float w1 = 2 * h1 + h0, w2 = h1 + 2 * h0; return (w1 + w2) / (w1 / a + w2 / b);
  };
  float h = k[i + 1].t - k[i].t, u = (t - k[i].t) / h, m0 = slope(i) * h, m1 = slope(i + 1) * h, u2 = u * u, u3 = u2 * u;
  return (2 * u3 - 3 * u2 + 1) * k[i].v + (u3 - 2 * u2 + u) * m0 + (-2 * u3 + 3 * u2) * k[i + 1].v + (u3 - u2) * m1;
}
struct Aff { float a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0;  // x' = a x + c y + tx ; y' = b x + d y + ty
  V2 operator()(V2 p) const { return {a * p.x + c * p.y + tx, b * p.x + d * p.y + ty}; }
  float scale() const { return std::sqrt(std::fabs(a * d - b * c)); } };
inline Aff operator*(const Aff& p, const Aff& q) { return {p.a * q.a + p.c * q.b, p.b * q.a + p.d * q.b, p.a * q.c + p.c * q.d, p.b * q.c + p.d * q.d, p.a * q.tx + p.c * q.ty + p.tx, p.b * q.tx + p.d * q.ty + p.ty}; }
inline Aff translate(float x, float y) { return {1, 0, 0, 1, x, y}; }
inline Aff scaleA(float x, float y) { return {x, 0, 0, y, 0, 0}; }
inline Aff rotateA(float r) { float c = std::cos(r), s = std::sin(r); return {c, s, -s, c, 0, 0}; }
bool writePNG(const std::string& path, int w, int h, const uint8_t* rgb);
}  // namespace sumi
