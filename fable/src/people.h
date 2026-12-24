// The people of the hill: one small skeleton, each figure painted in a handful of strokes.
#pragma once
#include "film.h"
namespace fude {
struct Act { float lean = .03f, look = 0, bend = 0; V3 L{-.17f, .42f, .05f}, R{.17f, .42f, .05f}; float yaw = 0; float lunge = 0, kneel = 0; };   // lunge: weight thrown on the front foot; kneel: down on the ground. hands: right, up, forward of the feet, in body heights. yaw 0 back to us, +pi/2 faces right, pi faces us
Act mixA(const Act& a, const Act& b, float t);
struct Fig {
  float x = 960, y = 900, h = 120; Act a;                                   // feet and height, design px
  float headR = .068f, shoulderY = .80f, hipY = .47f, hem = .10f, wide = 1, arm = .36f;   // proportions; hem: height of the robe's edge above the ground
  float tone = .5f; int hat = 0;                                            // hat 0 none (hair) 1 conical, on the head 2 kerchief 3 hat worn on the back
  int hair = 0;                                                             // 0 topknot 1 bun low 2 child's bob 3 grey
  float sash = 1; bool red = false; bool cape = false; int prop = 0;        // prop 1 petal in both hands 2 naruko (bird clappers) 3 bamboo broom 4 hat in the right hand 5 staff
  float walk = 0, step = 0;                                                 // stride 0..1 and its phase
  float wind = 0, t = 0; uint32_t seed = 1;
  float cup = 0; V3 bowl{0, 0, 0};                                          // both hands make a bowl; its centre in body coordinates
  float swing = 0;                                                          // how fast the broom or the clappers are moving, -1..1: the twigs trail
  float propInk = 1; float ink = 1, gone = 0;                                                  // painted 0..1; taken away again 0..1 (hands first)
};
Fig childFig(const ChildPose& p);                                           // the child as a figure, for poses the kit does not name
void drawFig(Canvas& c, const Fig& f);
V2 figPoint(const Fig& f, V3 p);                                            // body point -> design px
}  // namespace fude
