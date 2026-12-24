// Sisters & coin toolkit: height grids, sculpted heads, lapped cloth, stitched thread. (sisters artist)
#pragma once
#include <omp.h>
#include "geo.h"
#include "passages.h"
namespace sumi::sis {
inline float gridQ() { static float q = [] { const char* e = std::getenv("SIS_Q"); return e ? float(std::atof(e)) : 1.f; }(); return q; }   // SIS_Q=.5 for quick studies
struct Grid {
  BBox bb{0, 0, 1, 1}; float sc = 1; int w = 0, h = 0; std::vector<float> v;
  Grid() {}
  Grid(BBox b, float s, float init = 0) : bb(b), sc(s), w(std::max(2, int(std::ceil((b.x1 - b.x0) * s)))), h(std::max(2, int(std::ceil((b.y1 - b.y0) * s)))), v(size_t(w) * h, init) {}
  V2 world(int x, int y) const { return {bb.x0 + (x + .5f) / sc, bb.y0 + (y + .5f) / sc}; }
  float& at(int x, int y) { return v[size_t(y) * w + x]; }
  float px(int x, int y) const { x = x < 0 ? 0 : x >= w ? w - 1 : x; y = y < 0 ? 0 : y >= h ? h - 1 : y; return v[size_t(y) * w + x]; }
  float operator()(V2 p) const { float x = (p.x - bb.x0) * sc - .5f, y = (p.y - bb.y0) * sc - .5f; float fx = std::floor(x), fy = std::floor(y); int ix = int(fx), iy = int(fy); x -= fx; y -= fy; return lerp(lerp(px(ix, iy), px(ix + 1, iy), x), lerp(px(ix, iy + 1), px(ix + 1, iy + 1), x), y); }
  template <class F> void each(F f) {
#pragma omp parallel for schedule(dynamic, 4)
    for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) at(x, y) = f(world(x, y), x, y); }
  Grid blur(float sigmaWorld) const {   // three box passes ~ gaussian
    Grid o = *this; int r = std::max(1, int(sigmaWorld * sc * 1.0f + .5f)); std::vector<float> t(v.size());
    for (int it = 0; it < 3; it++) {
#pragma omp parallel for
      for (int y = 0; y < h; y++) { double s = 0; for (int i = -r; i <= r; i++) s += o.px(i, y); for (int x = 0; x < w; x++) { t[size_t(y) * w + x] = float(s / (2 * r + 1)); s += o.px(x + r + 1, y) - o.px(x - r, y); } }
#pragma omp parallel for
      for (int x = 0; x < w; x++) { auto g = [&](int y) { y = y < 0 ? 0 : y >= h ? h - 1 : y; return t[size_t(y) * w + x]; }; double s = 0; for (int i = -r; i <= r; i++) s += g(i); for (int y = 0; y < h; y++) { o.at(x, y) = float(s / (2 * r + 1)); s += g(y + r + 1) - g(y - r); } }
    }
    return o; }
};
inline Path poly(const Spine& s) { Path p; for (auto& q : s) p.push_back({q.x, q.y}); return p; }
inline Path curveOf(const std::vector<V2>& k, float step = 0) { Spine s; for (V2 q : k) s.push_back({q.x, q.y, step > 0 ? step : .06f}); return poly(cr(s, step)); }
// distance to an open polyline. side>0: to the right of travel as seen on the page (y down). u: 0..1 along it
struct Hit { float d, side, u; };
struct Curve { Path p; std::vector<float> cum; float L = 0; BBox bb{1e9f, 1e9f, -1e9f, -1e9f};
  Curve() {}
  Curve(const Path& q) : p(q) { cum.push_back(0); for (size_t i = 0; i < p.size(); i++) { if (i) { L += len(p[i] - p[i - 1]); cum.push_back(L); } bb.x0 = std::min(bb.x0, p[i].x); bb.x1 = std::max(bb.x1, p[i].x); bb.y0 = std::min(bb.y0, p[i].y); bb.y1 = std::max(bb.y1, p[i].y); } }
  Hit hit(V2 w) const { float b = 1e18f; Hit h{1e9f, 1, 0}; for (size_t i = 0; i + 1 < p.size(); i++) { V2 d = p[i + 1] - p[i], q = w - p[i]; float l2 = dot(d, d); float t = l2 > 0 ? clampf(dot(q, d) / l2) : 0; V2 e = q - d * t; float m = dot(e, e); if (m < b) { b = m; h.side = cross(d, q) >= 0 ? 1 : -1; h.u = (cum[i] + t * (cum[i + 1] - cum[i])) / L; } } h.d = std::sqrt(b); return h; }
  V2 at(float u) const { float T = clampf(u) * L; for (size_t i = 1; i < p.size(); i++) if (cum[i] >= T || i + 1 == p.size()) { float l = cum[i] - cum[i - 1]; return lerp(p[i - 1], p[i], l > 0 ? clampf((T - cum[i - 1]) / l) : 0); } return p.back(); }
  V2 dir(float u) const { return norm(at(u + .01f) - at(u - .01f)); }
};
inline bool inside(const Path& p, V2 w) { bool c = false; for (size_t i = 0, j = p.size() - 1; i < p.size(); j = i++) if ((p[i].y > w.y) != (p[j].y > w.y) && w.x < (p[j].x - p[i].x) * (w.y - p[i].y) / (p[j].y - p[i].y) + p[i].x) c = !c; return c; }
// signed distance to a closed path, positive inside
inline Grid regionField(const Path& p, BBox bb, float sc) { Path q = p; q.push_back(p[0]); Curve c(q); Grid g(bb, sc); g.each([&](V2 w, int, int) { float d = c.hit(w).d; return inside(p, w) ? d : -d; }); return g; }
inline BBox bounds(const Path& p, float m) { BBox b{1e9f, 1e9f, -1e9f, -1e9f}; for (V2 q : p) { b.x0 = std::min(b.x0, q.x - m); b.x1 = std::max(b.x1, q.x + m); b.y0 = std::min(b.y0, q.y - m); b.y1 = std::max(b.y1, q.y + m); } return b; }
struct Ramp { std::vector<std::pair<float, Pig>> s; Pig operator()(float x) const { if (x <= s[0].first) return s[0].second; for (size_t i = 1; i < s.size(); i++) if (x <= s[i].first) return mix(s[i - 1].second, s[i].second, (x - s[i - 1].first) / (s[i].first - s[i - 1].first)); return s.back().second; } };

