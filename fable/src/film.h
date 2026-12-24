// The film: stages, clock, handoffs. t is always film time in seconds (24 fps, 120 s, 2880 frames, 0..2879).
#pragma once
#include "bird.h"
#define WEAK __attribute__((weak))
namespace fude {
constexpr int FPS = 24, FRAMES = 2880; constexpr float T_END = 2879.f / 24.f;
// ---- stages. Each draws the whole picture for its own window; windows do not overlap. -----------------------------
WEAK void stageStroke(Canvas& c, float t);    //  0.0 -  17.0  one stroke, one becomes two           (lead)
WEAK void stageWorld(Canvas& c, float t);     // 17.0 -  41.0  the birds paint the world              (world.cpp)
WEAK void stageTree(Canvas& c, float t);      // 41.0 -  74.0  gifts, mistake, world without endings (tree.cpp)
WEAK void stageNight(Canvas& c, float t);     // 74.0 -  92.0  feather, ink, night, moon              (night.cpp)
WEAK void stageCoin(Canvas& c, float t);      // 92.0 - 120.0  dance, circle, child, coin             (lead)
constexpr float T1 = 17, T2 = 41, T3 = 74, T4 = 92;

// ---- shared clockwork: the wing beats never lose count, whoever is drawing. phase 0 = wings highest ----------------
inline float beatH(float t) { return 2 * PI * (.62f * t + .10f); }        // heron: slow
inline float beatC(float t) { return 2 * PI * (1.12f * t + .35f); }       // crow: quicker
inline Cam homeCam() { Cam c; c.p = {0, 0, -10}; c.f = 1500; c.set(); return c; }   // 1 world unit = 150 design px on the plane z=0
// Exact poses at the joins. Screen velocity is zero at each join (we travel with the birds). Both sides must match these.
inline Pose heronAt1(float t) { Pose p; p.seed = 1; p.pos = {-1.55f, .85f, 0}; p.scale = .66f; p.yaw = .34f; p.pitch = .07f; p.phase = beatH(t); p.amp = .78f; p.neck = .85f; return p; }
inline Pose crowAt1(float t) { Pose p; p.seed = 2; p.pos = {1.35f, -.75f, 0}; p.scale = .66f; p.yaw = .30f; p.pitch = .05f; p.phase = beatC(t); p.amp = .74f; return p; }
inline Pose heronAt2(float t) { Pose p = heronAt1(t); p.pos = {-1.10f, .55f, 0}; p.scale = .40f; p.yaw = .25f; p.pitch = .04f; return p; }
inline Pose crowAt2(float t) { Pose p = crowAt1(t); p.pos = {.85f, 1.15f, 0}; p.scale = .40f; p.yaw = .22f; return p; }
// join 3 (t = 74): absolutely bare paper.
// join 4 (t = 92): the whole sheet is night (density NIGHT of SUMIB ink) except the moon, a circle of bare paper, and the heron.
constexpr float MOONX = 960, MOONY = 486, MOONR = 330, NIGHT = 1.35f;
inline Pose heronAt4(float t) { Pose p = heronAt1(t); p.pos = {-2.75f, .55f, 0}; p.scale = .92f; p.yaw = .18f; p.pitch = .10f; return p; }
inline Pose crowAt4(float t) { Pose p = crowAt1(t); p.pos = {1.05f, -.30f, 0}; p.scale = .92f; p.yaw = PI - .25f; p.pitch = .06f; return p; }

// ---- kits other stages may borrow ----------------------------------------------------------------------------------
struct CoinPose { float cx = 960, cy = 486, dia = 475; float theta = 0;   // theta: turn about the (near) horizontal axis. 0 = heron face to us, pi/2 = on edge, pi = crow face
  float roll = 0; float ink = 1, gold = 1;                                // how far the drawing / the gold leaf has arrived (0..1)
  float light = 0, glint = -9; float alpha = 1; };
WEAK void drawCoin(Canvas& c, const CoinPose& p);                         // night.cpp's painter also makes the coin (coin.cpp)
struct ChildPose { float x = 960, y = 900, h = 260;                        // feet on the ground, standing height, design px
  float turn = 0;                                                          // 0 back to us, 1 profile to the right, -1 profile to the left
  float armL = 0, armR = 0;                                                // 0 hanging .. 1 straight up
  float cup = 0;                                                           // both hands brought together, held out and up as a bowl
  float look = 0;                                                          // head: 0 level .. 1 thrown back to the sky, -1 looking down at the hands
  float bend = 0;                                                          // knees
  float wind = 0, t = 0; float ink = 1; };                                 // sleeve and hem flutter; ink: 0..1 painted
WEAK void drawChild(Canvas& c, const ChildPose& p);                        // people.cpp
WEAK V2 childPalm(const ChildPose& p, int hand);                           // design px; 0 left, 1 right (both the same when cup = 1)
void drawFilm(Canvas& c, float t);
void paperClock(Canvas& c, float t);                                       // where the sheet of paper is (lead owns it)
}  // namespace fude
