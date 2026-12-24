#include "fude.h"
#include <omp.h>
#include <zlib.h>
#include <sys/stat.h>
#include <unistd.h>
namespace fude {
const Ink SUMI = {{2.42f, 2.36f, 2.26f}}, SUMIW = {{2.20f, 2.36f, 2.52f}}, SUMIB = {{2.52f, 2.38f, 2.20f}}, SHU = {{.20f, 1.62f, 2.15f}}, BENI = {{.07f, .62f, .50f}}, MOE = {{1.35f, .52f, 1.30f}}, KIN = {{.35f, .80f, 1.75f}};
static inline float fexp(float x) {  // fast exp for x <= 0
  if (x < -18) return 0; union { float f; int32_t i; } u; float t = x * 1.44269504f; float fi = std::floor(t); float fr = t - fi;
  float p = 1.f + fr * (.6931472f + fr * (.2402265f + fr * (.0555041f + fr * .0096181f))); u.f = p; u.i += int(fi) << 23; return u.f;
}
// ------------------------------------------------------------------------------------------ textures
static float pn(float x, float y, int px, int py, uint32_t sd) {  // periodic gradient noise
  float fx = std::floor(x), fy = std::floor(y); int ix = int(fx), iy = int(fy); x -= fx; y -= fy;
  auto g = [&](int i, int j, float a, float b) { i = ((i % px) + px) % px; j = ((j % py) + py) % py; return gradDot(lat(i, j, sd), a, b); };
  float u = x * x * x * (x * (x * 6 - 15) + 10), v = y * y * y * (y * (y * 6 - 15) + 10);
  return lerp(lerp(g(ix, iy, x, y), g(ix + 1, iy, x - 1, y), u), lerp(g(ix, iy + 1, x, y - 1), g(ix + 1, iy + 1, x - 1, y - 1), u), v);
}
Tex T_BR, T_TO, T_CL;
void Tex::build(int n_, std::vector<float> d, bool eq) {
  n = n_;
  if (eq) { std::vector<std::pair<float, uint32_t>> r(d.size()); for (size_t i = 0; i < d.size(); i++) r[i] = {d[i], uint32_t(i)}; std::sort(r.begin(), r.end()); for (size_t i = 0; i < r.size(); i++) d[r[i].second] = (i + .5f) / r.size(); }
  m.clear(); m.push_back(std::move(d)); int k = n;
  while (k > 1) { auto& a = m.back(); int h = k / 2; std::vector<float> b(size_t(h) * h); for (int y = 0; y < h; y++) for (int x = 0; x < h; x++) b[size_t(y) * h + x] = .25f * (a[size_t(2 * y) * k + 2 * x] + a[size_t(2 * y) * k + 2 * x + 1] + a[size_t(2 * y + 1) * k + 2 * x] + a[size_t(2 * y + 1) * k + 2 * x + 1]); m.push_back(std::move(b)); k = h; }
  lv = int(m.size());
}
static inline float bil(const std::vector<float>& a, int n, float x, float y) {
  x -= .5f; y -= .5f; float fx = std::floor(x), fy = std::floor(y); int ix = int(fx) & (n - 1), iy = int(fy) & (n - 1), jx = (ix + 1) & (n - 1), jy = (iy + 1) & (n - 1); x -= fx; y -= fy;
  const float *r0 = &a[size_t(iy) * n], *r1 = &a[size_t(jy) * n]; float p = r0[ix] + (r0[jx] - r0[ix]) * x, q = r1[ix] + (r1[jx] - r1[ix]) * x; return p + (q - p) * y;
}
float Tex::at(float x, float y, float lod) const {
  if (lod <= 0) return bil(m[0], n, x, y); int l = int(lod); if (l >= lv - 2) return .5f; float f = lod - l, k = 1.f / float(1 << l);
  float a = bil(m[l], n >> l, x * k, y * k); if (f < .02f) return a; return a + (bil(m[l + 1], n >> (l + 1), x * k * .5f, y * k * .5f) - a) * f;
}
void initFude() {
  if (T_BR.n) return; const int n = 1024;
  auto gen = [&](std::function<float(int, int)> f) { std::vector<float> d(size_t(n) * n);
#pragma omp parallel for schedule(static)
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) d[size_t(y) * n + x] = f(x, y); return d; };
  T_BR.build(n, gen([&](int x, int y) { return .55f * pn(x / 64.f, y / 4.f, 16, 256, 11) + .62f * pn(x / 128.f + .3f, y / 10.24f, 8, 100, 12) + .60f * pn(x / 128.f, y / 32.f, 8, 32, 13) + .22f * pn(x / 16.f, y / 5.12f, 64, 200, 14); }), true);
  T_TO.build(n, gen([&](int x, int y) { return .55f * pn(x / 3.2f, y / 3.2f, 320, 320, 21) + .6f * pn(x / 8.f, y / 8.f, 128, 128, 22) + .35f * std::fabs(pn(x / 10.24f, y / 10.24f, 100, 100, 23)) + .25f * pn(x / 32.f, y / 32.f, 32, 32, 24); }), true);
  T_CL.build(n, gen([&](int x, int y) { return pn(x / 64.f, y / 64.f, 16, 16, 31) + .5f * pn(x / 32.f, y / 32.f, 32, 32, 32) + .25f * pn(x / 16.f, y / 16.f, 64, 64, 33) + .12f * pn(x / 8.f, y / 8.f, 128, 128, 34); }), true);
  paperInit();
}
// ------------------------------------------------------------------------------------------ paper
static std::vector<Tex> T_PA;  // one tileable sheet of washi: shade around 0
void paperInit() {
  const int n = 4096; std::vector<float> d(size_t(n) * n); std::string f = "/tmp/fude_paper_v3.bin"; const char* e = getenv("FUDE_TMP"); if (e) f = std::string(e) + "/paper_v3.bin";
  FILE* h = fopen(f.c_str(), "rb"); bool ok = false; if (h) { ok = fread(d.data(), 4, d.size(), h) == d.size(); fclose(h); }
  if (!ok) {
#pragma omp parallel for schedule(static)
    for (int y = 0; y < n; y++) for (int x = 0; x < n; x++) d[size_t(y) * n + x] = .0100f * pn(x / 512.f, y / 512.f, 8, 8, 1) + .0110f * pn(x / 128.f, y / 128.f, 32, 32, 2) + .0120f * pn(x / 32.f, y / 32.f, 128, 128, 3) + .0170f * pn(x / 8.f, y / 8.f, 512, 512, 4) + .0200f * pn(x / 3.2f, y / 3.2f, 1280, 1280, 5);
    Rng r(4711); std::vector<float> fib(d.size(), 0.f);
    auto fibre = [&](float x, float y, float a, float L, float w, float amp, float curl) { float da = r.r(-curl, curl); int m = int(L / .7f);
      for (int i = 0; i < m; i++) { float u = i / float(m), k = amp * std::sin(PI * u); da += r.r(-curl, curl) * .06f; a += da * .7f; x += std::cos(a) * .7f; y += std::sin(a) * .7f; int R = int(w + 1.5f);
        for (int j = -R; j <= R; j++) for (int q = -R; q <= R; q++) { int X = int(std::floor(x)) + q, Y = int(std::floor(y)) + j; float dd = std::hypot(X + .5f - x, Y + .5f - y), c = clampf(w + .5f - dd); if (c <= 0) continue; float& t = fib[size_t(Y & (n - 1)) * n + (X & (n - 1))]; float v = k * c; if (std::fabs(v) > std::fabs(t)) t = v; } } };
    for (int i = 0; i < 15000; i++) fibre(r.r(0, n), r.r(0, n), r.r(-.7f, .7f) + (r.chance(.25f) ? r.r(0, 3) : 0), r.r(60, 420), r.r(.35f, .9f), r.r(-.020f, .024f), .004f);
    for (int i = 0; i < 1700; i++) fibre(r.r(0, n), r.r(0, n), r.r(0, 6.28f), r.r(120, 760), r.r(.6f, 1.5f), r.r(.010f, .034f), .006f);
    for (int i = 0; i < 300; i++) fibre(r.r(0, n), r.r(0, n), r.r(0, 6.28f), r.r(12, 60), r.r(.6f, 1.6f), r.r(-.085f, -.03f), .03f);
    for (size_t i = 0; i < d.size(); i++) d[i] += fib[i];
    std::string tmp = f + "." + std::to_string(getpid()); h = fopen(tmp.c_str(), "wb"); if (h) { fwrite(d.data(), 4, d.size(), h); fclose(h); rename(tmp.c_str(), f.c_str()); }
  }
  T_PA.resize(1); T_PA[0].build(n, std::move(d), false);
}
static inline float paperShade(float X, float Y, float z, float texPerPx) {  // X,Y page units (design px at zoom 1)
  // grain keeps its natural size at every magnification while staying locked to the page
  float lz = std::log2(std::max(z, 1e-4f)); float fl = std::floor(lz), fr = lz - fl; float a = 2 * std::exp2(fl), b = a * 2; float lodA = std::log2(std::max(1.f, texPerPx * a / z)), lodB = std::log2(std::max(1.f, texPerPx * b / z));
  const Tex& t = T_PA[0]; auto s = [&](float k, float lod) { if (lod <= .01f) return bil(t.m[0], t.n, X * k, Y * k); int l = std::min(int(lod + .5f), t.lv - 3); float q = k / float(1 << l); return bil(t.m[l], t.n >> l, X * q, Y * q); };
  float wA = 1 - fr, wB = fr; float nrm = 1 / std::sqrt(wA * wA + wB * wB); return (wA > .01f ? s(a, lodA) * wA : 0) * nrm + (wB > .01f ? s(b, lodB) * wB : 0) * nrm;
}
static const float PAPER[3] = {.9560f, .9330f, .8800f};
void paperAt(const Canvas& c, float X, float Y, float* rgb) {
  float dx = X - 960, dy = Y - 540; float cs = std::cos(c.pr), sn = std::sin(c.pr); float x = (dx * cs - dy * sn) / c.pz + c.px0, y = (dx * sn + dy * cs) / c.pz + c.py0;
  float s = 1 + paperShade(x, y, c.pz, 1 / c.S); rgb[0] = PAPER[0] * s; rgb[1] = PAPER[1] * (s * 1.0f); rgb[2] = PAPER[2] * (s + (s - 1) * .35f);
}
// ------------------------------------------------------------------------------------------ canvas
Canvas::Canvas(int w, int h) : W(w), H(h), S(w / DW), px(size_t(w) * h * 6) { for (size_t i = 0; i < px.size(); i += 6) { px[i] = px[i + 1] = px[i + 2] = 1; px[i + 3] = px[i + 4] = px[i + 5] = 0; } }
static thread_local std::vector<float> SC;  // scratch: v, w, s, q, a

