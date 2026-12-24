// Timber architecture in real perspective, decks, bridges, folded-paper lanterns, cords, banners.
#pragma once
#include "kit_people.h"
namespace sumi {
struct Eye { float cx = 0, hy = 0, D = 80; };                       // vanishing point (page), viewing distance in world units
inline V2 pv(const Eye& e, V3 q) { float k = e.D / std::max(e.D * .15f, e.D + q.z); return {e.cx + (q.x - e.cx) * k, e.hy + (q.y - e.hy) * k}; }   // q: x right, y page down, z away from us
struct Tone { float mist = 0; Pig air = pal::PAPER; float dark = 0; float t0 = 0; };   // aerial perspective, lamp-lit dark, arrival
inline Pig tone(Pig c, const Tone& a) { Pig d = {c.r * .50f, c.g * .40f, c.b * .34f}; return mix(mix(c, d, a.dark), a.air, a.mist); }
enum Roof { R_TILE, R_THATCH, R_BOARD };
struct House {
  uint32_t id = 1; V3 at{0, 0, 0}; float w = 24, d = 15, h = 9; float yaw = .5f; int floors = 1; float shrink = .82f;   // at: centre of the footprint at floor level; upper floors shrink
  Roof roof = R_TILE; float pitch = .62f, over = 3, sweep = 1.3f; Pig wall = hex(0xD9C6A2), timber = hex(0x5E4632), roofCol = hex(0x5C5450); float lit = .8f; Pig glow = pal::LAMP;
  bool deck = true; float deckOut = 4; bool rail = true; float stilts = 0; float detail = 1; Tone tone;
};
struct Win { V2 at; float r; float lit; };                          // centres of lit windows, for light layers
void paintHouse(Painter& p, const Eye& e, const House& h, std::vector<Win>* wins = nullptr);
struct Walk { std::vector<V3> path; float half = 3; uint32_t id = 1; bool rope = false; float railH = 4.2f, post = 3.4f, thick = .8f; Pig wood = hex(0x9A7B58); Tone tone; float detail = 1; float rx0 = -1e9f, rx1 = 1e9f; };   // centre line of a deck or bridge; rx0..rx1: extent of the near rail
enum { W_DECK = 1, W_FAR = 2, W_NEAR = 4 };
void paintWalk(Painter& p, const Eye& e, const Walk& w, int what);
V3 walkAt(const Walk& w, float x);                                  // deck point at page x (centre line)
void paintPost(Painter& p, V2 a, V2 b, float hw, Pig c, uint32_t seed, const Tone& tn = {}, float ink = .05f);   // a timber: wash, grain, two unequal ink edges
struct Lantern { uint32_t id = 1; float r = 1.5f, h = 3.8f; bool red = false; bool binding = false; float cord = 1.2f, tassel = 2.2f; float lit = 1; int ribs = 9; Tone tone; float detail = 1; Pig paper = pal::LAMP; };
struct LampPose { V2 hang; float ang = 0; float tasselAng = 0; float flick = 1; };
V2 lampPoint(const Lantern& l, const LampPose& q, float x, float y);  // x -1..1 across, y 0 hang .. 1 top cap .. 2 bottom cap, rotated with the swing
void paintLantern(Painter& p, const Lantern& l, const LampPose& q);
float flicker(float t, uint32_t id);                                 // soft, never strobing
float sway(float t, uint32_t id, float x, float gust = 0);           // pendulum angle, phase travels with x
std::vector<V2> sagCord(V2 a, V2 b, float sag, int n = 12);
void paintCord(Painter& p, const std::vector<V2>& c, float hw, Pig col, uint32_t seed, const Tone& tn = {});
void paintBanner(Painter& p, V2 a, V2 b, float drop, Pig col, float t, uint32_t id, const Tone& tn = {}, float wind = 1);        // cloth hung from two points
void paintStreamer(Painter& p, V2 a, float length, float width, float angle, Pig col, float t, uint32_t id, const Tone& tn = {}, float wind = 1);
void paintLadder(Painter& p, V2 topL, V2 topR, V2 footL, V2 footR, int rungs, uint32_t id, const Tone& tn = {});
struct Glow { V2 at; float r = 8, amt = .6f; Pig col = pal::LAMP; };
Layer glowLayer(std::vector<Glow> g, float elev, float order, float amb = 1, Pig ambCol = {1, 1, 1}, int step = 8);  // multiplicative light field; amb < 1 darkens everything first
}  // namespace sumi
