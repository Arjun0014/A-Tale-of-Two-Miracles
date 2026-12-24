// They paint the world. 17.0 - 41.0 s. Flight, birds, sun, order of painting.
#include "world.h"
namespace fude { namespace world {
using sumi::curve;
// ------------------------------------------------------------------------------------------------ the flight path
// heading: 0 = +z, positive = toward +x. off: how far the camera looks to the left of the direction of travel (1.2 = we fly alongside, 0 = we follow)
static float heading(float t) { static const std::vector<Key> k = {{17, 0}, {21, 0}, {23.2f, .16f}, {25.2f, -.10f}, {27.0f, .02f}, {28.6f, .10f}, {30.6f, 1.15f}, {32.4f, 1.02f}, {34.0f, 1.42f}, {35.6f, 1.20f}, {37.5f, 1.30f}, {41, 1.30f}}; return curve(k, t); }
static float offAng(float t) { static const std::vector<Key> k = {{17, 1.23f}, {19.2f, 1.16f}, {21.7f, .20f}, {23.4f, -.10f}, {25.2f, .10f}, {26.4f, .50f}, {28.5f, .50f}, {30.0f, .50f}, {31.4f, .10f}, {33.0f, -.12f}, {34.6f, .14f}, {35.8f, .10f}, {38.4f, 1.22f}, {41, 1.27f}}; return curve(k, t); }
static float speed(float t) { static const std::vector<Key> k = {{17, 7}, {19.5f, 9}, {22, 18}, {24.2f, 17}, {25.3f, 12.5f}, {26.2f, 15}, {27.2f, 14}, {29.2f, 11}, {31, 6.4f}, {35.6f, 6.0f}, {37.5f, 8}, {41, 8}}; return curve(k, t); }
static float alt(float t) { static const std::vector<Key> k = {{17, 50}, {20.5f, 50}, {23, 47}, {25.4f, 43}, {26.6f, 34}, {28.2f, 14}, {29.4f, 5.4f}, {30.6f, 3.9f}, {31.8f, 3.6f}, {34.2f, 3.9f}, {35.2f, 5.2f}, {36.4f, 17}, {37.4f, 31}, {38.6f, 36}, {41, 37}}; return curve(k, t); }
static float pitchC(float t) { static const std::vector<Key> k = {{17, 0}, {20, 0}, {22.6f, -.10f}, {25.2f, -.03f}, {26.8f, -.10f}, {28.4f, -.13f}, {29.8f, -.10f}, {31.2f, .03f}, {33.6f, .05f}, {35.3f, .46f}, {36.0f, .34f}, {36.9f, -.10f}, {37.4f, -.10f}, {38.3f, 0}, {41, 0}}; return curve(k, t); }
static float rollC(float t) { static const std::vector<Key> k = {{17, 0}, {20.0f, 0}, {21.4f, -.07f}, {23.0f, -.02f}, {24.6f, .13f}, {26.4f, 0}, {28.4f, 0}, {29.8f, -.10f}, {31.4f, 0}, {32.4f, .06f}, {33.5f, -.07f}, {35.0f, .05f}, {36.6f, .10f}, {38.2f, 0}, {41, 0}}; return curve(k, t); }
constexpr float A0 = 17.f, DTT = 1.f / 192.f; constexpr int NT = int((41.f - 17.f) * 192) + 3;
static const std::vector<V3>& flock() { static const std::vector<V3> P = [] { std::vector<V3> p(NT); V3 q{0, 0, 0}; for (int i = 0; i < NT; i++) { float t = A0 + i * DTT; q.y = alt(t); p[i] = q; float h = heading(t), v = speed(t); q.x += std::sin(h) * v * DTT; q.z += std::cos(h) * v * DTT; } return p; }(); return P; }
static V3 flockAt(float t) { const auto& P = flock(); float x = clampf((t - A0) / DTT, 0, NT - 1.001f); int i = int(x); return lerp(P[i], P[i + 1], x - i); }
Cam camAt(float t) { Cam c; c.f = 1500; c.yaw = heading(t) - offAng(t); c.pitch = pitchC(t); c.roll = rollC(t); V3 f{std::sin(c.yaw), 0, std::cos(c.yaw)}; c.p = flockAt(t) - f * 10.f; c.set(); return c; }
V3 at(float t, float sx, float sy, float d) { Cam c = camAt(t); return c.p + c.F * d + c.R * ((sx - c.ox) * d / c.f) + c.U * ((c.oy - sy) * d / c.f); }
// ------------------------------------------------------------------------------------------------ the twins
struct Tr { std::vector<Key> sx, sy, d, amp, neck, dih; };
static std::vector<Key> col(const std::vector<std::array<float, 4>>& a, int j) { std::vector<Key> k; for (auto& r : a) k.push_back({r[0], r[j]}); return k; }
static const Tr& track(Kind k) {      // when, where on the sheet, how deep
  static const Tr H = [] { Tr r; std::vector<std::array<float, 4>> a = {{17, 727.5f, 412.5f, 10}, {18.3f, 705, 366, 10}, {19.6f, 735, 318, 10.2f}, {21.5f, 850, 390, 12.0f}, {22.4f, 1070, 500, 13}, {23.2f, 960, 500, 13}, {24.2f, 640, 470, 12.5f}, {25.1f, 960, 400, 11.5f}, {26.6f, 965, 300, 10.2f}, {27.3f, 990, 400, 11.0f}, {27.9f, 1130, 460, 12.5f}, {28.6f, 1130, 570, 14.5f}, {29.65f, 960, 738, 16}, {30.4f, 810, 640, 13.5f}, {31.4f, 830, 520, 11.3f}, {32.2f, 1030, 420, 10.4f}, {32.65f, 1080, 420, 9.8f}, {33.4f, 930, 445, 8.8f}, {34.0f, 1030, 432, 7.9f}, {34.6f, 1190, 430, 7.1f}, {35.65f, 870, 455, 6.3f}, {35.95f, 850, 480, 5.8f}, {36.2f, 850, 500, 6.4f}, {37.1f, 720, 500, 13.0f}, {38.1f, 700, 530, 15}, {39.3f, 850, 480, 16}, {41, 795, 457.5f, 16.5f}};
    r.sx = col(a, 1); r.sy = col(a, 2); r.d = col(a, 3);
    r.amp = {{17, .78f}, {21, .80f}, {23.4f, .62f}, {25.4f, .70f}, {26.5f, .16f}, {28.6f, .10f}, {29.6f, .30f}, {30.8f, .62f}, {32, .55f}, {33.4f, .30f}, {34.6f, .66f}, {36, .92f}, {37.4f, .85f}, {41, .78f}};
    r.neck = {{17, .85f}, {41, .85f}}; r.dih = {{17, .12f}, {25.8f, .12f}, {27, .20f}, {28.6f, .20f}, {29.6f, .06f}, {30.6f, .14f}, {41, .12f}}; return r; }();
  static const Tr C = [] { Tr r; std::vector<std::array<float, 4>> a = {{17, 1162.5f, 652.5f, 10}, {18.4f, 1196, 660, 9.6f}, {20.0f, 1262, 640, 9.6f}, {21.1f, 1480, 730, 11.6f}, {21.7f, 1330, 760, 12.5f}, {22.4f, 1060, 835, 12.5f}, {23.1f, 790, 810, 12.5f}, {24.2f, 1000, 800, 11.5f}, {25.4f, 1270, 700, 14.5f}, {26.4f, 1440, 900, 15.5f}, {27.4f, 1420, 925, 16.0f}, {28.4f, 1500, 690, 17}, {29.5f, 1390, 450, 15}, {30.4f, 1300, 400, 13}, {31.3f, 1270, 450, 13.5f}, {31.95f, 1050, 720, 13}, {32.6f, 760, 700, 12.5f}, {33.6f, 1230, 590, 10.5f}, {34.3f, 1400, 690, 11.5f}, {34.8f, 1190, 760, 12.0f}, {35.4f, 720, 720, 12}, {36.05f, 330, 590, 12}, {36.35f, 300, 470, 12}, {36.7f, 430, 290, 12.2f}, {37.1f, 760, 195, 12.8f}, {37.7f, 1075, 260, 14.0f}, {38.1f, 1090, 390, 15}, {39.3f, 1160, 375, 16}, {41, 1087.5f, 367.5f, 16.5f}};
    r.sx = col(a, 1); r.sy = col(a, 2); r.d = col(a, 3); r.amp = {{17, .74f}, {23, .74f}, {24.4f, .42f}, {25.6f, .74f}, {27.4f, .40f}, {28.8f, .74f}, {31, .72f}, {32.4f, .40f}, {33.6f, .66f}, {35.4f, .86f}, {37.4f, .80f}, {41, .74f}};
    r.neck = {{17, .7f}, {41, .7f}}; r.dih = {{17, .12f}, {41, .12f}}; return r; }();
  return k == HERON ? H : C;
}
static V3 camPos(Kind k, float t) { const Tr& r = track(k); float D = curve(r.d, t); return {(curve(r.sx, t) - 960) * D / 1500, (540 - curve(r.sy, t)) * D / 1500, D}; }
static V3 worldPos(Kind k, float t) { Cam c = camAt(t); V3 q = camPos(k, t); return c.p + c.R * q.x + c.U * q.y + c.F * q.z; }
static Pose twin(Kind k, float t) {   // pose in the camera's own space (homeCam)
  const Tr& r = track(k); Cam c = camAt(t); Pose J1 = k == HERON ? heronAt1(t) : crowAt1(t), J2 = k == HERON ? heronAt2(t) : crowAt2(t); Pose p = J1; V3 q = camPos(k, t); p.pos = {q.x, q.y, q.z - 10};
  // they fly where they point: heading, climb and bank come from the path itself
  auto vel = [&](float s) { const float h = .20f; s = clampf(s, 17 + h, 41 - h); float a = s - h, b = s + h; return (worldPos(k, b) - worldPos(k, a)) * (1 / (b - a)); }; V3 v{0, 0, 0}; for (int i = -1; i <= 1; i++) v = v + vel(t + i * .16f) * (i ? .27f : .46f); float hb = std::atan2(v.x, v.z), spd = std::hypot(v.x, v.z), g = std::atan2(v.y, spd) * (k == HERON ? lerp(.85f, .42f, smooth(25.6f, 26.6f, t) * smooth(29.4f, 28.5f, t)) : .85f); V3 v0 = vel(t - .22f), v1 = vel(t + .22f); float dh = std::atan2(v1.x, v1.z) - std::atan2(v0.x, v0.z); if (dh > PI) dh -= 2 * PI; if (dh < -PI) dh += 2 * PI; float be = .95f * std::tanh(spd * dh / .44f / 15.f); be *= smooth(17, 19.5f, t);
  V3 d{std::sin(hb) * std::cos(g), std::sin(g), std::cos(hb) * std::cos(g)}, rt{std::cos(hb), 0, -std::sin(hb)}, up0 = cross(d, rt); if (up0.y < 0) up0 = -up0; V3 up = up0 * std::cos(be) + rt * std::sin(be);
  auto cs = [&](V3 v) { return V3{dot(v, c.R), dot(v, c.U), dot(v, c.F)}; }; V3 dc = cs(d), uc = cs(up); p.yaw = std::atan2(dc.z, dc.x); p.pitch = std::asin(clampf(dc.y, -1, 1));
  float cp = std::cos(p.pitch), sp = std::sin(p.pitch), cy = std::cos(p.yaw), sy = std::sin(p.yaw); V3 U0{-cy * sp, cp, -sy * sp}, R0{sy, 0, -cy}; p.roll = std::atan2(-dot(uc, R0), dot(uc, U0));
  p.amp = curve(r.amp, t); p.neck = curve(r.neck, t); p.dih = curve(r.dih, t); p.headPitch = -.35f * g; p.headYaw = clampf(-.5f * be, -.4f, .4f) * .5f; { float w = smooth(22.0f, 23.5f, t) * smooth(38.0f, 36.8f, t) * smooth(.62f, .22f, std::fabs(p.yaw - PI / 2 + .1f)); w = std::max(w, k == HERON ? smooth(25.8f, 26.6f, t) * smooth(29.0f, 28.3f, t) : 0.f); p.headYaw += (k == HERON ? .46f : .38f) * w; p.headPitch += .10f * w; }   // seen from behind, they look aside: brow and bill must read
  auto mixP = [&](const Pose& a, const Pose& b, float w) { Pose q = a; q.pos = lerp(a.pos, b.pos, w); q.scale = lerp(a.scale, b.scale, w); q.yaw = lerp(a.yaw, b.yaw, w); q.pitch = lerp(a.pitch, b.pitch, w); q.roll = lerp(a.roll, b.roll, w); q.amp = lerp(a.amp, b.amp, w); q.neck = lerp(a.neck, b.neck, w); q.dih = lerp(a.dih, b.dih, w); q.headPitch = lerp(a.headPitch, b.headPitch, w); q.headYaw = lerp(a.headYaw, b.headYaw, w); return q; };
  p = mixP(p, J1, 1 - smoother(17.f, 19.0f, t)); p = mixP(p, J2, smoother(38.6f, 41.f - 1.f / 24, t)); return p;
}
// ------------------------------------------------------------------------------------------------ mist
void mistLayer(Canvas& c, const Cam& cam, V3 A, float top, float soft, float amt, uint32_t seed, float t, float sc) {
  float z = dep(cam, A); amt *= smooth(19, 34, z); if (z < 1.5f || amt <= .003f) return; float k = cam.f / z; V3 T = A; T.y = top; float x0, y0, zz; if (!cam.proj(T, x0, y0, zz)) return; float cr = std::cos(cam.roll), sr = std::sin(cam.roll); float yT = y0 - soft * k * 3.0f; if (yT > DH) return;
  Fude f; f.mode = RESERVE; f.dens = 1; float sx = (seed * 37 & 255), sy = (seed * 91 & 255), dr = t * .35f; float reach = std::fabs(sr) * 1200; float inv = 1 / (k * sc);
  c.field(0, std::max(0.f, yT - reach), DW, DH, 8, f, [=](float x, float y) { float dx = x - x0, dy = y - y0; float u = dx * cr + dy * sr, v = -dx * sr + dy * cr; float n = T_CL.at(u * inv * 34 + sx + dr, v * inv * 90 + sy, 1.5f) - .5f, n2 = T_CL.at(u * inv * 11 - sx + dr * .4f, sy * 3 + v * inv * 20, 1) - .5f; float h = v / (soft * k) + n * 1.5f + n2 * 1.9f; return amt * smooth(-1.1f, 1.0f, h); });
}
// ------------------------------------------------------------------------------------------------ the sun and the sea of mist
static void sunset(Canvas& c, const Cam& cam, float t) {
  if (t < 36.9f) return; static const Cam C0 = camAt(38.9f); const float az = C0.yaw + .035f, R = 405; float sink = 640 * smoother(39.0f, 41.0f, t); float el = .050f; V3 d{std::sin(az) * std::cos(el), std::sin(el), std::cos(az) * std::cos(el)}; float x, y, z; if (!cam.proj(cam.p + d * 1000.f, x, y, z)) return; y += sink;
  float u = curve({{37.30f, 0}, {37.62f, .16f}, {38.05f, .56f}, {38.42f, .90f}, {38.72f, 1}}, t); washSun(c, x, y, R, u, 640 - 60 * smoother(39.4f, 40.7f, t));
}
static void islands(Canvas& c, const Cam& cam, float t) {   // the last of the land: two long ridges, one sweep each, answering the first stroke
  if (t < 37.0f) return; static const Cam C0 = camAt(38.9f); float sink = 380 * smoother(39.2f, 40.75f, t); auto P = [&](float X, float Y, float& x, float& y) { V3 d = norm(C0.F + C0.R * ((X - 960) / 1500) + C0.U * ((540 - Y) / 1500)); float z; if (!cam.proj(cam.p + d * 1000.f, x, y, z)) { x = -9999; y = 0; } y += sink; };
  struct Rg { float t0, t1; Ks k; Wash w; }; static const std::vector<Rg> R = {
    {37.75f, 38.65f, {{2100, 560, 1}, {1990, 534, 1}, {1900, 500, 1}, {1826, 452, 1}, {1772, 440, 1}, {1716, 462, 1}, {1640, 512, 1}, {1566, 536, 1}, {1490, 578, 1}, {1400, 604, 1}, {1300, 640, 1}}, {250, .32f, .74f, 130, 1700, .14f, .5f, .5f, SUMI, 41}},
    {37.20f, 38.15f, {{-180, 560, 1}, {-60, 520, 1}, {40, 468, 1}, {112, 440, 1}, {176, 386, 1}, {226, 372, 1}, {286, 398, 1}, {350, 456, 1}, {432, 482, 1}, {520, 524, 1}, {620, 546, 1}, {740, 598, 1}, {860, 640, 1}}, {300, .64f, .72f, 150, 1600, .12f, .5f, .75f, SUMI, 43}}};
  for (auto& g : R) { float u = clampf((t - g.t0) / (g.t1 - g.t0)); if (u <= 0) continue; u = .35f * u + .65f * easeOut(u, 2.4f); Ks k = spline(g.k, 12); std::vector<V2> Q; for (auto& q : k) { float x, y; P(q.x, q.y, x, y); Q.push_back({x, y}); } washRidge(c, Q, g.w, u); }
  struct Tr2 { float x, y, h, t0; uint32_t s; }; static const Tr2 T[7] = {{178, 387, 34, 37.72f, 1}, {200, 379, 26, 37.76f, 2}, {244, 378, 40, 37.80f, 3}, {340, 448, 24, 37.88f, 4}, {1746, 449, 26, 38.25f, 5}, {1780, 442, 34, 38.28f, 6}, {1806, 447, 20, 38.31f, 7}};
  for (auto& q : T) { float x, y; P(q.x, q.y, x, y); fir(c, x, y, q.h, q.x > 960 ? .42f : .72f, clampf((t - q.t0) / .12f), q.s); }
}
static void mistSea(Canvas& c, const Cam& cam, float t) {
  if (t < 35.8f) return; float in = smooth(35.8f, 37.2f, t); float x, y, z; Cam lv = cam; V3 f{std::sin(cam.yaw), 0, std::cos(cam.yaw)}; if (!cam.proj(cam.p + f * 1000.f, x, y, z)) return; float rise = 110 * smoother(39.6f, 40.8f, t); float y0 = y + 64 - rise + 500 * (1 - in); float drift = (t - 37) * 5; float cr = std::cos(cam.roll), sr = std::sin(cam.roll);
  Fude m; m.mode = RESERVE; float yaw = cam.yaw; c.field(0, 0, DW, DH, 8, m, [=](float X, float Y) { float dx = X - 960, dy = Y - y0; float u = dx * cr + dy * sr + yaw * 1500, v = -dx * sr + dy * cr; float n = T_CL.at(u * .075f + drift, v * .30f + 40, 1) - .5f, n2 = T_CL.at(u * .19f + drift * 1.7f, v * .55f + 140, 1) - .5f; return smooth(-90, 130, v + n * 120 + n2 * 46); });
}
// ------------------------------------------------------------------------------------------------ on the water
static std::vector<Mark3> mirrored(std::vector<Mark3> m, const Cam& cam, float t) {   // marks live in the camera's own space
  V3 N{cam.R.y, cam.U.y, cam.F.y}; for (auto& k : m) { for (auto& a : k.r) { V3 q = a.p; q.z += 10; float h = cam.p.y + dot(N, q); a.p = a.p - N * (2 * h); a.p.x += .05f * std::sin(h * 9 + t * 5) * smooth(.1f, 1.6f, h); a.side = a.side - N * (2 * dot(a.side, N)); a.q *= .86f; } k.f.grad = -k.f.grad; k.f.lineSide = -k.f.lineSide; k.f.line *= .8f; } return m; }
struct Touch { std::vector<V3> tip; float t0, t1; }; static const Touch& touch() {   // where the tip of her wing meets the river
  static const Touch T = [] { Touch q; q.t0 = 29.42f; q.t1 = 29.98f; for (int i = 0; i <= 28; i++) { float t = lerp(q.t0, q.t1, i / 28.f); Cam c = camAt(t); auto m = bird(HERON, twin(HERON, t), homeCam()); V3 best{0, 1e9f, 0}; for (auto& k : m) for (auto& a : k.r) { V3 w = c.p + c.R * a.p.x + c.U * a.p.y + c.F * (a.p.z + 10); if (w.y < best.y) best = w; } q.tip.push_back(best); } if (getenv("WORLD_LOG")) for (auto& v : q.tip) fprintf(stderr, "tip %.2f %.2f %.2f\n", v.x, v.y, v.z); return q; }(); return T; }
static void wake(Canvas& c, const Cam& cam, float t) {
  const Touch& T = touch(); if (t < T.t0 || t > 32.2f) return; float fade = smooth(32.0f, 30.6f, t); int n = int(T.tip.size());
  V3 o = T.tip[n / 2]; o.y = 0; for (int j = 0; j < 6; j++) { int k = j % 2, q = j / 2; float tb = lerp(T.t0, T.t1, .5f) + .21f * q; if (t < tb) continue; float age = t - tb, R = .16f + 2.1f * age / (1 + .28f * age); Rs r; float a0 = 1.3f * q + k * (2.5f + .4f * q), sw = 2.0f + .45f * ((j * 5) % 3); for (int i = 0; i <= 30; i++) { float s = i / 30.f, a = a0 + sw * s; r.push_back({o + V3{std::cos(a) * R, 0, std::sin(a) * R}, .016f / (1 + .2f * age) * std::pow(std::sin(PI * clampf(s * .96f + .02f)), .5f) * (.75f + .45f * std::sin(s * 5 + j)), lerp(1.f, .85f, s), 1}); } Fude g; g.hairs = 8; g.rough = .10f; g.edgeDry = .3f; g.rim = 0; g.seed = 20 + j; g.dens = .85f / (1 + 1.1f * age); draw3(c, cam, r, g, easeOut(age / .25f), 0, fade); }
}
// ------------------------------------------------------------------------------------------------ everything, far to near
static void paint(Canvas& c, float t) {
  Cam cam = camAt(t), hc = homeCam(); Items it; ridges(c, cam, t); crags(c, cam, t, it); gorge(c, cam, t, it); grove(c, cam, t, it);
  Pose ph = twin(HERON, t), pc = twin(CROW, t); const float front = 4.5f * smooth(33.45f, 33.75f, t) * smooth(35.10f, 34.90f, t);   // in the thick of the grove she is painted over the near culms
  it.push_back({ph.pos.z + 10 - front, [&, ph] { drawBird(c, hc, bird(HERON, ph, hc)); }}); it.push_back({pc.pos.z + 10, [&, pc] { drawBird(c, hc, bird(CROW, pc, hc)); }});
  if (t > 28.2f && t < 32.4f) { float k = smooth(28.2f, 29.0f, t) * smooth(32.4f, 31.4f, t); it.push_back({ph.pos.z + 10.6f, [&, ph, k] { drawBird(c, hc, mirrored(bird(HERON, ph, hc), cam, t), 1, 0, .42f * k); }}); it.push_back({pc.pos.z + 10.6f, [&, pc, k] { drawBird(c, hc, mirrored(bird(CROW, pc, hc), cam, t), 1, 0, .26f * k); }}); it.push_back({ph.pos.z + 10.4f, [&] { wake(c, cam, t); }}); }
  if (t > 35.8f) it.push_back({60, [&] { sunset(c, cam, t); islands(c, cam, t); mistSea(c, cam, t); }});
  std::stable_sort(it.begin(), it.end(), [](const Item& a, const Item& b) { return a.z > b.z; }); for (auto& i : it) i.draw();
}
static void worldProbe() {   // smoothness and joins, printed only when asked for
  for (Kind k : {HERON, CROW}) { Pose a = twin(k, 17), b = k == HERON ? heronAt1(17) : crowAt1(17), c = twin(k, 41 - 1e-4f), d = k == HERON ? heronAt2(41 - 1e-4f) : crowAt2(41 - 1e-4f); auto cmp = [&](Pose p, Pose q) { fprintf(stderr, "dpos %.4f dyaw %.4f dpitch %.4f droll %.4f dscale %.4f damp %.4f dneck %.4f dphase %.4f hy %.4f hp %.4f dih %.4f\n", len(p.pos - q.pos), p.yaw - q.yaw, p.pitch - q.pitch, p.roll - q.roll, p.scale - q.scale, p.amp - q.amp, p.neck - q.neck, p.phase - q.phase, p.headYaw - q.headYaw, p.headPitch - q.headPitch, p.dih - q.dih); }; cmp(a, b); cmp(c, d);
    float my = 0, mr = 0, mp = 0, mx = 0, ty = 0, tr = 0, tp = 0, tx = 0; Pose p0 = twin(k, 17), p1 = twin(k, 17 + 1 / 60.f); for (int i = 2; i < 24 * 60; i++) { float t = 17 + i / 60.f; Pose p = twin(k, t); auto dd = [&](float u, float v, float w, float& m, float& at) { float q = std::fabs(u - 2 * v + w) * 3600; if (q > m) { m = q; at = t; } }; dd(p.yaw, p1.yaw, p0.yaw, my, ty); dd(p.roll, p1.roll, p0.roll, mr, tr); dd(p.pitch, p1.pitch, p0.pitch, mp, tp); auto sx = [](const Pose& q) { return q.pos.x / (q.pos.z + 10) * 1500; }; dd(sx(p), sx(p1), sx(p0), mx, tx); p0 = p1; p1 = p; }
    fprintf(stderr, "%s max acc: yaw %.1f @%.2f  roll %.1f @%.2f  pitch %.1f @%.2f  sx %.0f px/s2 @%.2f\n", k == HERON ? "heron" : "crow", my, ty, mr, tr, mp, tp, mx, tx);
    for (float t = 17; t < 41; t += .5f) { Pose p = twin(k, t); fprintf(stderr, "%5.1f yaw %6.2f pitch %5.2f roll %5.2f z %5.1f\n", t, p.yaw, p.pitch, p.roll, p.pos.z + 10); } }
}
}  // namespace world
void stageWorld(Canvas& c, float t) { static bool once = [] { if (getenv("WORLD_PROBE")) world::worldProbe(); return true; }(); (void)once; world::paint(c, t); }
}  // namespace fude