struct StrokeJob : Job {
  std::vector<Pt> p; std::vector<V2> tn; Fude f; float S; float wm, pad; int x0, x1;
  void band(Canvas& c, int a, int b) override {
    const int n = int(p.size()); float mnx = 1e9f, mxx = -1e9f; float R0 = pad;
    for (int i = 0; i + 1 < n; i++) { float w = std::max(p[i].w, p[i + 1].w) * (1 + f.rough) + R0; if (std::max(p[i].y, p[i + 1].y) + w < a || std::min(p[i].y, p[i + 1].y) - w > b) continue; mnx = std::min(mnx, std::min(p[i].x, p[i + 1].x) - w); mxx = std::max(mxx, std::max(p[i].x, p[i + 1].x) + w); }
    int X0 = std::max(0, int(std::floor(mnx))), X1 = std::min(c.W, int(std::ceil(mxx)) + 1); if (X0 >= X1) return; int bw = X1 - X0, bh = b - a; size_t N = size_t(bw) * bh;
    if (SC.size() < N * 6) SC.resize(N * 6); float *V = SC.data(), *WW = V + N, *SS = WW + N, *QQ = SS + N, *AA = QQ + N, *TV = AA + N; for (size_t i = 0; i < N; i++) V[i] = 1e9f;
    for (int i = 0; i + 1 < n; i++) {
      const Pt &A = p[i], &B = p[i + 1]; float w = std::max(A.w, B.w) * (1 + f.rough) + R0; float ex = std::max(B.x, A.x) + w, ix = std::min(A.x, B.x) - w; int ya = std::max(a, int(std::floor(std::min(A.y, B.y) - w))), yb = std::min(b, int(std::ceil(std::max(A.y, B.y) + w)) + 1); if (ya >= yb) continue;
      V2 tA = tn[i], tB = tn[i + 1]; float dx = B.x - A.x, dy = B.y - A.y, L = std::sqrt(dx * dx + dy * dy); if (L < 1e-5f) continue; float ux = dx / L, uy = dy / L; bool first = i == 0, last = i + 2 == n; float ext = w * 1.02f + 1;
      for (int y = ya; y < yb; y++) {
        float py = y + .5f, lo = ix, hi = ex;  // x-range: |perp| <= w and -ext <= along <= L+ext
        float ry = py - A.y; if (std::fabs(uy) > 1e-4f) { float c0 = (ry * ux - w * 1.5f) / uy, c1 = (ry * ux + w * 1.5f) / uy; if (c0 > c1) std::swap(c0, c1); lo = std::max(lo, A.x + c0); hi = std::min(hi, A.x + c1); }
        if (std::fabs(ux) > 1e-4f) { float c0 = (-ext - ry * uy) / ux, c1 = (L + ext - ry * uy) / ux; if (c0 > c1) std::swap(c0, c1); lo = std::max(lo, A.x + c0); hi = std::min(hi, A.x + c1); }
        int xa = std::max(X0, int(std::floor(lo))), xb = std::min(X1, int(std::ceil(hi)) + 1); size_t row = size_t(y - a) * bw - X0;
        for (int x = xa; x < xb; x++) {
          float qx = x + .5f - A.x, qy = ry; float da = qx * tA.x + qy * tA.y, db = (B.x - x - .5f) * tB.x + (B.y - py) * tB.y; float t, d;
          if (da < 0) { if (!first) continue; t = 0; if (f.capIn <= .01f) { if (da < -1) continue; } }
          else if (db < 0) { if (!last) continue; t = 1; if (f.capOut <= .01f) { if (db < -1) continue; } }
          else { float q = da + db; if (q < 1e-6f) continue; t = da / q; }
          float cx = qx - dx * t, cy = qy - dy * t, nx = tA.x + (tB.x - tA.x) * t, ny = tA.y + (tB.y - tA.y) * t; float side = nx * cy - ny * cx;
          float ss = A.s + (B.s - A.s) * t;
          if (da < 0 && f.capIn > .01f) { float al = da / f.capIn; d = std::sqrt(side * side + al * al); ss += da / std::max(1.f, wm); } else if (t == 1 && db < 0 && f.capOut > .01f) { float al = db / f.capOut; d = std::sqrt(side * side + al * al); ss -= db / std::max(1.f, wm); } else d = std::sqrt(cx * cx + cy * cy);
          float ww = A.w + (B.w - A.w) * t; if (d > ww * (1 + f.rough) + R0) continue; size_t k = row + x; if (d < V[k]) { V[k] = d; TV[k] = side; WW[k] = ww; SS[k] = ss; QQ[k] = A.q + (B.q - A.q) * t; AA[k] = A.a + (B.a - A.a) * t; }
        }
      }
    }
    // ---- shade
    const float sdx = (f.seed * 97u & 1023) + .37f, sdy = (f.seed * 57u & 1023) + .71f; const float stre = 64 / f.streak; const float bl = f.bleed * S;
    for (int y = a; y < b; y++) { size_t row = size_t(y - a) * bw; float* o = c.at(X0, y);
      for (int x = 0; x < bw; x++, o += 6) {
        float dd = V[row + x]; if (dd > 1e8f) continue; float d = TV[row + x]; float w = WW[row + x], s = SS[row + x], q = QQ[row + x], aa = AA[row + x]; float thin = 1; if (w < .6f) { thin = std::max(0.f, w / .6f); w = .6f; }
        float v = d / w, sgn = v < 0 ? -1.f : 1.f; float av = std::min(1.5f, dd / w); float e = 1; bool big = w > 2.5f;
        if (big && f.rough > 0) e += smooth(0, .4f, std::fabs(v)) * f.rough * 2 * (T_CL.at(s * 26 + sdx + (sgn > 0 ? 311.f : 0.f), sdy * 3, 0) - .5f) + f.rough * .7f * (T_CL.at(s * 120 + sdx, sdy + (sgn > 0 ? 511.f : 0.f), std::max(0.f, std::log2(120 / w))) - .5f);
        float dp = (e - av) * w; if (dp < -.5f - bl) continue;
        float cov = f.soft > 0 ? smooth(0, f.soft * w + 1, dp + .5f) : clampf(dp + .5f);
        float B = .5f, To = .5f; float D = clampf(f.dry + 1.12f * (1 - q)); float cv = clampf(v, -1.2f, 1.2f);
        if (big) { float lb = std::log2(std::max(1.f, f.hairs * 4 / w)); B = T_BR.at(s * stre + sdx, cv * f.hairs * 4 + sdy, lb); 
          if (D > .004f || f.edgeDry > 0) { float lt = std::log2(std::max(1.f, f.tk / w)); To = T_TO.at(s * f.tk + sdx, cv * f.tk + sdy, lt);
            float De = clampf(D + f.edgeDry * av * av * av * av * (.06f + D * 1.2f)); float t = f.tooth * (.35f + .65f * smooth(0, .5f, D)); float bb = ((1 - t) * B + t * To - .5f) / std::sqrt((1 - t) * (1 - t) + t * t) + .5f; float ep = .045f + .10f * std::min(lb, 3.f); De = De * (1 + 2 * ep) - ep; cov *= smooth(De - ep, De + ep, bb); }
        } else cov *= 1 - D * D;
        // gradient across the loaded brush
        float m = 1; float gv = clampf(v * .5f + .5f); if (f.grad > 0) m = 1 - f.grad * std::pow(gv, f.gradPow); else if (f.grad < 0) m = 1 + f.grad * std::pow(1 - gv, f.gradPow); if (f.hollow > 0) m *= 1 - f.hollow * (1 - std::pow(av, 2.2f));
        float wet = 1 - D; if (big) { if (f.pool > 0) m *= 1 + f.pool * 2.2f * (T_CL.at(s * 34 + sdy, v * 40 + sdx, std::max(0.f, std::log2(40 / w))) - .5f); m *= 1 + .34f * (B - .5f) * (1 + D); if (f.rim > 0) { float rw = std::max(1.1f * S, .05f * w); m += f.rim * wet * fexp(-std::max(0.f, dp) / rw); } }
        if (bl > 0) { float r = bl * (.15f + 1.35f * T_CL.at(x * .8f / S + X0 * .8f / S, y * .8f / S, 0)); float cb = dp > 0 ? fexp(-dp / (.4f * r + .5f)) : clampf(1 + dp / r); cov += (1 - cov) * cb * cb * .8f * std::pow(wet, 5.f); }
        if (f.headS < 1e8f || f.tailS0 > -1e8f || f.endS0 < 1e8f) { float hn = f.jag > 0 ? (T_BR.at(sdy * 5, cv * f.hairs * 4 + sdy, std::max(0.f, std::log2(f.hairs * 4 / w))) - .5f) * f.jag : 0; float pw = std::max(1.f, wm * .5f); if (f.headS < 1e8f) { float z = f.headS - s; cov *= clampf((z + hn) * pw + .5f); if (f.fresh > 0) m *= 1 + f.fresh * fexp(-std::max(0.f, z) / f.freshLen); } if (f.tailS0 > -1e8f) { float z = s - f.tailS0; cov *= smooth(-.02f, .5f + .4f * f.jag, z + 2.2f * hn + .4f * (To - .5f)); } if (f.endS0 < 1e8f) { float z = f.endS0 - s; cov *= smooth(-.02f, .5f + .4f * f.jag, z + 2.2f * hn + .4f * (To - .5f)); } }
        if (f.slant != 0) cov *= clampf((s + .5f - f.slant * v - .3f * (B - .5f)) * w * .7f + .5f);
        if (cov <= .002f) continue; float od = f.dens * aa * m * thin * (.62f + .38f * clampf(q));
        if (f.mode == STAIN) { float z = od * cov; float r = fexp(-f.ink.k[0] * z), g = fexp(-f.ink.k[1] * z), bb = fexp(-f.ink.k[2] * z); o[0] *= r; o[1] *= g; o[2] *= bb; o[3] *= r; o[4] *= g; o[5] *= bb;
          if (f.sheen > 0 && f.headS < 1e8f) { float hz = std::max(0.f, f.headS - s); float hl = f.sheen * cov * wet * fexp(-hz / f.freshLen) * (.25f + 1.5f * smooth(.35f, .95f, B)) * fexp(-(v + .38f) * (v + .38f) * 9.f); o[3] += hl * .60f; o[4] += hl * .64f; o[5] += hl * .68f; } }
        else if (f.mode == BODY) { float al = clampf(cov * od), k = 1 - al, tx = 1 + .10f * (To - .5f) + .08f * (B - .5f); o[0] *= k; o[1] *= k; o[2] *= k; o[3] = o[3] * k + f.body.r * al * tx; o[4] = o[4] * k + f.body.g * al * tx; o[5] = o[5] * k + f.body.b * al * tx; }
        else { float al = clampf(cov * aa * thin * f.dens), k = 1 - al; float z = 0;
          if (f.shade > 0) z += f.shade * m * (.75f + .5f * (B - .5f)); if (f.line > 0) { float ln = f.line * S * (.10f + 1.6f * T_CL.at(s * 22 + sdx, sgn > 0 ? sdy : sdy + 377, 0)) * smooth(-.1f, .45f, q); if (f.lineSide != 0) ln *= .16f + .84f * smooth(-.55f, .35f, v * f.lineSide); float lc = clampf(ln * .5f - std::fabs(dp - ln * .5f) + .5f); z = z * (1 - lc) + f.lineDens * lc; }
          static const float GO[3] = {.988f, .980f, .958f}; float wh = f.white; for (int j = 0; j < 3; j++) { float e = z > 0 ? fexp(-f.ink.k[j] * z * al) : 1.f; o[j] = (o[j] * k + al * (1 - wh)) * e; o[3 + j] = (o[3 + j] * k + al * wh * GO[j]) * e; } }
      } }
  }
};
void Canvas::stroke(std::vector<Pt> q, const Fude& f) {
  std::vector<Pt> p; p.reserve(q.size()); for (size_t i = 0; i < q.size(); i++) { if (!p.empty()) { float d = std::hypot(q[i].x - p.back().x, q[i].y - p.back().y); float mn = clampf(.10f * std::max(q[i].w, p.back().w), .8f, 6.f); if (d < mn) { if (i + 1 == q.size() && p.size() > 1 && d > 1e-3f) p.back() = q[i]; continue; } } p.push_back(q[i]); }
  if (p.size() == 1) { Pt a = p[0]; a.x += .02f; p.push_back(a); } if (p.size() < 2) return;
  auto j = std::make_unique<StrokeJob>(); j->f = f; j->S = S; j->pad = 1.5f + f.bleed * S * 1.8f; float x0 = 1e9f, y0 = 1e9f, x1 = -1e9f, y1 = -1e9f, wm = 0; for (auto& a : p) { float w = a.w * (1 + f.rough) + j->pad; x0 = std::min(x0, a.x - w); y0 = std::min(y0, a.y - w); x1 = std::max(x1, a.x + w); y1 = std::max(y1, a.y + w); wm = std::max(wm, a.w); }
  if (x1 < 0 || y1 < 0 || x0 > W || y0 > H || !(x1 - x0 < 1e7f)) return; j->wm = wm; j->y0 = std::max(0, int(y0)); j->y1 = std::min(H, int(y1) + 2);
  int n = int(p.size()); j->tn.resize(n); for (int i = 0; i < n; i++) { V2 a{0, 0}; if (i) a = a + norm(V2{p[i].x - p[i - 1].x, p[i].y - p[i - 1].y}); if (i + 1 < n) a = a + norm(V2{p[i + 1].x - p[i].x, p[i + 1].y - p[i].y}); if (dot(a, a) < 1e-3f) a = i + 1 < n ? norm(V2{p[i + 1].x - p[i].x, p[i + 1].y - p[i].y}) : j->tn[i - 1]; j->tn[i] = norm(a); }
  j->p = std::move(p); jobs.push_back(std::move(j));
}
struct FieldJob : Job { int x0, x1, step; Fude f; std::function<float(float, float)> fn; float S;
  void band(Canvas& c, int a, int b) override {
    a = std::max(a, y0); b = std::min(b, y1); if (a >= b) return; int st = step, X0 = x0 / st, X1 = (x1 - 1) / st + 2, nx = X1 - X0 + 1; int Y0 = a / st, Y1 = (b - 1) / st + 2; std::vector<float> r0(nx), r1(nx); int cur = -1;
    auto row = [&](int j, std::vector<float>& r) { for (int i = 0; i < nx; i++) r[i] = fn((X0 + i) * st / S, j * st / S); };
    for (int y = a; y < b; y++) { int j = y / st; if (j != cur) { if (j == cur + 1 && cur >= 0) std::swap(r0, r1); else row(j, r0); row(j + 1, r1); cur = j; } float fy = float(y - j * st) / st; float* o = c.at(x0, y);
      for (int x = x0; x < x1; x++, o += 6) { int i = x / st - X0; float fx = float(x - (i + X0) * st) / st; float v = lerp(lerp(r0[i], r0[i + 1], fx), lerp(r1[i], r1[i + 1], fx), fy); if (v <= .0015f) continue;
        if (f.mode == STAIN) { v *= f.dens; float r = fexp(-f.ink.k[0] * v), g = fexp(-f.ink.k[1] * v), bb = fexp(-f.ink.k[2] * v); o[0] *= r; o[1] *= g; o[2] *= bb; o[3] *= r; o[4] *= g; o[5] *= bb; }
        else { float al = clampf(v * f.dens), k = 1 - al; if (f.mode == RESERVE) { o[0] = o[0] * k + al; o[1] = o[1] * k + al; o[2] = o[2] * k + al; o[3] *= k; o[4] *= k; o[5] *= k; } else { o[0] *= k; o[1] *= k; o[2] *= k; o[3] = o[3] * k + f.body.r * al; o[4] = o[4] * k + f.body.g * al; o[5] = o[5] * k + f.body.b * al; } } } }
  } };