// ---------------------------------------------------------------------------------------------- the head
struct M3 { V3 a, b, c; V3 operator()(V3 v) const { return {dot(a, v), dot(b, v), dot(c, v)}; } M3 t() const { return {{a.x, b.x, c.x}, {a.y, b.y, c.y}, {a.z, b.z, c.z}}; } };
inline M3 mul(const M3& p, const M3& q) { M3 t = q.t(); return {{dot(p.a, t.a), dot(p.a, t.b), dot(p.a, t.c)}, {dot(p.b, t.a), dot(p.b, t.b), dot(p.b, t.c)}, {dot(p.c, t.a), dot(p.c, t.b), dot(p.c, t.c)}}; }
struct Head {
  // placement
  V2 c; float scale = 1.2f, yaw = 0, pitch = 0, roll = 0;
  // construction (cranium half width = 1; x viewer's right, y down, z to the lens)
  float cheek = .42f, cheekY = .56f, cheekX = .46f, jaw = .76f, chinY = .99f, chinR = .17f, brow = 1, noseW = .1f, noseY = .54f, noseL = .95f, lipW = .17f, lipY = .83f, pout = 1, eyeY = .25f, eyeX = .42f, lid = .21f, fore = .78f, squash = 0;
  Pig light, base, half, shade, deep, blush, bounce; V3 L{-.45f, -.62f, .64f}; uint32_t seed = 1;
  M3 R, Ri;
  void setup() { float cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch), cr_ = std::cos(roll), sr = std::sin(roll);
    M3 Y{{cy, 0, sy}, {0, 1, 0}, {-sy, 0, cy}}, X{{1, 0, 0}, {0, cp, sp}, {0, -sp, cp}}, Z{{cr_, -sr, 0}, {sr, cr_, 0}, {0, 0, 1}}; R = mul(Z, mul(X, Y)); Ri = R.t(); }
  static float ell(V3 p, V3 c, V3 r) { V3 q = p - c; V3 a{q.x / r.x, q.y / r.y, q.z / r.z}, b{a.x / r.x, a.y / r.y, a.z / r.z}; float k0 = len(a), k1 = len(b); return k0 * (k0 - 1) / std::max(k1, 1e-5f); }
  static float smin(float a, float b, float k) { float h = std::max(k - std::fabs(a - b), 0.f) / k; return std::min(a, b) - h * h * k * .25f; }
  static float smax(float a, float b, float k) { return -smin(-a, -b, k); }
  static float cap(V3 p, V3 a, V3 b, float r0, float r1) { V3 d = b - a, q = p - a; float t = clampf(dot(q, d) / dot(d, d)); return len(q - d * t) - lerp(r0, r1, t); }
  float sdf(V3 p) const {
    float d = ell(p, {0, -.24f, -.18f}, {1.0f, 1.04f, 1.14f});
    d = smin(d, ell(p, {0, -.26f, .24f}, {fore, fore * .98f, fore * .92f}), .30f);
    d = smin(d, ell(p, {0, .44f, .12f}, {jaw, .70f, .72f}), .34f);
    V3 q{std::fabs(p.x), p.y, p.z};
    float cs = p.x > 0 ? 1 + squash : 1;                                              // the cheek that leans on the cloth is fuller
    d = smin(d, ell(q, {cheekX, cheekY, .40f}, {cheek * cs, cheek * .94f, cheek * .95f}), .24f);
    d = smin(d, ell(p, {0, .74f, .58f}, {.28f, .24f, .25f}), .20f);                      // muzzle
    d = smin(d, len(p - V3{0, chinY, .52f}) - chinR, .20f);
    d = smax(d, -ell(q, {eyeX * .96f, eyeY - .05f, 1.04f}, {.21f, .13f, .14f}), .22f);       // shallow orbit
    d = smin(d, ell(q, {eyeX, eyeY + .025f, .655f}, {lid, lid * .74f, lid * .80f}), .07f);          // the closed lid over the eye
    d = smin(d, cap(p, {0, eyeY - .02f, .74f}, {0, noseY - .02f, noseL - .07f}, .055f, .075f), .16f);
    d = smin(d, ell(p, {0, noseY, noseL}, {noseW * 1.06f, noseW * .92f, noseW}), .07f);
    d = smin(d, ell(q, {noseW * .98f, noseY + .035f, noseL - .075f}, {noseW * .62f, noseW * .56f, noseW * .75f}), .05f);
    d = smax(d, -(len(V3{q.x - noseW * .60f, p.y - noseY - .095f, p.z - noseL + .02f}) - noseW * .27f), .03f);
    float lz = .835f; d = smin(d, ell(q, {lipW * .36f, lipY - .040f, lz}, {lipW * .62f, .036f, .062f}), .045f);
    d = smin(d, ell(p, {0, lipY + .046f * pout, lz + .004f}, {lipW * .60f, .044f * pout, .066f}), .045f);
    float my = lipY + .004f - .10f * q.x * q.x / lipW + .010f * std::exp(-q.x * q.x * 1500); d = smax(d, -cap(V3{q.x, p.y - my, p.z}, {0, 0, lz + .075f}, {lipW * .98f, 0, lz - .015f}, .010f, .012f), .022f);   // mouth line
    d = smax(d, -ell(p, {0, lipY - .135f, lz + .085f}, {.024f, .06f, .04f}), .05f);             // philtrum
    d = smax(d, -ell(p, {0, lipY + .125f, lz + .055f}, {.10f, .035f, .07f}), .08f);           // under the lower lip
    return d;
  }
  V3 grad(V3 p, float e = .006f) const { return norm(V3{sdf({p.x + e, p.y, p.z}) - sdf({p.x - e, p.y, p.z}), sdf({p.x, p.y + e, p.z}) - sdf({p.x, p.y - e, p.z}), sdf({p.x, p.y, p.z + e}) - sdf({p.x, p.y, p.z - e})}); }
  V2 toWorld(V3 h) const { V3 v = R(h); return {c.x + v.x * scale, c.y + v.y * scale}; }
  V3 surf(float x, float y) const { float z = 1.6f; for (int i = 0; i < 80; i++) { float d = sdf({x, y, z}); if (d < .0008f) break; z -= d * .8f; if (z < -.6f) break; } return {x, y, z}; }   // front of the face at head coordinates
  V2 on(float x, float y) const { return toWorld(surf(x, y)); }
  bool facing(float x, float y, float lim = .05f) const { V3 p = surf(x, y); return R(grad(p)).z > lim; }
  std::vector<V2> feat(const std::vector<V2>& k) const { std::vector<V2> o; for (V2 q : k) o.push_back(on(q.x, q.y)); return o; }
  bool trace(V2 w, V3& hp, float& miss) const { V3 o{(w.x - c.x) / scale, (w.y - c.y) / scale, 2.f}; V3 od = Ri(o), dd = Ri({0, 0, -1}); float t = 0; miss = 9; for (int i = 0; i < 90; i++) { V3 p = od + dd * t; float d = sdf(p); miss = std::min(miss, d); if (d < .0012f) { hp = p; return true; } t += d * .85f; if (t > 3.6f) break; } return false; }
};

