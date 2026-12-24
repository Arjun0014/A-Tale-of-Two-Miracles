// 74 - 92 s. Bare paper; one black feather; ink that opens in rings (suminagashi) until the sheet is night; a moon of bare paper;
// the heron, who can only be seen now that there is ink; the crow, who was the night all along.
#include "night.h"
#include <omp.h>
namespace fude {
namespace {
constexpr float TOUCH = 79.02f, FX = 858, FY = 646;                       // when and where the feather meets the page
const V2 FA{FX - 176, FY + 92}, FB{FX + 188, FY - 104};                   // quill and tip as it lies

// ------------------------------------------------------------------------------------------------ the night itself
struct NightField {
  float t, mx, my, mr, dry = 1;
  // density at a design position: one enormous wide brush wound round and round the moon
  float operator()(float X, float Y) const {
    float dx = X - mx, dy = Y - my, r = std::sqrt(dx * dx + dy * dy), a = std::atan2(dy, dx) * (1 / (2 * PI)) + .0016f * t, sp = r + 930.91f * a, s2 = r + 1861.8f * a;
    float b1 = T_BR.at(a * 2048, sp * 1.1f, 0), b2 = T_BR.at(a * 1024 + 300, s2 * .55f + 400, 0), band = fract(sp / 232.7275f), bw = .5f + .5f * std::cos(2 * PI * band);
    float cl = T_CL.at(X * .16f + 60 + t * .5f, Y * .16f + 90 - t * .3f, 0), c2 = T_CL.at(X * .55f + 700 - t * .4f, Y * .55f + 210, 0);
    float d = 1 + .20f * (b1 - .5f) + .16f * (b2 - .5f) + .36f * (cl - .5f) + .14f * (c2 - .5f) - .10f * bw + .16f * std::exp(-band * 26.f);
    float wv = .5f + .24f * std::sin(X * .0037f + 1.5f * std::sin(Y * .0031f + 1 + t * .03f) + .6f * std::sin(X * .0083f - Y * .0061f)) + .22f * std::sin(Y * .0047f + 1.4f * std::sin(X * .0026f + 2) - t * .04f), tl = tri(wv * 7), tm = tri(wv * 3 + .37f); d += .12f * std::pow(tl, 12.f) - .09f * std::pow(tm, 26.f);                              // tide marks: what is left of the rings
    d *= 1 + .018f * std::sin(t * .9f + cl * 5);
    if (mr > 0) { float e = std::max(0.f, r - mr); d *= 1 - .30f * std::exp(-e / 55) - .10f * std::exp(-e / 210); }
    return NIGHT * d; }
  // how much ink there is at the brushed edge of the moon. S: device pixels per design px
  float edge(float X, float Y, float S) const {
    if (mr <= 0) return 1; float dx = X - mx, dy = Y - my, r = std::sqrt(dx * dx + dy * dy); if (r > mr + 30) return 1; if (r < mr - 8) return 0;
    float ux = dx / std::max(r, 1e-3f), uy = dy / std::max(r, 1e-3f), k = std::min(1.f, mr / 200); float e = r - mr - k * (3.4f * (T_CL.at(ux * 70 + 200, uy * 70 + 300, 0) - .5f) + 1.3f * (T_CL.at(ux * 340 + 600, uy * 340 + 500, 0) - .5f)), c = clampf(e * S + .5f);
    if (e < 26 && dry > 0) { float a = std::atan2(dy, dx); float zn = std::max(bump(-2.05f, .35f, a), .55f * bump(1.7f, 2.9f, a)); if (zn > 0) { float br = T_BR.at(a * (1024 / (2 * PI)) * .55f + 90, r * 2.9f + 90, S < 1.5f ? 1.f : 0.f), th = dry * (.80f * zn * (1 - e / 26)); c *= smooth(th - .09f, th + .09f, br); } }   // where the brush left the circle its hairs let the paper through
    return c; }
};
struct NightJob : Job {
  NightField f; float amt;
  void band(Canvas& c, int a, int b) override {
    a = std::max(a, y0); b = std::min(b, y1); const float iS = 1 / c.S;
    for (int y = a; y < b; y++) { float* o = c.at(0, y); float Y = (y + .5f) * iS;
      for (int x = 0; x < c.W; x++, o += 6) { float X = (x + .5f) * iS, e = f.edge(X, Y, c.S); if (e <= 0) continue; float d = f(X, Y) * amt; for (int j = 0; j < 3; j++) { float T = 1 - e + e * std::exp(-SUMIB.k[j] * d); o[j] *= T; o[3 + j] *= T; } } } }
};

// ------------------------------------------------------------------------------------------------ the marbling (suminagashi)
// Ink and clear water let down by turns at one point. label = how far behind the front a ring travels (design px); the water bends the sheet by an inverse map.
// Few rings, each its own: black, grey or a breath; crisp where it pushes outward, feathered behind; along its length it swells, thins to a hair and breaks.
// Densities are integrated over label once per frame, so every pixel footprint is averaged exactly.
constexpr float LMAX = 2000; constexpr int LUTN = 65536;
struct Ring { float l0, p, W, d, solid, h; };                               // label of the outer edge, room up to the next ring, inked width, density, how solid behind the edge, chance
const std::vector<Ring>& rings() {
  static const std::vector<Ring> R = [] { std::vector<Ring> v; Rng r(6127); float l = 0; auto add = [&](float p, float W, float d, float so) { v.push_back({l, p, W, d, so, r.f()}); l += p; };
    add(9, 3.4f, 1.25f, .8f); add(8, 1.6f, .75f, .8f); add(14, 1.5f, .60f, .8f); add(34, 24, .50f, .1f); add(38, 20, 1.30f, .7f); add(9, 1.6f, .70f, .8f); add(34, 2.4f, .95f, .8f); add(62, 44, .40f, .05f); add(70, 40, 1.30f, .6f);   // the first eight, by hand
    int last = 1; while (l < LMAX) { int k = r.i(0, 3); if (k == last) k = (k + 1) & 3; last = k;
      if (k == 0) { float W = r.chance(.5f) ? r.r(36, 66) : r.r(16, 32); add(W + r.r(24, 58), W, r.r(1.10f, 1.45f), r.r(.50f, .95f)); }                          // black, with weight
      else if (k == 1) { int n = r.i(2, 3); for (int i = 0; i < n; i++) add(r.r(6.5f, 15), r.r(1.1f, 2.4f), r.r(.45f, 1.05f), .8f); l += r.r(8, 26); }   // a few hairs together
      else if (k == 2) { float W = r.r(44, 98); add(W + r.r(18, 48), W, r.r(.26f, .62f), r.r(0, .2f)); }                        // grey, breathing out behind its edge
      else { add(r.r(55, 105), r.r(2.0f, 4.5f), r.r(.8f, 1.2f), .8f); } }                                   // one line, then clear water
    return v; }(); return R; }
float front(float t) { if (t <= TOUCH) return 0; return curve({{TOUCH, 0}, {79.6f, 34}, {80.4f, 100}, {81.4f, 250}, {82.6f, 468}, {83.8f, 690}, {85.0f, 880}, {86.2f, 1030}, {87.6f, 1150}}, t) + 6 * std::sin(2 * PI * .80f * (t - TOUCH)) * smooth(79.8f, 81.4f, t); }
float clearR(float t) { return MOONR * curve({{81.9f, 0}, {82.6f, .075f}, {83.5f, .27f}, {84.6f, .62f}, {85.7f, .92f}, {86.6f, 1}}, t); }   // the clear centre
struct Water {                                                              // where everything is at one moment
  float t, g, g2, w, k, h, hb, R, Rc, Lc, B; V2 F{FX, FY}, C, D; int gw = 0, gh = 0; float gs = 2.5f, gx = -40, gy = -40; std::vector<float> G;
  static V2 swirl(V2 p, V2 c, float a, float s) { V2 d = p - c; float e = dot(d, d) / (s * s); if (e > 9) return p; return c + rot(d, -a * std::exp(-e)); }
  static constexpr int NV = 9; static constexpr float V[NV][4] = {{395, 520, 2.3f, 300}, {1430, 210, -2.9f, 310}, {1190, 905, 2.6f, 270}, {640, 890, -2.0f, 230}, {190, 130, -2.0f, 280}, {1760, 560, 2.3f, 290}, {860, 190, 2.0f, 210}, {1640, 1010, -2.0f, 250}, {60, 860, 1.9f, 240}};
  V2 vc(int i) const { return {V[i][0] + 16 * std::sin(w + i), V[i][1] + 14 * std::cos(w * 1.1f + i * 2)}; } float va(int i) const { return V[i][2] * lerp(g, g2, (i % 3) * .5f); }
  V2 tine(V2 p, V2 o, V2 m, float A, float wd, float sg) const { m = norm(m); float d = dot(p - o, perp(m)); return p + m * (sg * A * g2 / (1 + std::sqrt(d * d + 900) / wd)); }
  V2 wob(V2 p) const { return {17 * std::sin(p.y * .0117f + 1.2f + w) + 6.5f * std::sin(p.y * .031f + p.x * .013f + 2.6f - w), 17 * std::sin(p.x * .0101f + .4f - w) + 6.5f * std::sin(p.x * .027f - p.y * .012f + .7f + w)}; }   // the small unhurried wavering
  V2 back(V2 p) const { p = tine(p, {620, 500}, {.55f, -.84f}, 230, 105, -1); p = tine(p, {1330, 560}, {-.80f, .60f}, 190, 90, -1); for (int i = 0; i < NV; i++) p = swirl(p, vc(i), va(i), V[i][3]); return p + wob(p) * k; }
  V2 forth(V2 q) const { V2 p = q; for (int i = 0; i < 12; i++) p = q - wob(p) * k; for (int i = NV - 1; i >= 0; i--) p = swirl(p, vc(i), -va(i), V[i][3]); p = tine(p, {1330, 560}, {-.80f, .60f}, 190, 90, 1); return tine(p, {620, 500}, {.55f, -.84f}, 230, 105, 1); }
  explicit Water(float T) : t(T) { g = 1.12f * smooth(79.9f, 88.4f, t); g2 = 1.12f * smooth(80.8f, 89.0f, t); w = t * .17f; k = smooth(79.6f, 82.6f, t); h = 1 - smooth(TOUCH + .5f, 81.7f, t); hb = 1 - smooth(80.2f, 82.2f, t); R = front(t); Rc = clearR(t); Lc = 60 + 1.15f * Rc; B = smoother(82.3f, 85.8f, t);
    V2 f = forth(F); C = lerp(f, V2{MOONX, MOONY}, smoother(82.2f, 86.1f, t)); D = C - f; }      // the clear centre drifts to where the moon will stand, and takes the sheet with it
  // distance from the source as the water has bent it; q: where the point came from
  float rho(V2 p, V2& q) const { V2 z = p - C; float rm = len(z); q = back(p - D * std::exp(-rm * rm / (650.f * 650.f))); float r = len(q - F);
    if (h > .001f) { V2 a = lerp(F, lerp(FA, FB, .03f), h), ab = lerp(F, lerp(FA, FB, .97f), h) - a, y = q - a; float L2 = std::max(1.f, dot(ab, ab)), u = clampf(dot(y, ab) / L2); V2 bw = perp(ab) * (.055f * std::sin(PI * u) * h); float c = len(y - ab * u - bw); float e2 = std::fabs(2 * u - 1); r = c + h * (34 * std::pow(e2, 2.4f) + 7 * std::sin(u * 7.3f + 1 + (dot(y, bw) > 0 ? 1.9f : 0.f)) * (1 - e2)) * smooth(0, 26, c); }   // at first the source is as long as the feather
    if (hb > 0) { V2 d = norm(FB - FA), y = q - F; float al = dot(y, d), cs = cross(d, y); r = std::max(0.f, r + smooth(4, 40, r) * 9 * hb * std::sin(al * .021f + cs * .009f + 1.1f) * std::sin(cs * .026f - al * .008f + .4f)); }
    q = q - F; if (B > 0) { float wt = B * (1 - smooth(Rc + 24, Rc + 470, rm)); r = lerp(r, rm, wt); q = lerp(q * (1 / std::max(1.f, len(q))), z * (1 / std::max(1.f, rm)), smooth(0, .7f, wt)) * std::max(r, 1.f); float fl = rm * .86f * B, e = clampf(.5f + .5f * (r - fl) / 60); r = lerp(fl, r, e) + 60 * e * (1 - e); } return r; }                 // near the clear centre the rings round themselves
  float label(float r) const { float s = 1 + Rc / Lc; return R - (r < Rc ? (r - Rc) * s : r - Rc * std::exp(-(r - Rc) / Lc)); }
  void lattice(int th) { gw = int(2000 / gs) + 2; gh = int(1160 / gs) + 2; G.resize(size_t(gw) * gh * 3);
#pragma omp parallel for schedule(static) num_threads(th)
    for (int y = 0; y < gh; y++) for (int x = 0; x < gw; x++) { V2 q; float* o = &G[(size_t(y) * gw + x) * 3]; o[0] = rho({gx + x * gs, gy + y * gs}, q); o[1] = q.x; o[2] = q.y; } }
  void at(float X, float Y, float* o, int n) const { float u = clampf((X - gx) / gs, 0, gw - 1.001f), v = clampf((Y - gy) / gs, 0, gh - 1.001f); int i = int(u), j = int(v); u -= i; v -= j; const float *a = &G[(size_t(j) * gw + i) * 3], *b = a + gw * 3; for (int c = 0; c < n; c++) { float s = a[c] + (a[c + 3] - a[c]) * u, e = b[c] + (b[c + 3] - b[c]) * u; o[c] = s + (e - s) * v; } }
  // the ring of a given label on the ray from the source at angle a (feather frame): for the hairs of the feather that turn into rings
  V2 onRing(float l, float a) const { V2 d = norm(FB - FA), n = perp(d), e = d * std::cos(a) + n * std::sin(a), q; float want = std::max(0.f, R - l), lo = 0, hi = 420; for (int i = 0; i < 16; i++) { float m = .5f * (lo + hi); (rho(C + e * m, q) < want ? lo : hi) = m; } return C + e * lo; }
};
struct Marble : Job {
  Water W; float S = 1, nightK = 0, show = 1, spill = 0; std::vector<float> PA, E, Z, H;                               // integral of the density; where each ring starts; how far it has flooded; its chance
  explicit Marble(float t) : W(t) {}
  void prepare(const Canvas& c) {
    S = c.S; y0 = 0; y1 = c.H; const float t = W.t, ds = LMAX / LUTN, fill = .5f * smooth(83.9f, 87.3f, t) + .5f * clampf((t - 84.1f) / 3.0f), rim = smooth(82.1f, 83.2f, t); show = smooth(TOUCH + .40f, TOUCH + 1.15f, t); spill = 620 * std::pow(clampf((t - 84.6f) / 2.6f), 1.7f); std::vector<float> A(LUTN + 1, 0.f); Z.assign(LUTN + 1, 0.f); E.assign(LUTN + 1, 0.f); H.assign(LUTN + 1, 0.f); const auto& v = rings();
    for (size_t q = 0; q < v.size(); q++) { const Ring& g = v[q]; float end = q + 1 < v.size() ? v[q + 1].l0 : g.l0 + g.p, z = clampf(fill * 1.8f - .80f * clampf(g.l0 / 1300) + .16f * (g.h - .5f) * bump(0, 1, fill)); z = z * z * (3 - 2 * z); float room = end - g.l0, wd = lerp(g.W, room * 1.03f, std::pow(z, .8f)), d = lerp(g.d, NIGHT, smooth(.15f, .95f, z)); int a = int(g.l0 / ds), b = std::min(LUTN, int(end / ds) + 1);
      for (int i = a; i <= b; i++) { float l = (i + .5f) * ds - g.l0; Z[i] = z; H[i] = g.h; E[i] = g.l0; if (l < 0) continue; if (l < wd) { float u = l / wd, m = lerp(std::pow(1 - u, 1.7f), std::min(1.f, 2.6f * std::pow(1 - u, .75f)), g.solid) * .82f + .30f * std::exp(-l / 1.6f); A[i] = std::max(A[i], d * lerp(m, 1, z)); } } }
    if (rim > 0) { float rw = lerp(2.2f, 9, fill); for (int i = std::max(0, int((W.R - rw) / ds)); i <= std::min(LUTN, int(W.R / ds)); i++) { float u = (W.R - i * ds) / rw, m = rim * lerp(.95f, NIGHT, fill) * std::pow(clampf(1 - u), .7f); A[i] = std::max(A[i], m); H[i] = -1; E[i] = W.R - rw; } }   // the innermost ring stays with the clear water
    for (int i = std::max(0, int(W.R / ds) + 1); i <= LUTN; i++) { A[i] = 0; H[i] = -1; }                                  // nothing has been let down there yet: clear water
    PA.assign(LUTN + 2, 0.f); double sa = 0; for (int i = 0; i <= LUTN; i++) { PA[i] = float(sa); sa += 1 - std::exp(-2.36f * A[i]); } PA[LUTN + 1] = float(sa);
    W.lattice(c.threads > 0 ? c.threads : omp_get_max_threads()); }
  static float nextE(float e) { const auto& v = rings(); auto it = std::upper_bound(v.begin(), v.end(), e + .02f, [](float a, const Ring& g) { return a < g.l0; }); return it == v.end() ? LMAX : it->l0 - .05f; }
  static float cum(const std::vector<float>& P, float z) { z = clampf(z, 0, float(LUTN)); int i = int(z); return P[i] + (P[i + 1] - P[i]) * (z - i); }
  void band(Canvas& c, int a, int b) override {
    const float iS = 1 / S, t = W.t, wet = smooth(TOUCH + .15f, TOUCH + .8f, t) * (1 - smooth(80.6f, 82.0f, t)), K = LUTN / LMAX, lt = std::max(0.f, std::log2(1.3f * iS)); NightField nf{t, MOONX, MOONY, MOONR, 1}; std::vector<float> r0(c.W + 1), r1(c.W + 1);
    auto row = [&](int y, std::vector<float>& r) { float Y = (y + .5f) * iS, o; for (int x = 0; x <= c.W; x++) { W.at((x + .5f) * iS, Y, &o, 1); r[x] = W.label(o); } }; row(a, r0);
    for (int y = a; y < b; y++) { row(y + 1, r1); float* o = c.at(0, y); float Y = (y + .5f) * iS;
      for (int x = 0; x < c.W; x++, o += 6) { float X = (x + .5f) * iS, l = r0[x], w = std::max(.02f, std::hypot(r0[x + 1] - l, r1[x] - l)), gd = w * S; float hal = wet > 0 ? wet * .20f * std::exp(l < 0 ? l / 15 : -l / 20) * (.45f + 1.1f * T_CL.at(X * 1.1f + 70, Y * 1.1f + 30, 0)) : 0; if (l < -spill - 4 * gd && nightK <= 0 && hal < .004f) continue; float d = hal; if (spill > 0 && l < 2 * gd) { float To = T_CL.at(X * 1.5f + 200, Y * 1.5f + 77, 0) - .5f; d = std::max(d, NIGHT * clampf((l + spill) / gd * iS + To * 1.6f + .5f) * smooth(0, 30, spill)); }   // the outermost ring runs out over what paper is left
        
        if (l > -4 * gd) { float To = T_TO.at(X * 1.3f + 11, Y * 1.3f + 5, lt), Tc = T_CL.at(X * 1.5f + 200, Y * 1.5f + 77, std::max(0.f, lt - .3f)); int li = int(clampf(l * K, 0, LUTN)); float z = Z[li], hh = H[li], le = l + gd * (1 - .8f * z) * (.7f * (To - .5f) + 1.9f * (Tc - .5f));       // the paper eats a little into every edge
          float q[3]; W.at(X, Y, q, 3); float qr = std::hypot(q[1], q[2]), iq = 1 / std::max(1.f, qr), ca = q[1] * iq, sa = q[2] * iq, sp = 30 + 26 * hh; bool rimL = hh < 0; if (rimL) hh = 0; float n1 = T_CL.at(ca * sp + hh * 911, sa * sp + hh * 577, 2.4f), n2 = T_CL.at(ca * sp * 1.7f + hh * 333 + 50, sa * sp * 1.7f + hh * 801, 1.6f);
          float fr = rimL ? 0.f : (1 - z) * smooth(50, 240, qr), k0 = std::pow(smooth(.24f, .62f, n1), 1.25f), kp = lerp(1.f, .03f + .97f * k0, fr), brk = lerp(1.f, lerp(smooth(.24f, .40f, n2), 1.f, smooth(.03f, .22f, k0)), fr);      // along its length the ring swells, tapers to a hair, breaks
          float ww = w * 1.15f, e0 = E[int(clampf((le + .5f * ww) * K, 0, LUTN))], ik = 1 / kp; auto ph = [&](float v) { return v <= e0 ? v : e0 + (v - e0) * ik; }; float hi = std::min(ph(le + .5f * ww), W.R + 2), lo = std::min(ph(le - .5f * ww), hi);
          float M; if (kp > .999f) M = (cum(PA, (le + .5f * ww) * K) - cum(PA, (le - .5f * ww) * K)) / (ww * K) * brk; else { float en = nextE(e0); hi = std::min(hi, std::max(en, lo)); lo = std::min(lo, hi); M = (cum(PA, hi * K) - cum(PA, lo * K)) * kp / (ww * K) * brk; } M *= lerp(1.f, .55f, smooth(1.8f, 4.0f, gd) * (1 - z));   // stretched thin, the ink pales
          float dm = -std::log(std::max(.004f, 1 - clampf(M))) / 2.36f; dm *= 1 + .30f * (T_CL.at(X * .5f + 40, Y * .5f + 90, 0) - .5f) + (1 - z) * .20f * (To - .5f); d = std::max(d, dm * show); }
        float en = nightK > 0 ? nf.edge(X, Y, S) : 0, dn = nightK > 0 ? nf(X, Y) : 0; if (d <= .002f && nightK <= 0) continue;
        for (int j = 0; j < 3; j++) { float T = std::exp(-SUMIB.k[j] * d); if (nightK > 0) T = lerp(T, 1 - en + en * std::exp(-SUMIB.k[j] * dn), nightK); o[j] *= T; o[3 + j] *= T; } }
      std::swap(r0, r1); } }
};
constexpr float Water::V[Water::NV][4];

// ------------------------------------------------------------------------------------------------ the feather
struct Fall { V3 p, X, Y, N; float h; };                                     // position, shaft (toward the tip), across, face, height over the sheet 0..1
Fall fall(float t) {
  // a feather falls like a cradle: it hangs at the end of every swing, then slides down the next one
  struct E { float t, x, y; }; static const E e[5] = {{73.60f, 1330, -330}, {75.25f, 585, 110}, {76.90f, 1225, 335}, {78.22f, 745, 522}, {TOUCH + .02f, FX + 6, FY - 6}};
  int i = 0; while (i < 3 && t > e[i + 1].t) i++; float u = clampf((t - e[i].t) / (e[i + 1].t - e[i].t)), s = .5f - .5f * std::cos(PI * u), dip = i == 3 ? 14.f : 95.f - 18 * i; float x = lerp(e[i].x, e[i + 1].x, s), y = lerp(e[i].y, e[i + 1].y, s) + dip * 4 * s * (1 - s);
  float A = curve({{73.60f, .62f}, {75.37f, -.60f}, {77.02f, .50f}, {78.32f, -.12f}, {TOUCH + .1f, .494f}}, t);                                          // slope of the shaft: the leading end lifts as it hangs
  float bank = curve({{73.60f, .5f}, {74.55f, 1.22f}, {75.35f, .64f}, {76.10f, -.05f}, {76.95f, .72f}, {77.75f, 1.28f}, {TOUCH, 1.50f}}, t), yaw = curve({{73.60f, .75f}, {75.3f, -.35f}, {76.95f, .45f}, {TOUCH, 0}}, t);
  float h = std::pow(1 - smooth(73.8f, TOUCH, t), .8f), z = -2.3f * h, k = (10 + z) / 10; Fall f; f.h = h; f.p = {(x - 960) / 150 * k, (540 - y) / 150 * k, z};
  f.X = norm(V3{std::cos(A) * std::cos(yaw), std::sin(A), std::cos(A) * std::sin(yaw)}); V3 up = norm(V3{0, 1, 0} - f.X * f.X.y), ot = cross(f.X, up); f.Y = norm(up * std::sin(bank) + ot * std::cos(bank)); f.N = cross(f.X, f.Y); return f; }
void drawFeather(Canvas& c, float t) {
  Cam cam = homeCam(); Fall F = fall(std::min(t, TOUCH + .02f)); const float melt = smooth(TOUCH + .05f, TOUCH + 1.55f, t); if (t > TOUCH + 2.0f) return; std::unique_ptr<Water> wa; if (t > TOUCH) wa = std::make_unique<Water>(t);
  const float L = 3.05f, fade = 1 - smooth(.04f, .62f, melt), sway = std::sin(t * 2.3f), curl = lerp(1.f, .25f, smooth(77.7f, TOUCH, t));
  auto P = [&](float u, float v, float n) { return F.p + F.X * ((u - .47f) * L) + F.Y * (v + .44f * (u - .5f) * (u - .5f) - .05f) + F.N * (n + curl * (.55f * (u - .45f) * (u - .45f) - .34f * v * v)); };
  auto flow = [&](V3 p, float k) { if (melt <= 0) return p; float g = .55f * melt * melt * k; float x = p.x * 3.1f, y = p.y * 3.1f; return p + V3{std::sin(y * 1.3f + 1) + .5f * std::sin(x * 2.1f + y), std::sin(x * 1.1f + 2.2f) + .5f * std::sin(y * 2.3f - x), 0} * g; };   // water takes the hairs
  // its shadow, coming to meet it
  if (float k = (1 - F.h) * (1 - F.h) * (1 - smooth(TOUCH - .05f, TOUCH + .3f, t)); k > .01f) { Ks s; for (int i = 0; i <= 8; i++) { float u = lerp(.08f, 1.f, i / 8.f), x, y, z, x2, y2; cam.proj(P(u, 0, 0), x, y, z); cam.proj(P(u, .26f, 0), x2, y2, z); float w = std::hypot(x2 - x, y2 - y) + 6 + 50 * F.h; s.push_back({x + 170 * F.h + 5, y + 230 * F.h + 8, w * (.35f + .65f * std::sin(PI * clampf(u * .92f + .06f))), 1, 1}); }
    Fude f; f.ink = SUMIB; f.dens = .075f * k; f.soft = 1; f.rough = 0; f.edgeDry = 0; f.rim = 0; f.pool = 0; draw2(c, spline(s, 6), f); }
  Rng r(550);
  static const float SP[2][3] = {{.335f, .665f, 2}, {.47f, .80f, 2}}, SA[2][3] = {{.15f, .23f, 0}, {.12f, .16f, 0}};   // where the vane has parted, and how far
  auto wid = [&](int s, float u) { float e = std::min(1.f, smooth(.09f, .34f, u) * std::pow(clampf((1.016f - u) / .34f), .60f)); return (s ? .235f : .430f) * e * (1 + .06f * std::sin(u * 9 + s)); };
  // under each vane a loaded wash that stops well short of the edge
  for (int s = 0; s < 2; s++) { float S = s ? -1.f : 1.f; Rs k; for (int i = 0; i <= 12; i++) { float u = lerp(.15f, .97f, i / 12.f), w = wid(s, u) * .30f; k.push_back({flow(P(u + .03f, S * w * .95f, 0), .5f), w, 1, 1, F.Y}); }
    Fude f; f.ink = SUMIB; f.dens = (s ? .62f : .50f) * fade; f.grad = s ? .35f : -.35f; f.hairs = 40; f.streak = 16; f.rim = 0; f.seed = 70 + s; f.edgeDry = .6f; f.soft = .6f; draw3(c, cam, spline3(k, 4), f); }
  // every barb one hair of the brush: thick where it leaves the shaft, a point where it ends, leaning and clinging to its neighbours
  for (int s = 0; s < 2; s++) { float S = s ? -1.f : 1.f; const int n = 176; for (int i = 0; i < n; i++) { float u = .115f + .872f * std::pow((i + .5f) / n, .95f), cl = std::sin(i * .83f) * std::sin(i * .29f + 1), W = wid(s, u) * (1 + .035f * cl + r.r(-.05f, .035f)), an = lerp(1.0f, .30f, std::pow(u, 1.35f)), so = .018f * cl;
      for (int q = 0; q < 2; q++) { float d = u - SP[s][q]; so += (d > 0 ? 1.f : -1.f) * std::exp(-std::fabs(d) / .020f) * SA[s][q]; } so += .010f * std::sin(u * 30 + sway) + .020f * std::sin(t * 3.1f + u * 7) * F.h;
      float ln = W / std::max(.22f, std::sin(an)), dn = (s ? 1.0f : .82f) * r.r(.62f, 1.15f), q1 = r.r(.72f, 1.f), tx = (std::cos(an) * ln * 1.08f + so) / L; Rs k; const float U[6] = {0, .22f, .48f, .72f, .90f, 1.f}, Wd[6] = {1, .95f, .80f, .52f, .24f, .03f};
      for (int j = 0; j < 6; j++) { float z = U[j], uu = u + tx * (z * .80f + .20f * z * z * z), v = S * W * (1.22f * z - .22f * z * z); k.push_back({P(uu, v, -.02f * z), .0148f * Wd[j], lerp(1.f, q1, z), lerp(1.f, s ? .95f : .72f, z * z), {0, 0, 0}}); }
      float tu = TOUCH + .06f + .42f * std::fabs(u - .30f) + .16f * hashf(i, s, 4), m = smoother(tu, tu + .95f, t), gone = 1 - smooth(TOUCH + 1.05f + .35f * hashf(i, s, 6), TOUCH + 1.95f, t);     // in the water each hair lies down along a ring, and is that ring
      if (m > 0 && wa) { static const float LB[4] = {.6f, 9.5f, 17.6f, 32.f}; float lb = LB[(i + s) & 3] + 1.3f * (hashf(i, s, 7) - .5f), x0 = (u - .47f) * L * 150, ln2 = 46 + 40 * hashf(i, s, 8); for (int j = 0; j < 6; j++) { float xx = clampf(x0 + (j / 5.f - .35f) * ln2, -226, 236), la = 30 * std::sqrt(std::max(0.f, 1 - std::pow(std::fabs(xx - 5) / 231.5f, 3.f))); V2 a = wa->onRing(lb, std::atan2(-S * la, xx)); V3 q{(a.x - 960) / 150, (540 - a.y) / 150, 0}; k[j].p = lerp(k[j].p, q, m); const float Wr[6] = {.0016f, .0052f, .0068f, .0066f, .0048f, .0014f}; k[j].w = lerp(k[j].w, Wr[j] * ((i + s) & 3 ? .62f : 1.f), m); k[j].a = lerp(k[j].a, .72f, m); } }
      if (gone <= 0) continue; Fude f; f.ink = SUMIB; f.dens = .60f * dn * gone; f.hairs = 7; f.streak = 18; f.rim = 0; f.rough = .02f; f.edgeDry = .3f; f.pool = 0; f.seed = 300 + i + s * 200; f.capOut = 1; draw3(c, cam, spline3(k, 4), f); } }
  // down at the root: long soft hairs in loose arcs that never lie still
  for (int i = 0; i < 90; i++) { float S = i & 1 ? 1.f : -1.f, u = r.r(.070f, .165f), a = r.r(.55f, 1.55f), ln = r.r(.16f, .40f) * smooth(.045f, .11f, u), ph = r.r(0, 6.28f), bn = r.r(-.30f, .42f), al = a; Rs k; V2 q{0, 0};
    for (int j = 0; j < 6; j++) { k.push_back({flow(P(u + q.x / L, S * (q.y + .004f), .05f * std::sin(ph + j)), 1), lerp(.0032f, .0007f, j / 5.f), 1, lerp(1.f, .45f, j / 5.f), {0, 0, 0}}); al += bn * .42f + .07f * std::sin(ph + j * 1.1f + t * 2.2f * F.h + t * .3f); q = q + V2{std::cos(al), std::sin(al)} * (ln / 5); }
    Fude f; f.ink = SUMIB; f.dens = r.r(.14f, .46f) * fade; f.rim = 0; f.edgeDry = 0; f.pool = 0; f.bleed = 3 * melt; draw3(c, cam, spline3(k, 5), f); }
  // the shaft: kept paper with one inked side, a bare quill
  { Rs k; for (int i = 0; i <= 10; i++) { float u = i / 10.f; k.push_back({flow(P(lerp(-.015f, .950f, u), 0, .012f), .3f), lerp(.0270f, .0026f, std::pow(u, .66f)) * (i == 0 ? .30f : 1.f), 1, 1, {0, 0, 0}}); }
    Fude f; f.mode = RESERVE; f.white = .25f; f.shade = .55f; f.grad = .8f; f.line = 1.1f; f.lineSide = -1; f.lineDens = 1.0f; f.rough = .02f; f.edgeDry = 0; f.rim = 0; f.hairs = 8; f.streak = 14; f.ink = SUMIB; f.dens = fade; draw3(c, cam, spline3(k, 5), f); }
}

// ------------------------------------------------------------------------------------------------ the birds
using Track = std::vector<Key>;
Pose heronN(float t) {
  static const Track X{{84.0f, -3.9f}, {85.4f, -3.95f}, {86.8f, -4.02f}, {88.2f, -4.05f}, {89.4f, -3.86f}, {90.8f, -3.20f}, {92, -2.75f}}, Y{{84.0f, -10.f}, {84.7f, -7.7f}, {85.3f, -5.55f}, {86.2f, -2.9f}, {87.0f, -1.40f}, {88.2f, .12f}, {89.5f, 1.02f}, {90.8f, .92f}, {92, .55f}}, Sc{{84.0f, 2.30f}, {86.2f, 2.10f}, {88.2f, 1.60f}, {89.6f, 1.26f}, {90.8f, 1.02f}, {92, .92f}};
  Pose p = heronAt4(t); p.pos.x = curve(X, t); p.pos.y = curve(Y, t); p.scale = curve(Sc, t); p.yaw = curve({{84, .50f}, {86.5f, .58f}, {89, .42f}, {92, .18f}}, t); p.pitch = curve({{84, .18f}, {85.4f, .26f}, {86.6f, .44f}, {88.3f, .30f}, {89.8f, -.02f}, {90.8f, -.10f}, {92, .10f}}, t); p.roll = curve({{84, .10f}, {87, .14f}, {89.6f, -.20f}, {91, -.10f}, {92, 0}}, t);
  p.amp = curve({{84, .95f}, {87.5f, .86f}, {88.9f, .74f}, {89.9f, .30f}, {90.9f, .34f}, {92, .78f}}, t); p.dih = curve({{88.6f, .12f}, {90.0f, .26f}, {91.0f, .24f}, {92, .12f}}, t); p.neck = curve({{84, .25f}, {87, .40f}, {89.4f, .82f}, {90.7f, .45f}, {92, .85f}}, t);
  p.headYaw = curve({{85.8f, 0}, {86.8f, -.60f}, {87.3f, -.55f}, {88.1f, .42f}, {88.6f, .38f}, {89.3f, -.12f}, {90.2f, -.10f}, {92, 0}}, t); p.headPitch = curve({{85.8f, 0}, {87.0f, .20f}, {88.4f, -.12f}, {89.6f, -.10f}, {90.75f, -.52f}, {91.1f, -.48f}, {92, 0}}, t); return p; }   // she bows to her
Pose crowN(float t) {
  static const Track X{{87.4f, 6.05f}, {88.7f, 5.80f}, {89.6f, 4.05f}, {90.3f, 2.30f}, {90.95f, 1.02f}, {91.35f, .78f}, {92, 1.05f}}, Y{{87.4f, -1.45f}, {88.7f, -1.42f}, {89.5f, -2.05f}, {90.1f, -1.62f}, {90.8f, .02f}, {91.25f, .34f}, {92, -.30f}}, Sc{{87.4f, 2.5f}, {88.7f, 2.4f}, {89.7f, 1.62f}, {90.6f, 1.14f}, {91.3f, .98f}, {92, .92f}};
  Pose p = crowAt4(t); p.pos.x = curve(X, t); p.pos.y = curve(Y, t); p.scale = curve(Sc, t); p.yaw = PI - curve({{87.4f, .55f}, {89.2f, .50f}, {90.6f, .10f}, {92, .25f}}, t); p.pitch = curve({{87.4f, -.05f}, {89.2f, -.16f}, {89.9f, .10f}, {90.5f, .52f}, {91.2f, .20f}, {92, .06f}}, t); p.roll = curve({{87.4f, 0}, {89.3f, -.20f}, {90.3f, -.52f}, {91.1f, .16f}, {92, 0}}, t);
  p.amp = curve({{88.4f, .20f}, {89.2f, .78f}, {90.3f, .80f}, {91.1f, .36f}, {92, .74f}}, t); p.dih = curve({{90.2f, .12f}, {91.1f, .34f}, {92, .12f}}, t); p.flare = curve({{90.6f, 0}, {91.2f, .45f}, {92, 0}}, t); p.tail = curve({{90.4f, .35f}, {91.1f, .85f}, {92, .35f}}, t); p.headYaw = curve({{90.2f, 0}, {91.0f, .30f}, {92, 0}}, t); p.headPitch = curve({{88.4f, 0}, {89.4f, .10f}, {90.4f, -.30f}, {91.3f, .12f}, {92, 0}}, t); return p; }
void drawHeron(Canvas& c, float t) {
  Cam cam = homeCam(); Pose p = heronN(t); BirdLook L; L.night = 1; auto m = bird(HERON, p, cam, L); const float q = smooth(84.6f, 87.2f, t);
  if (q < 1) for (auto& k : m) { if (k.f.mode == RESERVE) { k.f.white *= q; k.f.shade *= q; k.f.line *= q; } else k.f.dens *= smooth(.15f, .8f, q); }   // while there is little ink she is only a place the lines do not cross
  drawBird(c, cam, m); }
}  // namespace
void scratch(std::vector<Mark3>& m, const Cam& cam, float amount, float plain);
namespace {
void drawCrow(Canvas& c, float t) {
  Cam cam = homeCam(); Pose p = crowN(t); BirdLook L; L.night = 1; const float in = smooth(88.75f, 89.75f, t), open = smooth(87.95f, 88.55f, t) * (1 - .97f * bump(88.98f, 89.24f, t)), big = 1 - smooth(88.9f, 90.4f, t); auto m = bird(CROW, p, cam, L);
  V3 e{}; float ew = 0; for (auto& k : m) if (k.f.mode == BODY && !k.r.empty()) { e = (k.r.front().p + k.r.back().p) * .5f; ew = k.r[0].w; }                // her own eye, wherever the head has it
  if (in > 0) { const float K = 1 - smooth(89.9f, 91.6f, t); auto q = m; for (auto& k : q) if (k.f.mode == RESERVE) { k.f.shade = lerp(k.f.shade, std::max(k.f.shade, 1.9f), K); k.f.grad *= 1 - .72f * K; float ar = smooth(0, .7f, in); k.f.shade = lerp(1.30f, k.f.shade, ar); k.f.grad *= ar; }
    scratch(q, cam, in * in, smooth(CROW_JOIN_DRY ? 1e6f : 91.0f, CROW_JOIN_DRY ? 2e6f : 91.95f, t)); drawBird(c, cam, q); }
  // before that there is only the eye: one slit of gold in the dark, that widens until it is round
  float x, y, z; if (big > .002f && ew > 0 && open > 0 && cam.proj(e, x, y, z)) { const float R = ew * lerp(1.f, 1.9f, big) * cam.f / z, A = std::min(1.f, big * 3), lid = R * open; V2 d = norm(V2{-1, .16f}), n = perp(d);
    auto disc = [&](float hl, float hw, float up, float pw) { Ks k; const float U[9] = {-1, -.86f, -.6f, -.3f, 0, .3f, .6f, .86f, 1}; for (float u : U) k.push_back({x + d.x * u * hl + n.x * up * (1 - u * u), y + d.y * u * hl + n.y * up * (1 - u * u), std::max(.10f, hw * std::pow(std::max(0.f, 1 - u * u), pw)), 1, 1}); return spline(k, 5); };
    Fude f; f.mode = BODY; f.rim = 0; f.edgeDry = .05f; f.rough = .02f; f.hairs = 26; f.seed = 91;
    f.body = hex(0x8A6226); f.dens = A; draw2(c, disc(R * 1.34f, lid, 0, .58f), f);                                                                        // dark gold, the corners drawn out
    f.body = hex(0xD2A247); f.dens = A * .95f; draw2(c, disc(R * 1.02f, lid * .84f, 0, .52f), f); f.body = hex(0xF3D27E); f.dens = A * .80f; f.edgeDry = .8f; draw2(c, disc(R * .84f, lid * .50f, R * .20f * open, .52f), f);      // the light in it lies low
    Fude b; b.ink = SUMIB; b.dens = 2.2f * A; b.edgeDry = 0; b.rough = .01f; b.rim = 0; float pr = std::min(R * .54f, lid * .94f); if (pr > .4f) draw2(c, {{x - .2f, y, pr, 1}, {x + .2f, y, pr, 1}}, b);
    Fude w; w.mode = BODY; w.body = hex(0xFFF6DC); w.dens = A * smooth(.75f, 1, open); w.edgeDry = 0; w.rough = 0; w.rim = 0; draw2(c, {{x - R * .22f, y - R * .24f, R * .10f, 1}, {x - R * .14f, y - R * .27f, R * .07f, 1}}, w); } }
// flakes of white let go into the dark
void drawFlakes(Canvas& c, float t) {
  static const int N = 22; for (int i = 0; i < N; i++) { Rng r(9100 + i); float t0 = 86.2f + 3.6f * r.f(), life = r.r(2.1f, 3.4f), u = (t - t0) / life; if (u <= 0 || u >= 1 || t > 91.9f) continue; float sz = r.r(4.5f, 11.f) * (r.chance(.15f) ? 1.5f : 1) * smooth(0, .12f, u) * smooth(1, .75f, u) * smooth(91.9f, 91.2f, t); if (sz < .3f) continue; float ph = r.r(0, 6.28f), sp = r.r(1.4f, 2.6f), x = r.r(60, 1500) + 210 * u + 46 * std::sin(t * sp + ph), y = r.r(-60, 700) + 330 * u + 16 * std::sin(2 * (t * sp + ph));
    float a = ph + .9f * std::sin(t * sp + ph + 1) + t * .5f, tw = .25f + .75f * std::fabs(std::cos(t * sp * .8f + ph)); V2 d{std::cos(a), std::sin(a)}, n = perp(d); Fude f; f.mode = RESERVE; f.white = .85f; f.shade = .20f; f.grad = .8f; f.rim = 0; f.hairs = 12; f.edgeDry = .1f; f.rough = .025f; f.seed = i + 40; float cu = .25f * sz * std::sin(ph + t);
    draw2(c, spline({{x - d.x * sz, y - d.y * sz, sz * .08f * tw, 1}, {x - d.x * sz * .45f + n.x * cu, y - d.y * sz * .45f + n.y * cu, sz * .40f * tw, 1}, {x + d.x * sz * .25f + n.x * cu, y + d.y * sz * .25f + n.y * cu, sz * .62f * tw, 1}, {x + d.x * sz * .8f + n.x * cu * .4f, y + d.y * sz * .8f + n.y * cu * .4f, sz * .44f * tw, 1}, {x + d.x * sz, y + d.y * sz, sz * .20f * tw, .95f}}, 5), f); } }
}  // namespace

// The crow against the dark. Her printed outlines go; in their place a nearly dry brush of white has touched only some of her feathers:
// it lands, drags, skips and lifts, never the whole way round. amount: how far the light has found her; plain 1 = the marks exactly as bird() made them.
void scratch(std::vector<Mark3>& m, const Cam& cam, float amount, float plain) {
  std::vector<Mark3> o; o.reserve(m.size() * 2); const float dry = (1 - plain) * amount;
  for (auto& k : m) { if (k.f.mode != RESERVE || k.f.line <= 0 || k.r.size() < 4) { o.push_back(k); continue; }
    Mark3 a = k; a.f.line *= plain * amount; o.push_back(a); if (dry <= 0) continue; uint32_t h = hashu(k.id, 4177); if ((h & 7) > 3 || dot(k.r[0].side, k.r[0].side) < .01f) continue;                       // half the feathers, head and body are left to the night
    int n = int(k.r.size()); float u0 = .22f + .40f * ((h >> 4) & 255) / 255.f, u1 = u0 + .22f + .36f * ((h >> 12) & 255) / 255.f, sg = ((h >> 20) & 255) / 255.f * 1.5f - .75f, wm = 0; for (auto& p : k.r) wm = std::max(wm, p.w); Mark3 b; b.z = k.z; b.id = k.id;
    for (int i = 0; i <= 14; i++) { float u = lerp(u0, std::min(u1, .97f), i / 14.f) * (n - 1); int j = std::min(n - 2, int(u)); float f = u - j; V3 p = lerp(k.r[j].p, k.r[j + 1].p, f), tg = norm(k.r[j + 1].p - k.r[j].p), sd = k.r[j].side; if (dot(sd, sd) < .01f) sd = norm(cross(tg, norm(p - cam.p))); float w = lerp(k.r[j].w, k.r[j + 1].w, f), z = i / 14.f;
      float pr = std::pow(std::max(0.f, std::sin(PI * std::pow(z, .62f))), .8f) * (.55f + .45f * std::sin(z * 7 + (h & 63))); b.r.push_back({p + sd * (sg * w), std::max(.0004f, wm * (.05f + .11f * std::pow((h >> 3 & 63) / 63.f, 2.f)) * pr), lerp(1.f, .42f, z), 1, {0, 0, 0}}); }
    b.f.mode = RESERVE; b.f.white = .55f; b.f.shade = .55f * ((h >> 9) & 7) / 7.f; b.f.dens = std::min(1.f, dry * 1.3f); b.f.dry = 0; b.f.hairs = 9; b.f.streak = 10; b.f.rough = .12f; b.f.edgeDry = .5f; b.f.rim = 0; b.f.seed = h & 1023; o.push_back(b); }
  m = std::move(o); }

void drawNight(Canvas& c, float t, float amount, float mx, float my, float mr) { if (amount <= 0) return; auto j = std::make_unique<NightJob>(); j->f = {t, mx, my, mr, 1}; j->amt = amount; j->y0 = 0; j->y1 = c.H; c.jobs.push_back(std::move(j)); }

void stageNight(Canvas& c, float t) {
  if (t < 74.05f) return; const float full = 87.6f;
  if (t >= full) drawNight(c, t); else if (t > TOUCH) { auto m = std::make_unique<Marble>(t); m->nightK = smooth(86.3f, full, t); m->prepare(c); c.jobs.push_back(std::move(m)); }
  if (t < TOUCH + 2) drawFeather(c, t);
  if (t > 87.9f) drawCrow(c, t);
  if (t > 84.0f) drawHeron(c, t);
  if (t > 86.2f) drawFlakes(c, t);
}
}  // namespace fude