void Canvas::field(float X0, float Y0, float X1, float Y1, int step, const Fude& f, std::function<float(float, float)> fn) {
  auto j = std::make_unique<FieldJob>(); j->x0 = std::max(0, int(X0 * S)); j->x1 = std::min(W, int(std::ceil(X1 * S))); j->y0 = std::max(0, int(Y0 * S)); j->y1 = std::min(H, int(std::ceil(Y1 * S))); if (j->x0 >= j->x1 || j->y0 >= j->y1) return; j->step = std::max(1, int(step * S + .5f)); j->f = f; j->fn = std::move(fn); j->S = S; jobs.push_back(std::move(j));
}
void Canvas::flush() {
  const int BH = 48; int nb = (H + BH - 1) / BH; int th = threads > 0 ? threads : omp_get_max_threads();
#pragma omp parallel for schedule(dynamic, 1) num_threads(th)
  for (int k = 0; k < nb; k++) { int a = k * BH, b = std::min(H, a + BH); for (auto& j : jobs) if (j->y0 < b && j->y1 > a) j->band(*this, a, b); }
  jobs.clear();
}
void Canvas::clear() { jobs.clear(); int th = threads > 0 ? threads : omp_get_max_threads();
#pragma omp parallel for schedule(static) num_threads(th)
  for (int y = 0; y < H; y++) { float* p = at(0, y); for (int x = 0; x < W; x++, p += 6) { p[0] = p[1] = p[2] = 1; p[3] = p[4] = p[5] = 0; } } }
