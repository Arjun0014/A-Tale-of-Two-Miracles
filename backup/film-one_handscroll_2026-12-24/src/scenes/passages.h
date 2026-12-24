// Every passage appends its layers for time t (seconds). Weak symbols: a build may leave any of them out.
#pragma once
#include "../engine/studio.h"
#define WEAK __attribute__((weak))
namespace sumi {
WEAK void passScroll(Scene& s, float t);     // desk, rollers, unrolling, ink drop, seed (lead)
WEAK void passWorld(Scene& s, float t);      // tree, mountains, cliffs, winter (world artist)
WEAK void passHollybank(Scene& s, float t);  // canopy village (figures artist)
WEAK void passLeaf(Scene& s, float t);       // the falling leaf, decay, threads, sprout, root light (lead)
WEAK float leafGround(float x);              // height of the miniature ground the leaf lands on
WEAK void passUnderbell(Scene& s, float t);  // root city (figures artist)
WEAK void passGate(Scene& s, float t);       // the divided supply (figures artist)
WEAK void passSisters(Scene& s, float t);    // heart chamber (sisters artist)
WEAK void passCoin(Scene& s, float t);       // relief, coin, toss (sisters artist)
WEAK void passAir(Scene& s, float t);        // mist, snow, star (lead)
}  // namespace sumi
