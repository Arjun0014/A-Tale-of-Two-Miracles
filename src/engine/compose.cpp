#include "compose.h"
#include <immintrin.h>
#include <omp.h>
namespace sumi {
View::View(const Cam& c_, int W_, int H_) : c(c_), W(W_), H(H_) {
  k = W / 1920.f; F = FOCAL * k; cx = W * .5f + c.sx * k; cy = H * .5f + c.sy * k; float h = FOCAL / c.z; float cp = std::cos(c.pitch), sp = std::sin(c.pitch);
  N = {0, -sp, -cp}; D = {0, cp, -sp}; R = {1, 0, 0}; auto yw = [&](V3 v) { V2 q = rot({v.x, v.y}, c.yaw); return V3{q.x, q.y, v.z}; }; N = yw(N); D = yw(D); R = yw(R);
  float cr_ = std::cos(c.roll), sr = std::sin(c.roll); V3 r2 = R * cr_ + D * sr, d2 = D * cr_ - R * sr; R = r2; D = d2; P = V3{c.x, c.y, 0} - N * h;
}
BBox View::bounds(float e, float m) const { BBox b{1e9f, 1e9f, -1e9f, -1e9f}; float us[3] = {-m, W * .5f, W + m}, vs[3] = {-m, H * .5f, H + m}; for (float u : us) for (float v : vs) { V2 o; if (!onPlane(u, v, e, o)) { o = {c.x + (u < 1 ? -1 : 1) * 9000.f, c.y - 9000.f}; } b.x0 = std::min(b.x0, o.x); b.x1 = std::max(b.x1, o.x); b.y0 = std::min(b.y0, o.y); b.y1 = std::max(b.y1, o.y); } return b; }
Cam lerpCam(const Cam& a, const Cam& b, float t) { return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), std::exp(lerp(std::log(a.z), std::log(b.z), t)), lerp(a.pitch, b.pitch, t), lerp(a.yaw, b.yaw, t), lerp(a.roll, b.roll, t), lerp(a.sx, b.sx, t), lerp(a.sy, b.sy, t)}; }

