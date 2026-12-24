#include "paint.h"
#include <fcntl.h>
#include <omp.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#include <zlib.h>
namespace sumi {
// ================================================================================= spines
static V2 crp(V2 a, V2 b, V2 c, V2 d, float t) {  // centripetal-ish uniform CR
  float t2 = t * t, t3 = t2 * t;
  return (a * (-t3 + 2 * t2 - t) + b * (3 * t3 - 5 * t2 + 2) + c * (-3 * t3 + 4 * t2 + t) + d * (t3 - t2)) * .5f;
}
Spine cr(const Spine& k, float step) {
  int n = int(k.size()); if (n < 2) return k; Spine o;
  for (int i = 0; i + 1 < n; i++) {
    const SP &a = k[std::max(0, i - 1)], &b = k[i], &c = k[i + 1], &d = k[std::min(n - 1, i + 2)];
    float L = len(pos(c) - pos(b)); float w = std::max(.0001f, .5f * (b.w + c.w)); float st = step > 0 ? step : std::max(w * .45f, L / 24);
    int m = std::max(2, std::min(400, int(std::ceil(L / st)))); if (step <= 0) m = std::max(m, 5);
    for (int j = 0; j < m; j++) { float t = float(j) / m; V2 p = crp(pos(a), pos(b), pos(c), pos(d), t); float e = t * t * (3 - 2 * t); o.push_back({p.x, p.y, lerp(b.w, c.w, e), lerp(b.p, c.p, e)}); }
  }
  o.push_back(k[n - 1]); return o;
}
Spine wobble(const Spine& s, float amp, float wl, uint32_t seed) {
  Spine o = s; float L = 0; int n = int(s.size());
  for (int i = 0; i < n; i++) { if (i) L += len(pos(s[i]) - pos(s[i - 1])); V2 d = norm(pos(s[std::min(n - 1, i + 1)]) - pos(s[std::max(0, i - 1)])); V2 q = perp(d) * (amp * 1.8f * fbm(L / wl, seed * .77f, 2, seed)); o[i].x += q.x; o[i].y += q.y; }
  return o;
}
float spineLen(const Spine& s) { float L = 0; for (size_t i = 1; i < s.size(); i++) L += len(pos(s[i]) - pos(s[i - 1])); return L; }
static int locate(const Spine& s, float u, float& f) {
  float T = spineLen(s) * clampf(u), L = 0; int n = int(s.size());
  for (int i = 1; i < n; i++) { float l = len(pos(s[i]) - pos(s[i - 1])); if (L + l >= T || i == n - 1) { f = l > 0 ? clampf((T - L) / l) : 0; return i - 1; } L += l; }
  f = 0; return 0;
}
SP spineAt(const Spine& s, float u) { float f; int i = locate(s, u, f); const SP &a = s[i], &b = s[std::min(int(s.size()) - 1, i + 1)]; return {lerp(a.x, b.x, f), lerp(a.y, b.y, f), lerp(a.w, b.w, f), lerp(a.p, b.p, f)}; }
V2 spineDir(const Spine& s, float u) { float f; int i = locate(s, u, f), n = int(s.size()); return norm(pos(s[std::min(n - 1, i + 2)]) - pos(s[std::max(0, i - 1)])); }
Spine taper(Spine s, float in, float out, float tip) {
  float T = spineLen(s), L = 0; for (size_t i = 0; i < s.size(); i++) { if (i) L += len(pos(s[i]) - pos(s[i - 1])); float u = T > 0 ? L / T : 0; float k = 1;
    if (in > 0 && u < in) k *= lerp(tip, 1, std::sqrt(smooth(0, 1, u / in))); if (out > 0 && u > 1 - out) k *= lerp(tip, 1, std::pow(smooth(0, 1, (1 - u) / out), .8f)); s[i].w *= k; } return s;
}
// ================================================================================= paths
Path smoothPath(const Path& c, int sub) { Path o; int n = int(c.size()); for (int i = 0; i < n; i++) for (int j = 0; j < sub; j++) o.push_back(crp(c[(i + n - 1) % n], c[i], c[(i + 1) % n], c[(i + 2) % n], float(j) / sub)); return o; }
Path roughen(const Path& p, float amp, float wl, uint32_t seed) {
  Path o; int n = int(p.size()); float L = 0;
  for (int i = 0; i < n; i++) { V2 a = p[i], b = p[(i + 1) % n]; float l = len(b - a); int m = std::max(1, int(l / (wl * .3f))); V2 q = perp(norm(b - a));
    for (int j = 0; j < m; j++) { V2 r = lerp(a, b, float(j) / m); float k = fbm(r.x / wl, r.y / wl, 3, seed, .6f) * 2 * amp; o.push_back(r + q * k); L += l / m; } }
  return o;
}
Path blob(V2 c, float rx, float ry, float irr, uint32_t seed, int n, float ang) {
  Rng r(seed); Path k; float ph = r.r(0, 6.28f); for (int i = 0; i < n; i++) { float a = 2 * PI * i / n + r.r(-.5f, .5f) * 2 * PI / n * .6f; float q = 1 + irr * (r.r(-1, 1) * .6f + .5f * std::sin(a * 2 + ph)); k.push_back(c + rot({rx * q * std::cos(a), ry * q * std::sin(a)}, ang)); }
  return smoothPath(k, 5);
}
Path quad(V2 a, V2 b, V2 c, V2 d) { return {a, b, c, d}; }
Path ellipse(V2 c, float rx, float ry, int n, float ang) { Path p; for (int i = 0; i < n; i++) { float a = 2 * PI * i / n; p.push_back(c + rot({rx * std::cos(a), ry * std::sin(a)}, ang)); } return p; }

float toothAt(float x, float y) {  // paper tooth, wavelength a few pixels, slightly fibrous
  static std::vector<float> T; static bool ready = false;
#pragma omp critical(tooth_init)
  if (!ready) { T.resize(512 * 512); for (int j = 0; j < 512; j++) for (int i = 0; i < 512; i++) { auto per = [&](float f, uint32_t s) { float u = i / 512.f, v = j / 512.f; auto g = [&](float a, float b) { return gn(a * f, b * f, s); }; float wx = u, wy = v; return lerp(lerp(g(u, v), g(u - 1, v), wx), lerp(g(u, v - 1), g(u - 1, v - 1), wx), wy); };
        T[j * 512 + i] = clampf(.5f + .55f * per(170, 5) + .45f * per(83, 6) + .3f * per(37, 7)); } ready = true; }
  int xi = int(std::floor(x)) & 511, yi = int(std::floor(y)) & 511; return T[yi * 512 + xi];
}
// ================================================================================= raster
struct Scratch { std::vector<uint32_t> stamp; std::vector<float> best, s, v, w; std::vector<int> touched; uint32_t id = 0; int cw = 0, ch = 0;
  void size(int W, int H) { if (W != cw || H != ch) { cw = W; ch = H; size_t n = size_t(W) * H; stamp.assign(n, 0); best.resize(n); s.resize(n); v.resize(n); w.resize(n); id = 0; } } };

struct StrokeMark : Mark {
  Spine sp; Brush b; std::vector<float> cum; float S;
  void raster(Canvas& c, int Y0, int Y1, void* sc_) const override {
    Scratch& k = *(Scratch*)sc_; k.id++; k.touched.clear(); int W = c.w; float sc = c.sc; int n = int(sp.size());
    float wmaxAll = 0; for (auto& q : sp) wmaxAll = std::max(wmaxAll, q.w); wmaxAll = std::max(wmaxAll * sc, b.px0);
    bool flat = b.dry > .3f;
    for (int i = 0; i + 1 < n; i++) {
      float ax = (sp[i].x - c.ox) * sc, ay = (sp[i].y - c.oy) * sc, bx = (sp[i + 1].x - c.ox) * sc, by = (sp[i + 1].y - c.oy) * sc;
      float wa = std::max(sp[i].w * sc, b.px0), wb = std::max(sp[i + 1].w * sc, b.px0); float R = std::max(wa, wb) * (1 + b.rough) + 1.2f;
      int y0 = std::max(Y0, int(std::floor(std::min(ay, by) - R))), y1 = std::min(Y1 - 1, int(std::ceil(std::max(ay, by) + R))); if (y0 > y1) continue;
      int x0 = std::max(0, int(std::floor(std::min(ax, bx) - R))), x1 = std::min(W - 1, int(std::ceil(std::max(ax, bx) + R))); if (x0 > x1) continue;
      float dx = bx - ax, dy = by - ay, L2 = dx * dx + dy * dy, iL2 = L2 > 1e-9f ? 1 / L2 : 0, L = std::sqrt(L2), iL = L > 1e-6f ? 1 / L : 0;
      for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) {
        float px = x + .5f - ax, py = y + .5f - ay; float tr = (px * dx + py * dy) * iL2; float t = clampf(tr); float qx = px - t * dx, qy = py - t * dy; float d = std::sqrt(qx * qx + qy * qy); float w = lerp(wa, wb, t); float over = 0;
        if (flat && ((i == 0 && tr < 0) || (i == n - 2 && tr > 1))) { over = (tr < 0 ? -tr : tr - 1) * L; if (over > w * .9f) continue; d = std::fabs(dx * py - dy * px) * iL; }   // brush footprint, not a round cap
        if (d > w * (1 + b.rough) + 1) continue; float m = d / std::max(w, .3f); int id = (y - Y0) * W + x;
        if (k.stamp[id] != k.id) { k.stamp[id] = k.id; k.touched.push_back(id); } else if (k.best[id] <= m) continue;
        k.best[id] = m; float side = (dx * py - dy * px) * iL; k.v[id] = side >= 0 ? d : -d; k.s[id] = cum[i] + t * (cum[i + 1] - cum[i]) + (over > 0 ? (tr < 0 ? -over : over) / sc : 0); k.w[id] = w;
      }
    }
    float iw = 1.f / std::max(1e-5f, avgw), iStreak = iw / std::max(.2f, b.streak); float so = (b.seed % 977) * 1.37f;
    for (int id : k.touched) {
      int x = id % W, y = id / W + Y0; float s = k.s[id], w = k.w[id], d = k.v[id]; float u = S > 0 ? clampf(s / S) : 0;
      float ew = 1; if (b.rough > 0) ew += b.rough * 1.6f * fbm(s * iw * b.roughF + so, d > 0 ? 3.7f : 9.1f, 2, b.seed + (d > 0 ? 1 : 2), .6f);
      float hw = w * ew; float av = std::fabs(d) / std::max(hw, .3f); float e = hw - std::fabs(d); float cov = w < .5f ? clampf(e + .5f) * std::min(1.f, w * 2) : clampf(e + .5f); if (cov <= 0) continue; av = std::min(av, 1.f);
      if (b.soft > 0) cov *= smooth(0, 1, (1 - av) / b.soft);
      if (s < 0 || s > S) { float ov = (s < 0 ? -s : s - S) * sc / std::max(w, .3f); float q = d / std::max(hw, .3f); float reach = (.05f + .62f * n01(q * b.nb * .7f + so, s < 0 ? 1.3f : 5.7f, b.seed + 41)) * std::sqrt(std::max(0.f, 1 - q * q)); cov *= smooth(reach + .08f, reach - .04f, ov); if (cov <= .002f) continue; }
      int ii = std::min(int(sp.size()) - 1, int(u * (sp.size() - 1))); float load = sp[ii].p * (1 - b.fade * u);
      float tooth = toothAt(float(x), float(y)); float vv = d / std::max(hw, .3f);
      if (b.dry > 0) {
        float bv = vv * b.nb * .5f; float br = .62f * gn(bv + so, s * iStreak, b.seed + 11) + .45f * gn(bv * 2.3f - so, s * iStreak * 1.9f + 7, b.seed + 12) + .25f * gn(bv * 5.1f, s * iStreak * 3.7f, b.seed + 13);
        float lvl = .5f + br * 1.05f + (tooth - .5f) * .35f; float th = b.dry * (.30f + .55f * u + .35f * av * av) + (1 - load) * .45f; cov *= smooth(th - .10f, th + .13f, lvl); if (cov <= .002f) continue;
      }
      float a = b.dens * load * cov; if (b.edge > 0) a *= 1 + b.edge * std::exp(-(1 - av) / b.edgeW);
      if (b.pool > 0) a *= 1 + b.pool * 2.2f * fbm(s * iw * .35f + so, vv * .8f, 2, b.seed + 21); a *= 1 + b.gran * (tooth - .5f) * 2;
      float arr = lerp(b.t0, b.t1, u); if (b.lag != 0) arr += b.lag * (av * av * .8f + .5f * gn(vv * b.nb * .6f, s * iStreak, b.seed + 31));
      deposit(c.at(x, y), b.col, a, b.body, arr, b.gold);
    }
  }
  float avgw = 1;
};
void Painter::stroke(const Spine& s0, const Brush& b) {
  if (s0.size() < 2) return; auto m = std::make_unique<StrokeMark>(); m->sp = s0; m->b = b; float k = xf.scale(); float wm = 0, ws = 0;
  for (auto& q : m->sp) { V2 p = xf({q.x, q.y}); q.x = p.x; q.y = p.y; q.w *= k; wm = std::max(wm, q.w); ws += q.w; }
  m->avgw = std::max(1e-4f, .5f * (wm + ws / m->sp.size())); m->cum.resize(m->sp.size()); float L = 0; m->cum[0] = 0; for (size_t i = 1; i < m->sp.size(); i++) { L += len(pos(m->sp[i]) - pos(m->sp[i - 1])); m->cum[i] = L; } m->S = L;
  BBox bb{1e9f, 1e9f, -1e9f, -1e9f}; for (auto& q : m->sp) { float r = q.w * (1 + b.rough); bb.x0 = std::min(bb.x0, q.x - r); bb.y0 = std::min(bb.y0, q.y - r); bb.x1 = std::max(bb.x1, q.x + r); bb.y1 = std::max(bb.y1, q.y + r); } m->bb = bb; marks.push_back(std::move(m));
}
void Painter::line(const std::vector<V2>& p, float hw, Pig col, float dens, uint32_t seed, float body, bool curved) {
  if (p.size() < 2) return; Spine s; Rng r(seed); int n = int(p.size());
  if (!curved) { for (int i = 0; i + 1 < n; i++) { int m = 4; for (int j = 0; j < m; j++) { V2 q = lerp(p[i], p[i + 1], float(j) / m); s.push_back({q.x, q.y, hw * r.r(.75f, 1.2f), r.r(.85f, 1.1f)}); } } s.push_back({p[n - 1].x, p[n - 1].y, hw * .7f, 1}); s = wobble(s, hw * .35f, hw * 22, seed); }
  else { for (int i = 0; i < n; i++) s.push_back({p[i].x, p[i].y, hw * r.r(.72f, 1.2f), r.r(.85f, 1.1f)}); s = cr(s); }
  s = taper(s, .08f, .14f, .35f); Brush b; b.col = col; b.dens = dens; b.body = body; b.dry = .12f; b.nb = 3; b.streak = 14; b.fade = .12f; b.edge = .1f; b.rough = .12f; b.roughF = .25f; b.pool = .3f; b.gran = .2f; b.seed = seed; b.px0 = .38f; stroke(s, b);
}
struct FillMark : Mark {
  Path p; Fill f;
  void raster(Canvas& c, int Y0, int Y1, void* sc_) const override {
    Scratch& k = *(Scratch*)sc_; float sc = c.sc; int n = int(p.size()); int W = c.w;
    int bx0 = std::max(0, int(std::floor((bb.x0 - c.ox) * sc)) - 1), bx1 = std::min(W - 1, int(std::ceil((bb.x1 - c.ox) * sc)) + 1); int by0 = std::max(Y0, int(std::floor((bb.y0 - c.oy) * sc)) - 1), by1 = std::min(Y1 - 1, int(std::ceil((bb.y1 - c.oy) * sc)) + 1); if (bx0 > bx1 || by0 > by1) return;
    float D = std::max(1.5f, std::max(f.soft, f.edgeW * 3) * sc);  // distance field reach in px
    D = std::min(D, 160.f);
    for (int y = by0; y <= by1; y++) std::fill(k.best.begin() + size_t(y - Y0) * W + bx0, k.best.begin() + size_t(y - Y0) * W + bx1 + 1, D);
    std::vector<V2> q(n); for (int i = 0; i < n; i++) q[i] = {(p[i].x - c.ox) * sc, (p[i].y - c.oy) * sc};
    for (int i = 0; i < n; i++) { V2 a = q[i], b = q[(i + 1) % n]; int y0 = std::max(by0, int(std::floor(std::min(a.y, b.y) - D))), y1 = std::min(by1, int(std::ceil(std::max(a.y, b.y) + D))), x0 = std::max(bx0, int(std::floor(std::min(a.x, b.x) - D))), x1 = std::min(bx1, int(std::ceil(std::max(a.x, b.x) + D)));
      V2 d = b - a; float L2 = dot(d, d), iL2 = L2 > 1e-9f ? 1 / L2 : 0; for (int y = y0; y <= y1; y++) { float* r = &k.best[size_t(y - Y0) * W]; for (int x = x0; x <= x1; x++) { float px = x + .5f - a.x, py = y + .5f - a.y, t = clampf((px * d.x + py * d.y) * iL2), qx = px - t * d.x, qy = py - t * d.y, m = qx * qx + qy * qy; if (m < r[x] * r[x]) r[x] = std::sqrt(m); } } }
    std::vector<std::pair<float, int>> xs; V2 g = f.g1 - f.g0; float gl = dot(g, g); bool grad = gl > 1e-9f; float ca = std::cos(f.streakAng), sa = std::sin(f.streakAng); float so = (f.seed % 991) * 1.31f;
    for (int y = by0; y <= by1; y++) {
      xs.clear(); float yc = y + .5f; for (int i = 0; i < n; i++) { V2 a = q[i], b = q[(i + 1) % n]; if ((a.y <= yc) != (b.y <= yc)) xs.push_back({a.x + (yc - a.y) / (b.y - a.y) * (b.x - a.x), a.y < b.y ? 1 : -1}); }
      std::sort(xs.begin(), xs.end()); size_t xi = 0; int wind = 0; float* r = &k.best[size_t(y - Y0) * W];
      for (int x = bx0; x <= bx1; x++) {
        float xc = x + .5f; while (xi < xs.size() && xs[xi].first <= xc) wind += xs[xi++].second; float sd = wind != 0 ? r[x] : -r[x]; if (sd < -1) continue;
        float cov = f.soft > 0 ? smooth(0, f.soft * sc, sd) : clampf(sd + .5f); if (cov <= .002f) continue; V2 w{x / sc + c.ox, y / sc + c.oy};
        float a = f.dens; float gt = 0; if (grad) { gt = clampf(dot(w - f.g0, g) / gl); a *= lerp(f.d0, f.d1, smooth(0, 1, gt)); } if (a <= .001f) continue;
        float m = 0; if (f.var > 0 || f.mixAmt > 0) m = fbm(w.x * f.varF + so, w.y * f.varF - so, 4, f.seed, .55f); a *= 1 + f.var * 2 * m; float tooth = toothAt(float(x), float(y)); a *= 1 + f.gran * (tooth - .5f) * 2;
        if (f.edge > 0) a *= 1 + f.edge * std::exp(-std::max(0.f, sd) / std::max(.6f, f.edgeW * sc)) * (.6f + 1.2f * n01(w.x * f.varF * 2.3f, w.y * f.varF * 2.3f, f.seed + 5));
        if (f.streakAmt > 0) { float su = (w.x * ca + w.y * sa) * f.streakF * .12f, sv = (-w.x * sa + w.y * ca) * f.streakF; float st = gn(su + so, sv, f.seed + 9) + .5f * gn(su * 2.1f, sv * 2.3f, f.seed + 10); a *= clampf(1 + f.streakAmt * 1.8f * st, 0, 2.2f); }
        Pig col = f.col; if (f.mixAmt > 0) col = mix(f.col, f.col2, clampf(f.mixAmt * smooth(.32f, .68f, .5f + fbm(w.x * f.mixF - so, w.y * f.mixF + so, 3, f.seed + 3) * 1.1f)));
        float arr = f.t0; if (f.tmode == 1) arr = lerp(f.t0, f.t1, gt); else if (f.tmode == 2) arr = lerp(f.t0, f.t1, clampf(.55f * (1 - sd / D) + .45f * (.5f + m)));
        deposit(c.at(x, y), col, a * cov, f.body, arr, f.gold);
      }
    }
  }
};
void Painter::fill(const Path& p, const Fill& f) {
  if (p.size() < 3) return; auto m = std::make_unique<FillMark>(); m->p = p; m->f = f; float k = xf.scale(); for (auto& q : m->p) q = xf(q); m->f.g0 = xf(f.g0); m->f.g1 = xf(f.g1); if (len(f.g1 - f.g0) < 1e-9f) m->f.g1 = m->f.g0; m->f.edgeW *= k; m->f.soft *= k; m->f.varF /= k; m->f.mixF /= k; m->f.streakF /= k; m->f.streakAng += std::atan2(xf.b, xf.a);
  BBox bb{1e9f, 1e9f, -1e9f, -1e9f}; for (auto& q : m->p) { bb.x0 = std::min(bb.x0, q.x); bb.y0 = std::min(bb.y0, q.y); bb.x1 = std::max(bb.x1, q.x); bb.y1 = std::max(bb.y1, q.y); } m->bb = bb; marks.push_back(std::move(m));
}
struct FuncMark : Mark { std::function<Px(V2, float)> f;
  void raster(Canvas& c, int Y0, int Y1, void*) const override {
    int x0 = std::max(0, int((bb.x0 - c.ox) * c.sc)), x1 = std::min(c.w - 1, int((bb.x1 - c.ox) * c.sc)), y0 = std::max(Y0, int((bb.y0 - c.oy) * c.sc)), y1 = std::min(Y1 - 1, int((bb.y1 - c.oy) * c.sc));
    for (int y = y0; y <= y1; y++) for (int x = x0; x <= x1; x++) { Px p = f({(x + .5f) / c.sc + c.ox, (y + .5f) / c.sc + c.oy}, c.sc); if (p.a > 0) deposit(c.at(x, y), p.col, p.a, p.body, p.arr, p.gold); }
  } };
