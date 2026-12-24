// 103 - 120 s. The circle turns to gold, the land comes back, a child catches it and throws. (lead)
#include "finale.h"
namespace fude {
WEAK void drawLand(Canvas& c, const Cam& cam, float t, float bloom, float ink);
extern const Ink ROSEI __attribute__((weak));
// ---- where things are ----------------------------------------------------------------------------------------------
constexpr float T_CATCH = 108.45f, T_TOSS = 110.95f;
static constexpr float LANDX = .10f;
static const V3 FEET{3.40f, -2.967f, 0};
static Cam landCam(float t) { Cam c = homeCam(); c.p.x += LANDX; float in = smoother(107.7f, 109.6f, t) * (1 - smoother(110.55f, 111.5f, t)); c.p = c.p + V3{1.95f, -.42f, 4.0f} * in; float up = curve({{110.6f, 0}, {111.4f, .35f}, {112.4f, 3.4f}, {113.6f, 9.f}, {115, 13}, {120, 15}}, t); c.p.y += up; c.set(); return c; }
static ChildPose kid(float t) {
  ChildPose k; k.t = t; { Cam c = landCam(t); float x, y, z; c.proj(FEET, x, y, z); k.x = x; k.y = y; k.h = 372 * 10 / z; } k.wind = .35f; k.ink = smooth(105.2f, 106.3f, t); k.turn = curve({{105, -.16f}, {106.6f, -.22f}, {107.7f, -.74f}, {108.6f, -.90f}, {110.4f, -.92f}, {111.1f, -.50f}, {113, -.3f}}, t); auto q = [&](std::initializer_list<Key> v) { return curve(v, t); };
  k.look = q({{105, .75f}, {107.9f, .85f}, {108.45f, .55f}, {109.2f, -.55f}, {110.2f, -.62f}, {110.75f, .1f}, {111.1f, 1.f}, {113, 1.f}});
  k.armL = q({{105.6f, .05f}, {106.8f, .55f}, {107.8f, .72f}, {108.35f, .60f}, {109.0f, .30f}, {110.4f, .30f}, {110.75f, .16f}, {111.0f, .95f}, {111.6f, 1.f}, {113, .9f}}); k.armR = k.armL * .98f;
  k.cup = q({{106.6f, 0}, {107.7f, 1}, {110.95f, 1}, {111.4f, .25f}, {113, .1f}}); k.bend = q({{107.9f, 0}, {108.45f, .35f}, {109.1f, .05f}, {110.2f, .05f}, {110.7f, .55f}, {111.02f, 0}, {113, 0}}); return k; }
static V2 palm(float t) { ChildPose k = kid(t); if (childPalm) return childPalm(k, 0); return {k.x + 60, k.y - k.h * .72f}; }
static float coinHand(float t) { return kid(t).h * .135f; }
static float seat(float t) { return kid(t).h * .012f; }   // how deep the coin lies in the hands
// ---- the coin ------------------------------------------------------------------------------------------------------
CoinPose coinAt(float t) {
  CoinPose p; auto q = [&](std::initializer_list<Key> v) { return curve(v, t); }; const float P = PI;
  if (t < T_CATCH) {   // hangs like a moon where the circle was, then lets go
    V2 h = palm(std::max(t, 107.9f)); float s = smoother(105.35f, 107.1f, t); V2 sky{1236, 232}; float fall = clampf((t - 107.2f) / (T_CATCH - 107.2f)); fall = fall * fall * (1.12f - .12f * fall);
    p.cx = lerp(lerp(960, sky.x, s), h.x, smooth(0, 1, std::pow(fall, .8f))); p.cy = lerp(lerp(486, sky.y, s), h.y + seat(t), fall); p.dia = std::exp(lerp(lerp(std::log(475.f), std::log(150.f), s), std::log(coinHand(t)), std::pow(fall, .9f)));
    p.theta = P * smoother(105.1f, 106.5f, t) + (fall > 0 ? P * 5 * fall * fall : 0);   // heron in ink; it turns, and the crow comes round in gold
    p.ink = q({{103.3f, 0}, {104.0f, .42f}, {104.35f, .68f}, {104.55f, .80f}, {105.2f, 1.f}}); p.gold = smooth(104.95f, 106.3f, t); p.glint = q({{106.0f, -1.5f}, {107.3f, 1.5f}}); if (t < 106.0f || t > 107.3f) p.glint = -9; p.alpha = smooth(103.4f, 104.0f, t);
  } else if (t < T_TOSS) { V2 h = palm(t); p.cx = h.x; p.cy = h.y + seat(t) - 3 * std::sin(smooth(T_CATCH, T_CATCH + .35f, t) * P); p.dia = coinHand(t); p.theta = 6 * P + P * lerp(.0f, .285f, smooth(T_CATCH, T_CATCH + .5f, t)); p.roll = -.10f * smooth(T_CATCH, T_CATCH + .6f, t); p.glint = q({{109.2f, -1.6f}, {110.4f, 1.6f}}); if (t < 109.2f || t > 110.4f) p.glint = -9; }
  else { V2 h = palm(T_TOSS); float x = t - T_TOSS; p.dia = std::exp(q({{T_TOSS, std::log(coinHand(T_TOSS))}, {111.7f, std::log(62.f)}, {112.9f, std::log(190.f)}, {114.3f, std::log(372.f)}, {116.2f, std::log(452.f)}, {118.4f, std::log(473.f)}, {T_END, std::log(475.f)}}));
    p.cx = lerp(h.x, 960, smoother(T_TOSS + .1f, 114.2f, t)); p.cy = q({{T_TOSS, h.y + seat(T_TOSS)}, {111.25f, 360}, {111.8f, 215}, {112.9f, 330}, {114.6f, 520}, {116.6f, 522}, {T_END, 486}});
    p.theta = q({{T_TOSS, 6.285f * P}, {112.0f, 11.2f * P}, {113.0f, 14.1f * P}, {114.1f, 15.5f * P}, {115.45f, 16 * P}, {116.95f, 16.5f * P}, {118.4f, 17 * P}, {T_END, 17.5f * P}, {121.4f, 17.95f * P}}); p.roll = q({{T_TOSS, -.10f}, {111.7f, .22f}, {113, -.16f}, {116, .055f}, {T_END, -.012f}}); (void)x; }
  p.light = -.25f + .3f * std::sin(p.theta * .5f); return p; }
// ---- loose petals and feathers -------------------------------------------------------------------------------------
static void petal(Canvas& c, float x, float y, float s, float a, float flip, float pink, bool ink, uint32_t seed, float al) {
  V2 d{std::cos(a), std::sin(a)}, n{-d.y, d.x}; float w = s * (.16f + .46f * std::fabs(std::cos(flip))), cv = .34f * s * std::sin(flip * .8f + 1); Fude f; f.hairs = 14; f.edgeDry = .1f; f.rough = .07f; f.seed = seed; f.rim = .2f; Ks k; const float U[6] = {-1, -.55f, -.05f, .45f, .85f, 1}, Wd[6] = {.22f, .74f, 1, .92f, .55f, .2f}; for (int i = 0; i < 6; i++) { float cc = cv * (1 - U[i] * U[i]); k.push_back({x + d.x * U[i] * s + n.x * cc, y + d.y * U[i] * s + n.y * cc, w * Wd[i], 1}); }
  if (ink) { f.dens = .9f * al; f.edgeDry = .5f; } else { f.mode = RESERVE; f.white = .85f; f.dens = al; f.ink = {{.09f + .25f * (1 - pink), .55f, .48f}}; f.shade = .16f + .34f * pink; f.grad = std::sin(flip) > 0 ? .95f : -.95f; f.gradPow = .6f; f.line = .9f; f.lineDens = .55f; f.lineSide = f.grad > 0 ? -1.f : 1.f; } draw2(c, spline(k, 5), f); }
static void fallingAir(Canvas& c, float t) {   // seen from the ground, then from beside the rising coin
  static const struct F { float x, y, s, sp, ph; bool ink; } *f = [] { static F a[64]; Rng r(8080); for (auto& q : a) q = {r.f(), r.f(), r.r(6, 15), r.r(.7f, 1.4f), r.r(0, 6.28f), r.chance(.13f)}; return a; }(); float rise = curve({{110.6f, 0}, {111.3f, 90}, {112.2f, 900}, {113.4f, 2100}, {115, 3000}, {117, 3500}, {120, 3800}}, t); float in = smooth(104.6f, 107, t), out = 1 - smooth(115.2f, 118.6f, t);
  for (int i = 0; i < 64; i++) { auto& q = f[i]; float dp = .55f + .9f * fract(i * .618f); float y = std::fmod(q.y * 1240 + (t - 100) * 46 * q.sp * dp + rise * dp * .55f, 1240.f) - 80; float x = std::fmod(q.x * 2100 + (t - 100) * 30 * q.sp + 40 * std::sin(t * .9f * q.sp + q.ph), 2100.f) - 90; float a = clampf(in * 1.6f - .6f * q.y) * clampf(out * 1.8f - .8f * q.x); if (a <= .02f) continue; petal(c, x, y, q.s * dp * 1.5f, q.ph + .8f * std::sin(t * 1.3f * q.sp + q.ph) + t * .3f, t * 2.1f * q.sp + q.ph, fract(i * .37f) < .5f ? 1.f : .25f, q.ink, i + 3, a); } }
static void clouds(Canvas& c, float t) {   // wisps of mist slip down past us as the coin climbs: each one sweep of a pale, side-loaded brush and a thin echo
  float r = curve({{110.6f, 0}, {111.4f, 60}, {112.4f, 900}, {113.4f, 1900}, {114.6f, 2750}, {117.2f, 3750}, {120, 3950}}, t); if (r <= 1) return; struct W { float y; Ks k; float d; uint32_t s; };
  static const std::vector<W> w = {{-330, {{-60, 60, 8, .9f}, {150, 18, 34, 1}, {420, 34, 40, .86f}, {690, -10, 26, .62f}, {930, 6, 4, .34f}}, .30f, 3}, {-250, {{180, 60, 3, .8f}, {420, 84, 10, .8f}, {720, 52, 4, .5f}}, .22f, 4}, {-1010, {{1130, 40, 5, .8f}, {1390, -22, 30, 1}, {1640, 10, 44, .9f}, {1980, -34, 24, .55f}}, .24f, 5}, {-930, {{1290, 70, 2, .8f}, {1560, 92, 9, .8f}, {1830, 58, 3, .45f}}, .18f, 6}, {-1700, {{60, 10, 4, .85f}, {330, -30, 22, .95f}, {610, 6, 26, .7f}, {860, -14, 4, .34f}}, .16f, 7}};
  for (auto& q : w) { float y = q.y + r * .82f; if (y < -160 || y > 1240) continue; Ks k = q.k; for (auto& a : k) { a.x += 30 * (t - 112); a.y += y; } Fude f; f.dens = q.d; f.grad = .97f; f.gradPow = .7f; f.seed = q.s; f.streak = 16; f.hairs = 70; f.rim = .05f; f.dry = .06f; draw2(c, spline(k, 14), f); } }
void finaleLand(Canvas& c, float t) {
  if (t < 103.3f) return; Cam cam = landCam(t); float lift = (cam.p.y) * 150;   // design px the ground has sunk at z = 0
  if (t > 104.5f && lift < 1500) { if (drawLand) drawLand(c, cam, t, .62f, smooth(104.5f, 107.2f, t)); }
  if (t > 105 && lift < 700 && drawChild) drawChild(c, kid(t));
  if (t > 104.6f) { clouds(c, t); fallingAir(c, t); }
  float sh = smoother(114.9f, 118.4f, t); if (sh > 0) { Fude f; f.ink = SUMIW; f.dens = .125f * sh; c.field(480, 800, 1440, 1050, 1, f, [](float x, float y) {   // the ground beneath it: a breath of thin ink dragged sideways by a nearly dry brush
      float dx = (x - 960) / 292, dy = (y - 922) / 46; float d = std::sqrt(dx * dx + dy * dy); if (d > 1.45f) return 0.f; float b = .6f * T_BR.at(x * .55f + 200, y * 1.5f + 40, 0) + .4f * T_BR.at(x * .8f + 511, y * 4.2f, 0); float e = d + (b - .5f) * .75f * smooth(.35f, 1.1f, d); return smooth(1.08f, .25f, e) * (.62f + .62f * b); }); }
  if (drawCoin) { CoinPose p = coinAt(t); p.cy += 0; drawCoin(c, p); }
}
}  // namespace fude
