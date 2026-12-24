// The studio's brush. A Painter records marks (strokes, washes, shaders) in world units and rasterises
// them into a pigment Canvas. Pigment is stored as per-channel transmittance T plus body colour C, so
//   result = below * T + C
// Every texel also stores an ink ARRIVAL value (0..1) used by the compositor to let the ink arrive, bleed and dry.
#pragma once
#include "core.h"
namespace sumi {
struct Texel { float t[3] = {1, 1, 1}, c[3] = {0, 0, 0}, arr = 0, gold = 0, d = 0; };
struct Canvas {
  int w = 0, h = 0; float ox = 0, oy = 0, sc = 1;  // px = (world - o) * sc
  std::vector<Texel> px;
  Canvas() {}
  Canvas(float x0, float y0, float x1, float y1, float scale) : w(int(std::ceil((x1 - x0) * scale))), h(int(std::ceil((y1 - y0) * scale))), ox(x0), oy(y0), sc(scale), px(size_t(w) * h) {}
  Texel& at(int x, int y) { return px[size_t(y) * w + x]; }
};
// deposit density a of pigment col. body 0 = transparent stain (multiplies), 1 = opaque body colour.
inline void deposit(Texel& t, const Pig& col, float a, float body, float arr, float gold = 0) {
  if (a <= 0.0005f) return;
  float st = a * (1 - body), bo = clampf(a * body);
  if (st > 0) {
    float r = std::exp(std::log(col.r + .004f) * st), g = std::exp(std::log(col.g + .004f) * st), b = std::exp(std::log(col.b + .004f) * st);
    t.t[0] *= r; t.t[1] *= g; t.t[2] *= b; t.c[0] *= r; t.c[1] *= g; t.c[2] *= b;
  }
  if (bo > 0) {
    float k = 1 - bo; t.t[0] *= k; t.t[1] *= k; t.t[2] *= k;
    t.c[0] = t.c[0] * k + col.r * bo; t.c[1] = t.c[1] * k + col.g * bo; t.c[2] = t.c[2] * k + col.b * bo; t.gold *= k;
  }
  if (gold > 0) t.gold = std::max(t.gold, gold * clampf(a));
  float w = std::min(a, 1.5f); t.d += w; t.arr += (arr - t.arr) * (w / t.d);
}

// ---- spines -----------------------------------------------------------------------------------
struct SP { float x, y, w = 1, p = 1; };       // position, HALF width (world units), ink load
using Spine = std::vector<SP>;
Spine cr(const Spine& ctrl, float step = 0);    // Catmull-Rom through authored control points, resampled by arc length
Spine wobble(const Spine& s, float amp, float wavelength, uint32_t seed);   // hand tremor, normal offset
inline V2 pos(const SP& s) { return {s.x, s.y}; }
float spineLen(const Spine& s);
SP spineAt(const Spine& s, float u);            // u in 0..1 by arc length
V2 spineDir(const Spine& s, float u);
Spine taper(Spine s, float in, float out, float tip = .05f); // multiply widths: ramps over the first/last fraction

struct Brush {
  Pig col = pal::INK; float dens = 1, body = 0;
  float dry = .25f;      // 0 fully wet .. 1 broken dry brush
  float nb = 10;         // number of bristle clumps across the stroke
  float streak = 5;      // streak length in stroke half-widths
  float fade = .3f;      // ink running out along the stroke
  float edge = .25f, edgeW = .16f;   // pigment pooled at the drying edge
  float rough = .07f, roughF = 1.2f; // independent wander of the two edges (fraction of half width, cycles per half-width)
  float soft = 0;        // feathered sides (fraction of half width)
  float pool = .25f;     // slow variation of density
  float gran = .25f;     // paper tooth granulation
  float t0 = 0, t1 = 0, lag = 0;     // arrival along the stroke; lag delays the outer bristles
  float gold = 0; uint32_t seed = 1; float px0 = 0;  // px0: minimum rendered half-width in px (keeps hairlines alive)
};
using Path = std::vector<V2>;
struct Fill {
  Pig col = pal::INK, col2 = pal::INK; float dens = 1, body = 0;
  float mixAmt = 0, mixF = .2f;      // wet-in-wet second pigment, frequency in cycles per world unit
  float edge = .35f, edgeW = 1;      // evaporation line (world units)
  float soft = 0;                    // feather (world units)
  float var = .25f, varF = .3f;      // mottling
  float gran = .25f;
  V2 g0{0, 0}, g1{0, 0}; float d0 = 1, d1 = 1;       // density gradient: d0 at g0 .. d1 at g1 (use for lost edges)
  float streakAmt = 0, streakAng = 0, streakF = 1;   // directional bristle texture
  float t0 = 0, t1 = 0; int tmode = 0;               // arrival: 0 uniform t0, 1 along g0->g1, 2 noisy bleed from t0 to t1 (edge last)
  float gold = 0; uint32_t seed = 1;
};
struct Px { Pig col = pal::INK; float a = 0, body = 0, arr = 0, gold = 0; };
struct BBox { float x0, y0, x1, y1; };

struct Mark { BBox bb; virtual ~Mark() {} virtual void raster(Canvas& c, int y0, int y1, void* scratch) const = 0; };
struct Painter {
  std::vector<std::unique_ptr<Mark>> marks; std::vector<Aff> stack; Aff xf; float hidden = 0;
  void push(const Aff& a) { stack.push_back(xf); xf = xf * a; }
  void pop() { xf = stack.back(); stack.pop_back(); }
  void stroke(const Spine& s, const Brush& b);                  // s: resampled spine (use cr())
  void line(const std::vector<V2>& p, float halfw, Pig col, float dens = 1, uint32_t seed = 1, float body = 0, bool curved = true); // ink contour with pressure
  void fill(const Path& p, const Fill& f);
  void func(BBox bb, std::function<Px(V2 world, float sc)> f);  // arbitrary shader, NOT affected by xf
  void render(Canvas& c, int threads = 0) const;                // band-parallel, order preserving
};
// ---- path helpers ------------------------------------------------------------------------------
Path smoothPath(const Path& ctrl, int sub = 8);                        // closed Catmull-Rom
Path roughen(const Path& p, float amp, float wavelength, uint32_t seed);   // organic boundary, resampled
Path blob(V2 c, float rx, float ry, float irregular, uint32_t seed, int n = 14, float angle = 0);
Path quad(V2 a, V2 b, V2 c, V2 d);
Path ellipse(V2 c, float rx, float ry, int n = 28, float ang = 0);
float toothAt(float px, float py);  // paper tooth in canvas pixels

// ---- sheets: baked paintings on disk, memory mapped --------------------------------------------------
struct Sheet {
  struct Level { int w, h; const uint16_t* px; const uint8_t* occ; int ow, oh; };  // 8 x u16 per texel : T rgb, C rgb, arrival, gold ; occ = 32px tile non-empty
  std::vector<Level> lv; float x0 = 0, y0 = 0, x1 = 0, y1 = 0, sc = 1; std::string name;
  void* map = nullptr; size_t mapLen = 0; std::vector<uint8_t> own;
  ~Sheet();
};
void saveSheet(const std::string& path, Canvas& c);                    // writes full mip chain
std::shared_ptr<Sheet> loadSheet(const std::string& path);
std::shared_ptr<Sheet> liveSheet(Canvas& c, int levels = 1);            // in-memory sheet for per-frame drawing
}  // namespace sumi
