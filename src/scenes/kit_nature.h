// Shared landscape vocabulary (world artist owns the implementation in kit_nature.cpp).
#pragma once
#include "../engine/studio.h"
namespace sumi {
struct LimbStyle {
  uint32_t seed = 1; float detail = 1;   // detail: typical bark stroke width in WORLD units is about 0.06*halfwidth/detail
  float gold = .4f;                       // amount of inlaid gold veins
  float moss = .3f; float darkSide = -1;  // -1: left side in shadow, +1: right side
  Pig wash = pal::BARK; float dens = 1;
  float t0 = 0, t1 = 0, spread = 0;       // arrival along the limb; spread: extra delay from the axis to the bark edge (the stroke widens)
  float goldLate = 0;                     // extra arrival delay of the gold veins after the bark around them
  float snowy = 0;                        // 0..1 cools the ink a little
  float under = 1;                        // opacity of the opaque body underneath (0: transparent stain only)
  float contour = 1;                      // weight of the ink outline
  int knots = -1;                         // number of random knots, -1: chosen from the length
  struct Knot { V2 at; float r; };        // authored knots in world space: the grain flows round them
  std::vector<Knot> at;
  std::function<float(V2 world, float u, float v, float bristle)> when;   // optional authored arrival: world position, u along the limb, v -1..1 across, bristle about -.7..7 noise combed along the grain
};
void paintLimb(Painter& p, const Spine& axis, const LimbStyle& st);                               // bark, contour, crevices, knots
Spine limbBody(const Spine& axis, uint32_t styleSeed);   // the axis with the swollen half widths paintLimb really uses (to find its true edge)
void paintGrain(Painter& p, const Spine& axis, const LimbStyle& st, BBox at, int count, float hw, float len);   // extra hair-thin bark strokes in a window, following the same grain as paintLimb
void setArrival(Painter& p, BBox bb, std::function<float(V2 world, const Texel& now)> f);   // rewrites the ink clock of everything painted so far inside bb (return -1e9 to leave a texel)
std::function<void()> firstInk(Painter& p, BBox bb);   // call the result after each overlapping form: where it covers wood that is already painted it keeps the earlier clock, so late marks never punch holes
std::function<void()> clipToWood(Painter& p, BBox bb);   // call before painting on top of something; call the result afterwards: marks that fell on bare paper vanish
void paintTwigs(Painter& p, const Spine& axis, int count, float lenFrac, uint32_t seed, float t0 = 0, float t1 = 0, std::vector<SP>* tips = nullptr, float tipW = .18f);  // crooked side branches; tips returned for foliage
struct FoliageStyle { uint32_t seed = 1; float leaf = 1.2f; Pig a = pal::JADE, b = pal::JADEL, dark = pal::JADED; float dens = 1; float gold = .05f; float t0 = 0, t1 = 0; float tone = 0; };   // tone: -.3 shaded .. +.3 sunlit   // leaf: leaf length in world units
void paintFoliage(Painter& p, V2 c, float rx, float ry, const FoliageStyle& st);                  // one cloud-like pad: wash, dabs, dark underside, broken rim
void paintGoldVein(Painter& p, const Spine& s, uint32_t seed, float t0 = 0, float t1 = 0);        // broken islands with ochre gaps
void paintGoldTree(Painter& p, const Spine& s, uint32_t seed, int depth = 2, float t0 = 0, float t1 = 0);   // a gold vein that forks like a root
void paintCliff(Painter& p, const Path& top, float height, uint32_t seed, float dens = 1, float detail = 1, float t0 = 0, float t1 = 0);  // axe-cut strokes under an authored top edge, lost in mist
void paintMountain(Painter& p, const Path& ridge, float height, uint32_t seed, Pig col, float dens = 1, float detail = 1, float t0 = 0, float t1 = 0); // ridge polyline, texture strokes, lost foot
void paintSnowOn(Painter& p, const Spine& top, float thick, uint32_t seed, float t0 = 0, float t1 = 0, float grow = 0);   // grow > 0: arrival rises with height, so snow lands as a thin broken line and thickens. gofun snow lying along an upper edge, blue-grey underside
}  // namespace sumi
