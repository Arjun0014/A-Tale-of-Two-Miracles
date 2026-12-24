// 92 - 120 s. The dance, the circle, the child, the coin. (lead)
#include "film.h"
#include "stroke.h"
#include "finale.h"
#include "night.h"
namespace fude {
// ------------------------------------------------------------------ orientation from two axes
static V3 rotY(V3 v, float a) { float c = std::cos(a), s = std::sin(a); return {v.x * c - v.z * s, v.y, v.x * s + v.z * c}; }
static void axes(const Pose& p, V3& F, V3& U) { V3 o = birdPoint(p, {0, 0, 0}); F = norm(birdPoint(p, {1, 0, 0}) - o); U = norm(birdPoint(p, {0, 1, 0}) - o); }
void setAxes(Pose& p, V3 F, V3 U) { F = norm(F); U = norm(U - F * dot(U, F)); p.yaw = std::atan2(F.z, F.x); p.pitch = std::asin(clampf(F.y, -1, 1)); float cp = std::cos(p.pitch), sp = std::sin(p.pitch), cy = std::cos(p.yaw), sy = std::sin(p.yaw); V3 u{-cy * sp, cp, -sy * sp}, r{sy, 0, -cy}; p.roll = std::atan2(-dot(U, r), dot(U, u)); }
// ------------------------------------------------------------------ the turning of the two grounds
constexpr float CX = MOONX, CY = MOONY;
static float turnA(float t) { return PI + curve({{92, 0}, {93.5f, .16f}, {95.5f, 1.25f}, {98, 4.1f}, {100.5f, 8.6f}, {102.6f, 13.6f}, {104.4f, 17.6f}, {106.f, 6 * PI}}, t); }   // ends with the seam where the coin has it
static float outer(float t) { return curve({{92, 1500}, {100.2f, 1450}, {101.6f, 900}, {103.0f, 380}, {104.2f, 237.5f}, {110, 237.5f}}, t); }                         // the night is wound in
static float twist(float r) { return -1.22f * std::log(r + .20f); }
// signed "nightness": >0 night, <0 paper; magnitude about px from the border
static float side(float x, float y, float t, float& r, float& ang) { float dx = x - CX, dy = y - CY; r = std::sqrt(dx * dx + dy * dy); ang = std::atan2(dy, dx); float psi = ang - turnA(t) - twist(r / MOONR) * smooth(92.f, 95.f, t); return std::cos(psi); }
static float nightAt(float x, float y, float t) {   // 0 paper .. 1 night
  float r, a; float c = side(x, y, t, r, a); float R = MOONR; float lim = outer(t);
  // bristles run along the turning
  float an = a - turnA(t); const float KA = 1024 / (2 * PI); float br = .42f * T_BR.at(std::log(r + 60) * 120 + an * KA, r * 1.9f, 0) + .36f * T_BR.at(std::log(r + 60) * 90 + an * KA + 300, r * .55f + 90, 0) + .22f * T_BR.at(an * KA * 2, r * 4.1f + 40, 0) - .5f; float lo = T_CL.at(r * .18f + 40 * std::cos(a - turnA(t)), 300 + 40 * std::sin(a - turnA(t)), 0) - .5f;
  float open = smoother(92.6f, 97.2f, t); float un = T_CL.at(r * .55f + 700, 40 + 26 * std::cos(a - turnA(t)), 0); float px = c * std::max(60.f, r) + br * (26 + 250 * smooth(70, 420, r) * un * un * un * 1.9f + 34 * un) + lo * 40; 
  float outN = smooth(-7, 7, px), n;   // the finished swirl
  // the paper arm grows out of the moon, the dark arm grows into it
  float reachO = lerp(R - 30, 1700, std::pow(open, 1.6f)), reachI = lerp(R + 30, -190, smoother(92.6f, 95.8f, t)); float edgeO = (reachO - r) / 260 , edgeI = (r - reachI) / 150;
  float moon = smooth(-3, 3, r - R - br * 14 - lo * 6);
  float w = R * 1.0f; (void)w; float hw = 1.0f; (void)hw;
  float paperArm = smooth(-7, 7, -(px + (1 - smooth(0, 1, edgeO)) * 2.2f * std::max(r, 60.f)));   // 1 inside the arm
  float darkArm = smooth(-7, 7, px - (1 - smooth(0, 1, edgeI)) * 2.2f * std::max(r, 60.f));
  n = std::max(moon * (1 - paperArm), darkArm); if (t > 97.3f) n = outN;
  if (lim < 1400) { float e = lim - r + br * lerp(8, 90, smooth(240, 900, lim)) + lo * lerp(4, 60, smooth(240, 900, lim)); n *= smooth(-3, 4, e); }
  return n;
}
static void swirl(Canvas& c, float t, float amount) {
  Fude f; f.ink = SUMIB; f.dens = NIGHT * amount; float lim = outer(t) + 120; float T = turnA(t);
  c.field(std::max(0.f, CX - lim), std::max(0.f, CY - lim), std::min(DW, CX + lim), std::min(DH, CY + lim), 1, f, [t, T](float x, float y) { float n = nightAt(x, y, t); if (n <= .002f) return 0.f; float r = std::hypot(x - CX, y - CY), a = std::atan2(y - CY, x - CX) - T; float b = T_BR.at(std::log(r + 60) * 120 + a * (1024 / (2 * PI)), r * 1.1f, 0), l = T_CL.at(r * .2f + 60 * std::cos(a), 60 * std::sin(a) + 100, 0); return n * (.84f + .22f * b + .16f * l); });
}
// ------------------------------------------------------------------ what the wind of their wings carries: petals on the dark, flecks of ink on the light
struct Mote { float r, a, v, s, sp, ph; };
static const std::vector<Mote>& motes() { static std::vector<Mote> m = [] { std::vector<Mote> o; Rng r(5150); for (int i = 0; i < 170; i++) { float R = 150 + 900 * std::sqrt(r.f()); o.push_back({R, r.r(0, 2 * PI), r.r(.8f, 1.2f), r.r(5, 13) * (r.chance(.12f) ? 1.6f : 1), r.r(.6f, 2.4f), r.r(0, 6.28f)}); } return o; }(); return m; }
static void drawMotes(Canvas& c, float t) {
  float in = smooth(93.5f, 97.f, t); float lim = outer(t); float A = turnA(t) - PI; for (size_t i = 0; i < motes().size(); i++) { auto& m = motes()[i]; float a = m.a + A * m.v * std::pow(330 / m.r, .35f); float r = m.r * std::min(1.f, .15f + .85f * lim / 1450) + 14 * std::sin(t * 1.1f + m.ph); if (r < 60) continue; float x = CX + std::cos(a) * r, y = CY + std::sin(a) * r; if (x < -30 || y < -30 || x > DW + 30 || y > DH + 30) continue; float n = nightAt(x, y, t); float app = clampf(in * 2.2f - hashf(int(i), 3) * 1.2f) * (1 - smooth(101.8f, 103.4f, t)); if (app <= 0) continue;
    float th = m.ph + t * m.sp; V2 d{std::cos(a + PI / 2 + .5f * std::sin(th)), std::sin(a + PI / 2 + .5f * std::sin(th))}; float w = m.s * (.28f + .5f * std::fabs(std::sin(th * .9f))) * app, L = m.s * app; Fude f; f.hairs = 12; f.edgeDry = .1f; f.rim = .3f; f.rough = .10f; f.seed = int(i) + 1; V2 pe{-d.y, d.x}; float cv = .28f * L * std::sin(th * .7f + 1); Ks k{{x - d.x * L, y - d.y * L, w * .30f, 1}, {x - d.x * L * .45f + pe.x * cv, y - d.y * L * .45f + pe.y * cv, w * .82f, 1}, {x + d.x * L * .15f + pe.x * cv, y + d.y * L * .15f + pe.y * cv, w, 1}, {x + d.x * L * .65f + pe.x * cv * .5f, y + d.y * L * .65f + pe.y * cv * .5f, w * .78f, .95f}, {x + d.x * L, y + d.y * L, w * .34f, .9f}};
    if (n > .5f) { f.mode = RESERVE; f.white = .8f; f.shade = .22f; f.grad = .9f; f.dens = 1; if (i % 7 == 0) { f.ink = BENI; f.shade = .5f; } draw2(c, spline(k, 5), f); } else { f.dens = .85f; f.edgeDry = .5f; for (auto& q : k) q.w *= .8f; draw2(c, spline(k, 5), f); } }
}
// ------------------------------------------------------------------ the two dancers
static Pose dancer(Kind k, float t) {
  Pose p = k == HERON ? heronAt4(t) : crowAt4(t); const float T0 = 92; float wv = smoother(T0, 95.2f, t); float sgn = k == HERON ? 0.f : PI; float th = turnA(t) + sgn; float r0 = k == HERON ? 413.4834f : 186.0302f, a0 = k == HERON ? .06898f : .56116f;
  float lim = outer(t); float rr = lerp(r0, 304, smoother(T0, 96, t)); float sc = 1; if (lim < 1400) { float q = smooth(237.5f, 1450, lim); rr = lerp(108, 304, std::pow(q, .55f)); sc = lerp(.40f, 1.f, std::pow(q, .5f)); }
  th += a0 * (1 - wv); float x = CX + std::cos(th) * rr, y = CY + std::sin(th) * rr; p.pos = {(x - 960) / 150, -(y - 540) / 150, 0};
  V3 F0, U0; axes(p, F0, U0); V3 F1 = norm(V3{-std::sin(th), -std::cos(th), 0} + V3{-std::cos(th), std::sin(th), 0} * .22f), U1 = norm(V3{-std::cos(th) * .42f, std::sin(th) * .42f, -1});   // seen from above, leaning into the circle
  setAxes(p, lerp(F0, F1, wv), lerp(U0, U1, wv)); p.scale *= sc * lerp(1.f, .84f, wv); float gl = smooth(94.5f, 97, t); p.amp = lerp(p.amp, .34f, gl); p.dih = lerp(p.dih, .10f, gl); p.tail = lerp(p.tail, .6f, gl); p.neck = lerp(p.neck, .55f, gl); return p; }
void stageCoin(Canvas& c, float t) {
  Cam cam = homeCam();
  if (t < 105.25f) {
    float k = smooth(92.02f, 93.0f, t); if (k < 1) drawNight(c, t, 1 - k, MOONX, MOONY, MOONR); if (k > 0) swirl(c, t, k);   // one ink texture dissolves into the other
    drawMotes(c, t);
    for (int k = 0; k < 2; k++) { Kind K = k ? HERON : CROW; Pose p = dancer(K, t); float x, y, z; cam.proj(p.pos, x, y, z); BirdLook L; L.night = 1; float gone = K == HERON ? smooth(103.75f, 104.75f, t) : smooth(104.05f, 104.95f, t); if (gone < 1) { auto m = bird(K, p, cam, L); if (K == CROW) scratch(m, cam); drawBird(c, cam, m, 1, gone); } }
  }
  finaleLand(c, t);
}
}  // namespace fude