void Painter::func(BBox bb, std::function<Px(V2, float)> f) { auto m = std::make_unique<FuncMark>(); m->bb = bb; m->f = std::move(f); marks.push_back(std::move(m)); }

void Painter::render(Canvas& c, int threads) const {
  if (c.w <= 0 || c.h <= 0) return; toothAt(0, 0); int BH = c.h > 1500 ? 48 : 32; int nb = (c.h + BH - 1) / BH; std::vector<std::vector<uint32_t>> bins(nb); float x1w = c.ox + c.w / c.sc;
  for (size_t i = 0; i < marks.size(); i++) { const BBox& b = marks[i]->bb; if (b.x1 < c.ox - 1 / c.sc * 2 || b.x0 > x1w + 2 / c.sc) continue; int a = int(std::floor(((b.y0 - c.oy) * c.sc - 3) / BH)), e = int(std::floor(((b.y1 - c.oy) * c.sc + 3) / BH)); a = std::max(a, 0); e = std::min(e, nb - 1); for (int j = a; j <= e; j++) bins[j].push_back(uint32_t(i)); }
#pragma omp parallel num_threads(threads > 0 ? threads : omp_get_max_threads())
  { Scratch s; s.size(c.w, BH);
#pragma omp for schedule(dynamic, 1)
    for (int j = 0; j < nb; j++) for (uint32_t i : bins[j]) marks[i]->raster(c, j * BH, std::min(c.h, (j + 1) * BH), &s); }
}
// ================================================================================= sheets
struct Hdr { char magic[8]; int32_t w, h, levels, pad; float x0, y0, x1, y1, sc, r[3]; };
static std::vector<uint8_t> pack(Canvas& c, int levels) {
  struct F { int w, h; std::vector<float> a, d; }; std::vector<F> L; F f{c.w, c.h, {}, {}}; size_t n = size_t(c.w) * c.h; f.a.resize(n * 8); f.d.resize(n);
#pragma omp parallel for schedule(static)
  for (long i = 0; i < long(n); i++) { Texel& t = c.px[i]; float* o = &f.a[i * 8]; for (int k = 0; k < 3; k++) { o[k] = t.t[k]; o[3 + k] = t.c[k]; } o[6] = clampf(t.arr); o[7] = clampf(t.gold); f.d[i] = std::min(t.d, 2.f); }
  L.push_back(std::move(f)); if (levels <= 0) { levels = 1; int w = c.w, h = c.h; while (w > 8 && h > 8 && levels < 12) { w = (w + 1) / 2; h = (h + 1) / 2; levels++; } }
  for (int l = 1; l < std::max(levels, 5); l++) { F& p = L.back(); if (p.w < 2 || p.h < 2) break; F q{(p.w + 1) / 2, (p.h + 1) / 2, {}, {}}; q.a.resize(size_t(q.w) * q.h * 8); q.d.resize(size_t(q.w) * q.h);
#pragma omp parallel for schedule(static)
    for (int y = 0; y < q.h; y++) for (int x = 0; x < q.w; x++) { float* o = &q.a[(size_t(y) * q.w + x) * 8]; float dw = 0, ar = 0; for (int k = 0; k < 8; k++) o[k] = 0; for (int j = 0; j < 2; j++) for (int i = 0; i < 2; i++) { int sx = std::min(p.w - 1, 2 * x + i), sy = std::min(p.h - 1, 2 * y + j); size_t id = size_t(sy) * p.w + sx; const float* s = &p.a[id * 8]; for (int k = 0; k < 8; k++) if (k != 6) o[k] += s[k] * .25f; float d = p.d[id] + 1e-6f; dw += d; ar += s[6] * d; } o[6] = ar / dw; q.d[size_t(y) * q.w + x] = dw * .25f; }
    L.push_back(std::move(q)); }
  for (int l = int(L.size()) - 2; l >= 0; l--) { F &p = L[l], &q = L[l + 1];  // push arrival into empty texels so reveal edges do not halo
#pragma omp parallel for schedule(static)
    for (int y = 0; y < p.h; y++) for (int x = 0; x < p.w; x++) { size_t id = size_t(y) * p.w + x; float d = p.d[id]; if (d < .05f) { float up = q.a[(size_t(y / 2) * q.w + x / 2) * 8 + 6]; float k = d / .05f; p.a[id * 8 + 6] = lerp(up, p.a[id * 8 + 6], k); } } }
  if (int(L.size()) > levels) L.resize(levels);
  size_t tot = sizeof(Hdr) + L.size() * 16; for (auto& p : L) { size_t ow = (p.w + 31) / 32, oh = (p.h + 31) / 32; tot = (tot + 63) & ~size_t(63); tot += size_t(p.w) * p.h * 16; tot += ow * oh; }
  std::vector<uint8_t> o(tot + 64, 0); Hdr h{}; std::memcpy(h.magic, "TMSHEET1", 8); h.w = c.w; h.h = c.h; h.levels = int(L.size()); h.x0 = c.ox; h.y0 = c.oy; h.sc = c.sc; h.x1 = c.ox + c.w / c.sc; h.y1 = c.oy + c.h / c.sc; std::memcpy(o.data(), &h, sizeof h); size_t at = sizeof(Hdr) + L.size() * 16;
  for (auto& p : L) { at = (at + 63) & ~size_t(63); uint16_t* u = (uint16_t*)(o.data() + at); size_t m = size_t(p.w) * p.h * 8;
#pragma omp parallel for schedule(static)
    for (long i = 0; i < long(m); i++) u[i] = uint16_t(clampf(p.a[i]) * 65535.f + .5f);
    at += m * 2; int ow = (p.w + 31) / 32, oh = (p.h + 31) / 32; uint8_t* oc = o.data() + at; at += size_t(ow) * oh;
#pragma omp parallel for schedule(static)
    for (int ty = 0; ty < oh; ty++) for (int tx = 0; tx < ow; tx++) { uint8_t any = 0; for (int y = ty * 32; y < std::min(p.h, ty * 32 + 32) && !any; y++) for (int x = tx * 32; x < std::min(p.w, tx * 32 + 32); x++) { const uint16_t* t = u + (size_t(y) * p.w + x) * 8; if (t[0] < 65400 || t[1] < 65400 || t[2] < 65400 || t[3] > 100 || t[4] > 100 || t[5] > 100) { any = 1; break; } } oc[size_t(ty) * ow + tx] = any; } }
  o.resize(at); return o;
}
static void wire(Sheet& s, const uint8_t* b) { const Hdr* h = (const Hdr*)b; s.x0 = h->x0; s.y0 = h->y0; s.x1 = h->x1; s.y1 = h->y1; s.sc = h->sc; int w = h->w, hh = h->h; size_t at = sizeof(Hdr) + size_t(h->levels) * 16; for (int l = 0; l < h->levels; l++) { at = (at + 63) & ~size_t(63); Sheet::Level L; L.w = w; L.h = hh; L.px = (const uint16_t*)(b + at); at += size_t(w) * hh * 16; L.ow = (w + 31) / 32; L.oh = (hh + 31) / 32; L.occ = b + at; at += size_t(L.ow) * L.oh; s.lv.push_back(L); w = (w + 1) / 2; hh = (hh + 1) / 2; } }
void saveSheet(const std::string& path, Canvas& c) { auto b = pack(c, 0); std::string t = path + ".tmp"; FILE* f = std::fopen(t.c_str(), "wb"); if (!f) { std::perror(path.c_str()); std::exit(1); } if (std::fwrite(b.data(), 1, b.size(), f) != b.size()) { std::perror("write"); std::exit(1); } std::fclose(f); std::rename(t.c_str(), path.c_str()); }
std::shared_ptr<Sheet> loadSheet(const std::string& path) { int fd = open(path.c_str(), O_RDONLY); if (fd < 0) return nullptr; struct stat st; fstat(fd, &st); void* m = mmap(nullptr, size_t(st.st_size), PROT_READ, MAP_SHARED, fd, 0); close(fd); if (m == MAP_FAILED) return nullptr; auto s = std::make_shared<Sheet>(); s->map = m; s->mapLen = size_t(st.st_size); s->name = path; wire(*s, (const uint8_t*)m); return s; }
std::shared_ptr<Sheet> liveSheet(Canvas& c, int levels) { auto s = std::make_shared<Sheet>(); s->own = pack(c, levels); wire(*s, s->own.data()); return s; }
Sheet::~Sheet() { if (map) munmap(map, mapLen); }