void Canvas::develop(std::vector<float>& acc, float wt, float vig) {
  if (acc.size() != size_t(W) * H * 3) acc.assign(size_t(W) * H * 3, 0.f); int th = threads > 0 ? threads : omp_get_max_threads();
#pragma omp parallel for schedule(static) num_threads(th)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float X = (x + .5f) / S, Y = (y + .5f) / S, p[3]; paperAt(*this, X, Y, p); const float* o = at(x, y); float r2 = ((X - 960) * (X - 960) * .8f + (Y - 540) * (Y - 540)) / (960.f * 960); float vg = 1 - vig * .085f * smooth(.25f, 1.3f, r2);
      float* q = &acc[(size_t(y) * W + x) * 3]; for (int j = 0; j < 3; j++) q[j] += wt * (p[j] * o[j] + o[3 + j]) * vg * gain[j]; }
}
void quantise(const std::vector<float>& a, int W, int H, std::vector<uint8_t>& rgb) {
  rgb.resize(a.size());
#pragma omp parallel for schedule(static)
  for (int y = 0; y < H; y++) for (int x = 0; x < W; x++) { float n = (hashf(x, y, 5) - .5f) + (hashf(x, y, 9) - .5f); size_t i = (size_t(y) * W + x) * 3; for (int j = 0; j < 3; j++) rgb[i + j] = uint8_t(clampf(a[i + j] * 255 + .5f + n * .5f, 0, 255)); }
}
void Canvas::finish(std::vector<uint8_t>& rgb, float vig) { std::vector<float> a; develop(a, 1, vig); quantise(a, W, H, rgb); }
// ------------------------------------------------------------------------------------------ authoring
Ks spline(const Ks& c, int sub) { int n = int(c.size()); if (n < 3) { if (n < 2) return c; Ks o; for (int j = 0; j <= sub; j++) { float t = float(j) / sub, e = t; o.push_back({lerp(c[0].x, c[1].x, t), lerp(c[0].y, c[1].y, t), lerp(c[0].w, c[1].w, e), lerp(c[0].q, c[1].q, t), lerp(c[0].a, c[1].a, t)}); } return o; }
  Ks o; auto cr = [](float a, float b, float c, float d, float t) { float t2 = t * t, t3 = t2 * t; return .5f * (a * (-t3 + 2 * t2 - t) + b * (3 * t3 - 5 * t2 + 2) + c * (-3 * t3 + 4 * t2 + t) + d * (t3 - t2)); };
  for (int i = 0; i + 1 < n; i++) { K a = i ? c[i - 1] : K{2 * c[0].x - c[1].x, 2 * c[0].y - c[1].y, c[0].w}, b = c[i], d = c[i + 1], e = i + 2 < n ? c[i + 2] : K{2 * d.x - b.x, 2 * d.y - b.y, d.w}; for (int j = 0; j < sub; j++) { float t = float(j) / sub, m = t * t * (3 - 2 * t); o.push_back({cr(a.x, b.x, d.x, e.x, t), cr(a.y, b.y, d.y, e.y, t), lerp(b.w, d.w, m), lerp(b.q, d.q, t), lerp(b.a, d.a, t)}); } } o.push_back(c[n - 1]); return o; }
