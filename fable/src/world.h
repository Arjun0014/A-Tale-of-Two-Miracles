// "They paint the world" - shared declarations for the world passage (17.0 - 41.0 s).
#pragma once
#include "film.h"
#include <array>
#include <memory>
namespace fude { namespace world {
// ---- flight -------------------------------------------------------------------------------------------------------
Cam camAt(float t);                                       // the travelling camera (world space)
V3 at(float t, float sx, float sy, float depth);          // world point that is seen at design px (sx,sy), this deep, at time t
inline float dep(const Cam& c, V3 p) { return dot(p - c.p, c.F); }
inline float aerial(float d, float near_, float far_, float lo) { return lerp(1.f, lo, smooth(near_, far_, d)); }
// a thing to be painted at a depth; far things first
struct Item { float z; std::function<void()> draw; };
using Items = std::vector<Item>;
// ---- rock ---------------------------------------------------------------------------------------------------------
void ridges(Canvas& c, const Cam& cam, float t);          // the first sweeps (always the farthest things)
void crags(Canvas& c, const Cam& cam, float t, Items& it);
void gorge(Canvas& c, const Cam& cam, float t, Items& it); // two cliffs, the waterfall, the river
// ---- bamboo -------------------------------------------------------------------------------------------------------
void grove(Canvas& c, const Cam& cam, float t, Items& it);
// ---- the wide flat brush ------------------------------------------------------------------------------------------
struct Wash { float drop = 260, dens = .8f, q1 = .6f, hairs = 60, streak = 900, tapIn = .16f, tapOut = .35f, reserve = 0; Ink ink = SUMI; uint32_t seed = 1; };   // streak in design px
void washRidge(Canvas& c, const std::vector<V2>& P, const Wash& w, float u);
void washSun(Canvas& c, float cx, float cy, float R, float u, float mistY);
void fir(Canvas& c, float x, float y, float h, float dens, float u, uint32_t seed);
// ---- small shared strokes ----------------------------------------------------------------------------------------
void mistLayer(Canvas& c, const Cam& cam, V3 anchor, float top, float soft, float amount, uint32_t seed, float t, float scale = 14);
} }
