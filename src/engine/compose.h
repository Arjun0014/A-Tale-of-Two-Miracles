// Perspective multiplane camera over the painted page. Page plane is z=0, x right, y down, +z toward the lens.
#pragma once
#include "paint.h"
namespace sumi {
struct Cam { float x = 0, y = 0, z = 1; float pitch = 0, yaw = 0, roll = 0; float sx = 0, sy = 0; };  // look-at point on page, zoom = px (at 1920 wide) per world unit, sx/sy: lens shift in 1920-px
constexpr float FOCAL = 2304.f;  // px at 1920 wide
struct View {
  int sub = 0;  // motion-blur subframe this view belongs to
  Cam c; int W, H; float k, F, cx, cy; V3 P, R, D, N;  // camera position, right, down, forward
  View(const Cam& c, int W, int H);
  V3 ray(float u, float v) const { return N * F + R * (u - cx) + D * (v - cy); }
  bool onPlane(float u, float v, float e, V2& o) const { V3 d = ray(u, v); if (d.z > -1e-6f) return false; float s = (e - P.z) / d.z; if (s <= 0) return false; o = {P.x + d.x * s, P.y + d.y * s}; return true; }
  V3 project(V3 p) const { V3 q = p - P; float z = dot(q, N); return {cx + F * dot(q, R) / z, cy + F * dot(q, D) / z, z}; }   // screen px and depth
  float zoomAt(float e) const { return F / std::max(1e-3f, P.z - e); }  // px per unit (top-down)
  float height() const { return P.z; }
  BBox bounds(float e, float marginPx = 0) const;  // world box visible on plane e
};
struct Layer {
  std::shared_ptr<Sheet> tex; float elev = 0, opac = 1;
  bool reveal = false; float tau = 1, soft = .04f, wet = .35f;   // arrival clock in the sheet's 0..1 arrival units
  std::function<V2(V2)> warp; int grid = 16;                       // sampling displacement in world units, lattice evaluated
  std::function<float(V2)> mask;                                   // extra opacity, lattice evaluated
  std::function<Px(V2, float)> shader; int step = 2;               // procedural pigment (instead of tex), lattice evaluated every `step` px
  bool light = false;                                              // shader.col is a multiplicative light gain (may exceed 1), a = amount
  BBox bb{-1e9f, -1e9f, 1e9f, 1e9f};                               // bounds for shader layers
  Aff place, inv; bool placed = false;                             // optional placement of a sheet: world = place(sheet)
  float bias = 0; int onlySub = -1; float order = 0; const char* name = "";         // layers are composited by ascending order
  void setPlace(const Aff& a) { place = a; placed = true; float q = a.a * a.d - a.b * a.c; inv = {a.d / q, -a.b / q, -a.c / q, a.a / q, 0, 0}; V2 t = inv({a.tx, a.ty}); inv.tx = -t.x; inv.ty = -t.y; }
};
struct Scene {
  std::vector<Layer> layers; float t = 0;
  std::function<Cam(float)> cam;                                   // seconds -> camera
  std::function<bool(const View&, float u, float v, float* rgb)> solid;   // opaque 3D geometry replacing the page (desk, rollers); return true if hit
  std::function<void(const View&, float u, float v, V2 page, float* rgb)> after;  // per-sample finishing in page space (light falloff, coin composite)
  float goldT = 0, goldGain = 1; float paperGain = 1; int sub = 4; float shutter = .5f; int threads = 0; float grain = 1;
};
inline float subOffset(const Scene& s, int j) { return s.sub > 1 ? ((j + .5f) / s.sub - .5f) * s.shutter / 24.f : 0; }   // time offset of subframe j (motion blur); pair with Layer::onlySub
void initPaper();
void paperAt(V2 w, float zoom, float& shade, float& tooth, float& fleck);
void renderScene(const Scene& s, int W, int H, float* rgb /* W*H*3, display-referred 0..1 */);
void toRGB8(const float* rgb, int n, uint8_t* o, int W);
Cam lerpCam(const Cam& a, const Cam& b, float t);
}  // namespace sumi
