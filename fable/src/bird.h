// The twins. One skeleton, two paintings: the crow is ink laid on paper, the heron is paper kept out of the ink.
#pragma once
#include "fude.h"
namespace fude {
struct Pose {
  V3 pos{0, 0, 0}; float yaw = 0, pitch = 0, roll = 0, scale = 1;   // yaw 0: flies toward +x (screen right), +90 deg: into the picture
  float phase = 0, amp = .75f, dih = .12f;   // wing beat: phase 0 = wings highest, 0..pi downstroke
  float fold = 0;                             // 0 spread .. 1 folded on the back
  float neck = .7f;                           // 0 drawn back .. 1 stretched
  float headYaw = 0, headPitch = 0;           // relative to the body
  float legs = 0;                             // 0 trailing (heron) / tucked (crow) .. 1 reaching down to stand
  float tail = .35f;                          // fan of the tail
  float beak = 0;                             // open
  float flare = 0;                            // wings cupped forward to brake
  uint32_t seed = 1;
};
struct Mark3 { Rs r; Fude f; float z; int id; };   // z: painter's depth (larger = painted earlier)
enum Kind { HERON, CROW };
struct BirdLook { float dens = 1, line = 1.25f, shade = 1, night = 0; float halo = .40f; };   // night 0..1: how much black surrounds us. halo: sotoguma, the pale wash laid round a white bird so that it shines (scaled by shade, off at night)
std::vector<Mark3> bird(Kind k, const Pose& p, const Cam& cam, const BirdLook& l = {});
void drawBird(Canvas& c, const Cam& cam, const std::vector<Mark3>& m, float u1 = 1, float u0 = 0, float fog = 1);
V3 birdPoint(const Pose& p, V3 local);
}  // namespace fude
