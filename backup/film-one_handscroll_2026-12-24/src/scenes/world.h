// Shared between world.cpp and winter.cpp
#pragma once
#include "kit_nature.h"
namespace sumi {
struct Strand { Spine s; int d; float det; uint32_t sd; };
std::vector<Strand> strands();                         // the muscles and root flares of the trunk
float trunkEdge(float y);                               // page x of the trunk's right edge
void paintTree(Painter& p, std::vector<SP>* tips);     // whole tree without leaves; tips: x, y, twig length, arrival
void paintKnot(Painter& p);                            // the spiral burl at the origin
struct Nest { const char* n; BBox b; float zmin; float feather = .07f; };
void nest(Scene& s, const std::vector<Nest>& v, float elev, float order, std::function<void(Layer&)> tune, float zoomNow, const BBox& view);
float rectMask(V2 p, const BBox& b, float f);
float worldDrain(float t);                             // 1 before 86 s, 0 after 90 s
void passWinter(Scene& s, float t);
}
