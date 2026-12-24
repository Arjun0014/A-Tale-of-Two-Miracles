// The grove. Every joint is one stroke: the brush is pressed, drawn, stopped; a breath of paper; then the next. Nodes are hooked afterwards, leaves are pressed and flicked.
#include "world.h"
namespace fude { namespace world {
struct Leaf { V3 o; float an, len, w, bend; float t0; float ph; };             // hangs in the plane that faces us; an from straight down
struct Twig { Rs r; float t0; };
struct Sp { int nd; float sd, up, len; std::vector<Leaf> lf; float t0; float droop = .55f; };
struct Culm { V3 b, rt; float w, H, lean, arc, ink; float t0, rate; int det; uint32_t seed; std::vector<float> node; std::vector<Sp> sp; Sp crown; };
static float gust(float t) { return .5f + .5f * std::sin(t * 1.1f) + .9f * bump(32.2f, 34.0f, t) + 1.2f * bump(35.0f, 37.4f, t); }
static V3 on(const Culm& c, float y, float t) { float u = y / c.H; float x = c.lean * y + c.arc * c.H * .16f * u * u * u + (.05f + .30f * u * u) * u * .5f * gust(t) * std::sin(t * 1.35f + c.seed * .7f); return c.b + c.rt * x + V3{0, y - .20f * std::fabs(c.arc) * u * u * u * c.H * .16f, 0}; }
static void fill(Sp& s, Rng& r, int grp, float big) {   // three, four, five leaves to a hand; one long, one short, one turned away; the wind comes from the left
  s.droop = r.r(.30f, .95f); for (int g = 0; g < grp; g++) { float at = grp == 1 ? 1 : lerp(.42f, 1.f, g / float(grp - 1)); int m = 2 + int(r.u() % 4); float c0 = s.sd * r.r(-.15f, .75f) + .12f, sp = r.r(.38f, .92f); int lng = int(r.u() % m); for (int j = 0; j < m; j++) { Leaf l; float f = m > 1 ? j / float(m - 1) * 2 - 1 : 0; l.an = c0 + f * sp + r.r(-.13f, .13f); l.len = r.r(.48f, .82f) * (j == lng ? 1.38f : 1.f) * big; if (g == grp - 1 && j == 0 && r.chance(.55f)) { l.an = s.sd * r.r(1.15f, 1.75f); l.len *= .8f; } l.w = l.len * r.r(.056f, .080f) * (l.len < .6f * big ? 1.15f : 1.f); l.bend = r.r(-.12f, .18f) * (l.an > 0 ? 1 : -1); l.o = {at - .07f * (m - 1 - j) * r.r(.3f, 1.f), r.r(-.01f, .01f), 0}; l.t0 = s.t0 + .12f + .09f * g + .04f * j; l.ph = r.r(0, 6); s.lf.push_back(l); } }
}
static Culm make(V3 b, V3 rt, float w, float H, float lean, float arc, float ink, float t0, float rate, int det, uint32_t seed, float leafy) {
  Culm c{b, rt, w, H, lean, arc, ink, t0, rate, det, seed}; c.b.y = 0; Rng r(seed); float y = 0; int k = 0; float s0 = w * r.r(9.0f, 11.5f); while (y < H) { c.node.push_back(y); float g = s0 * lerp(.42f, 1.f, smooth(0, 4, k)) * lerp(1, .62f, smooth(.55f, 1, y / H)) * r.r(.92f, 1.08f); y += g; k++; } c.node.push_back(H); int n = int(c.node.size());
  int side = r.chance(.5f) ? 1 : -1; for (int i = 3; i < n - 1; i++) { float u = c.node[i] / H; if (!r.chance(leafy * lerp(.30f, 1.0f, smooth(.25f, .75f, u)))) continue; side = -side; int m = u > .6f && r.chance(.5f) ? 2 : 1; for (int q = 0; q < m; q++) { Sp s; s.nd = i; s.sd = q ? -side : side; s.up = r.r(.35f, .95f); s.len = r.r(.7f, 1.7f) * lerp(1, .7f, u); s.t0 = t0 + (i + 1.2f) / rate + r.r(.0f, .15f); c.sp.push_back(s); } }
  c.crown.nd = n - 1; c.crown.sd = r.chance(.5f) ? 1 : -1; c.crown.up = .9f; c.crown.len = .16f; c.crown.t0 = t0 + (n - 1.f) / rate; for (int j = 0; j < 4; j++) { Leaf l; l.o = {.1f + .25f * j, 0, 0}; l.an = (j & 1 ? -1.f : 1.f) * r.r(1.5f, 2.7f); l.len = r.r(.30f, .52f); l.w = l.len * r.r(.055f, .07f); l.bend = -.12f * (l.an > 0 ? 1 : -1); l.t0 = c.crown.t0 + .05f * j; l.ph = r.r(0, 6); c.crown.lf.push_back(l); }
  for (auto& s : c.sp) fill(s, r, det > 1 ? 2 + int(r.u() % 2) : 1 + int(r.u() % 3), 1);
  return c;
}
static void leafStroke(Canvas& c, const Cam& cam, V3 o, V3 X, float an, float len_, float w, float bend, float ink, uint32_t seed, float u) {
  len_ *= u; w *= .45f + .55f * u; V3 U{0, 1, 0}; auto P = [&](float s) { float a = an + bend * s * 1.6f; return o + X * (std::sin(a) * len_ * s) - U * (std::cos(a) * len_ * s); }; Fude f; f.dens = ink; f.hairs = 22; f.streak = 8; f.rough = .035f; f.edgeDry = .25f; f.rim = .16f; f.tk = 30; f.grad = bend > 0 ? .34f : -.34f; f.seed = seed; f.pool = .22f;
  draw3(c, cam, spline3({{P(0), w * .16f, 1}, {P(.10f), w * .46f, 1}, {P(.36f), w, 1}, {P(.66f), w * .66f, .93f}, {P(.88f), w * .22f, .84f}, {P(1), w * .02f, .7f}}, 5), f);
}
static void hand(Canvas& c, const Cam& cam, V3 N, V3 rt, const Sp& s, float ink, float cw, uint32_t seed, float t) {   // a twig and its leaves
  float x, y, zz; if (!cam.proj(N, x, y, zz)) return; float k = cam.f / zz; if (y < -2.4f * k || y > DH + 2.4f * k || x < -3 * k || x > DW + 3 * k) return; const V3 UP{0, 1, 0}; float sw = .05f * gust(t) * std::sin(t * 1.9f + seed); auto T = [&](float u, float v) { float a = s.up * (1 - s.droop * u); return N + rt * (s.sd * s.len * u) + UP * (s.len * (u * a + v) + sw * u * u); };
  Fude g; g.dens = 1.2f * ink; g.hairs = 9; g.rough = .16f; g.edgeDry = .4f; g.rim = .1f; g.seed = seed; float tw = std::max(.011f, cw * .10f); draw3(c, cam, spline3({{T(0, 0), tw * 1.25f, 1}, {T(.30f, .02f), tw * .70f, 1}, {T(.335f, .025f), tw * 1.05f, 1}, {T(.66f, -.01f), tw * .50f, .9f}, {T(.70f, -.005f), tw * .75f, .9f}, {T(1.0f, .0f), tw * .28f, .85f}}, 4), g, clampf((t - s.t0) / .14f));
  int li = 0; for (auto& l : s.lf) { li++; float u = clampf((t - l.t0) / .11f); if (u <= 0) continue; u = u * u * (1.6f - .6f * u); leafStroke(c, cam, T(l.o.x, l.o.y), rt, l.an + (.05f + .04f * l.o.x) * gust(t) * std::sin(t * 2.3f + l.ph), l.len, l.w, l.bend, 1.25f * ink * (.74f + .30f * hashf(seed, li)), seed * 3 + li, u); }
}
static void paintCulm(Canvas& c, const Cam& cam, const Culm& m, float t) {
  if (t < m.t0) return; V3 mid = m.b; mid.y = cam.p.y; float z = std::hypot(mid.x - cam.p.x, mid.z - cam.p.z); if (z < .3f) return;
  bool seen = false; for (float dy : {-3.f, 0.f, 4.f, 9.f, 15.f}) { V3 q = m.b; q.y = clampf(cam.p.y + dy, 0, m.H); float d = dep(cam, q); if (d < .3f) continue; float xs = cam.ox + cam.f * dot(q - cam.p, cam.R) / d, pad = (2.8f + std::fabs(m.lean) * 8 + std::fabs(m.arc) * 3) * cam.f / d; if (xs + pad > 0 && xs - pad < DW) seen = true; } if (!seen) return;
  float fog = aerial(z, 5, 34, .13f), ink = m.ink * fog; int n = int(m.node.size()); float gp = m.w * .30f; float px = cam.f / z * m.w; V3 UP{0, 1, 0};
  auto wAt = [&](float y) { return m.w * lerp(1.f, .05f, std::pow(clampf(y / m.H), 1.7f)); };
  for (int i = 0; i + 1 < n; i++) { float t0 = m.t0 + i / m.rate; if (t < t0) break; float u = clampf((t - t0) * m.rate / .82f); u = u < 1 ? .65f * easeOut(u, 2.f) + .35f * u : 1; float ya = m.node[i] + gp, yb = m.node[i + 1] - gp * .2f; V3 A = on(m, ya, t), B = on(m, yb, t); if (dep(cam, A) < .25f && dep(cam, B) < .25f) continue; float x, y, zz; if (cam.proj(A, x, y, zz) && y < -60 && i > 0) { float x2, y2; if (cam.proj(B, x2, y2, zz) && y2 < -60) continue; }
    float wa = wAt(ya), wb = wAt(yb); Rng r(m.seed * 31 + i); float a0 = i == 0 ? 0.f : smooth(-.2f, 2.4f, ya), a1 = smooth(-.2f, 2.4f, yb); Fude f; f.mode = RESERVE; f.shade = 1.42f * ink * r.r(.86f, 1.12f); f.hollow = .66f; f.grad = .42f; f.gradPow = .9f; f.hairs = m.det > 1 ? 76 : 40; f.streak = 15 + 14 * hashf(m.seed, i, 3); f.tooth = .15f; f.rough = .022f; f.edgeDry = .35f; f.rim = .30f; f.pool = .30f; f.capIn = .16f; f.capOut = .22f; f.jag = .8f; f.fresh = .35f; f.freshLen = 1; f.seed = m.seed * 5 + i * 3; f.tk = 100; f.soft = 0;
    float dq = r.r(.0f, .16f); auto P = [&](float s) { return on(m, lerp(ya, yb, s), t); }; Rs q = spline3({{P(0), wa * 1.10f, 1, a0}, {P(.05f), wa * 1.09f, 1, lerp(a0, a1, .05f)}, {P(.14f), wa * .985f, .97f, lerp(a0, a1, .14f)}, {P(.5f), lerp(wa, wb, .5f) * .95f, .80f - dq, lerp(a0, a1, .5f)}, {P(.86f), wb * .985f, .76f - dq, lerp(a0, a1, .86f)}, {P(.95f), wb * 1.08f, .92f, a1}, {P(1), wb * 1.11f, .95f, a1}}, 7); bool last = i + 2 == n; float set = last ? 0.f : smooth(t0 + .84f / m.rate, t0 + 1.02f / m.rate, t);   // set: the next joint has begun and this one is pressed shut
    if (set < 1) { float tot = 0; std::vector<float> S(q.size(), 0.f); for (size_t j = 1; j < q.size(); j++) S[j] = tot += len(q[j].p - q[j - 1].p); float hd = std::min(1.f, u) * tot, Ln = (last ? 7.f : 1.9f) * std::max(wa, wb); for (size_t j = 0; j < q.size(); j++) { float d = clampf((hd - S[j]) / Ln), k = last ? .03f + .97f * std::pow(d, .8f) : .10f + .90f * std::sqrt(1 - (1 - d) * (1 - d)); q[j].w *= lerp(k, 1.f, set); } f.capOut = lerp(1.f, .22f, set); f.jag = lerp(4.2f, .8f, set); f.edgeDry = lerp(.9f, .35f, set); }
    { Rs b = q; Fude g; g.mode = RESERVE; g.edgeDry = 0; g.rough = .01f; g.rim = 0; g.capIn = .1f; g.capOut = f.capOut; for (auto& z : b) { z.q = 1; z.w *= .95f; } draw3(c, cam, b, g, set < 1 ? std::max(0.f, u - .8f * std::max(wa, wb) / std::max(1e-3f, yb - ya)) : u); } draw3(c, cam, q, f, std::min(u, lerp(.995f, 1.f, set)));
    if (i > 0 && t > t0 + .55f / m.rate && px > 1.2f) { V3 Q = on(m, m.node[i] + gp * .42f, t); float w = wAt(m.node[i]); float k = r.r(-.10f, .10f), hs = r.chance(.5f) ? 1.f : -1.f; Fude h; h.dens = 1.5f * ink; h.hairs = 12; h.rough = .10f; h.edgeDry = .7f; h.seed = m.seed + i; h.tk = 24; h.rim = .2f; auto N = [&](float a, float b) { return Q + m.rt * (a * w * hs) + UP * ((b + k * a) * w); };
      draw3(c, cam, spline3({{N(-1.26f, .34f), w * .04f, 1}, {N(-1.02f, .10f), w * .150f, 1}, {N(-.40f, -.05f), w * .085f, .95f}, {N(.35f, -.06f), w * .075f, .86f}, {N(.98f, .10f), w * .145f, .95f}, {N(1.28f, .40f), w * .025f, .8f}}, 5), h, clampf((t - t0 - .55f / m.rate) / .09f), 0, a1); }
  }
  // twigs and leaves
  if (t > m.crown.t0) hand(c, cam, on(m, m.H, t), m.rt, m.crown, ink, m.w * .4f, m.seed + 5, t);
  int si = 0; for (auto& s : m.sp) { si++; if (t < s.t0) continue; hand(c, cam, on(m, m.node[s.nd] + gp * .5f, t), m.rt, s, ink, m.w, m.seed + si * 11, t); }
}
static const std::vector<Culm>& all() {
  static const std::vector<Culm> C = [] { std::vector<Culm> v; Rng r(77);
    auto put = [&](float tr, float sx, float d, float w, float H, float lean, float arc, float ink, float t0, float rate, int det, uint32_t seed, float leafy) { Cam c = camAt(tr); V3 rt{std::cos(c.yaw), 0, -std::sin(c.yaw)}; V3 f{std::sin(c.yaw), 0, std::cos(c.yaw)}; V3 b = c.p + f * d + rt * ((sx - 960) * d / 1500);
      for (int it = 0; it < 12; it++) { float md = 1e9f; V3 q{}; for (float a = 30; a < 37.5f; a += .02f) { V3 p = camAt(a).p; float e = std::hypot(p.x - b.x, p.z - b.z); if (e < md) { md = e; q = p; } } if (md >= 1.2f) break; V3 o{b.x - q.x, 0, b.z - q.z}; b = b + norm(o) * (1.22f - md); }   // we thread between them, never through
      v.push_back(make(b, rt, w, H, lean, arc, ink, t0, rate, det, seed, leafy)); };
    // the near ones, one by one:  when, where, how deep  | width height lean arc ink | starts, joints per second
    put(32.10f, 210, 4.2f, .175f, 21, .020f, .5f, 1.10f, 30.85f, 5.2f, 2, 5, .35f);
    put(32.90f, 2120, 3.7f, .190f, 22, -.030f, -.6f, 1.20f, 31.55f, 5.0f, 2, 17, .30f);
    put(33.70f, 330, 3.4f, .180f, 20, .045f, .8f, 1.15f, 32.35f, 5.4f, 2, 29, .40f);
    put(34.35f, 1560, 4.4f, .165f, 21, -.015f, -.5f, 1.0f, 32.95f, 5.6f, 2, 31, .35f);
    put(34.95f, 120, 2.9f, .195f, 22, .015f, .6f, 1.25f, 33.35f, 6.4f, 2, 43, .30f);
    put(35.45f, 2230, 3.9f, .180f, 21, -.04f, -.7f, 1.15f, 33.90f, 8.0f, 2, 59, .35f);
    // the great sprays: which culm, how high, which way, how long, how many hands
    auto spray = [&](int k, float y, float sd, float up, float len, int grp, float big, uint32_t seed) { Culm& m = v[k]; int n = 1; while (n + 2 < int(m.node.size()) && m.node[n] < y) n++; Sp s; s.nd = n; s.sd = sd; s.up = up; s.len = len; s.t0 = m.t0 + (n + 1.1f) / m.rate; Rng q(seed); fill(s, q, grp, big); m.sp.push_back(s); };
    spray(0, 5.0f, 1, .55f, .95f, 3, .85f, 901); spray(1, 5.3f, -1, .50f, 1.15f, 4, .95f, 911); spray(2, 4.5f, 1, .65f, .85f, 3, .80f, 921); spray(3, 5.6f, 1, .45f, 1.20f, 4, .95f, 931); spray(4, 6.4f, 1, .55f, .90f, 3, .85f, 941); spray(4, 7.6f, 1, .55f, 1.2f, 4, .95f, 943); spray(5, 5.6f, -1, .45f, 1.15f, 4, .95f, 951); spray(5, 8.0f, -1, .60f, 1.3f, 5, .95f, 953); spray(5, 10.5f, -1, .5f, 1.2f, 5, .9f, 955); spray(4, 10.2f, 1, .5f, 1.2f, 4, .9f, 957);
    // the middle ground
    put(32.0f, 1500, 11, .130f, 19, .03f, .8f, .82f, 30.75f, 6.5f, 1, 61, .5f);
    put(32.4f, 560, 10, .120f, 18, -.05f, -.9f, .78f, 31.05f, 7.0f, 1, 67, .55f);
    put(33.2f, 1180, 13, .135f, 20, -.02f, .7f, .80f, 31.65f, 6.8f, 1, 71, .5f);
    put(33.8f, 700, 12, .125f, 18, .06f, 1.0f, .78f, 32.25f, 7.2f, 1, 73, .55f);
    put(34.4f, 1330, 10, .130f, 19, .035f, -.8f, .82f, 32.85f, 6.8f, 1, 79, .5f);
    put(35.0f, 600, 9, .125f, 20, -.03f, .9f, .80f, 33.45f, 7.0f, 1, 83, .5f);
    put(35.6f, 1180, 12, .130f, 19, .02f, .8f, .78f, 33.85f, 7.4f, 1, 89, .6f);
    // the pale ones behind
    for (int i = 0; i < 44; i++) { float tr = lerp(30.3f, 35.6f, (i + r.f()) / 44.f), d = r.r(17, 40), sx = r.r(-150, 2070); Cam c = camAt(tr); V3 b = at(tr, sx, 540, d); bool bad = false; for (float q = 30.5f; q < 37.5f; q += .1f) { V3 p = camAt(q).p; if (std::hypot(p.x - b.x, p.z - b.z) < 3.4f) bad = true; } for (auto& o : v) if (std::hypot(o.b.x - b.x, o.b.z - b.z) < 1.1f) bad = true; if (bad) continue;
      put(tr, sx, d, r.r(.09f, .13f), r.r(15, 20), r.r(-.06f, .06f), r.r(-1, 1), r.r(.55f, .8f), std::max(29.9f, tr - 1.3f) + r.r(-.2f, .35f), r.r(7.5f, 10), 1, 200 + i * 7, .45f); }
    for (auto& m : v) if (m.seed == 361) m.sp.erase(std::remove_if(m.sp.begin(), m.sp.end(), [](const Sp& q) { return q.nd == 19 && q.sd < 0; }), m.sp.end());   // leaves the crow a window of paper
    return v; }();
  return C;
}
void grove(Canvas& c, const Cam& cam, float t, Items& it) {
  if (t < 29.6f || t > 40) return; for (auto& m : all()) { V3 b = m.b; b.y = cam.p.y; float z = std::hypot(b.x - cam.p.x, b.z - cam.p.z); it.push_back({z, [&c, &cam, &m, t] { paintCulm(c, cam, m, t); }}); }
}
} }