Rs spline3(const Rs& c, int sub) { int n = int(c.size()); if (n < 2) return c; Rs o; auto cr = [](V3 a, V3 b, V3 c, V3 d, float t) { float t2 = t * t, t3 = t2 * t; return (a * (-t3 + 2 * t2 - t) + b * (3 * t3 - 5 * t2 + 2) + c * (-3 * t3 + 4 * t2 + t) + d * (t3 - t2)) * .5f; };
  for (int i = 0; i + 1 < n; i++) { V3 a = i ? c[i - 1].p : c[0].p * 2 - c[1].p, d = i + 2 < n ? c[i + 2].p : c[n - 1].p * 2 - c[n - 2].p; const R3 &b = c[i], &e = c[i + 1]; for (int j = 0; j < sub; j++) { float t = float(j) / sub, m = t * t * (3 - 2 * t); o.push_back({cr(a, b.p, e.p, d, t), lerp(b.w, e.w, m), lerp(b.q, e.q, t), lerp(b.a, e.a, t), lerp(b.side, e.side, t)}); } } o.push_back(c[n - 1]); return o; }
void Cam::set() { float cy = std::cos(yaw), sy = std::sin(yaw), cp = std::cos(pitch), sp = std::sin(pitch); F = {sy * cp, sp, cy * cp}; V3 r{cy, 0, -sy}, u{-sy * sp, cp, -cy * sp}; float c = std::cos(roll), s = std::sin(roll); R = r * c + u * s; U = u * c - r * s; }
static void emit(Canvas& c, std::vector<Pt>& o, Fude f, float tot, float u1, float u0) {
  if (o.size() < 2) return; if (u1 < 1) {   // the head of a stroke under way: a blunt wet front into which the bristles run straight
    const float cap = .55f; float h = std::max(.02f, u1 * tot); float g = std::sqrt(clampf(h / (cap * 1.8f))); float cut = std::max(.012f, h - cap * g); std::vector<Pt> r;
    for (size_t i = 0; i < o.size(); i++) { if (o[i].s < cut) r.push_back(o[i]); else { const Pt &a = o[i ? i - 1 : 0], &b = o[i]; float t = clampf((cut - a.s) / std::max(1e-5f, b.s - a.s)); if (i) r.push_back({lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.w, b.w, t), cut, lerp(a.q, b.q, t), lerp(a.a, b.a, t)}); break; } }
    if (r.size() < 2) return; for (auto& a : r) a.w *= g; f.headS = h + .25f * f.jag; f.capOut = cap; f.capIn = lerp(cap, f.capIn, g); o = std::move(r); }
  if (u0 > 0) f.tailS0 = u0 * (tot + 1.5f) - .6f; c.stroke(std::move(o), f);
}
void draw2(Canvas& c, const Ks& k, Fude f, float u1, float u0) {
  if (u1 <= 0 || u0 >= 1 || k.size() < 2) return; std::vector<Pt> o; o.reserve(k.size()); float wr = 1e-4f; for (auto& a : k) wr = std::max(wr, a.w); float s = 0; for (size_t i = 0; i < k.size(); i++) { if (i) s += std::hypot(k[i].x - k[i - 1].x, k[i].y - k[i - 1].y) / wr; o.push_back({k[i].x * c.S, k[i].y * c.S, k[i].w * c.S, s, k[i].q, k[i].a}); } emit(c, o, f, s, u1, u0);
}
void drawSplit(Canvas& c, const Ks& k, Fude f, float a, float b) {
  if (b <= a) return; std::vector<Pt> o; float wr = 1e-4f; for (auto& q : k) wr = std::max(wr, q.w); float s = 0; for (size_t i = 0; i < k.size(); i++) { if (i) s += std::hypot(k[i].x - k[i - 1].x, k[i].y - k[i - 1].y) / wr; o.push_back({k[i].x * c.S, k[i].y * c.S, k[i].w * c.S, s, k[i].q, k[i].a}); }
  if (a > 0) f.tailS0 = a * (s + 1.5f) - .6f; if (b < 1) f.endS0 = b * (s + 1.5f) - .6f; c.stroke(std::move(o), f);
}
void draw3(Canvas& c, const Cam& cam, const Rs& r, Fude f, float u1, float u0, float fog) {
  if (u1 <= 0 || u0 >= 1 || r.size() < 2) return; std::vector<Pt> o; o.reserve(r.size()); float wr = 1e-6f; for (auto& a : r) wr = std::max(wr, a.w); float s = 0; bool any = false;
  for (size_t i = 0; i < r.size(); i++) { if (i) s += len(r[i].p - r[i - 1].p) / wr; float x, y, z; if (!cam.proj(r[i].p, x, y, z)) { if (o.size() > 1) break; o.clear(); continue; } float w = cam.f / z * r[i].w; float sl = dot(r[i].side, r[i].side); if (sl > .01f) { V3 e = r[i].side * (1 / std::sqrt(sl)); V3 vd = norm(r[i].p - cam.p); float al = dot(e, vd); w *= std::max(.10f, std::sqrt(std::max(0.f, 1 - al * al))); } o.push_back({x * c.S, y * c.S, std::min(w * c.S, 9000.f), s, r[i].q, r[i].a}); any = true; }
  if (!any) return; f.dens *= fog; emit(c, o, f, s, u1, u0);
}
bool writePNG8(const std::string& path, int w, int h, const uint8_t* rgb) {
  std::vector<uint8_t> raw((size_t(w) * 3 + 1) * h); for (int y = 0; y < h; y++) { uint8_t* r = &raw[(size_t(w) * 3 + 1) * y]; r[0] = 1; const uint8_t* s = rgb + size_t(w) * 3 * y; for (int x = 0; x < w * 3; x++) r[1 + x] = s[x] - (x >= 3 ? s[x - 3] : 0); }
  uLongf cl = compressBound(raw.size()); std::vector<uint8_t> cmp(cl); compress2(cmp.data(), &cl, raw.data(), raw.size(), 3); FILE* f = fopen(path.c_str(), "wb"); if (!f) return false; auto be = [](uint8_t* p, uint32_t v) { p[0] = v >> 24; p[1] = v >> 16; p[2] = v >> 8; p[3] = v; };
  auto chunk = [&](const char* t, const uint8_t* d, uint32_t n) { uint8_t b[8]; be(b, n); memcpy(b + 4, t, 4); fwrite(b, 1, 8, f); if (n) fwrite(d, 1, n, f); uint32_t c = crc32(0, (const Bytef*)t, 4); if (n) c = crc32(c, d, n); be(b, c); fwrite(b, 1, 4, f); };
  fwrite("\x89PNG\r\n\x1a\n", 1, 8, f); uint8_t ih[13]; be(ih, w); be(ih + 4, h); ih[8] = 8; ih[9] = 2; ih[10] = ih[11] = ih[12] = 0; chunk("IHDR", ih, 13); chunk("IDAT", cmp.data(), cl); chunk("IEND", nullptr, 0); fclose(f); return true;
}
}  // namespace fude
