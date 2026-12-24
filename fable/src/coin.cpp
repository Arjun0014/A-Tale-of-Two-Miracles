// THE COIN. A real solid: every pixel casts rays at a perspective cylinder (thickness / diameter .105) with a raised lip,
// a recessed field, a hand-struck outline with one nick, and a reeded rim. Old gold leaf over black ink.
//
// Both faces are drawn here from hand-placed strokes on the unit disc (no pictures). Everything is authored as FIGURE against GAP:
//   face A, the heron: figure = gold (paper before the gold comes), gap and ground = ink.
//   face B, the crow : figure = ink, gap and ground = gold (paper before the gold comes).
// The heron turns anticlockwise with a leafed sprig in her bill, the crow turns clockwise with roots running from her feet.
// The leaves and the roots stand at the same place of the rim on opposite sides: one plant grows through the coin.
//
// ORIENTATION. World: x right, y up, z into the picture. theta turns about the horizontal axis; the TOP of the heron face goes AWAY from us:
//   theta 0      heron to us, upright           pi/2   on edge, heron face looks up to the sky, crow face down to the earth
//   theta pi     crow to us, upright            3pi/2  on edge, crow face up, heron face down
// roll turns the whole picture of the coin clockwise on screen. light swings the key light sideways (radians, + to the right).
// glint: position of a soft travelling gleam across the coin in coin radii, -1.4 .. 1.4 (left to right); -9 = none.
#include "film.h"
#include <omp.h>
namespace fude {
namespace {
constexpr float HT = .105f, LIP = .900f, REC = .026f;            // half thickness, lip radius, depth of the field (coin radii)
constexpr int FN = 1536;
struct Tx { float f = 0, s = 0, h = 0, o = 1; };                  // figure, shade, height, order of painting
struct Map { std::vector<Tx> t; Map() : t(size_t(FN) * FN) {} };
struct Q { float u, v, e, w, s, L, px; V2 p; };                    // along 0..1, across -1..1, distance inside the edge, half width, arc length
using Shader = std::function<void(Tx&, const Q&)>;
inline V2 pol(float deg, float r) { float a = deg * PI / 180; return {r * std::cos(a), r * std::sin(a)}; }

// evaluate a stroke with varying width over the map
void lay(Map& m, const Ks& ctl, int sub, const Shader& sh, float pad = 0) {
  Ks k = spline(ctl, sub); int n = int(k.size()); std::vector<float> S(n, 0.f); for (int i = 1; i < n; i++) S[i] = S[i - 1] + std::hypot(k[i].x - k[i - 1].x, k[i].y - k[i - 1].y);
  std::vector<V2> tn(n); for (int i = 0; i < n; i++) { V2 a{0, 0}; if (i) a = a + norm(V2{k[i].x - k[i - 1].x, k[i].y - k[i - 1].y}); if (i + 1 < n) a = a + norm(V2{k[i + 1].x - k[i].x, k[i + 1].y - k[i].y}); tn[i] = norm(a); }
  const float px = 2.f / FN; float x0 = 9, x1 = -9, y0 = 9, y1 = -9, wm = 0; for (auto& a : k) { x0 = std::min(x0, a.x - a.w); x1 = std::max(x1, a.x + a.w); y0 = std::min(y0, a.y - a.w); y1 = std::max(y1, a.y + a.w); wm = std::max(wm, a.w); }
  float g = pad + 3 * px; int X0 = std::max(0, int((x0 - g + 1) / px)), X1 = std::min(FN, int((x1 + g + 1) / px) + 1), Y0 = std::max(0, int((y0 - g + 1) / px)), Y1 = std::min(FN, int((y1 + g + 1) / px) + 1); if (X0 >= X1 || Y0 >= Y1) return;
#pragma omp parallel for schedule(dynamic, 16)
  for (int y = Y0; y < Y1; y++) { float py = (y + .5f) * px - 1;
    for (int x = X0; x < X1; x++) { V2 p{(x + .5f) * px - 1, py}; float bd = 1e9f; Q q{};
      for (int i = 0; i + 1 < n; i++) { V2 A{k[i].x, k[i].y}, B{k[i + 1].x, k[i + 1].y}; float da = dot(p - A, tn[i]), db = dot(B - p, tn[i + 1]); float t; if (da < 0) { if (i) continue; t = 0; } else if (db < 0) { if (i + 2 < n) continue; t = 1; } else { float z = da + db; if (z < 1e-9f) continue; t = da / z; }
        V2 c = lerp(A, B, t), N = lerp(tn[i], tn[i + 1], t); V2 d = p - c; float dd = len(d); float w = lerp(k[i].w, k[i + 1].w, t); if (dd - w < bd) { bd = dd - w; q.v = (cross(N, d) < 0 ? -dd : dd) / std::max(1e-5f, w); q.w = w; q.s = lerp(S[i], S[i + 1], t); q.e = w - dd; } }
      if (bd > pad + px) continue; q.L = S[n - 1]; q.u = q.s / q.L; q.px = px; q.p = p; sh(m.t[size_t(y) * FN + x], q); } }
}
inline float cv(float e, float px) { return clampf(e / px + .5f); }
inline void put(Tx& t, float a, float f, float s, float h, float o) { if (a <= 0) return; t.f = lerp(t.f, f, a); t.s = lerp(t.s, s, a); t.h = lerp(t.h, h, a); if (a > .5f) t.o = o; }

struct Author {
  Map& m; float base = 0; float ord = 0, dord = .008f; bool dark;    // dark: the figure is ink (crow)
  float next() { ord += dord; return ord; }
  // separating gap: a brush line cut round a figure before it is laid
  void gap(const Ks& k, int sub, float g, uint32_t seed, float from = 0) { float o = ord; lay(m, k, sub, [=](Tx& t, const Q& q) { float gw = g * (.45f + 1.1f * T_CL.at(q.s * 160 + seed * 37.f, (q.v > 0 ? 91.f : 7.f) + seed * 11.f, 0)); float a = cv(q.e + gw * (from > 0 ? smooth(from * .6f, from * 1.6f, q.u) : 1.f), q.px); if (from > 0) a *= (1 - cv(q.e, q.px) * smooth(from * 2, from * 1.5f, q.u)) * smooth(from * .55f, from * .7f, q.u); put(t, a, 0, 0, t.h - .15f, o); }, g * 1.6f); }
  void feather(V2 r, V2 c1, V2 c2, V2 tip, float w, float lay_, uint32_t seed, float side = 1, float barb = 1) {
    Ks k; const float U[8] = {0, .12f, .28f, .48f, .68f, .84f, .95f, 1}, W[8] = {.40f, .62f, .84f, 1.f, 1.f, .84f, .48f, .10f};
    for (int i = 0; i < 8; i++) { float t = U[i], a = 1 - t; V2 p = r * (a * a * a) + c1 * (3 * a * a * t) + c2 * (3 * a * t * t) + tip * (t * t * t); k.push_back({p.x, p.y, w * W[i]}); }
    float o = next(); const float gk = clampf(w / .050f, .42f, 1.f); gap(k, 5, .0085f * gk, seed); bool dk = dark; const float sx = seed * 53.f + 11, sy = seed * 29.f + 5;
    lay(m, k, 5, [=](Tx& t, const Q& q) { float a = cv(q.e, q.px); if (a <= 0) return; float v = q.v * side;      // v > 0: the wide, soft vane
      float lw = .0062f * gk * (.35f + 1.2f * smooth(.02f, .35f, q.u) * (1 - .55f * smooth(.6f, 1, q.u))) * (v > 0 ? .55f : 1.25f); float f = smooth(lw * .4f, lw + q.px * 1.2f, q.e);
      float sw = .0060f * gk * (1 - .80f * q.u) ; float ax = std::fabs(q.v + .16f * side) * q.w; f = std::min(f, 1 - (1 - smooth(sw * .5f, sw + q.px, ax)) * (1 - smooth(.86f, .97f, q.u)));   // shaft
      // barbs: bristles of a drying brush leaving the shaft at a slant
      float av = std::fabs(q.v + .16f * side); float bs = q.s - av * q.w * 1.7f; float br = T_BR.at(av * 30 + sx, bs * 900 + sy, .5f); float n = T_CL.at(q.s * 150 + sx, q.v * 9 + sy, 0);
      float D = barb * (dk ? .40f : .27f) * smooth(.15f, .85f, q.u + .25f * (n - .5f)) * (v > 0 ? 1.f : .45f) * smooth(.0f, .3f, av); f *= 1 - smooth(1 - D - .10f, 1 - D + .06f, br) * (dk ? .95f : .80f);
      if (seed % 5 == 1) { float su = .70f + .04f * (seed % 3), z = std::fabs((q.u - su) * q.L + (1 - av) * q.w * 1.6f); if (v > .1f) f *= smooth(.0f, .0045f * (av) + q.px, z); }     // a split in the vane
      float sd = clampf(.85f * (1 - smooth(.0f, .75f, q.u)) + .35f * smooth(.1f, 1.f, v) + .25f * (br - .5f)); float h = lay_ + .55f * std::sqrt(std::max(0.f, 1 - .85f * q.v * q.v)) - .25f * (1 - smooth(0, .010f, ax)) + .05f * (br - .5f);
      put(t, a, f, sd, h, o + .03f * q.u); });
  }
  // a rounded body part with contour and modelling. shadeSide: which side carries the grey
  void form(const Ks& k, int sub, float gp, float lay_, float shadeSide, uint32_t seed, float hi = 1.2f, float fade = 0) {
    float o = next(); gap(k, sub, gp, seed, fade); float sx = seed * 41.f; lay(m, k, sub, [=](Tx& t, const Q& q) { float a = cv(q.e, q.px) * (fade > 0 ? smooth(fade * .15f, fade * 1.7f, q.u) : 1.f); if (a <= 0) return; float br = T_BR.at(q.s * 260 + sx, q.v * 70 + sx, 0);
      put(t, a, 1, clampf(.75f * smooth(-.2f, 1, q.v * shadeSide) + .3f * (br - .5f)), lay_ + hi * std::sqrt(std::max(0.f, 1 - q.v * q.v)), o + .03f * q.u); });
  }
  // brush line. val 1 figure, 0 gap. dry: the end breaks up
  void line(const Ks& k, int sub, float val, uint32_t seed, float dry = .5f, float dh = .3f, float lay_ = -1) { float o = next(); float sx = seed * 67.f; lay(m, k, sub, [=](Tx& t, const Q& q) { float br = T_BR.at(q.s * 330 + sx, q.v * 22 + sx, 0); float D = dry * smooth(.45f, 1, q.u); float a = cv(q.e, q.px) * smooth(D - .12f, D + .12f, br + .12f); put(t, a, val, .1f, lay_ >= 0 ? lay_ + .4f * std::sqrt(std::max(0.f, 1 - q.v * q.v)) : t.h + (val > .5f ? dh : -dh), o + .04f * q.u); }); }
  void outlined(const Ks& k, int sub, float g, uint32_t seed, float dry, float lay_, float from = 0) { gap(k, sub, g, seed, from); line(k, sub, 1, seed, dry, .3f, lay_); }
  void leaf(V2 a, V2 b, float w, float bend, uint32_t seed) { V2 d = b - a, n = perp(d); auto at = [&](float t) { return a + d * t + n * (bend * 4 * t * (1 - t)); }; Ks k; const float U[6] = {0, .15f, .4f, .68f, .9f, 1}, W[6] = {.12f, .62f, 1.f, .72f, .24f, .03f}; for (int i = 0; i < 6; i++) { V2 p = at(U[i]); k.push_back({p.x, p.y, w * W[i]}); }
    float o = next(); gap(k, 6, .008f, seed); float lb = base; bool dk = dark; (void)dk; lay(m, k, 6, [=](Tx& t, const Q& q) { float c = cv(q.e, q.px); if (c <= 0) return; float mid = std::fabs(q.v) * q.w; float f = 1 - (1 - smooth(.0016f, .0016f + q.px * 1.4f, mid)) * (1 - smooth(.72f, .9f, q.u)); float vs = q.s - std::fabs(q.v) * q.w * 1.1f; float vn = std::fabs(fract(vs * 24) - .5f) / 24; f *= 1 - .75f * (1 - smooth(.0008f, .0008f + q.px * 1.3f, vn)) * smooth(.12f, .3f, std::fabs(q.v)) * smooth(1.f, .8f, std::fabs(q.v)) * smooth(.1f, .2f, q.u) * smooth(.85f, .7f, q.u);
      put(t, c, f, q.v > 0 ? .55f : .05f, lb + .9f + (q.v > 0 ? .5f : .9f) * (1 - std::fabs(q.v)), o + .02f * q.u); }); }
  // a wing laid round the ring. arm: control points of the leading edge from shoulder to fingertip, in polar (deg, r). dir +1 anticlockwise
  void wing(const std::vector<V2>& armP, float dir, int nf, float d0, float d1, float rt, float wF, uint32_t seed) {
    Ks ar; for (auto& a : armP) { V2 p = pol(a.x, a.y); ar.push_back({p.x, p.y, .01f}); } Ks as = spline(ar, 16); int n = int(as.size()); std::vector<float> S(n, 0.f); for (int i = 1; i < n; i++) S[i] = S[i - 1] + std::hypot(as[i].x - as[i - 1].x, as[i].y - as[i - 1].y);
    auto at = [&](float t) { float s = t * S[n - 1]; int i = 0; while (i < n - 2 && S[i + 1] < s) i++; float f = clampf((s - S[i]) / std::max(1e-6f, S[i + 1] - S[i])); return V2{lerp(as[i].x, as[i + 1].x, f), lerp(as[i].y, as[i + 1].y, f)}; };
    auto row = [&](int cnt, float t0, float t1, float len0, float len1, float w, float layr, float rimR, float barb, uint32_t sd) { for (int i = cnt - 1; i >= 0; i--) { Rng g(sd + i * 17); float t = lerp(t0, t1, i / float(cnt - 1)); V2 r = at(t); float a0 = std::atan2(r.y, r.x) * 180 / PI, r0 = len(r); float D = lerp(len0, len1, std::pow(t, .8f)) * g.r(.95f, 1.05f) * dir; float R1 = rimR > 0 ? rimR + g.r(-.006f, .004f) : r0 + (rt - r0) * -rimR * g.r(.92f, 1.08f);
        V2 c1 = pol(a0 + D * .22f, lerp(r0, R1, .52f)), c2 = pol(a0 + D * .62f, lerp(r0, R1, .97f)), tp = pol(a0 + D, R1); feather(r, c1, c2, tp, w * g.r(.94f, 1.08f) * lerp(.92f, 1.08f, t), layr + .012f * (cnt - i), sd + i, dir, barb); } };
    row(nf, .16f, 1.f, d0, d1, wF, .1f, rt, 1, seed);
    row(int(nf * .92f), .14f, .93f, d0 * .62f, d1 * .46f, wF * .82f, .55f, -.60f, .7f, seed + 100);
    row(int(nf * .86f), .12f, .86f, d0 * .38f, d1 * .27f, wF * .72f, .95f, -.33f, .45f, seed + 200);
    // the arm: one thin pressed stroke, then small scale feathers that hide it from the outside
    Ks a2; const float Wa[9] = {.050f, .046f, .038f, .031f, .027f, .024f, .020f, .014f, .004f}; for (int i = 0; i < 9; i++) { V2 p = at(i / 8.f), q = at(std::min(1.f, i / 8.f + .01f)), z = at(std::max(0.f, i / 8.f - .01f)); V2 nn = perp(norm(q - z)) * -dir; p = p - nn * (Wa[i] * .35f); a2.push_back({p.x, p.y, Wa[i]}); } form(a2, 5, .009f, 1.35f, dir, seed + 300, 1.1f);
    int nm = int(nf * 1.25f); for (int i = nm - 1; i >= 0; i--) { Rng g(seed + 500 + i); float t = lerp(.02f, .90f, i / float(nm - 1)); V2 p = at(t), q = at(std::min(1.f, t + .01f)), z = at(std::max(0.f, t - .01f)); V2 d = norm(q - z), nn = perp(d) * -dir; float w = lerp(.036f, .016f, t) * g.r(.88f, 1.1f); V2 r = p - nn * (w * .45f) - d * (w * .4f), e = p + nn * (w * g.r(1.0f, 1.35f)) + d * (w * g.r(3.2f, 4.1f)); V2 c = p + nn * (w * .15f) + d * (w * 1.6f); feather(r, lerp(r, c, .6f), lerp(c, e, .45f), e, w * .72f, 1.5f, seed + 520 + i, dir, .2f); }
  }
};

void drawHeron(Map& m) {
  Author a{m}; a.dark = false; a.ord = .02f;
  // far wing (lower), near wing (upper)
  a.wing({{250, .10f}, {262, .30f}, {268, .44f}, {292, .515f}, {318, .55f}, {342, .575f}}, 1, 13, 26, 46, .872f, .064f, 11);
  a.wing({{110, .08f}, {92, .30f}, {98, .46f}, {122, .525f}, {152, .55f}, {186, .575f}, {204, .59f}}, 1, 16, 26, 50, .872f, .064f, 51);
  // legs: trailing back along the ring
  a.outlined({{-.26f, -.17f, .020f}, {-.40f, -.24f, .0105f}, {-.54f, -.305f, .0100f}, {-.675f, -.350f, .0085f}}, 8, .0085f, 3, .1f, 1.6f); a.outlined({{-.22f, -.21f, .020f}, {-.36f, -.30f, .0105f}, {-.48f, -.385f, .0100f}, {-.600f, -.465f, .0085f}}, 8, .0085f, 4, .1f, 1.7f);
  for (int f = 0; f < 2; f++) { V2 o = f ? V2{-.600f, -.465f} : V2{-.675f, -.350f}; for (int i = 0; i < 3; i++) { V2 d = rot(V2{-1, -.42f}, (i - 1) * .34f) * .115f; a.outlined({{o.x, o.y, .0065f}, {o.x + d.x * .5f, o.y + d.y * .5f, .0055f}, {o.x + d.x, o.y + d.y, .0015f}}, 5, .006f, 9 + i + f * 3, .1f, 1.6f); } }
  // tail and body
  for (int i = 0; i < 5; i++) { float t = i / 4.f - .5f; V2 r{-.20f, -.13f}, d = rot(V2{-.255f, -.135f}, t * .75f); a.feather(r, r + d * .3f, r + d * .7f, r + d, .034f, .8f + .1f * i, 700 + i, t < 0 ? 1.f : -1.f, .5f); }
  a.form({{-.30f, -.185f, .040f}, {-.18f, -.125f, .108f}, {-.02f, -.055f, .140f}, {.11f, -.008f, .118f}, {.200f, .002f, .070f}}, 8, .013f, 1.6f, -1, 61, 1.7f);
  for (int i = 0; i < 13; i++) { float t = i / 12.f, r = (i * 7 % 5) / 4.f - .5f; V2 p{lerp(.13f, -.18f, t), lerp(-.03f, -.135f, t) + r * .13f - .012f}, d{-.072f, -.030f - .02f * r}; a.line({{p.x, p.y, .0007f}, {p.x + d.x * .5f, p.y + d.y * .3f, .0026f}, {p.x + d.x, p.y + d.y, .0005f}}, 5, 0, 180 + i, .5f, .3f); }
  // back plumes: long hairs let go over the tail
  for (int i = 0; i < 7; i++) { float t = i / 6.f; V2 p{.06f - .05f * i * .6f, .055f - .035f * t * 2}; V2 e{-.30f - .10f * std::sin(i * 2.1f) - .06f * t, .035f - .20f * t}; V2 c{lerp(p.x, e.x, .5f), lerp(p.y, e.y, .5f) + .035f}; a.line({{p.x, p.y, .0012f}, {c.x, c.y, .0032f}, {e.x, e.y, .0007f}}, 8, 0, 80 + i, .35f, .3f); }
  // neck, one S; head; bill; crest
  a.form({{.13f, -.015f, .100f}, {.255f, -.030f, .074f}, {.345f, .055f, .050f}, {.330f, .165f, .041f}, {.235f, .250f, .037f}, {.190f, .350f, .036f}, {.240f, .440f, .039f}, {.320f, .470f, .046f}, {.385f, .462f, .034f}}, 8, .013f, 2.2f, -1, 62, 1.5f, .085f);
  for (int i = 0; i < 6; i++) { V2 p{.205f + .022f * i, -.045f + .006f * i}, d = V2{-.10f, -.085f} * (1 - .07f * i); a.line({{p.x, p.y, .0010f}, {p.x + d.x * .4f, p.y + d.y * .6f, .0032f}, {p.x + d.x, p.y + d.y, .0006f}}, 6, 0, 90 + i, .3f, .3f); }
  for (int i = 0; i < 2; i++) a.outlined({{.315f, .497f, .0055f}, {.225f, .530f - .012f * i, .0066f}, {.105f + .02f * i, .505f - .045f * i, .0050f}, {.010f + .05f * i, .430f - .055f * i, .0012f}}, 8, .0065f, 100 + i, .1f, 2.4f);
  a.outlined({{.368f, .470f, .0250f}, {.440f, .455f, .0175f}, {.535f, .428f, .0100f}, {.640f, .394f, .0022f}}, 8, .008f, 110, 0, 2.8f);
  a.line({{.385f, .459f, .0016f}, {.46f, .444f, .0026f}, {.585f, .410f, .0008f}}, 6, 0, 111, .1f, .4f);
  a.line({{.343f, .480f, .0098f}, {.349f, .480f, .0098f}}, 3, 0, 112, 0, .5f);
  // the sprig: carried crosswise in the bill, leaves opening into the gap of the ring
  a.base = 1.2f; a.outlined({{.462f, .318f, .0046f}, {.512f, .420f, .0072f}, {.532f, .530f, .0066f}, {.480f, .650f, .0052f}, {.375f, .745f, .0024f}}, 8, .008f, 120, .05f, 2.9f);
  a.leaf({.531f, .515f}, {.690f, .490f}, .038f, .12f, 130); a.leaf({.525f, .565f}, {.625f, .592f}, .029f, -.16f, 131); a.leaf({.514f, .590f}, {.345f, .600f}, .038f, .14f, 132); a.leaf({.478f, .650f}, {.530f, .690f}, .025f, -.12f, 133); a.leaf({.440f, .692f}, {.262f, .690f}, .036f, .12f, 134); a.leaf({.378f, .742f}, {.225f, .802f}, .030f, -.12f, 135); a.leaf({.484f, .362f}, {.625f, .300f}, .032f, -.14f, 136); a.leaf({.374f, .744f}, {.395f, .795f}, .017f, .1f, 137);
}
void drawCrow(Map& m) {
  Author a{m}; a.dark = true; a.ord = .02f;
  a.wing({{-250, .10f}, {-262, .30f}, {-268, .44f}, {-292, .515f}, {-318, .55f}, {-342, .575f}}, -1, 13, 26, 46, .872f, .064f, 1011);
  a.wing({{-110, .08f}, {-92, .30f}, {-98, .46f}, {-122, .525f}, {-152, .55f}, {-186, .575f}, {-204, .59f}}, -1, 16, 26, 50, .872f, .064f, 1051);
  // tail
  for (int i = 0; i < 6; i++) { float t = i / 5.f - .5f; V2 r{.22f, .015f}, d = rot(V2{.335f, -.045f}, t * .62f); a.feather(r, r + d * .3f, r + d * .7f, r + d, .040f, .8f + .1f * i, 1700 + i, t < 0 ? 1.f : -1.f, .6f); }
  // roots: a crown under her feet, then arms feeling their way out to the rim
  struct Rt { float a, w, wob; }; const Rt R[8] = {{-101, .021f, .05f}, {-88, .026f, -.06f}, {-77, .019f, .05f}, {-65, .030f, -.05f}, {-54, .018f, .06f}, {-43, .027f, -.055f}, {-31, .020f, .05f}, {-20, .015f, -.05f}};
  const int ord[8] = {0, 7, 2, 5, 4, 1, 6, 3}; a.base = 1.3f;
  for (int q = 0; q < 8; q++) { int id = ord[q]; const Rt& r = R[id]; V2 o{.165f + .006f * (id - 3.5f), -.275f}, e = pol(r.a, .896f), d = e - o, n = perp(norm(d)); float L = len(d); float ph0 = id * 1.9f, fr = 1.15f + .35f * hashf(id, 3);
    auto P = [&](float t) { V2 dn{(id - 3.5f) * .006f, -.10f * 4 * t * (1 - t) * (1 - t)}; float w = std::sin(2 * PI * fr * t + ph0) + .35f * std::sin(2 * PI * fr * 2.3f * t + ph0 * 2); return o + d * t + n * (std::fabs(r.wob) * .62f * w * smooth(0, .35f, t) * (1 - .55f * smooth(.75f, 1, t))) + dn; }; auto T = [&](float t) { return norm(P(t + .01f) - P(t - .01f)); };
    Ks k; for (int z = 0; z <= 10; z++) { float t = z / 10.f; V2 p = P(t); k.push_back({p.x, p.y, r.w * (1.15f * std::pow(1 - t, 1.15f) + .15f) * (1 + .12f * std::sin(z * 2.3f + id))}); } a.outlined(k, 5, .0080f, 1200 + q, .10f, 1.4f + .1f * q);
    for (int z = 0; z < 4; z++) { float t = .34f + .15f * z + .05f * hashf(q, z, 8); V2 b = P(t), tg = T(t); float sg = (z + id) & 1 ? 1.f : -1.f; float ln = (.150f - .024f * z) * (.75f + .5f * hashf(q, z, 5)); V2 dr = rot(tg, sg * (.70f + .25f * hashf(q, z))); V2 m1 = b + dr * (ln * .45f), m2 = b + dr * (ln * .8f) + tg * (ln * .22f), m3 = b + dr * ln + tg * (ln * .55f); if (len(m3) > .885f) continue; float w0 = r.w * (1.05f - t) * .62f; a.outlined({{b.x, b.y, w0}, {m1.x, m1.y, w0 * .7f}, {m2.x, m2.y, w0 * .42f}, {m3.x, m3.y, .0010f}}, 6, .0060f, 1300 + q * 5 + z, .1f, 1.4f, .10f); }
    for (int z = 0; z < 2; z++) { Ks h; for (int y = 0; y <= 5; y++) { float t = .06f + .09f * z + .075f * y; V2 p = P(t), nn = perp(T(t)); float of = (z ? .34f : -.30f) * r.w * (1 - t); h.push_back({p.x + nn.x * of, p.y + nn.y * of, y == 0 || y == 5 ? .0006f : .0021f}); } a.line(h, 4, 0, 1400 + q * 3 + z, .4f, .3f); } }
  // shanks and feet that grip the crown
  a.form({{.03f, -.05f, .070f}, {.085f, -.135f, .038f}, {.115f, -.185f, .017f}}, 6, .009f, 1.7f, -1, 71, .8f); a.form({{.13f, -.04f, .072f}, {.175f, -.125f, .038f}, {.195f, -.180f, .017f}}, 6, .009f, 1.7f, -1, 72, .8f);
  for (int f = 0; f < 2; f++) { V2 k = f ? V2{.194f, -.176f} : V2{.114f, -.180f}, o = f ? V2{.205f, -.262f} : V2{.120f, -.262f}; a.outlined({{k.x, k.y, .0135f}, {(k.x + o.x) / 2, (k.y + o.y) / 2, .0110f}, {o.x, o.y, .0135f}}, 5, .008f, 1500 + f, 0, 2.3f); for (int i = 0; i < 4; i++) { float s = i == 3 ? .062f : -.072f - .012f * i; float dy = i == 3 ? -.030f : -.010f - .026f * i; a.outlined({{o.x, o.y, .0120f}, {o.x + s * .55f, o.y + .014f + dy * .3f, .0105f}, {o.x + s, o.y + dy, .0070f}, {o.x + s * 1.12f, o.y + dy - .028f, .0014f}}, 6, .007f, 1510 + f * 5 + i, 0, 2.4f); } }
  // body, breast, head
  a.form({{.30f, -.005f, .040f}, {.17f, .020f, .102f}, {.01f, .055f, .142f}, {-.12f, .115f, .140f}, {-.20f, .175f, .110f}}, 8, .013f, 1.8f, 1, 1061, 1.7f);
  for (int i = 0; i < 15; i++) { float t = i / 14.f, r = (i * 7 % 5) / 4.f - .5f; V2 p{lerp(-.12f, .20f, t), lerp(.115f, .02f, t) + r * .17f}; V2 d = V2{.080f, -.018f - .03f * r}; a.line({{p.x, p.y, .0008f}, {p.x + d.x * .5f, p.y + d.y * .2f, .0030f}, {p.x + d.x, p.y + d.y, .0006f}}, 5, 0, 1100 + i, .5f, .3f); }
  a.form({{-.08f, .095f, .130f}, {-.17f, .175f, .122f}, {-.235f, .270f, .100f}, {-.270f, .342f, .086f}, {-.305f, .368f, .068f}, {-.345f, .368f, .042f}}, 8, .013f, 2.2f, 1, 1062, 1.5f, .22f);
  for (int i = 0; i < 10; i++) { float t = i / 9.f, r = (i & 1) * .030f; V2 p{lerp(-.318f, -.150f, t) + r, lerp(.285f, .085f, t) + r}, d = rot(V2{.026f, -.088f}, -.30f + .42f * t); a.line({{p.x, p.y, .0006f}, {p.x + d.x * .4f, p.y + d.y * .5f, .0030f}, {p.x + d.x, p.y + d.y, .0005f}}, 6, 0, 1120 + i, .3f, .5f); }
  a.outlined({{-.325f, .345f, .026f}, {-.390f, .330f, .0165f}, {-.460f, .309f, .0100f}, {-.528f, .284f, .0015f}}, 7, .0065f, 1130, 0, 2.7f, .30f);
  a.outlined({{-.320f, .372f, .040f}, {-.385f, .362f, .0275f}, {-.455f, .345f, .0210f}, {-.520f, .312f, .0115f}, {-.556f, .272f, .0018f}}, 8, .0065f, 1131, 0, 2.9f, .26f);
  for (int i = 0; i < 5; i++) a.line({{-.330f + .003f * i, .396f - .010f * i, .0006f}, {-.375f, .388f - .010f * i, .0021f}, {-.418f - .006f * i, .368f - .008f * i, .0005f}}, 5, 0, 1140 + i, .2f, .3f);
  for (int i = 0; i < 6; i++) { V2 p{-.265f + .022f * i, .425f - .026f * i}, d{.050f, -.040f - .004f * i}; a.line({{p.x, p.y - .02f, .0005f}, {p.x + d.x * .5f, p.y + d.y * .4f - .02f, .0024f}, {p.x + d.x, p.y + d.y - .02f, .0005f}}, 5, 0, 1160 + i, .4f, .3f); }
  a.line({{-.3085f, .3885f, .0150f}, {-.3045f, .3885f, .0150f}}, 3, 0, 1150, 0, .3f); a.line({{-.3085f, .3885f, .0096f}, {-.3045f, .3885f, .0096f}}, 3, 1, 1151, 0, .5f);
}
struct FaceTex { int n; std::vector<std::vector<float>> g; std::vector<std::vector<float>> o; };   // mips of (gold, shade, nx, ny); order
FaceTex TF[2];
void buildFace(int i) {
  Map m; (i ? drawCrow : drawHeron)(m); FaceTex& F = TF[i]; F.n = FN; std::vector<float> g(size_t(FN) * FN * 4), o(size_t(FN) * FN);
  std::vector<float> h(size_t(FN) * FN), h2(h.size()); for (size_t k = 0; k < h.size(); k++) h[k] = m.t[k].h; const int R = 2;
  for (int it = 0; it < 2; it++) {
#pragma omp parallel for
    for (int y = 0; y < FN; y++) for (int x = 0; x < FN; x++) { float s = 0; for (int d = -R; d <= R; d++) s += h[size_t(y) * FN + std::clamp(x + d, 0, FN - 1)]; h2[size_t(y) * FN + x] = s / (2 * R + 1); }
#pragma omp parallel for
    for (int y = 0; y < FN; y++) for (int x = 0; x < FN; x++) { float s = 0; for (int d = -R; d <= R; d++) s += h2[size_t(std::clamp(y + d, 0, FN - 1)) * FN + x]; h[size_t(y) * FN + x] = s / (2 * R + 1); } }
#pragma omp parallel for
  for (int y = 0; y < FN; y++) for (int x = 0; x < FN; x++) { size_t k = size_t(y) * FN + x; int xa = std::max(0, x - 1), xb = std::min(FN - 1, x + 1), ya = std::max(0, y - 1), yb = std::min(FN - 1, y + 1); const float K = .010f * FN / 4; const Tx& t = m.t[k]; float f = i ? 1 - t.f : t.f; g[k * 4] = f; g[k * 4 + 1] = t.s; g[k * 4 + 2] = -(h[size_t(y) * FN + xb] - h[size_t(y) * FN + xa]) * K; g[k * 4 + 3] = -(h[size_t(yb) * FN + x] - h[size_t(ya) * FN + x]) * K; o[k] = t.o; }
  auto mip = [](std::vector<std::vector<float>>& L, std::vector<float> b, int ch) { int n = FN; L.push_back(std::move(b)); while (n > 6) { int q = n / 2; std::vector<float> r(size_t(q) * q * ch); auto& a = L.back(); for (int y = 0; y < q; y++) for (int x = 0; x < q; x++) for (int c = 0; c < ch; c++) r[(size_t(y) * q + x) * ch + c] = .25f * (a[(size_t(2 * y) * n + 2 * x) * ch + c] + a[(size_t(2 * y) * n + 2 * x + 1) * ch + c] + a[(size_t(2 * y + 1) * n + 2 * x) * ch + c] + a[(size_t(2 * y + 1) * n + 2 * x + 1) * ch + c]); L.push_back(std::move(r)); n = q; } };
  mip(F.g, std::move(g), 4); mip(F.o, std::move(o), 1);
}
void buildFaces() { static bool done = false; if (done) return; done = true; buildFace(0); buildFace(1); }
void texAt(const std::vector<std::vector<float>>& L, int ch, float x, float y, float lod, float* out) {
  auto one = [&](int l, float* r) { int n = FN >> l; const auto& a = L[l]; float u = clampf((x + 1) * .5f * n - .5f, 0, n - 1.001f), v = clampf((y + 1) * .5f * n - .5f, 0, n - 1.001f); int i = int(u), j = int(v); u -= i; v -= j; const float *p = &a[(size_t(j) * n + i) * ch], *q = p + size_t(n) * ch; for (int c = 0; c < ch; c++) { float s = p[c] + (p[c + ch] - p[c]) * u, t = q[c] + (q[c + ch] - q[c]) * u; r[c] = s + (t - s) * v; } };
  lod = clampf(lod, 0, 7.f); int l = int(lod); float f = lod - l; one(l, out); if (f > .02f) { float r[4]; one(l + 1, r); for (int c = 0; c < ch; c++) out[c] += (r[c] - out[c]) * f; }
}

// ---- the solid ------------------------------------------------------------------------------------------------------
constexpr float CH = .014f; inline float brow(float z) { float a = clampf((std::fabs(z) - .70f) / .30f); return CH * a * a; }   // shoulders of the rim are worn round
inline float nick(float ph) { float n = std::remainder(ph - 2.46f, 2 * PI) / .036f; return std::fabs(n) < 2.4f ? .019f * std::exp(-n * n) * (1 + .5f * n) : 0.f; }
inline float outline(float ph) {                                   // hand struck: never quite round, one nick
  float r = 1 - .0035f + .0048f * std::sin(2 * ph + .7f) + .0032f * std::sin(3 * ph - 1.1f) + .0020f * std::sin(7 * ph + 2.f) + .0012f * std::sin(17 * ph); return r - nick(ph); }
float OUT[4097]; void buildOutline() { for (int i = 0; i <= 4096; i++) OUT[i] = outline(-PI + i * 2 * PI / 4096); }
inline float outT(float x, float y) { float a = (std::atan2(y, x) + PI) * (4096 / (2 * PI)); int i = std::clamp(int(a), 0, 4095); return OUT[i] + (OUT[i + 1] - OUT[i]) * (a - i); }
constexpr int NR = 132; float REED[NR + 1], RD[NR];                 // reeds: angles, depth
void buildReeds() { static bool d = false; if (d) return; d = true; buildOutline(); Rng r(9117); std::vector<float> w(NR); float s = 0; for (auto& a : w) { a = r.r(.62f, 1.38f); if (r.chance(.10f)) a *= 1.5f; s += a; } float x = -PI; for (int i = 0; i < NR; i++) { REED[i] = x; x += w[i] / s * 2 * PI; RD[i] = r.r(.55f, 1.f); if (r.chance(.07f)) RD[i] *= .35f; } REED[NR] = PI + 1e-4f; }
const Pig G_DK = hex(0x7A5620), G_MD = hex(0xBE9044), G_HI = hex(0xF8DB89), LAC = hex(0x12110F);
inline Pig goldRamp(float t) { t = std::max(0.f, t); Pig d2 = G_DK * .50f; if (t < .28f) return mix(d2, G_DK, smooth(0, 1, t / .28f)); if (t < .60f) return mix(G_DK, G_MD, (t - .28f) / .32f); if (t < 1.f) { float u = (t - .60f) / .40f; return mix(G_MD, G_HI, u * u * (1.6f - .6f * u)); } return mix(G_HI, hex(0xFFF3CC), clampf((t - 1) * 1.2f)); }
inline float seamDist(V2 p) {                                       // distance to the S that divides the disc (two half circles), heron coordinates
  auto arc = [](V2 q, float side) { q.x -= 0; float r = .45f; V2 c{0, side * .45f}; V2 d = q - c; bool in = side > 0 ? d.x < 0 : d.x > 0; float a = std::fabs(len(d) - r); if (in) return a; return std::min(len(q - V2{0, 0}), len(q - V2{0, side * .9f})); };
  return std::min(arc(p, 1), arc(p, -1)); }

// Leaf that has let go: whole angular flakes are gone, hairline cracks run on from the holes. p in coin radii.
// returns leaf 0..1; lip: the lifted edge of the leaf round a hole
struct Hole { float x, y, r, a; };                                       // where the leaf has gone, chosen by hand: side 0 heron, 1 crow, 2 rim (angle, z)
const Hole HOLES[3][5] = {{{-.72f, .65f, .11f, .75f}, {.87f, -.41f, .10f, .72f}, {-.16f, -.955f, .08f, .75f}, {0, 0, 0, 0}, {0, 0, 0, 0}}, {{.70f, .66f, .11f, .75f}, {-.89f, -.34f, .09f, .75f}, {.20f, .955f, .07f, .7f}, {0, 0, 0, 0}, {0, 0, 0, 0}},
                          {{-1.06f, .015f, .115f, .95f}, {-2.50f, -.06f, .075f, .9f}, {1.00f, .03f, .105f, .70f}, {2.46f, .05f, .075f, .9f}, {0, 0, 0, 0}}};
// nearest two cells: distance to the wall between them and both names
float cells(float x, float y, uint32_t sd, uint32_t& a, uint32_t& b, V2& p1, V2& p2) { int ix = int(std::floor(x)), iy = int(std::floor(y)); float d1 = 9, d2 = 9; a = b = 0; for (int j = -2; j <= 2; j++) for (int i = -2; i <= 2; i++) { uint32_t h = lat(ix + i, iy + j, sd); V2 q{ix + i + .15f + .7f * (h & 1023) / 1023.f, iy + j + .15f + .7f * ((h >> 10) & 1023) / 1023.f}; float d = std::hypot(q.x - x, q.y - y); if (d < d1) { d2 = d1; p2 = p1; b = a; d1 = d; p1 = q; a = h; } else if (d < d2) { d2 = d; p2 = q; b = h; } } V2 m = (p1 + p2) * .5f, n = norm(p2 - p1); return dot(m - V2{x, y}, n); }
float brokenLeaf(V2 p, float px, int side, uint32_t sd, float& lip) {
  lip = 0; float near = 0; for (auto& h : HOLES[side]) if (h.r > 0) { float dx = p.x - h.x, dy = p.y - h.y, e = (dx * dx + dy * dy) / (h.r * h.r); if (e < 14) near = std::max(near, h.a * std::exp(-e * .30f)); }
  auto zone = [&](V2 q) { float z = 0; for (auto& h : HOLES[side]) if (h.r > 0) { float dx = q.x - h.x, dy = q.y - h.y; z = std::max(z, h.a * std::exp(-(dx * dx + dy * dy) / (h.r * h.r))); } return z; }; near = smooth(.10f, .45f, near); if (near <= 0) return 1;
  float lf = std::max(0.f, std::log2(px * 700)); float wx = (T_CL.at(p.x * 130 + 11, p.y * 130 + 700, 0) - .5f) * .34f + (T_CL.at(p.x * 700, p.y * 700 + 90, lf) - .5f) * .15f, wy = (T_CL.at(p.x * 130 + 300, p.y * 130, 0) - .5f) * .34f + (T_CL.at(p.x * 700 + 400, p.y * 700, lf) - .5f) * .15f;
  const float K = side == 2 ? 13.f : 19.f; uint32_t a, b; V2 pa, pb; float e = cells(p.x * K + wx + 40, p.y * K + wy + 40, 300 + sd, a, b, pa, pb) / K; auto gone = [&](uint32_t h, V2 c) { return ((h >> 21) & 1023) / 1023.f < zone((c - V2{40, 40}) * (1 / K)) * .95f; }; bool ga = gone(a, pa), gb = gone(b, pb); float sp = px * .8f + .0010f;
  if (ga) { if (gb) return 0; float in = smooth(-sp * .5f, sp * .5f + .0006f, e); return 1 - in; }
  if (gb) { lip = (1 - smooth(.0022f, .0060f + sp, e)); return 1; }                                        // the torn edge stands up a little and takes the light
  float cw = .0011f * near; return 1 - .92f * (1 - smooth(cw, cw + sp, e)) * clampf(cw / (px * .7f) + .2f) * near; }

struct CoinJob : Job {
  CoinPose P; float S, R, Dc, ct, st, cr, sr, cx, cy; int x0, x1; V3 key, eye; 
  struct Smp { float a = 0; float T[3] = {0, 0, 0}, C[3] = {0, 0, 0}; };
  V3 world(V3 q) const { return V3{q.x, 0, 0} + V3{0, ct, st} * q.y + V3{0, st, -ct} * q.z; }   // coin (a, b, c) -> world, coin radii
  // light on gold. N unit, W position, both world
  float tone(V3 N, V3 W, float gl, float an = 0) const { V3 L = norm(key - W), V = norm(eye - W), H = norm(L + V); if (an > 0) { V3 ax = world({0, 0, 1}); H = norm(H - ax * (dot(H, ax) * an)); } float d = std::max(0.f, dot(N, L)), h = std::max(0.f, dot(N, H)); float h4 = h * h * h * h, sp = std::pow(h, 26.f); float b = std::max(0.f, dot(N, norm(V3{.35f, -.90f, -.30f})));
float sky = .5f + .5f * N.y; float grz = 1 - std::fabs(dot(N, V)); return .075f + .10f * sky + .43f * d + .20f * h4 + .42f * sp + .30f * b + .10f * grz * grz * d + gl * (.16f + .60f * h4); }
  Smp hit(float X, float Y, float px) const {   // X, Y in coin radii on the plane through the centre, y up
    Smp o; V3 d{X, Y, Dc}; V3 O{0, 0, -Dc}; auto cc = [&](V3 v) { return V3{v.x, v.y * ct + v.z * st, v.y * st - v.z * ct}; }; V3 oc = cc(O), dc = cc(d);
    float gl = 0; if (P.glint > -5) { float z = (X + .35f * Y - P.glint) / .16f; gl = std::exp(-z * z); }
    int face = -1; float t = 1e9f; V3 q;
    if (std::fabs(oc.z) > HT && std::fabs(dc.z) > 1e-7f) { float s = oc.z > 0 ? 1.f : -1.f; float tf = (s * HT - oc.z) / dc.z; V3 h = oc + dc * tf; float r = std::hypot(h.x, h.y); if (r < 1.03f && r <= outT(h.x, h.y) - CH) { face = s > 0 ? 0 : 1; t = tf; q = h; } }
    if (face < 0) { float A = dc.x * dc.x + dc.y * dc.y, B = oc.x * dc.x + oc.y * dc.y; if (A < 1e-12f) return o; float C = oc.x * oc.x + oc.y * oc.y - 1.02f * 1.02f, D = B * B - A * C; if (D <= 0) return o; float ta = (-B - std::sqrt(D)) / A, tb = -B / A, tc = tb, td = tb;   // from the bounding cylinder to the point nearest the axis, inside the slab
      if (std::fabs(dc.z) > 1e-7f) { float z0 = (-HT - oc.z) / dc.z, z1 = (HT - oc.z) / dc.z; if (z0 > z1) std::swap(z0, z1); ta = std::max(ta, z0); tc = clampf((-.70f * HT - oc.z) / dc.z, ta, z1); td = clampf((.70f * HT - oc.z) / dc.z, ta, z1); tb = clampf(tb, ta, z1); } else if (std::fabs(oc.z) > HT) return o;
      auto fn = [&](float tt) { V3 p = oc + dc * tt; return std::hypot(p.x, p.y) - outT(p.x, p.y) + brow(p.z / HT); }; float fa = fn(ta), fb = fn(tb); { float fc = fn(tc), fd = fn(td); if (fc < fb) { fb = fc; tb = tc; } if (fd < fb) { fb = fd; tb = td; } } if (fb > 0) return o; if (fa > 0) for (int it = 0; it < 9; it++) { float m = it < 7 ? .5f * (ta + tb) : ta + (tb - ta) * fa / (fa - fb); float fm = fn(m); if (fm > 0) { ta = m; fa = fm; } else { tb = m; fb = fm; } } else tb = ta; t = tb; q = oc + dc * t; }
    o.a = 1; const float gA = P.gold, iA = P.ink; float order = 0, G = 1, sh = 0; V3 N; float goldT = 0; float wear = 0, extra = 0; V2 fp{q.x, q.y};
    if (face >= 0) { float s = face == 0 ? 1.f : -1.f; float r = std::hypot(q.x, q.y); bool wall = false; if (r < LIP) { float tf = (s * (HT - REC) - oc.z) / dc.z; V3 h = oc + dc * tf; float r2 = std::hypot(h.x, h.y); if (r2 >= LIP) { wall = true; V2 u{h.x / r2, h.y / r2}; fp = u * LIP; } else { fp = {h.x, h.y}; q = h; } }
      V2 ur = norm(fp); r = len(fp); float pxl = px; 
      if (r >= LIP || wall) { float Ro = outline(std::atan2(fp.y, fp.x)) - CH; float z = wall ? 0 : clampf((r - LIP) / (Ro - LIP)); float sl = wall ? -1.1f : (z < .5f ? -(1 - z / .5f) * .75f : std::pow((z - .5f) / .5f, 2.f) * 1.05f); float ph = std::atan2(fp.y, fp.x); auto rn = [&](float k, float o1) { return T_CL.at(ur.x * k + o1, ur.y * k + o1 * 1.7f, 0); }; float ham = .16f * (rn(90, r * 160) - .5f); V3 n{ur.x * sl + ham, ur.y * sl - ham, s}; N = world(norm(n));
        float iw = .012f + .020f * rn(40, 300 + face * 200); float ringL = 1 - smooth(iw * .5f - pxl, iw * .5f + pxl, std::fabs(r - LIP - .002f)); if (wall) ringL = 1; float br = T_BR.at(std::fabs(ph) * 170, r * 700 + face * 333, 1); G = 1 - .92f * ringL * smooth(.05f, .30f, br + .35f); float in2 = std::fabs(z - .80f) * (Ro - LIP); float lw2 = .0035f * rn(60, 222); G = std::min(G, 1 - .7f * (1 - smooth(lw2, lw2 + pxl * 1.4f, in2)) * smooth(.45f, .6f, rn(50, 444))); sh = .15f; order = fract(ph / (2 * PI) + .40f) * .42f; wear = .55f; }
      else { V2 f2 = face == 0 ? fp : V2{fp.x, -fp.y}; float g[4], od; float lod = std::log2(std::max(1.f, px * FN * .5f)); texAt(TF[face].g, 4, f2.x, f2.y, lod, g); if (iA < 1) texAt(TF[face].o, 1, f2.x, f2.y, 0, &od); else od = 0; order = .30f + .62f * clampf(od / .92f); G = g[0]; sh = g[1]; float ny = face == 0 ? g[3] : -g[3]; float w1 = T_CL.at(fp.x * 70 + 40, fp.y * 70 + 80 + face * 200, 0) - .5f, w2 = T_CL.at(fp.x * 70 + 440, fp.y * 70 + 280, 0) - .5f; V3 n{g[2] + .22f * w1 - (r > .82f ? ur.x * .35f * smooth(.82f, LIP, r) : 0), ny + .22f * w2 - (r > .82f ? ur.y * .35f * smooth(.82f, LIP, r) : 0), s}; N = world(norm(n)); wear = 1;
        V2 ld{-.045f, .055f}; if (std::fabs(ct) > .2f) { float ly = ld.y / std::max(.3f, std::fabs(ct)) * (ct * 1.f > 0 ? 1 : -1); float qx = fp.x + ld.x, qy = fp.y + ly * .8f; extra = -.24f * smooth(LIP - .035f, LIP + .02f, std::hypot(qx, qy)); } }
    } else { float ph = std::atan2(q.y, q.x); int i = int(std::upper_bound(REED, REED + NR + 1, ph) - REED) - 1; i = std::clamp(i, 0, NR - 1); float w = REED[i + 1] - REED[i], u = (ph - REED[i]) / w * 2 - 1, z = q.z / HT; float top = .74f - .07f * hashf(i, 3), bot = -.74f + .07f * hashf(i, 4); float inz = smooth(top + .05f, top - .06f, z) * smooth(bot - .05f, bot + .06f, z), az = std::fabs(z), zs = z > 0 ? 1.f : -1.f;
      V3 er = norm(V3{q.x, q.y, 0}), et{-er.y, er.x, 0}; float dep = RD[i]; float tilt = std::sin(u * PI * .5f) * std::fabs(u) * 1.25f * dep * inz + (hashf(i, 11) - .5f) * .22f * inz;                          // every reed a small rounded pillar, none quite true
      float bd = clampf((az - .76f) / .24f); float bz = zs * (az > .76f ? lerp(-.55f, 1.35f, bd) : -.35f * smooth(.60f, .76f, az)); N = world(norm(er + et * tilt + V3{0, 0, bz}));
      // groove: a brush cut, thick where it lands and thin where it lifts
      float zz = (z - bot) / (top - bot); float fl = hashf(i, 7) > .5f ? zz : 1 - zz; float cw = (.09f + .17f * dep) * (.40f + .80f * std::sin(PI * clampf(fl * .8f + .16f))) * .5f * w; float du = std::min(1 + u, 1 - u) * .5f * w + .10f * w * (T_CL.at(q.z * 300 + i * 13, i * 29.f, 0) - .5f); float fore = std::max(.12f, std::fabs(dot(world(er), V3{0, 0, -1}))); float pr = px / fore; float cut = (1 - smooth(cw - pr * .6f, cw + pr * .9f, du)) * inz * clampf(1.4f * cw / (pr + 1e-5f) + .2f); float br = T_BR.at(q.z * 420 + i * 31, ph * 900, 1); G = 1 - cut * (.72f + .28f * smooth(.2f, .5f, br));
      float lw = (.022f + .045f * T_CL.at(ph * 46, z > 0 ? 40.f : 140.f, 0)); G = std::min(G, 1 - .92f * (1 - smooth(lw - px / HT * .5f, lw + px / HT * .8f, std::fabs(az - .765f))) * smooth(.22f, .40f, T_CL.at(ph * 60 + 77, z > 0 ? 240.f : 340.f, 0)));   // one long brush line under each lip, lifting now and then
      sh = .10f; order = .28f + .45f * fract(ph / (2 * PI) + .4f); wear = .62f; fp = {ph * 1.0f, q.z + 3.f}; }
    // ---- leaf: old, broken, pasted in sheets
    float wn = T_CL.at(fp.x * 95 + 13, fp.y * 95 + 71 + face * 300, 0), wf = T_TO.at(fp.x * 330 + 90, fp.y * 330 + face * 170, 1); float leaf = 1, seam = 0, lipL = 0;
    { float sp = px * 1.2f; if (face < 0) leaf = brokenLeaf({fp.x, fp.y - 3}, px, 2, 3, lipL); else { leaf = brokenLeaf(fp, px, face, 11 + face * 4, lipL);
        float mk = smooth(.55f, .76f, T_CL.at(fp.x * 38 + 500, fp.y * 38 + 60 + face * 90, 0)); if (mk > 0) { float wx = (T_CL.at(fp.x * 120, fp.y * 120 + 700, 0) - .5f) * .35f, wy = (T_CL.at(fp.x * 120 + 300, fp.y * 120, 0) - .5f) * .35f; float f2, f1 = worley(fp.x * 5.2f + wx + 20, fp.y * 5.2f + wy + 20, 91 + face, nullptr, &f2); float cw = .0016f * mk; leaf *= 1 - .85f * (1 - smooth(cw * 5.2f, (cw + sp) * 5.2f + .004f, f2 - f1)) * clampf(cw / sp + .25f); } }
      if (face >= 0) { V2 h = rot(fp, .21f + face * .5f); float gx = std::fabs(fract(h.x / .47f + .13f) - .5f) * .47f, gy = std::fabs(fract(h.y / .47f + .37f) - .5f) * .47f; float wb = .012f * wn + .006f; seam = std::max(1 - smooth(wb, wb + .004f + sp, gx), 1 - smooth(wb, wb + .004f + sp, gy)); } }
    // ---- how far the gold has come: out from the S, last over the rim
    float rq = std::max(1e-4f, std::hypot(q.x, q.y)); float sd = seamDist(face == 1 ? V2{fp.x, -fp.y} : face == 0 ? fp : V2{q.x / rq, q.y / rq});   // rim, lip and faces turn to gold together
    if (face < 0 || rq >= LIP) sd *= .80f;
    float fr = gA * 1.16f - .04f; goldT = 1; 
    if (gA < 1) { V2 h = rot(fp, .21f); uint32_t id; float f1 = worley(h.x * 17, h.y * 17, 41, &id); float jit = ((id & 255) / 255.f - .5f) * .11f + (wn - .5f) * .16f; float z = fr - sd / .66f * .74f + jit - f1 * .03f; goldT = gA <= 0 ? 0.f : smooth(0, .012f + px * 3, z); if (gA > 0 && z < 0 && z > -.20f) { float q2 = T_TO.at(fp.x * 520, fp.y * 520, 0); goldT = std::max(goldT, smooth(.93f + (-z) * .33f, .96f + (-z) * .33f, q2)); } }
    // ---- ink drawing under it
    float pv = 1; if (iA < 1) pv = smooth(order - .02f, order + .05f, iA * 1.05f - .02f + .05f * (wn - .5f)); if (iA <= 0) pv = 0;
    float inkD = (1 - G) * (1.15f + .7f * (wn - .5f) + .35f * (wf - .5f)) + G * sh * .30f; static const float K[3] = {2.42f, 2.36f, 2.26f}; o.a = std::max(pv, goldT);
    float gg = clampf(G * leaf); float mott = (wn - .5f) * .15f + (wf - .5f) * .06f; float t0 = tone(N, world(q), gl, face < 0 ? .92f * (1 - smooth(.70f, .80f, std::fabs(q.z) / HT)) : 0.f); if (face < 0) t0 = (t0 - .52f) * 1.22f + .49f + .15f * (T_BR.at(fp.y * 420, fp.x * 1100, 1) - .5f) * smooth(.45f, .9f, t0); float tg = t0 + extra - sh * .15f + mott + seam * .055f; Pig cg = goldRamp(tg);
    // lacquer: almost black, a little sheen, a few specks of gold dust left in it
    float sheen = std::max(0.f, t0 - .45f); float dust = face >= 0 ? smooth(.955f, .985f, T_TO.at(fp.x * 610 + 33, fp.y * 610 + 7, .4f)) * smooth(.45f, .75f, T_CL.at(fp.x * 60 + 90, fp.y * 60 + 10 + face * 77, 0)) : 0; Pig cl = LAC; cl = cl * (1 + 1.6f * sheen); cl = mix(cl, cg, .55f * dust); if (lipL > 0) { tg += .20f * lipL; cg = goldRamp(tg); } if (leaf < 1) cl = mix(cl, G_DK * .62f, (1 - leaf) * G * clampf(.55f * (t0 - .34f))); Pig c = mix(cl, cg, gg);
    for (int j = 0; j < 3; j++) { float T = std::exp(-K[j] * inkD); o.T[j] = T * (1 - goldT); } o.C[0] = c.r * goldT; o.C[1] = c.g * goldT; o.C[2] = c.b * goldT; return o; }
  void band(Canvas& c, int a, int b) override { a = std::max(a, y0); b = std::min(b, y1); const float k = 1 / (R * S); float edge = std::fabs(ct); int nx = 2, ny = 2; if (edge < .55f) ny = 3; if (edge < .30f) ny = 4; if (edge < .16f) ny = 6; float pxs = k / nx; float inR = 0; (void)inR;
    for (int y = a; y < b; y++) { float* o = c.at(x0, y); for (int x = x0; x < x1; x++, o += 6) { float A = 0, T[3] = {0, 0, 0}, C[3] = {0, 0, 0}; int n = 0; for (int j = 0; j < ny; j++) for (int i = 0; i < nx; i++) { float ox = (i + (j + .5f) / ny) / nx, oy = (j + (i + .5f) / nx) / ny; float X = (x + ox - cx) * k, Y = -(y + oy - cy) * k; float X1 = X * cr - Y * sr, Y1 = X * sr + Y * cr; n++; if (X1 * X1 + Y1 * Y1 > 1.07f) continue; Smp s = hit(X1, Y1, pxs); if (s.a <= 0) continue; A += s.a; for (int q = 0; q < 3; q++) { T[q] += s.T[q] * s.a + 0; C[q] += s.C[q]; } }
        if (A <= 0) continue; float in = P.alpha / n; for (int q = 0; q < 3; q++) { o[q] = o[q] * (1 - A * in) + T[q] * in; o[3 + q] = o[3 + q] * (1 - A * in) + C[q] * in; } } } }
};
}  // namespace

void drawCoin(Canvas& c, const CoinPose& p) {
  if (p.alpha <= 0 || p.dia < 1 || (p.ink <= 0 && p.gold <= 0)) return; buildFaces(); buildReeds(); float ccx, ccy; auto j = std::make_unique<CoinJob>(); j->P = p; j->S = c.S; j->R = p.dia * .5f; j->Dc = 2304 / j->R; j->ct = std::cos(p.theta); j->st = std::sin(p.theta); if (std::fabs(j->ct) < 1e-6f) j->ct = 0; j->cr = std::cos(p.roll); j->sr = std::sin(p.roll); j->cx = p.cx * c.S; j->cy = p.cy * c.S; j->eye = {0, 0, -j->Dc};
  // the struck outline and the perspective would make it a hair too wide or off centre: measure across the axis, then it is exactly dia wide about (cx, cy)
  { float a0 = 9, a1 = -9; for (int i = 0; i < 720; i++) { float a = i * 2 * PI / 720, r = outline(a) + nick(a); for (float zr : {-.70f, .70f}) { V3 w = j->world({r * std::cos(a), r * std::sin(a), zr * HT}); float x = w.x * j->Dc / (j->Dc + w.z); a0 = std::min(a0, x); a1 = std::max(a1, x); } } float R2 = j->R * 2 / (a1 - a0), m = .5f * (a0 + a1) * R2; j->R = R2; ccx = p.cx - m * j->cr; ccy = p.cy - m * j->sr; j->cx = ccx * c.S; j->cy = ccy * c.S; }
  { V3 k{-2.3f, 2.5f, -3.0f}; float a = p.light; j->key = {k.x * std::cos(a) - k.z * std::sin(a), k.y, k.x * std::sin(a) + k.z * std::cos(a)}; }
  // silhouette: hull of the two struck outlines, for bounds and for the brushed contour
  struct HP { float x, y, ph; }; std::vector<HP> pt; const int N = 180; const float ZR[12] = {-1, -.97f, -.93f, -.88f, -.80f, -.70f, .70f, .80f, .88f, .93f, .97f, 1}; for (float zr : ZR) for (int i = 0; i < N; i++) { float a = i * 2 * PI / N, r = outline(a) + nick(a) - brow(zr); V3 w = j->world({r * std::cos(a), r * std::sin(a), zr * HT}); float z = j->Dc / (j->Dc + w.z); V2 q{w.x * z, w.y * z}; pt.push_back({q.x * j->cr + q.y * j->sr, -(-q.x * j->sr + q.y * j->cr), a}); }
  float x0 = 9, x1 = -9, y0 = 9, y1 = -9; for (auto& q : pt) { x0 = std::min(x0, q.x); x1 = std::max(x1, q.x); y0 = std::min(y0, q.y); y1 = std::max(y1, q.y); } float Rp = j->R * c.S; j->x0 = std::max(0, int(j->cx + x0 * Rp) - 2); j->x1 = std::min(c.W, int(j->cx + x1 * Rp) + 3); j->y0 = std::max(0, int(j->cy + y0 * Rp) - 2); j->y1 = std::min(c.H, int(j->cy + y1 * Rp) + 3); if (j->x0 >= j->x1 || j->y0 >= j->y1) return; float R = j->R; c.jobs.push_back(std::move(j));
  // contour: one stroke of sumi round the silhouette, pressing and lifting
  std::sort(pt.begin(), pt.end(), [](const HP& a, const HP& b) { return a.x < b.x || (a.x == b.x && a.y < b.y); }); auto cr3 = [](const HP& a, const HP& b, const HP& c) { return (b.x - a.x) * (c.y - b.y) - (b.y - a.y) * (c.x - b.x); }; std::vector<HP> h; for (int pass = 0; pass < 2; pass++) { size_t st = h.size(); for (auto& q : pt) { while (h.size() >= st + 2 && cr3(h[h.size() - 2], h[h.size() - 1], q) <= 0) h.pop_back(); h.push_back(q); } h.pop_back(); std::reverse(pt.begin(), pt.end()); }
  int n = int(h.size()); std::vector<float> s(n + 1, 0.f); for (int i = 0; i < n; i++) s[i + 1] = s[i] + std::hypot(h[(i + 1) % n].x - h[i].x, h[(i + 1) % n].y - h[i].y); float L = s[n]; float u1 = clampf(p.ink / .42f); if (p.gold >= 1) u1 = 1; Ks ks; const float swell = .655f; const int M = 300; const float cr0 = std::cos(p.roll), sr0 = std::sin(p.roll), ct0 = std::cos(p.theta); int k = 0; float per = L / (2 * PI);
  for (int i = 0; i <= M + 3; i++) { float t = i / float(M), z = fract(t) * L; if (i >= M) k = 0; while (k < n - 1 && s[k + 1] < z) k++; float f = (z - s[k]) / std::max(1e-6f, s[k + 1] - s[k]); const HP &ha = h[k], &hb = h[(k + 1) % n]; V2 q{lerp(ha.x, hb.x, f), lerp(ha.y, hb.y, f)}; float dph = std::remainder(hb.ph - ha.ph, 2 * PI), phx = ha.ph + dph * f, nk = std::fabs(dph) < .3f ? nick(phx) : 0; float w = .0022f + .0092f * std::pow(.5f + .5f * std::cos(2 * PI * (t - swell)), 2.4f); w *= .55f + .45f * per; if (i > M) w *= 1 - .3f * (i - M); if (nk > 0) { V2 v{std::cos(phx), std::sin(phx) * ct0}; q = q - V2{v.x * cr0 + v.y * sr0, v.x * sr0 - v.y * cr0} * (nk * 1.1f); } V2 e{hb.x - ha.x, hb.y - ha.y}; V2 o = norm(V2{e.y, -e.x}) * (w * .40f); ks.push_back({ccx + (q.x + o.x) * R, ccy + (q.y + o.y) * R, w * R, 1, p.alpha}); }
  Fude f; f.ink = SUMI; f.dens = 1.15f; f.hairs = 16; f.rough = .05f; f.edgeDry = 0; f.rim = .1f; f.pool = .1f; f.seed = 4242; f.streak = 9; draw2(c, ks, f, u1);
}
void coinDebugFace(int face, std::vector<uint8_t>& rgb, int& n) { buildFaces(); n = FN; rgb.resize(size_t(n) * n * 3); for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) { const float* p = &TF[face].g[0][(size_t(n - 1 - y) * n + x) * 4]; float v = p[0] * (1 - .45f * p[1]) * clampf(.8f + .5f * (-p[2] * .6f + p[3] * .8f), 0, 1.2f); float r = std::hypot((x + .5f) / n * 2 - 1, (y + .5f) / n * 2 - 1); if (r > LIP) v = r < 1 ? .6f : .95f; for (int c = 0; c < 3; c++) rgb[(size_t(y) * n + x) * 3 + c] = uint8_t(clampf(v) * 255); } }
}  // namespace fude
