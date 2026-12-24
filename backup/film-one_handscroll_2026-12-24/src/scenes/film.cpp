// The camera score: one continuous move over one page. Units: an adult is 10 units tall. Origin = the seed = the heart knot.
#include "passages.h"
namespace sumi {
struct CK { float t, x, y, z, pitch, roll; };
static const std::vector<CK> K = {
  // 1. the scroll opens
  {0.0f, -520, -330, .56f, .78f, 0}, {1.6f, -360, -240, .60f, .70f, 0}, {2.9f, -120, -90, .80f, .52f, 0}, {4.2f, -14, -10, 3.4f, .24f, 0}, {5.6f, 0, -2, 19, .04f, 0}, {6.9f, 2, -5, 21, 0, 0},
  // 2. the tree
  {8.0f, 4, -17, 15, 0, 0}, {9.4f, 6, -86, 6.2f, 0, 0}, {11.0f, 14, -235, 3.0f, 0, 0}, {12.6f, 24, -400, 1.75f, 0, 0}, {14.4f, 26, -430, .98f, 0, 0}, {16.4f, 34, -350, .64f, 0, 0}, {18.3f, 64, -335, .60f, 0, 0},
  {19.4f, 150, -400, .92f, 0, 0}, {20.6f, 350, -503, 3.4f, 0, 0}, {21.8f, 417, -522, 11.0f, 0, 0},
  // 3. Hollybank
  {23.2f, 432, -521, 16.5f, 0, 0}, {26.5f, 474, -519, 18.2f, 0, 0}, {29.6f, 536, -521, 17.6f, 0, 0}, {31.2f, 574, -522, 16.0f, 0, 0},
  // 4. the leaf
  {33.2f, 642, -440, 8.4f, 0, .015f}, {34.8f, 705, -262, 5.9f, 0, -.012f}, {36.1f, 772, -30, 6.6f, 0, 0}, {37.0f, 806, 104, 13.0f, 0, 0}, {38.1f, 821, 168.5f, 40, 0, 0}, {40.3f, 823.5f, 172.2f, 53, 0, 0}, {42.6f, 824.5f, 173.6f, 52, 0, 0}, {43.5f, 821, 212, 19, 0, 0}, {44.3f, 799, 318, 8.8f, 0, 0}, {45.2f, 742, 470, 8.2f, 0, 0}, {46.1f, 701, 546, 12.0f, 0, 0}, {47.3f, 697.5f, 556.5f, 20.0f, 0, 0},
  // 5. two levels, one heart
  {48.4f, 672, 518, 9.6f, 0, 0}, {50.7f, 448, 58, .745f, 0, 0}, {52.0f, 412, 62, .775f, 0, 0}, {54.1f, 252, 166.0f, 9.4f, 0, 0}, {55.5f, 247.5f, 171.3f, 17.0f, 0, 0}, {56.5f, 246.5f, 173.5f, 18.6f, 0, 0}, {57.5f, 243.6f, 183.2f, 29.0f, 0, 0}, {58.4f, 243.0f, 183.0f, 29.0f, 0, 0}, {59.7f, 206, 134, 8.6f, 0, 0}, {60.9f, 124, -34, 4.6f, 0, 0},
  // 6. one flake, one star
  {62.1f, 92, -8, 6.6f, 0, 0}, {63.4f, 74, 20, 9.0f, 0, 0}, {65.6f, 62, 8, 9.4f, 0, 0}, {67.4f, 26, 1, 14, 0, 0}, {69.6f, 3, 0, 42, 0, 0},
  // 7. the sisters
  {71.4f, -1.2f, -1.2f, 120, 0, 0}, {72.9f, -1.9f, -2.15f, 205, 0, 0}, {74.3f, -1.75f, -2.1f, 212, 0, 0}, {75.9f, 1.75f, 2.1f, 212, 0, 0}, {77.3f, 1.9f, 2.15f, 205, 0, 0}, {79.0f, 0, 0, 98, 0, 0}, {84.0f, 0, 0, 101, 0, 0},
  // 8. the coin
  {87.0f, 0, 0, 100, 0, 0}, {96.0f, 0, 0, 98, 0, 0}};
Cam filmCam(float t) {
  static std::vector<Key> X, Y, Z, P, R; static Cam ov; static int has = -1;
  if (has < 0) { for (auto& k : K) { X.push_back({k.t, k.x}); Y.push_back({k.t, k.y}); Z.push_back({k.t, std::log(k.z)}); P.push_back({k.t, k.pitch}); R.push_back({k.t, k.roll}); } has = 0; if (const char* e = std::getenv("SUMI_CAM")) { ov = Cam{}; if (std::sscanf(e, "%f,%f,%f,%f", &ov.x, &ov.y, &ov.z, &ov.pitch) >= 3) has = 1; } }
  if (has) return ov; Cam c; c.x = curve(X, t); c.y = curve(Y, t); c.z = std::exp(curve(Z, t)); c.pitch = curve(P, t); c.roll = curve(R, t); return c;
}
void addPassages(Scene& s, float t) {
  const char* only = std::getenv("SUMI_ONLY"); auto on = [&](const char* n) { return !only || std::strstr(only, n); };   // SUMI_ONLY=world,air for isolated studies
  if (passScroll && on("scroll")) passScroll(s, t); if (passWorld && on("world") && t < 73) { size_t n0 = s.layers.size(); passWorld(s, t);
    if (t > 30 && t < 53) { View v(s.cam(t), 1920, 1080); for (size_t i = n0; i < s.layers.size(); i++) { Layer& l = s.layers[i]; if (l.tex && !l.tex->map) continue; float mag = l.tex ? v.zoomAt(l.elev) / l.tex->sc : v.c.z / 2.2f; const bool soil = t > 42 && l.order >= 24 && l.order < 25;
      l.opac *= (1 - smooth(4.6f, 8.5f, mag)) * (soil ? smooth(42.45f, 43.05f, t) : 1 - .86f * smooth(37.2f, 38.4f, t) * (1 - smooth(42.8f, 43.6f, t)));
      if (soil && t < 44.2f && leafGround) { float H = v.P.z, k = H / (H - l.elev), ease = smooth(43.7f, 44.1f, t); V2 o{v.c.x, v.c.y}; auto m0 = l.mask;   // while the miniature ground is on the page the deep strata stay under its crest
        l.mask = [=](V2 p) { V2 q = o + (p - o) * k; float m = lerp(smooth(-.1f, 1.5f, q.y - leafGround(q.x)), 1.f, ease); return m0 ? m * m0(p) : m; }; } } } }   // coarse sheets bow out before the lens can see their texels; the miniature ground takes over
  if (passHollybank && on("hollybank")) passHollybank(s, t); if (passLeaf && on("leaf")) passLeaf(s, t);
  if (passUnderbell && on("underbell")) passUnderbell(s, t); if (passGate && on("gate")) passGate(s, t); if (passSisters && on("sisters")) passSisters(s, t); if (passCoin && on("coin")) passCoin(s, t); if (passAir && on("air")) passAir(s, t);
}
}  // namespace sumi