// ---------------------------------------------------------------------------------------------- cloth
// A piece of painted cloth or membrane: a region inflated like a bundle, with lapped folds along authored curves.
struct Lap { std::vector<V2> k; float amp = .10f, wg = .5f, ws = .06f, side = 1, ink = 1, in = .15f, out = .2f; };   // surface climbs over wg on `side`, drops over ws on the other
struct Soft { std::vector<V2> k; float amp = .05f, w = .14f, in = .25f, out = .35f; };   // a gentle ridge (or valley) with no line
struct Dye { Ramp r; Pig line; float body = 1, weave = .5f, mott = 1, ao = 1, relief = 1; Pig bounce; float bounceA = 0; float gold = 0; V3 L{-.42f, -.62f, .66f}; };
struct Cloth {
  Path region, hole; float R = 1.2f, domeA = .9f; std::vector<Lap> laps; std::vector<Soft> softs; Path domePath; V2 pole{0, 0}, away{0, 0}; float streak = 1; Dye dye; uint32_t seed = 1; float weaveAng = 0; float cast = .16f; V2 castOff{.05f, .08f}; float castA = .7f; float contour = 1; float sc = 110; float arr = .3f; float edgeRough = .008f; float hem = 0;   // hem: raised rolled edge width
  std::function<float(V2)> lift;     // extra height
  std::function<float(V2)> fadeOut;  // optional opacity
};
inline void paintCloth(Painter& p, const Cloth& c) {
  float sc = c.sc * gridQ(); BBox bb = bounds(c.region, c.cast * 3 + .08f); auto D = std::make_shared<Grid>(regionField(c.region, bb, sc)); if (!c.hole.empty()) { Grid h = regionField(c.hole, bb, sc); for (size_t i = 0; i < h.v.size(); i++) D->v[i] = std::min(D->v[i], -h.v[i]); }
  auto DM = D; if (!c.domePath.empty()) DM = std::make_shared<Grid>(regionField(c.domePath, bb, sc));
  // cast shadow on whatever lies below
  if (c.castA > 0) { auto K = std::make_shared<Grid>(D->bb, sc); K->each([&](V2 w, int, int) { return clampf((*D)(w - c.castOff) * sc + .5f); }); *K = K->blur(c.cast * .5f); float A = c.castA; p.func(bb, [=](V2 w, float) { Px o; o.a = A * (*K)(w); o.col = hex(0x4A2E22); o.body = 0; o.arr = .3f; if (o.a < .01f) o.a = 0; return o; }); }
  auto H = std::make_shared<Grid>(bb, sc); std::vector<Curve> cv; for (auto& l : c.laps) cv.push_back(Curve(curveOf(l.k, .05f))); std::vector<Curve> sv; for (auto& l : c.softs) sv.push_back(Curve(curveOf(l.k, .07f)));
  H->each([&](V2 w, int x, int y) { float d = D->at(x, y); if (d < -.12f) return 0.f; float dd = clampf(DM->at(x, y), 0, c.R) / c.R; float h = c.domeA * c.R * std::sqrt(std::max(0.f, 1 - (1 - dd) * (1 - dd)));
    if (c.hem > 0) h += c.hem * .55f * std::sqrt(std::max(0.f, 1 - std::pow(clampf(std::fabs(d - c.hem) / c.hem), 2.f)));
    for (size_t i = 0; i < cv.size(); i++) { const Lap& l = c.laps[i]; float m = std::max(l.wg, l.ws) + .02f; const BBox& b = cv[i].bb; if (w.x < b.x0 - m || w.x > b.x1 + m || w.y < b.y0 - m || w.y > b.y1 + m) continue; Hit q = cv[i].hit(w); float e = smooth(0, l.in, q.u) * smooth(1, 1 - l.out, q.u); if (e <= 0) continue; float s = q.side * l.side; float f = s > 0 ? std::pow(clampf(1 - q.d / l.wg), 1.7f) : 1 - smooth(0, l.ws, q.d); h += l.amp * e * f; }
    for (size_t i = 0; i < sv.size(); i++) { const Soft& l = c.softs[i]; float m = l.w * 2.4f; const BBox& b = sv[i].bb; if (w.x < b.x0 - m || w.x > b.x1 + m || w.y < b.y0 - m || w.y > b.y1 + m) continue; Hit q = sv[i].hit(w); float e = smooth(0, l.in, q.u) * smooth(1, 1 - l.out, q.u); float z = q.d / (l.w * (.55f + .75f * q.u)); h += l.amp * e * std::exp(-z * z); }
    h += .010f * fbm(w.x * 5, w.y * 5, 3, c.seed + 3) + .035f * fbm(w.x * 1.3f, w.y * 1.3f, 2, c.seed + 4); if (c.lift) h += c.lift(w); return h; });
  *H = H->blur(.010f); auto B1 = std::make_shared<Grid>(H->blur(.05f)), B2 = std::make_shared<Grid>(H->blur(.20f)); auto T = std::make_shared<Grid>(bb, sc); V3 L = norm(c.dye.L); const Dye dy = c.dye;
  T->each([&](V2 w, int x, int y) { float g = sc * .5f * dy.relief; V3 n = norm(V3{-(H->px(x + 1, y) - H->px(x - 1, y)) * g, -(H->px(x, y + 1) - H->px(x, y - 1)) * g, 1}); float dif = dot(n, L); float ao = clampf((B1->at(x, y) - H->at(x, y)) * 9) * .5f + clampf((B2->at(x, y) - H->at(x, y)) * 3.2f) * .5f; float hi = clampf((H->at(x, y) - B1->at(x, y)) * 10); float t = .80f - .60f * dif + dy.ao * ao * .55f - hi * .16f; float rim = 1 - n.z; t += .30f * rim * rim * (dif < .3f ? 1 : .2f); return t; });
  float wa = c.weaveAng; uint32_t sd = c.seed; auto fo = c.fadeOut; float rgh = c.edgeRough, arr = c.arr; V2 pole = c.pole; float strk = c.streak; V2 cdir = c.away; if (dot(cdir, cdir) < 1e-6f) { for (V2 q : c.region) cdir = cdir + (q - pole) * (1.f / c.region.size()); cdir = norm(cdir); }   // the seam of the polar streaks points away from the piece
 
  p.func(bb, [=](V2 w, float s) { Px o; float d = (*D)(w) + rgh * 2 * fbm(w.x * 7, w.y * 7, 2, sd + 9); float a = clampf(d * s + .5f); if (a <= 0) return o; float t = (*T)(w); float m = fbm(w.x * 1.1f, w.y * 1.1f, 5, sd, .58f), m2 = fbm(w.x * 6.f, w.y * 6.f, 3, sd + 1); t += dy.mott * (.20f * m + .07f * m2); { V2 q = w - pole; float rr = len(q), th = std::atan2(cross(cdir, q), dot(cdir, q)) * std::max(1.f, rr); t += strk * (.085f * gn(th * .8f + 3 * m, rr * 17, sd + 21) + .06f * gn(th * 1.6f, rr * 41, sd + 22)) * (.6f + .8f * n01(w.x * .9f, w.y * .9f, sd + 23)); }
    float t2 = t; for (float e : {.30f, .52f, .74f}) { float q = e + .08f * fbm(w.x * 2.3f, w.y * 2.3f, 3, sd + int(e * 90)); t2 += .05f * (smooth(q - .03f, q + .03f, t) - .5f) + .022f * std::exp(-std::pow((t - q - .02f) / .014f, 2)); }   // layered washes with drying lines
    Pig col = dy.r(clampf(t2)); if (dy.weave > 0) { V2 q = rot(w, wa); q.x += .03f * fbm(w.x * 2, w.y * 2, 2, sd + 5); q.y += .03f * fbm(w.x * 2 + 5, w.y * 2, 2, sd + 6); float k = smooth(38, 80, s); float wv = std::sin(q.x * 2 * PI * 21) * .5f + std::sin(q.y * 2 * PI * 21) * .5f; float sl = gn(q.x * 60, q.y * 7, sd + 7) + gn(q.x * 7, q.y * 60, sd + 8); float g = 1 + dy.weave * k * (.030f * wv + .075f * sl); col = col * g; }
    if (dy.bounceA > 0) col = mix(col, dy.bounce, dy.bounceA * smooth(.55f, .95f, t)); o.col = col; o.a = a * (fo ? fo(w) : 1); o.body = dy.body; o.arr = arr; o.gold = dy.gold * smooth(.45f, .15f, t); return o; });
  // ink: each lap crest is drawn once with a swelling line, sometimes lost
  Rng r(c.seed + 77); for (size_t i = 0; i < cv.size(); i++) { const Lap& l = c.laps[i]; if (l.ink <= 0) continue; Spine s; int n = 26; float ph = r.r(0, 9); for (int j = 0; j <= n; j++) { float u = lerp(l.in * .4f, 1 - l.out * .45f, float(j) / n); V2 q = cv[i].at(u); V2 pn = perp(cv[i].dir(u)) * (-l.side * .010f); float e = smooth(0, l.in, u) * smooth(1, 1 - l.out, u); s.push_back({q.x + pn.x, q.y + pn.y, .0125f * l.ink * (.30f + .9f * e) * (.75f + .7f * gn1(u * 5 + ph, c.seed + 5)), .55f + .5f * e}); } Brush b; b.col = c.dye.line; b.dens = 1.0f; b.dry = .12f; b.nb = 3; b.streak = 10; b.fade = 0; b.edge = .2f; b.rough = .14f; b.roughF = .3f; b.pool = .5f; b.seed = c.seed * 13 + int(i); b.px0 = .28f; b.t0 = b.t1 = c.arr; if (!c.fadeOut) p.stroke(taper(s, .1f, .12f, .15f), b); }
  if (!c.fadeOut) for (size_t i = 0; i < cv.size(); i++) { const Lap& l = c.laps[i]; if (l.ink <= 0) continue; Spine d, g; int n = 18; for (int j = 0; j <= n; j++) { float u = lerp(l.in * .6f, 1 - l.out * .7f, float(j) / n); V2 q = cv[i].at(u), pn = perp(cv[i].dir(u)) * l.side; float e = smooth(0, l.in, u) * smooth(1, 1 - l.out, u); float w = std::min(.16f, l.wg * .22f) * (.35f + .65f * e); d.push_back({q.x - pn.x * w * .7f, q.y - pn.y * w * .7f, w * .75f, .5f + .5f * e}); g.push_back({q.x + pn.x * w * .55f, q.y + pn.y * w * .55f, w * .42f, .4f + .6f * e}); }
    Brush a; a.col = c.dye.r(.92f); a.dens = .34f * l.ink; a.dry = .42f; a.nb = 9; a.streak = 7; a.fade = .25f; a.edge = .3f; a.soft = .5f; a.rough = .2f; a.seed = c.seed * 17 + int(i); a.t0 = a.t1 = c.arr; p.stroke(taper(d, .12f, .2f, .1f), a);
    Brush h; h.col = c.dye.r(.02f); h.body = .85f; h.dens = .55f; h.dry = .72f; h.nb = 8; h.streak = 9; h.fade = .4f; h.edge = 0; h.soft = .4f; h.rough = .2f; h.seed = c.seed * 19 + int(i); h.t0 = h.t1 = c.arr; p.stroke(taper(g, .15f, .25f, .1f), h); }
  auto outline = [&](const Path& q, float k, uint32_t sd2) { if (q.empty()) return; Spine s; float L = 0; for (size_t i = 0; i <= q.size(); i++) { V2 a = q[i % q.size()]; if (i) L += len(a - q[(i - 1) % q.size()]); s.push_back({a.x, a.y, .0115f * k * (.70f + 1.0f * gn1(L * .55f, sd2)), .9f + .5f * gn1(L * .8f, sd2 + 1)}); } Brush b; b.col = c.dye.line; b.dens = 1.05f; b.dry = .10f; b.nb = 3; b.streak = 12; b.fade = 0; b.edge = .2f; b.rough = .12f; b.roughF = .3f; b.pool = .5f; b.seed = sd2; b.px0 = .28f; b.t0 = b.t1 = c.arr; p.stroke(s, b); };
  if (c.contour > 0 && !c.fadeOut) { outline(c.region, c.contour, c.seed + 201); outline(c.hole, c.contour * .8f, c.seed + 202); }
}
}  // namespace sumi::sis
