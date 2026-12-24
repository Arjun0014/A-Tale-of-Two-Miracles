// Articulated miniature figures, drawn live with the brush. An adult is about 10 units tall, a child about 6.
// The skeleton is solved in page space: feet are planted on given contacts, hands really reach their targets.
#pragma once
#include "../engine/studio.h"
namespace sumi {
enum Hair { H_TOPKNOT, H_BUN, H_HIGHBUN, H_BOB, H_TUFTS, H_ELDER, H_SCARF, H_TAIL, H_KASA };
struct Garb {                          // who is it
  uint32_t id = 1; float h = 10, girth = 1;
  Hair hair = H_TOPKNOT; Pig hairCol = pal::HAIR, skin = pal::SKIN;
  Pig robe = pal::SAGE, trim = pal::INKV, sash = pal::UMBER, legs = pal::SEPIA, inner = pal::GOFUN;
  float len = .8f;                     // hem along the leg: 0 hip, .5 knee, 1 ankle
  float sleeve = 1, cuff = .86f;       // sleeve: hanging depth; cuff: how far down the forearm the sleeve ends
  bool vest = false; Pig vestCol = pal::SEPIA; bool apron = false; Pig apronCol = pal::PAPER;
  bool beard = false; float age = 0;   // age 0..1 stoops, thins and greys
};
struct Pose {
  V2 root{0, 0};                       // ground point under the pelvis
  float yaw = 0;                       // 0 faces screen right, PI/2 faces us, PI faces left, -PI/2 faces away
  float pelvis = .96f, shift = 0;      // pelvis height (fraction of leg length) and sideways weight shift
  float lean = 0, curl = 0;            // trunk angles, + tips towards screen right
  float headYaw = 0, nod = 0, tilt = 0; // head turn relative to body, nod + looks down, tilt + tips to screen right
  V2 hand[2]{{0, 0}, {0, 0}}; bool hang[2]{true, true};   // [0] the figure's right hand, [1] the left; hang: relaxed at the side
  float elbow[2]{0, 0};                // -1/+1 forces the elbow side, 0 chooses
  float grip[2]{.4f, .4f}; float wrist[2]{0, 0};          // 0 flat hand .. 1 fist; wrist: extra hand angle
  V2 foot[2]{{0, 0}, {0, 0}}; bool stand[2]{true, true};  // contact of the ball of the foot; stand: default stance under root
  float heel[2]{0, 0};                 // heel lift (radians)
  float swing = 0;                     // arm swing phase used by hanging arms
  float shadow = 1;                    // contact shadow under the feet
  float eye = 1;                       // 1 open, 0 closed or lowered
  int armOrder[2]{0, 0};               // -1 behind the trunk, +1 in front, 0 chooses
};
struct Lit { V2 at{0, 0}; float amt = 0; Pig col = pal::LAMP; float shade = 0; };   // lamp light on the figure; shade: overall dusk 0..1
enum { P_FAR = 1, P_BODY = 2, P_NEAR = 4, P_ALL = 7 };
struct Joints { V2 pelvis, neck, head, shoulder[2], elbow[2], wrist[2], hand[2], hip[2], knee[2], ankle[2]; float headH, s; bool front[2]; };
using Act = std::function<Pose(float)>;                    // a performance is a pure function of time
Joints solvePose(const Garb& g, const Pose& q);
void paintFigure(Painter& p, const Garb& g, const Act& act, float t, const Lit& lit = {}, int parts = P_ALL, float detail = 1, V2 wind = {0, 0});
void paintFigure(Painter& p, const Garb& g, const Pose& q, const Lit& lit = {}, int parts = P_ALL, float detail = 1);
Garb villager(uint32_t id, int people);                    // people 0: canopy greys, sage, ochre; 1: root reds, browns, indigo; negative height ids are children
Garb childOf(uint32_t id, int people);
BBox figureBox(const Pose& q, const Garb& g, float pad = 3);
Layer cluster(const Painter& p, const Scene& s, BBox bb, float elev, float order, float over = 1.25f);   // live drawing on a canvas fixed to bb: pigment grain never swims when the camera moves
// ---- acts ------------------------------------------------------------------------------------
Pose kneelAct(V2 at, float yaw, float t, uint32_t id, const Garb& g, bool oneKnee = false); // sitting on the heels, or one knee raised
Pose standAct(V2 at, float yaw, float t, uint32_t id);     // breathing, weight shifts
Pose walkAct(V2 from, V2 to, float t0, float t1, float t, uint32_t id, const Garb& g);   // planted feet, arms counter-swing
Pose railAct(V2 at, float yaw, float railY, float t, uint32_t id, const Garb& g);        // forearms on a rail
Pose carryAct(V2 from, V2 to, float t0, float t1, float t, uint32_t id, const Garb& g);  // both hands on a bundle in front
// ---- shapes shared with architecture --------------------------------------------------------------
struct CP { float x, y; bool c = false, quiet = false; };  // control point; c marks a corner, where the brush lifts; quiet: the run that starts here is not inked
Path shape(const std::vector<CP>& k, std::vector<std::vector<V2>>* runs = nullptr, bool closed = true, std::vector<uint8_t>* quiet = nullptr);
void inkRun(Painter& p, const std::vector<V2>& pts, float hw, Pig col, float dens, uint32_t seed, float body = 0);   // one brush gesture: enters thin, swells, lifts
struct Wash { Pig col = pal::SAGE; float dens = .8f, under = .95f, tint = .35f; float edge = .45f, edgeW = .10f; float ink = .046f, inkD = 1.0f; float bleed = .5f; Pig col2 = pal::UMBER; float mixA = .22f; Pig inkCol = pal::INK; float grad = .35f; uint32_t seed = 1; const Lit* lit = nullptr; float var = .12f; float t0 = 0; };
void washShape(Painter& p, const std::vector<CP>& k, const Wash& w);   // opaque ground, stain with pooled rim, lamp side, broken contour
}  // namespace sumi