bool writePNG(const std::string& path, int w, int h, const uint8_t* rgb) {
  std::vector<uint8_t> raw(size_t(h) * (size_t(w) * 3 + 1)); for (int y = 0; y < h; y++) { uint8_t* o = &raw[size_t(y) * (size_t(w) * 3 + 1)]; o[0] = 2; const uint8_t *r = rgb + size_t(y) * w * 3, *u = y ? r - size_t(w) * 3 : nullptr; for (int i = 0; i < w * 3; i++) o[1 + i] = uint8_t(r[i] - (u ? u[i] : 0)); }
  uLongf cl = compressBound(raw.size()); std::vector<uint8_t> z(cl); if (compress2(z.data(), &cl, raw.data(), raw.size(), 3) != Z_OK) return false; FILE* f = std::fopen(path.c_str(), "wb"); if (!f) return false; const uint8_t sig[8] = {137, 80, 78, 71, 13, 10, 26, 10}; std::fwrite(sig, 1, 8, f);
  auto chunk = [&](const char* t, const uint8_t* d, uint32_t n) { uint8_t b[4] = {uint8_t(n >> 24), uint8_t(n >> 16), uint8_t(n >> 8), uint8_t(n)}; std::fwrite(b, 1, 4, f); uLong c = crc32(0, (const Bytef*)t, 4); if (n) c = crc32(c, d, n); std::fwrite(t, 1, 4, f); if (n) std::fwrite(d, 1, n, f); uint8_t e[4] = {uint8_t(c >> 24), uint8_t(c >> 16), uint8_t(c >> 8), uint8_t(c)}; std::fwrite(e, 1, 4, f); };
  uint8_t ih[13] = {uint8_t(w >> 24), uint8_t(w >> 16), uint8_t(w >> 8), uint8_t(w), uint8_t(h >> 24), uint8_t(h >> 16), uint8_t(h >> 8), uint8_t(h), 8, 2, 0, 0, 0}; chunk("IHDR", ih, 13); chunk("IDAT", z.data(), uint32_t(cl)); chunk("IEND", nullptr, 0); std::fclose(f); return true;
}
}  // namespace sumi