// ------------------------------------------------------------------------------------ paper
constexpr int PN = 1024; static std::vector<float> PS, PT, PF, PQ;   // PQ: shade, tooth, fleck, 0 interleaved
static float per(float x, float y, float f, uint32_t s) { float u = x / PN, v = y / PN; return lerp(lerp(gn(u * f, v * f, s), gn((u - 1) * f, v * f, s), u), lerp(gn(u * f, (v - 1) * f, s), gn((u - 1) * f, (v - 1) * f, s), u), v); }
void initPaper() {
  if (!PS.empty()) return; std::vector<float> H(PN * PN), F(PN * PN, 0), K(PN * PN, 0);
#pragma omp parallel for
  for (int y = 0; y < PN; y++) for (int x = 0; x < PN; x++) H[y * PN + x] = .55f * per(x, y, 9, 1) + .5f * per(x, y, 37, 2) + .55f * per(x, y, 120, 3) + .5f * per(x, y, 300, 4);
  Rng r(4242); for (int i = 0; i < 5200; i++) {  // long kozo fibres, felted in all directions with a slight horizontal lay
    float x = r.r(0, PN), y = r.r(0, PN), a = r.g() * 1.5f + (r.chance(.25f) ? 1.5f : 0), L = r.r(14, 120) * (r.chance(.1f) ? 2.2f : 1), c = r.g() * .03f, h = r.r(.1f, .55f) * (r.chance(.42f) ? -1 : 1), wd = r.chance(.12f) ? 1.6f : .8f;
    for (float s = 0; s < L; s += .5f) { x += std::cos(a) * .5f; y += std::sin(a) * .5f; a += c * .5f + r.g() * .035f; float e = std::min(1.f, std::min(s, L - s) / 9); int xi = int(std::floor(x)), yi = int(std::floor(y)); for (int j = -1; j <= 2; j++) for (int k = -1; k <= 2; k++) { float d = std::hypot(xi + k - x, yi + j - y); float w = clampf(wd + .5f - d); if (w > 0) { int id = ((yi + j) & (PN - 1)) * PN + ((xi + k) & (PN - 1)); F[id] += h * w * e * .40f; } } } }
  for (int i = 0; i < 90; i++) { float x = r.r(0, PN), y = r.r(0, PN), a = r.r(0, 6.28f), L = r.r(2, 11), q = r.r(.25f, .9f); for (float s = 0; s < L; s += .5f) { x += std::cos(a) * .5f; y += std::sin(a) * .5f; a += r.g() * .1f; for (int j = -1; j <= 1; j++) for (int k = -1; k <= 1; k++) { int id = ((int(y) + j) & (PN - 1)) * PN + ((int(x) + k) & (PN - 1)); K[id] = std::max(K[id], q * (j == 0 && k == 0 ? 1.f : .35f)); } } }  // bark inclusions
  PS.resize(PN * PN); PT.resize(PN * PN); PF = K; auto h = [&](int x, int y) { int id = (y & (PN - 1)) * PN + (x & (PN - 1)); return H[id] + F[id] * .42f; };
#pragma omp parallel for
  for (int y = 0; y < PN; y++) for (int x = 0; x < PN; x++) { float gx = h(x + 1, y) - h(x - 1, y), gy = h(x, y + 1) - h(x, y - 1); int id = y * PN + x; PS[id] = clampf((gx * .55f + gy * .8f) * .5f, -1, 1) * .055f + h(x, y) * .018f; PT[id] = clampf(.5f + h(x, y) * .55f); }
  std::vector<float> q(size_t(PN) * PN * 4); for (int i = 0; i < PN * PN; i++) { q[i * 4] = PS[i]; q[i * 4 + 1] = PT[i] - .5f; q[i * 4 + 2] = PF[i]; q[i * 4 + 3] = 0; } PQ.swap(q);
}
static inline float samp(const std::vector<float>& T, float x, float y) { float fx = std::floor(x), fy = std::floor(y); int ix = int(fx), iy = int(fy); x -= fx; y -= fy; auto g = [&](int a, int b) { return T[(b & (PN - 1)) * PN + (a & (PN - 1))]; }; return lerp(lerp(g(ix, iy), g(ix + 1, iy), x), lerp(g(ix, iy + 1), g(ix + 1, iy + 1), x), y); }
struct PaperOct { int o[2]; float w[2], s[2], c[2], sn[2], ox[2], oy[2], n; };   // which octaves of the sheet are visible at this magnification
static PaperOct paperOct(float zoom) {
  PaperOct q; float l = std::log2(std::max(zoom, 1e-4f)); float f = std::floor(l), t = l - f; int k = int(f); q.w[1] = smooth(0, 1, t); q.w[0] = 1 - q.w[1]; q.n = 1 / std::sqrt(q.w[0] * q.w[0] + q.w[1] * q.w[1]);
  for (int j = 0; j < 2; j++) { int o = k + j; q.o[j] = o; q.s[j] = std::exp2(float(o)); float a = o * 1.94f; a -= std::floor(a / .6f) * .6f; q.c[j] = std::cos(a); q.sn[j] = std::sin(a); q.ox[j] = hashf(uint32_t(o + 50), 1) * PN; q.oy[j] = hashf(uint32_t(o + 50), 2) * PN; }
  return q;
}
static inline void paperSample(V2 w, const PaperOct& q, float& shade, float& tooth, float& fleck) {
  __m128 acc = _mm_setzero_ps(); for (int j = 0; j < 2; j++) { if (q.w[j] < .001f) continue; float X = w.x * q.s[j], Y = w.y * q.s[j]; float x = X * q.c[j] - Y * q.sn[j] + q.ox[j], y = X * q.sn[j] + Y * q.c[j] + q.oy[j]; float fx = std::floor(x), fy = std::floor(y); int ix = int(fx) & (PN - 1), iy = int(fy) & (PN - 1), ix1 = (ix + 1) & (PN - 1), iy1 = (iy + 1) & (PN - 1); x -= fx; y -= fy; const float* P = PQ.data(); __m128 a = _mm_loadu_ps(P + (size_t(iy) * PN + ix) * 4), b = _mm_loadu_ps(P + (size_t(iy) * PN + ix1) * 4), c = _mm_loadu_ps(P + (size_t(iy1) * PN + ix) * 4), d = _mm_loadu_ps(P + (size_t(iy1) * PN + ix1) * 4); __m128 tx = _mm_set1_ps(x); a = _mm_fmadd_ps(_mm_sub_ps(b, a), tx, a); c = _mm_fmadd_ps(_mm_sub_ps(d, c), tx, c); a = _mm_fmadd_ps(_mm_sub_ps(c, a), _mm_set1_ps(y), a); acc = _mm_fmadd_ps(a, _mm_set1_ps(q.w[j]), acc); }
  alignas(16) float r[4]; _mm_store_ps(r, acc); shade = r[0] * q.n; tooth = clampf(.5f + r[1] * q.n); fleck = r[2];
}
void paperAt(V2 w, float zoom, float& shade, float& tooth, float& fleck) { paperSample(w, paperOct(zoom), shade, tooth, fleck); }
// ------------------------------------------------------------------------------------ sampling
static inline __m256 fetch(const uint16_t* p) { return _mm256_cvtepi32_ps(_mm256_cvtepu16_epi32(_mm_loadu_si128((const __m128i*)p))); }
static inline bool sampleLevel(const Sheet::Level& L, float x, float y, __m256& o) {
  x -= .5f; y -= .5f; float fx = std::floor(x), fy = std::floor(y); int ix = int(fx), iy = int(fy); if (ix < 0 || iy < 0 || ix + 1 >= L.w || iy + 1 >= L.h) return false;
  if (!L.occ[(iy >> 5) * L.ow + (ix >> 5)] && !L.occ[((iy + 1) >> 5) * L.ow + ((ix + 1) >> 5)] && !L.occ[(iy >> 5) * L.ow + ((ix + 1) >> 5)] && !L.occ[((iy + 1) >> 5) * L.ow + (ix >> 5)]) return false;
  x -= fx; y -= fy; const uint16_t* p = L.px + (size_t(iy) * L.w + ix) * 8; __m256 wx = _mm256_set1_ps(x), wy = _mm256_set1_ps(y); __m256 a = fetch(p), b = fetch(p + 8), c = fetch(p + size_t(L.w) * 8), d = fetch(p + size_t(L.w) * 8 + 8);
  a = _mm256_fmadd_ps(_mm256_sub_ps(b, a), wx, a); c = _mm256_fmadd_ps(_mm256_sub_ps(d, c), wx, c); o = _mm256_mul_ps(_mm256_fmadd_ps(_mm256_sub_ps(c, a), wy, a), _mm256_set1_ps(1.f / 65535)); return true;
}
struct Acc { float t[3], c[3], g; };
void renderScene(const Scene& s, int W, int H, float* out) {
  initPaper(); static const float JX[8] = {.125f, .625f, -.125f, .375f, -.375f, .25f, -.25f, .0f}, JY[8] = {-.375f, .125f, .375f, -.125f, .0f, -.25f, .25f, .45f}; int sub = std::max(1, s.sub);
  std::vector<View> views; for (int j = 0; j < sub; j++) { float dt = sub > 1 ? ((j + .5f) / sub - .5f) * s.shutter / 24.f : 0; views.emplace_back(s.cam(s.t + dt), W, H); views.back().sub = j; }
  std::fill(out, out + size_t(W) * H * 3, 0.f); const int BH = 24; int bands = (H + BH - 1) / BH; const __m256 ident = _mm256_setr_ps(1, 1, 1, 0, 0, 0, 0, 0);
#pragma omp parallel num_threads(s.threads > 0 ? s.threads : omp_get_max_threads())
  {
    std::vector<Acc> acc(W); std::vector<float> X(W), Y(W), M(W); std::vector<uint8_t> ok(W); std::vector<V2> gA, gB; std::vector<float> mA, mB; std::vector<Px> pA, pB;
#pragma omp for schedule(dynamic, 1)
    for (int b = 0; b < bands; b++) for (int j = 0; j < sub; j++) {
      const View& v = views[j]; const bool flat = std::fabs(v.c.pitch) < 1e-5f; const PaperOct po = paperOct(v.F / v.P.z); float jx = sub > 1 ? .5f + (sub <= 4 ? JX[j & 7] : fract(j * .7549f + .13f) - .5f) : .5f, jy = sub > 1 ? .5f + (sub <= 4 ? JY[j & 7] : fract(j * .5698f + .37f) - .5f) : .5f; int y0 = b * BH, y1 = std::min(H, y0 + BH);
      struct LC { bool vis; std::vector<V2> g0, g1; std::vector<float> m0, m1; int gy = -1; std::vector<Px> p0, p1; int py = -1; }; static thread_local std::vector<LC> lc; lc.resize(s.layers.size());
      for (size_t li = 0; li < s.layers.size(); li++) { const Layer& L = s.layers[li]; LC& c = lc[li]; c.gy = c.py = -1; c.vis = L.opac > .002f && (L.onlySub < 0 || L.onlySub == j); if (!c.vis) continue; BBox bb = L.bb; if (L.tex) { if (L.placed) { BBox q{1e9f, 1e9f, -1e9f, -1e9f}; V2 cs[4] = {{L.tex->x0, L.tex->y0}, {L.tex->x1, L.tex->y0}, {L.tex->x1, L.tex->y1}, {L.tex->x0, L.tex->y1}}; for (V2 p : cs) { V2 w = L.place(p); q.x0 = std::min(q.x0, w.x); q.y0 = std::min(q.y0, w.y); q.x1 = std::max(q.x1, w.x); q.y1 = std::max(q.y1, w.y); } bb = q; } else bb = {L.tex->x0, L.tex->y0, L.tex->x1, L.tex->y1}; }
        if (L.elev >= v.P.z * .985f) { c.vis = false; continue; }
        if (bb.x0 > -1e8f) { BBox w{1e9f, 1e9f, -1e9f, -1e9f}; bool all = true; float us[3] = {0, W * .5f, float(W)}, vs[2] = {float(y0) - 1, float(y1) + 1}; for (float u : us) for (float vv : vs) { V2 o; if (!v.onPlane(u, vv, L.elev, o)) { all = false; break; } w.x0 = std::min(w.x0, o.x); w.x1 = std::max(w.x1, o.x); w.y0 = std::min(w.y0, o.y); w.y1 = std::max(w.y1, o.y); } float pad = L.warp ? 60.f / v.zoomAt(L.elev) : 0; if (all && (w.x0 > bb.x1 + pad || w.x1 < bb.x0 - pad || w.y0 > bb.y1 + pad || w.y1 < bb.y0 - pad)) c.vis = false; } }
      for (int y = y0; y < y1; y++) {
        float vv = y + jy; for (int x = 0; x < W; x++) acc[x] = {{1, 1, 1}, {0, 0, 0}, 0}; float* o = out + size_t(y) * W * 3;
        for (size_t li = 0; li < s.layers.size(); li++) {
          const Layer& L = s.layers[li]; LC& c = lc[li]; if (!c.vis) continue;
          V3 d0 = v.ray(jx, vv); float e = L.elev - v.P.z; V3 du = v.R;
          if (L.warp || L.mask) {  // lattice evaluated displacement / mask
            int g = L.grid, gy = y / g, gw = W / g + 2; if (c.gy != gy) { auto ev = [&](int yy, std::vector<V2>& G, std::vector<float>& Mk) { G.assign(gw, {}); Mk.assign(gw, 1); for (int i = 0; i < gw; i++) { V2 p; if (v.onPlane(float(i * g), float(yy * g), L.elev, p)) { if (L.warp) G[i] = L.warp(p); if (L.mask) Mk[i] = L.mask(p); } } }; if (c.gy == gy - 1 && c.gy >= 0) { std::swap(c.g0, c.g1); std::swap(c.m0, c.m1); } else ev(gy, c.g0, c.m0); ev(gy + 1, c.g1, c.m1); c.gy = gy; } }
          if (L.shader) {
            int g = std::max(1, L.step), gy = y / g, gw = W / g + 2; float zm = v.zoomAt(L.elev);
            if (c.py != gy) { auto ev = [&](int yy, std::vector<Px>& G) { G.assign(gw, Px{}); for (int i = 0; i < gw; i++) { V2 p; if (v.onPlane(float(i * g), float(yy * g), L.elev, p) && p.x >= L.bb.x0 && p.x <= L.bb.x1 && p.y >= L.bb.y0 && p.y <= L.bb.y1) G[i] = L.shader(p, zm); } }; if (c.py == gy - 1 && c.py >= 0) std::swap(c.p0, c.p1); else ev(gy, c.p0); ev(gy + 1, c.p1); c.py = gy; }
            float ty = (y + jy - gy * g) / g, ig = 1.f / g; for (int x = 0; x < W; x++) { int gx = x / g; float tx = (x + jx - gx * g) * ig; const Px &a = c.p0[gx], &b_ = c.p0[gx + 1], &cc = c.p1[gx], &d = c.p1[gx + 1]; float w0 = (1 - tx) * (1 - ty), w1 = tx * (1 - ty), w2 = (1 - tx) * ty, w3 = tx * ty; float A = a.a * w0 + b_.a * w1 + cc.a * w2 + d.a * w3; if (A < .0015f) continue; float wa0 = w0 * a.a, wa1 = w1 * b_.a, wa2 = w2 * cc.a, wa3 = w3 * d.a, iA = 1 / A; Pig col{(a.col.r * wa0 + b_.col.r * wa1 + cc.col.r * wa2 + d.col.r * wa3) * iA, (a.col.g * wa0 + b_.col.g * wa1 + cc.col.g * wa2 + d.col.g * wa3) * iA, (a.col.b * wa0 + b_.col.b * wa1 + cc.col.b * wa2 + d.col.b * wa3) * iA}; float body = (a.body * wa0 + b_.body * wa1 + cc.body * wa2 + d.body * wa3) * iA; float op = L.opac; if (L.mask) { int mx = x / L.grid; float ux = float(x) / L.grid - mx, uy = float(y) / L.grid - y / L.grid; op *= lerp(lerp(c.m0[mx], c.m0[mx + 1], ux), lerp(c.m1[mx], c.m1[mx + 1], ux), uy); } A *= op; Acc& q = acc[x];
              if (L.light) { float r = lerp(1, col.r, A), gg = lerp(1, col.g, A), bb = lerp(1, col.b, A); q.t[0] *= r; q.t[1] *= gg; q.t[2] *= bb; q.c[0] *= r; q.c[1] *= gg; q.c[2] *= bb; }
              else { float st = A * (1 - body), bo = clampf(A * body); float cr[3] = {col.r, col.g, col.b}; for (int k = 0; k < 3; k++) { float T = (1 - st * (1 - cr[k])) * (1 - bo); if (T < 0) T = 0; q.t[k] *= T; q.c[k] = q.c[k] * T + cr[k] * bo; } q.g *= 1 - bo; } }
            continue;
          }
          if (!L.tex) continue; const Sheet& S = *L.tex; float isc = S.sc; float dens = L.opac; float invSoft = 1 / std::max(1e-4f, L.soft);
          for (int x = 0; x < W;) {  // blocks of 64 px share a mip level
            int xe = std::min(W, x + 64); float zx = d0.z + du.z * (x + 32), s0 = e / zx; if (zx > -1e-6f || s0 <= 0) { x = xe; continue; } float zoomL = 1 / std::max(1e-6f, s0 * std::sqrt(1.f)); float zs = L.placed ? isc * L.inv.scale() : isc; float lod = clampf(std::log2(zs / zoomL) - .45f + L.bias, 0, float(S.lv.size() - 1)); int l0 = int(lod), l1 = std::min(l0 + 1, int(S.lv.size()) - 1); float lf = lod - l0; if (lf < .06f) l1 = l0; if (lf > .94f) l0 = l1; __m256 lfv = _mm256_set1_ps(lf); const Sheet::Level &A = S.lv[l0], &B = S.lv[l1]; float sA = isc / float(1 << l0), sB = isc / float(1 << l1);
            for (; x < xe; x++) {
              float dz = d0.z + du.z * x, t = e / dz; if (t <= 0) continue; float wx = v.P.x + (d0.x + du.x * x) * t, wy = v.P.y + (d0.y + du.y * x) * t; float op = dens;
              if (L.warp || L.mask) { int g = L.grid, gx = x / g; float ux = float(x) / g - gx, uy = float(y) / g - y / g; if (L.warp) { V2 q = lerp(lerp(c.g0[gx], c.g0[gx + 1], ux), lerp(c.g1[gx], c.g1[gx + 1], ux), uy); wx += q.x; wy += q.y; } if (L.mask) { op *= lerp(lerp(c.m0[gx], c.m0[gx + 1], ux), lerp(c.m1[gx], c.m1[gx + 1], ux), uy); if (op < .002f) continue; } }
              if (L.placed) { V2 q = L.inv({wx, wy}); wx = q.x; wy = q.y; } wx -= S.x0; wy -= S.y0; __m256 p, p2; bool h = sampleLevel(A, wx * sA, wy * sA, p); if (l1 != l0) { bool h2 = sampleLevel(B, wx * sB, wy * sB, p2); if (!h && !h2) continue; if (!h) p = ident; if (!h2) p2 = ident; p = _mm256_fmadd_ps(_mm256_sub_ps(p2, p), lfv, p); } else if (!h) continue;
              alignas(32) float q[8]; _mm256_store_ps(q, p); float vis = op; float wetk = 0; if (L.reveal) { float k = (L.tau - q[6]) * invSoft; if (k <= 0) continue; float vs = k < 1 ? k * k * (3 - 2 * k) : 1; vis *= vs; if (k < 6) wetk = L.wet * vs * (k < 1 ? 1 : (6 - k) * .2f); }
              Acc& a = acc[x]; for (int k = 0; k < 3; k++) { float T = q[k], C = q[3 + k]; if (vis != 1) { T = 1 - (1 - T) * vis; C *= vis; } if (wetk > 0) { float dk = 1 - wetk * (1 - T); T *= dk; C *= 1 - wetk * .3f; } if (T < 0) T = 0; a.t[k] *= T; a.c[k] = a.c[k] * T + C; } float tm_ = q[1] * vis + 1 - vis; a.g = a.g * tm_ + q[7] * vis; }
          }
        }
        V3 d0 = v.ray(jx, vv);
        for (int x = 0; x < W; x++) {
          float rgb[3]; if (s.solid && s.solid(v, x + jx, vv, rgb)) { o[x * 3] += rgb[0]; o[x * 3 + 1] += rgb[1]; o[x * 3 + 2] += rgb[2]; continue; }
          V3 d = d0 + v.R * float(x); float t = d.z < -1e-6f ? -v.P.z / d.z : 1e6f; V2 w{v.P.x + d.x * t, v.P.y + d.y * t}; float zoom = 1 / std::max(1e-6f, t); float sh, to, fl; if (flat) paperSample(w, po, sh, to, fl); else paperAt(w, zoom, sh, to, fl); const Acc& a = acc[x]; float ld = std::log2(std::max(zoom, 1e-3f));
          float base[3] = {pal::PAPER.r, pal::PAPER.g, pal::PAPER.b}; float g = clampf(a.g); float sheen = 0; if (g > .01f) { float lz = std::floor(ld); float sc = std::exp2(lz); V2 p2 = w * sc; float f1 = gn(p2.x * .16f, p2.y * .16f, 501), f2 = gn(p2.x * .055f, p2.y * .055f, 502); float sweep = std::sin((w.x * .8f + w.y * .5f) * sc * .0065f - s.goldT * 1.1f + f2 * 3.5f); sheen = .22f * smooth(.1f, 1, sweep) + .75f * smooth(.55f, 1.0f, sweep * .55f + f1 * 1.15f + .12f); }
          for (int k = 0; k < 3; k++) { float T = a.t[k]; float bodyK = clampf(1.06f - a.c[k] / (1.002f - T)); float T2 = clampf(T + (to - .5f) * 1.05f * s.grain * T * (1 - T) * bodyK); /* tooth breaks up stains, not opaque mist or gofun */ float pc = base[k] * (1 + (sh * 1.25f) * s.grain) * s.paperGain; pc -= fl * .12f * (k == 2 ? 1.25f : 1.f) * pc; float C = a.c[k] * (1 + (sh * .95f + (to - .5f) * .05f) * s.grain); if (g > .01f) { const float hi[3] = {pal::GOLDHI.r, pal::GOLDHI.g, pal::GOLDHI.b}; C += g * (sheen * s.goldGain) * std::max(0.f, hi[k] * 1.04f - C); } rgb[k] = pc * T2 + C; }
          if (s.after) s.after(v, x + jx, vv, w, rgb); o[x * 3] += rgb[0]; o[x * 3 + 1] += rgb[1]; o[x * 3 + 2] += rgb[2];
        }
      }
    }
  }
  float n = 1.f / sub; for (size_t i = 0; i < size_t(W) * H * 3; i++) out[i] = clampf(out[i] * n);
}
void toRGB8(const float* rgb, int n, uint8_t* o, int W) { for (int i = 0; i < n; i++) { int x = i % W, y = i / W; float d = (hashf(uint32_t(x), uint32_t(y), 3) + hashf(uint32_t(x), uint32_t(y), 4) - 1) * .5f; for (int k = 0; k < 3; k++) o[i * 3 + k] = uint8_t(clampf(rgb[i * 3 + k] * 255.f + .5f + d, 0, 255)); } }
}  // namespace sumi
