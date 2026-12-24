// The great tree, its hill and village; the people; the petals. Passage 41.0 - 74.0 s.
#pragma once
#include "film.h"
namespace fude {
// The restored land, composed for the last scene: under homeCam() the great boughs reach in from the upper left as far as x = 980, the village and the ridge stand right of the middle,
// the ground in front is calm and the sky right of x = 980 is open. (It is the land of the passage seen 4.55 units further to the right; the passage itself uses its own camera.)
// bloom 0..1: how much blossom, ink 0..1: how far it has been painted.
void drawLand(Canvas& c, const Cam& cam, float t, float bloom, float ink);

// ---- kit shared by tree.cpp (stage) and treekit.cpp (drawing) ------------------------------------------------------
V3 hw(float x, float y, float z = 0);               // home-view px at depth z -> world
inline float hs(float z = 0) { return (z + 10) / 1500; }   // home px -> world units at depth z
float groundY(float x, float z);                     // world height of the hill
struct TP { V3 p; float w, q, a; float fh = 0, fc = 0, fl = 0; };   // fh, fc: how far this point sinks under the heron / the crow; fl: gives to the wind
struct TS { std::vector<TP> r; Fude f; float a = 0, b = 1; int layer = 0, limb = -1; };      // [a,b]: when it is painted (0..1)
struct Site { V3 p, n; float R, rot; float fh, fc, fl; uint32_t id; float dh, dc; int kind; float b; };   // a blossom. kind 0 open 1 half 2 bud; dh, dc distance from the birds' feet; b when its twig is painted
struct Tree { std::vector<TS> s; std::vector<Site> b; TP perchH, perchC; std::vector<TP> low; };   // low: the long low bough, from the trunk outward
TP alongLow(float homeX);                            // a point on top of the low bough, for a bird that sidles
const Tree& theTree();
struct Sway { float dH = 0, dC = 0, t = 0, wind = 1; V3 at(V3 p, float fh, float fc, float fl) const; };
void drawTree(Canvas& c, const Cam& cam, const Sway& sw, float ink, float dens = 1, float thin = 1, int layer = -1);
struct Bloom { float open = 1; int gone = 0; float white = .92f, line = 1, alpha = 1, tint = 1; };   // gone: bit per petal already fallen
void drawBlossom(Canvas& c, const Cam& cam, V3 p, V3 n, float R, float rot, uint32_t id, const Bloom& b, int kind = 0);
struct Fx { V3 d, s, n; };                            // a petal's own axes: length, width, face
void drawPetal(Canvas& c, const Cam& cam, V3 p, const Fx& x, float R, uint32_t id, float white, float line, float alpha, float dark = 0, int detail = 0);
extern const Ink ROSEI, STAM;
}  // namespace fude
