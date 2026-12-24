// 0 - 17 s. One stroke; one becomes two. (lead)
#include "film.h"
#include "stroke.h"
namespace fude {
// ------------------------------------------------------------------ the circle. Page space: origin = centre of the sheet, 1 unit = 1 design px at rest
static const V2 CEN{0, MOONY - 540}; static const float RAD = 296, A0 = 2.10f, SWEEP = 5.98f;     // clockwise on screen, begins low on the left
static V2 ringAt(float u, float off = 0) { float a = A0 + SWEEP * u; float r = RAD + off - 9 * std::sin(a * 2 + .6f) - 7 * u + 5 * std::sin(a * 3 + 1.f); return {CEN.x + std::cos(a) * r * 1.015f, CEN.y + std::sin(a) * r}; }
static float ringW(float u) { return curve({{0, 40}, {.03f, 55}, {.10f, 58}, {.25f, 50}, {.45f, 46}, {.62f, 49}, {.80f, 42}, {.93f, 33}, {1.f, 15}}, u); }
static float ringQ(float u) { return curve({{0, .985f}, {.16f, .965f}, {.32f, .90f}, {.46f, .77f}, {.58f, .65f}, {.72f, .54f}, {.86f, .44f}, {.95f, .36f}, {1.f, .22f}}, u); }
const Ks& ensoKs() { static Ks k = [] { Ks o; const int n = 260; for (int i = 0; i <= n; i++) { float u = i / float(n); V2 p = ringAt(u); o.push_back({p.x, p.y, ringW(u), ringQ(u), 1}); } return o; }(); return k; }
// page -> design px through the lens over the desk
struct Lens { V2 c; float z = 1, r = 0; V2 operator()(V2 p) const { V2 d = rot(p - c, -r) * z; return {960 + d.x, 540 + d.y}; } };
static Ks through(const Lens& L, const Ks& k) { Ks o = k; for (auto& a : o) { V2 p = L({a.x, a.y}); a.x = p.x; a.y = p.y; a.w *= L.z; } return o; }
Fude ensoBrush() { Fude f; f.hairs = 116; f.streak = 26; f.rough = .045f; f.edgeDry = .62f; f.tooth = .30f; f.tk = 150; f.dens = 1.04f; f.rim = .14f; f.pool = .17f; f.seed = 7; f.jag = .5f; f.capIn = .8f; return f; }
static float headU(float t) { return curve({{.95f, 0.f}, {1.20f, .016f}, {1.60f, .0235f}, {1.95f, .030f}, {2.5f, .095f}, {3.1f, .235f}, {3.7f, .43f}, {4.3f, .665f}, {4.9f, .87f}, {5.45f, .985f}, {5.6f, 1.0f}}, t); }
static Lens lens(float t) {
  float u = headU(t); float back = smoother(2.7f, 6.0f, t); V2 h = ringAt(clampf(u)); float roll = lerp(-2.62f, 0, smoother(1.5f, 5.9f, t)); Lens L; float mz = 4.3f * (1 + .06f * smoother(0, 2.2f, t)); L.z = std::exp(lerp(std::log(mz), 0.f, back));
  // the eye rides just behind the wet front: in screen terms the head sits a little right of centre
  V2 lead = rot(V2{-150 + 260 * (1 - smooth(1.3f, 2.6f, t)), 10}, roll) * (1 / L.z); V2 idle = rot(V2{-60, 26}, roll) * ((1 - smoother(0, 1.9f, t)) / L.z); L.c = lerp(h + lead * .9f + idle, V2{0, 0}, back); L.r = roll; return L; }
struct Drop { float u; V2 p; float r; float tail; };
static const std::vector<Drop>& drops() { static std::vector<Drop> d = [] { std::vector<Drop> o; Rng r(91); for (int i = 0; i < 46; i++) { float u = i < 9 ? r.r(.0f, .06f) : r.r(.16f, .97f); float a = A0 + SWEEP * u; V2 q = ringAt(u), n{std::cos(a), std::sin(a)}, tg = perp(n); float s = r.chance(.8f) ? 1.f : -1.f; float dist = 58 + std::pow(r.f(), 2.4f) * (i < 9 ? 70 : 170); float fw = i < 9 ? r.r(-60, 40) : r.r(10, 150) * (dist / 160); float R = r.r(.7f, 1.4f) + std::pow(r.f(), 5.f) * 7.5f; o.push_back({clampf(u + fw / (RAD * SWEEP)), q + n * (s * dist) + tg * fw, R, R * r.r(.2f, 2.4f)}); } return o; }(); return d; }
void drawEnso(Canvas& c, const Lens& L, float u1, float u0, float wet, float ageStart) {
  Fude f = ensoBrush(); f.fresh = .10f * wet; f.freshLen = 4.5f; f.sheen = .26f * wet * smooth(1.7f, 2.7f, ageStart + 1.2f); f.bleed = 5.5f * L.z * smooth(0, 3.5f, ageStart); f.bleed = std::min(f.bleed, 7.f);
  draw2(c, through(L, ensoKs()), f, u1, u0);
}
// ------------------------------------------------------------------ birds coming out of the ring
Ks toScreen(const Cam& cam, const Rs& r) { Ks o; for (auto& a : r) { float x, y, z; if (!cam.proj(a.p, x, y, z)) continue; float w = cam.f / z * a.w; float sl = dot(a.side, a.side); if (sl > .01f) { V3 e = a.side * (1 / std::sqrt(sl)); float al = dot(e, norm(a.p - cam.p)); w *= std::max(.10f, std::sqrt(std::max(0.f, 1 - al * al))); } o.push_back({x, y, w, a.q, a.a}); } return o; }
static Pose heronBorn(float t) { Pose e = heronAt1(t), p = e; auto c = [&](std::initializer_list<Key> k) { return curve(k, t); };   // they find each other, bill to bill, and set off
  p.pos = {c({{6, -1.15f}, {10.5f, -1.60f}, {12.9f, -1.93f}, {13.6f, -1.95f}, {15.2f, -2.05f}, {17, e.pos.x}}), c({{6, .10f}, {10.5f, .30f}, {12.9f, .10f}, {13.7f, .08f}, {15.4f, .72f}, {17, e.pos.y}}), c({{6, 0}, {13.6f, 0}, {15.3f, .75f}, {17, 0}})};
  p.scale = c({{6, .80f}, {10.8f, .90f}, {13.0f, 1.10f}, {13.8f, 1.08f}, {17, e.scale}}); p.yaw = c({{6, -.10f}, {11.5f, .02f}, {13.7f, .04f}, {15.4f, .50f}, {17, e.yaw}}); p.pitch = c({{6, .44f}, {11, .30f}, {13.2f, .16f}, {14.8f, .24f}, {17, e.pitch}}); p.roll = c({{6, 0}, {13.7f, 0}, {15.0f, -.30f}, {17, 0}});
  p.amp = c({{6, .46f}, {10, .58f}, {13, .50f}, {14.6f, .80f}, {17, e.amp}}); p.dih = c({{6, .34f}, {11, .30f}, {13.4f, .30f}, {15.4f, .12f}, {17, e.dih}}); p.neck = c({{6, .15f}, {10.5f, .45f}, {12.9f, .80f}, {13.6f, .92f}, {14.6f, .70f}, {17, e.neck}}); p.headPitch = c({{6, -.5f}, {11, -.42f}, {13.1f, -.20f}, {13.6f, -.30f}, {14.6f, -.05f}, {17, 0}}); p.headYaw = 0; p.legs = c({{6, .55f}, {11, .34f}, {13.4f, .12f}, {15, 0}, {17, 0}}); p.flare = c({{6, .6f}, {11.5f, .5f}, {13.5f, .4f}, {14.8f, 0}, {17, 0}}); p.tail = c({{6, .7f}, {13.4f, .6f}, {15.2f, .35f}, {17, e.tail}}); return p; }
static Pose crowBorn(float t) { Pose e = crowAt1(t), p = e; auto c = [&](std::initializer_list<Key> k) { return curve(k, t); };
  p.pos = {c({{6, 1.30f}, {10.5f, 1.55f}, {12.9f, 1.36f}, {13.6f, 1.33f}, {14.9f, .95f}, {15.8f, .80f}, {17, e.pos.x}}), c({{6, .02f}, {10.5f, .10f}, {12.9f, .34f}, {13.6f, .34f}, {15.1f, -.85f}, {17, e.pos.y}}), c({{6, 0}, {13.6f, 0}, {15.0f, -2.3f}, {17, 0}})};
  p.scale = c({{6, .92f}, {10.8f, .98f}, {13.0f, 1.14f}, {13.8f, 1.10f}, {17, e.scale}}); p.yaw = c({{6, PI + .12f}, {11.6f, PI + .02f}, {13.7f, PI + .06f}, {14.35f, 1.22f * PI}, {14.85f, 1.52f * PI}, {15.4f, 1.82f * PI}, {16.2f, 1.99f * PI}, {17, 2 * PI + e.yaw}}); p.headYaw = c({{13.7f, 0}, {14.4f, -.75f}, {14.9f, -1.0f}, {15.5f, -.45f}, {16.2f, 0}, {17, 0}}); p.pitch = c({{6, .42f}, {11, .26f}, {13.4f, .10f}, {14.6f, -.22f}, {15.8f, .16f}, {17, e.pitch}}); p.roll = c({{6, 0}, {13.7f, 0}, {14.8f, -.50f}, {16, -.12f}, {17, 0}});
  p.amp = c({{6, .50f}, {10, .58f}, {13, .48f}, {14.4f, .62f}, {17, e.amp}}); p.dih = c({{6, .36f}, {13.4f, .28f}, {15, .12f}, {17, e.dih}}); p.neck = c({{6, .4f}, {13, .8f}, {13.6f, 1.f}, {14.6f, .85f}, {17, e.neck}}); p.headPitch = c({{6, -.3f}, {11, -.16f}, {13.1f, -.04f}, {13.6f, .05f}, {14.6f, .22f}, {16, 0}, {17, 0}}); p.legs = c({{6, .7f}, {11, .5f}, {13.4f, .3f}, {14.4f, 0}, {17, 0}}); p.flare = c({{6, .7f}, {11.5f, .55f}, {13.5f, .45f}, {14.6f, 0}, {17, 0}}); p.tail = c({{6, .9f}, {13.4f, .8f}, {15.2f, .5f}, {17, e.tail}}); return p; }
constexpr float GO = 6.6f, GOL = 2.6f, FLY = 2.6f;   // unravelling: first ribbon leaves, span of departures, flight time of one ribbon
static void unravel(Canvas& c, const Lens& L, const Cam& cam, Kind kind, float t) {
  Pose p = kind == HERON ? heronBorn(t) : crowBorn(t); auto m = bird(kind, p, cam); int n = int(m.size()); const V2 C = {CEN.x + 960, CEN.y + 540}; const int lanes = 6;
  for (int i = 0; i < n; i++) { int id = m[i].id; const bool eye = m[i].f.mode == BODY || (m[i].z > 1e5f);   // eyes, the red spot and the outer wash come last, in place
    Rng r(id * 7 + (kind == HERON ? 1000 : 1)); const int lanes = kind == HERON ? 9 : 6; int lane = (id * 5) % lanes; float k = ((id * 37) % n + .5f) / n;   // order of leaving, 0..1
    if (eye) { float a = smooth(GO + GOL + FLY * .55f, GO + GOL + FLY * 1.15f, t); if (a <= 0) continue; Ks d = toScreen(cam, m[i].r); if (m[i].z > 1e5f) { Fude f = m[i].f; f.dens *= a; draw2(c, d, f); } else { for (auto& q : d) q.w *= easeOut(a); draw2(c, d, m[i].f); } continue; }
    float uc = kind == CROW ? lerp(.02f, .485f, k) : lerp(.905f, .495f, k); float du = kind == CROW ? .055f : .075f; float dep = GO + (kind == HERON ? .35f : 0.f) + GOL * k; float lag = r.r(0, .22f); float tau = (t - dep - lag) / (FLY * r.r(.88f, 1.12f)); if (tau <= 0) continue;
    Ks d0 = toScreen(cam, m[i].r); if (d0.size() < 2) continue; Fude f = m[i].f; if (tau >= 1) { draw2(c, d0, f); continue; }
    const int q = 44; Ks d(q); { std::vector<float> L(d0.size(), 0.f); for (size_t j = 1; j < d0.size(); j++) L[j] = L[j - 1] + std::hypot(d0[j].x - d0[j - 1].x, d0[j].y - d0[j - 1].y); size_t a = 0; for (int j = 0; j < q; j++) { float w = L.back() * j / float(q - 1); while (a + 2 < d0.size() && L[a + 1] < w) a++; float g = clampf((w - L[a]) / std::max(1e-4f, L[a + 1] - L[a])); auto &A = d0[a], &B = d0[a + 1]; d[j] = {lerp(A.x, B.x, g), lerp(A.y, B.y, g), lerp(A.w, B.w, g), lerp(A.q, B.q, g), lerp(A.a, B.a, g)}; } }
    float off = ((lane + .5f) / lanes * 2 - 1); Ks o(q); const float turn = PI; bool rev = (id & 1); float em = smooth(.12f, .95f, tau), grow = smooth(0, .16f, tau); float sway = r.r(.15f, .95f);
    for (int j = 0; j < q; j++) { float jj = j / float(q - 1); float ju = rev ? 1 - jj : jj; float e = smoother(0, 1, clampf(tau * 1.32f - .32f * (1 - ju))); float u = clampf(uc + du * (ju - .5f) * 2); V2 s = ringAt(u, off * ringW(u) * .86f); s = V2{s.x + 960, s.y + 540} - C; float w0 = ringW(u) / lanes * (kind == CROW ? 1.35f : .92f) * std::sqrt(std::sin(PI * clampf(jj * .94f + .03f))) * grow * (kind == HERON ? smooth(.12f, .62f, ringQ(u)) : 1.f); V2 dd = rot(V2{d[j].x, d[j].y} - C, -turn);
      V2 x = lerp(s, dd, e) * (1 + .30f * std::sin(PI * e) * (sway * .8f + off * .35f)); V2 y = rot(x, turn * e) + C; o[j] = {y.x, y.y, lerp(w0, d[j].w, smooth(.1f, .95f, e)), lerp(ringQ(u) * (kind == HERON ? .92f : 1.02f), d[j].q, e), d[j].a}; }
    if (f.mode == RESERVE) { f.grad *= em; f.pool *= em; f.streak = lerp(26, f.streak, em); f.hairs = lerp(14, f.hairs, em); if (kind == HERON) { f.shade = lerp(1.6f, f.shade, smooth(.30f, .88f, em)); f.white *= smooth(.40f, .95f, em); f.edgeDry = lerp(.6f, f.edgeDry, em); f.line *= em; } }
    draw2(c, o, f); }
}
void stageStroke(Canvas& c, float t) {
  Lens L = lens(t); c.px0 = L.c.x; c.py0 = L.c.y; c.pz = L.z; c.pr = -L.r; c.pr = L.r;
  // the brush lands: a point, then the belly of the brush spreads and waits a moment
  float u0 = 0, u1 = 1; if (t < 5.6f) u1 = headU(t);
  float gone = smooth(0, 1, 1); (void)gone; float k = clampf((t - GO) / GOL);
  float eA = k * .485f, eB = k * .505f; bool ring = t >= .95f && k < 1;
  if (ring) { if (t < GO) drawEnso(c, L, u1, 0, 1 - smooth(5.6f, 7.2f, t), t - 1.2f); else { // both ends of the stroke let go of the paper
      Fude f = ensoBrush(); f.bleed = 5.5f * (1 - k); Ks s = through(L, ensoKs()); int n = int(s.size()); int mid = int(n * .49f); Ks a(s.begin(), s.begin() + mid + 1), b(s.begin() + mid, s.end()); std::reverse(b.begin(), b.end()); float ka = clampf(eA / .49f), kb = clampf((clampf((t - GO - .35f) / GOL) * .51f) / .51f); Fude g = f; g.capIn = .3f; f.capOut = .0f; g.capOut = 0; // the reversed half keeps the same bristles by mirroring
      drawSplit(c, s, f, ka * .49f, 1 - kb * .51f); } }
  for (auto& d : drops()) { float td = 0; if (t < 1.12f || (u1 < d.u && t < 5.6f)) continue; Fude f; f.dens = 1.05f; f.hairs = 10; f.edgeDry = 0; f.rough = .05f; f.seed = int(d.r * 97); f.rim = .3f; float fade = 1 - smooth(GO + .5f, GO + 2.8f, t + d.u); if (fade <= 0) continue; f.dens *= fade; float a = A0 + SWEEP * d.u; V2 tg{-std::sin(a), std::cos(a)}; V2 p = d.p, q = d.p + tg * (d.tail + .01f); Ks o{{p.x, p.y, d.r, 1}, {q.x, q.y, d.r * .55f, 1}}; draw2(c, through(L, spline(o, 5)), f); (void)td; }
  if (t > GO) { Cam cam = homeCam(); unravel(c, L, cam, CROW, t); unravel(c, L, cam, HERON, t); }
}
}  // namespace fude
