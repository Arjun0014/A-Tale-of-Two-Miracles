// FUDE - a vector sumi-e brush. Every mark is evaluated analytically, per pixel, per frame, at any resolution.
// Optical model: each pixel holds a transmittance T (ink) and a body colour C:  seen = paper * T + C.
#pragma once
#include "core.h"
namespace fude {
using namespace sumi;

constexpr float DW = 1920, DH = 1080;               // design space; device px = design px * S

struct Ink { float k[3]; };                          // absorption per unit density
inline Ink inkOf(Pig p) { return {{-std::log(p.r + .003f), -std::log(p.g + .003f), -std::log(p.b + .003f)}}; }
extern const Ink SUMI, SUMIW, SUMIB, SHU, BENI, MOE, KIN;   // lamp black, warm, blue-black, vermilion, blossom, young green, gold ochre

enum Mode { STAIN, BODY, RESERVE };                   // transparent ink | opaque colour | bare paper taken back

struct Pt { float x, y, w, s, q, a; };                 // device px, half width px, stroke coordinate (half-widths), ink load 0..1, density gain
struct Fude {
  Ink ink = {{2.42f, 2.36f, 2.26f}}; float dens = 1;   // optical density gain
  Mode mode = STAIN; Pig body = {1, 1, 1};
  float dry = 0;            // extra dryness 0..1
  float hairs = 46;         // bristles across the footprint
  float streak = 7;         // streak length in half widths
  float grad = 0;           // side loading: 0 even, >0 fades toward +v side, <0 toward -v side (|grad| 1 = to nothing)
  float gradPow = 1;
  float hollow = 0;         // both edges dark, light belly (bamboo)
  float rim = .22f;         // pigment gathered at the wet edge
  float rough = .05f;       // edge tremor, fraction of half width
  float edgeDry = .55f;     // outer bristles lift first
  float soft = 0;           // feathered edge, fraction of half width
  float bleed = 0;          // nijimi, design px
  float tooth = .32f;       // paper tooth in the dry passages
  float tk = 60;            // tooth texels per half width
  float pool = .16f;        // slow density drift
  float line = 0;           // contour drawn at both edges (design px), for white birds: reserve + contour in one mark
  float lineSide = 0;       // -1 / +1: contour kept on that side and round the tip, almost lost on the other
  float white = 0;          // RESERVE: shell white (gofun) laid over the paper, 0..1
  float lineDens = 1.1f; float shade = 0;  // grey modelling inside a reserve mark, side loaded by grad
  float capIn = 1, capOut = 1;   // 1 round ends, 0 cut
  float headS = 1e9f, fresh = 0, freshLen = 8;  // stroke still being drawn: head position (s units), wet darkness behind the head
  float sheen = 0;          // light lying on ink that is still wet, just behind the head
  float jag = 0;            // how unevenly the bristles start / leave (s units)
  float endS0 = 1e9f;       // erased from here (s units) to the end
  float tailS0 = -1e9f;     // erased from the start up to here (s units), with bristly edge
  float slant = 0;          // diagonal entry of the brush (s units across the footprint)
  uint32_t seed = 1;
};
struct Px { float dens = 0; float cov = 0; };

struct Tex { int n = 0, lv = 0; std::vector<std::vector<float>> m;      // tileable, square, power of two, box mips
  void build(int n_, std::vector<float> d, bool equalise);
  float at(float x, float y, float lod) const; };
extern Tex T_BR, T_TO, T_CL;                          // bristles, tooth, clouds
void initFude();

struct Canvas;
struct Job { virtual ~Job() {} int y0, y1; virtual void band(Canvas& c, int a, int b) = 0; };
struct Canvas {
  int W, H; float S; std::vector<float> px;            // 6 floats per pixel
  std::vector<std::unique_ptr<Job>> jobs; int threads = 0;
  float px0 = 0, py0 = 0, pz = 1, pr = 0;              // paper transform: design offset, zoom, rotation
  float gain[3] = {1, 1, 1};
  Canvas(int W, int H);
  float* at(int x, int y) { return &px[(size_t(y) * W + x) * 6]; }
  void stroke(std::vector<Pt> p, const Fude& f);         // p in device px
  // free field. f(x,y design px) -> density (mode STAIN), coverage (BODY, RESERVE). step: lattice in device px
  void field(float x0, float y0, float x1, float y1, int step, const Fude& f, std::function<float(float, float)> fn);
  void flush();                                         // rasterise all jobs in order
  void finish(std::vector<uint8_t>& rgb, float vignette = 1);
  void develop(std::vector<float>& acc, float weight, float vignette = 1);   // adds paper * T + C into acc (for motion blur)
  void clear();
};
void paperInit();
// colour of the bare sheet at a design position
void paperAt(const Canvas& c, float X, float Y, float* rgb);

// ---------- authoring helpers ------------------------------------------------------------------------
struct K { float x, y, w, q = 1, a = 1; };              // control point in design px or world units
using Ks = std::vector<K>;
Ks spline(const Ks& c, int sub = 10);                   // Catmull-Rom
struct Cam { V3 p{0, 0, 0}; float yaw = 0, pitch = 0, roll = 0, f = 1500; float ox = 960, oy = 540;   // x right, y up, z into the picture
  V3 R, U, F; void set();
  bool proj(V3 w, float& x, float& y, float& z) const { V3 d = w - p; z = dot(d, F); if (z < .02f) return false; x = ox + f * dot(d, R) / z; y = oy - f * dot(d, U) / z; return true; } };
struct R3 { V3 p; float w; float q = 1, a = 1; V3 side{0, 0, 0}; };   // 3D brush point; side = unit vector of the flat brush, zero = always faces us
using Rs = std::vector<R3>;
Rs spline3(const Rs& c, int sub = 8);
// draw helpers. ref: design px per half width at which bristles were chosen (kept attached to the stroke)
void draw2(Canvas& c, const Ks& k, Fude f, float u1 = 1, float u0 = 0);          // k already resampled, design px
void draw3(Canvas& c, const Cam& cam, const Rs& r, Fude f, float u1 = 1, float u0 = 0, float fog = 1);
inline float tri(float x) { return std::fabs(fract(x) * 2 - 1); }
void quantise(const std::vector<float>& acc, int W, int H, std::vector<uint8_t>& rgb);
bool writePNG8(const std::string& path, int w, int h, const uint8_t* rgb);
}  // namespace fude
