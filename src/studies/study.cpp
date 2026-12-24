// First brush studies: a turning trunk, a twig with leaves, a soft mountain. Not used by the film.
#include "../engine/studio.h"
namespace sumi {
static Reg r1("study_brush", {0, 0, 192, 108}, 10, [](Painter& p) {
  { Fill f; f.col = pal::MIST; f.dens = .55f; f.edge = .2f; f.edgeW = 1; f.var = .5f; f.varF = .05f; f.g0 = {0, 18}; f.g1 = {0, 58}; f.d0 = 1; f.d1 = 0; f.seed = 5; Path m = {{100, 62}, {108, 48}, {116, 44}, {122, 30}, {128, 24}, {133, 20}, {139, 27}, {146, 30}, {152, 40}, {163, 43}, {174, 52}, {188, 60}, {190, 66}, {100, 66}}; p.fill(roughen(m, 1.2f, 9, 3), f); }
  Spine s = cr({{20, 112, 13, 1.1f}, {27, 85, 11, 1}, {24, 60, 9.5f, 1}, {38, 38, 8, .95f}, {62, 26, 5.5f, .9f}, {88, 22, 3, .8f}, {104, 12, 1, .7f}});
  { Brush b; b.col = pal::BARK; b.dens = .9f; b.dry = 0; b.edge = .5f; b.pool = .5f; b.rough = .1f; b.fade = .1f; b.seed = 9; p.stroke(s, b); }
  Brush b; b.dry = .85f; b.nb = 26; b.streak = 6; b.dens = 1.3f; b.fade = .3f; b.seed = 4; p.stroke(s, b);
  { Spine e = s; for (auto& q : e) { q.x -= q.w * .75f; q.w *= .3f; } Brush c; c.dry = .4f; c.nb = 8; c.dens = 1.5f; c.seed = 8; p.stroke(e, c); }
  Rng r(3); for (int i = 0; i < 26; i++) { float x = r.r(110, 180), y = r.r(70, 100), a = r.r(-.6f, .6f) - .7f, L = r.r(5, 9); V2 d = rot({1, 0}, a); Spine l = cr({{x, y, .1f}, {x + d.x * L * .3f, y + d.y * L * .3f, L * .2f}, {x + d.x * L * .7f, y + d.y * L * .7f, L * .16f}, {x + d.x * L, y + d.y * L, .05f}}); Brush c; c.col = mix(pal::JADE, pal::JADEL, r.f()); c.dens = r.r(.6f, 1.3f); c.dry = r.r(0, .25f); c.edge = .5f; c.pool = .5f; c.seed = i + 40; p.stroke(l, c); }
  p.line({{108, 104}, {130, 92}, {150, 86}, {182, 70}}, .5f, pal::INK, 1.2f, 7);
  { Fill f; f.col = pal::GOLD; f.body = 1; f.gold = 1; f.dens = 1.2f; f.var = .3f; f.varF = .4f; f.edge = 0; p.fill(blob({80, 80}, 9, 6, .35f, 5), f); }
  { Fill f; f.col = pal::VERM; f.dens = .9f; f.edge = .6f; f.edgeW = .7f; f.var = .4f; f.varF = .15f; f.col2 = pal::AMBER; f.mixAmt = .6f; f.mixF = .08f; p.fill(roughen(blob({64, 92}, 11, 8, .25f, 8), .5f, 4, 2), f); }
});
}  // namespace sumi
