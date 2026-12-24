// fable still <sec|frame f> out.png [--w 1920]            one frame ("25s", "25.5s" or a bare frame number)
// fable strip <t0 s> <t1 s> <n> out.png [--w 480] [--cols 4]   n frames evenly spaced on one sheet
// fable crop <time> out.png --w 3840 --at X Y              1:1 1920x1080 crop of a 4K frame centred on design position X,Y
// fable coin out.json [--fps 60]                          motion of the coin from the throw to the last frame
// fable plate out.png [--w 3840]                          the bare sheet behind the last frame, without coin or shadow
// fable raw <f0> <f1> [--w 1920] [--fps 60]                rgb24 frames to stdout (frame n is drawn at n / fps seconds)
#include "film.h"
#include <chrono>
#include <omp.h>
using namespace fude;
namespace fude { WEAK CoinPose coinAt(float t); }
static float when(const char* s) { size_t n = strlen(s); return s[n - 1] == 's' ? atof(s) : atoi(s) / 24.f; }
static void render(Canvas& c, float t, int sub, float shutter, std::vector<uint8_t>& o) {
  static std::vector<float> acc; acc.assign(size_t(c.W) * c.H * 3, 0.f);
  for (int i = 0; i < sub; i++) { c.clear(); float q = sub > 1 ? t + ((i + .5f) / sub - .5f) * shutter / 24.f : t; if (int(q * 24 + 1e-3) >= FRAMES) q = t; drawFilm(c, std::max(0.f, q)); c.flush(); c.develop(acc, 1.f / sub); }
  quantise(acc, c.W, c.H, o);
}
int main(int ac, char** av) {
  int W = 1920, sub = 1, cols = 4, fps = 24; float shutter = .4f, ax = 960, ay = 540; std::vector<const char*> a;
  for (int i = 1; i < ac; i++) { std::string s = av[i]; if (s == "--w") W = atoi(av[++i]); else if (s == "--sub") sub = atoi(av[++i]); else if (s == "--fps") fps = atoi(av[++i]); else if (s == "--cols") cols = atoi(av[++i]); else if (s == "--shutter") shutter = atof(av[++i]); else if (s == "--threads") omp_set_num_threads(atoi(av[++i])); else if (s == "--at") { ax = atof(av[++i]); ay = atof(av[++i]); } else a.push_back(av[i]); }
  if (a.empty()) { fprintf(stderr, "see main.cpp\n"); return 1; } initFude(); std::string m = a[0]; std::vector<uint8_t> o;
  if (m == "still") { Canvas c(W, W * 9 / 16); auto t0 = std::chrono::steady_clock::now(); render(c, when(a[1]), sub, shutter, o); fprintf(stderr, "%.2f s\n", std::chrono::duration<float>(std::chrono::steady_clock::now() - t0).count()); writePNG8(a[2], c.W, c.H, o.data()); }
  else if (m == "crop") { if (W < 3840) W = 3840; Canvas c(W, W * 9 / 16); render(c, when(a[1]), sub, shutter, o); int w = 1920, h = 1080, x0 = std::clamp(int(ax * c.S) - w / 2, 0, c.W - w), y0 = std::clamp(int(ay * c.S) - h / 2, 0, c.H - h); std::vector<uint8_t> q(size_t(w) * h * 3); for (int y = 0; y < h; y++) memcpy(&q[size_t(y) * w * 3], &o[(size_t(y + y0) * c.W + x0) * 3], w * 3); writePNG8(a[2], w, h, q.data()); }
  else if (m == "strip") { if (W == 1920) W = 480; float t0 = when(a[1]), t1 = when(a[2]); int n = atoi(a[3]); int h = W * 9 / 16, rows = (n + cols - 1) / cols; std::vector<uint8_t> S(size_t(W) * cols * h * rows * 3, 255); Canvas c(W, h); for (int i = 0; i < n; i++) { float t = n > 1 ? lerp(t0, t1, i / float(n - 1)) : t0; render(c, t, sub, shutter, o); int X = i % cols * W, Y = i / cols * h; for (int y = 0; y < h; y++) memcpy(&S[(size_t(Y + y) * W * cols + X) * 3], &o[size_t(y) * W * 3], W * 3); } writePNG8(a[4], W * cols, h * rows, S.data()); }
  else if (m == "plate") { Canvas c(W, W * 9 / 16); paperClock(c, T_END); c.finish(o); writePNG8(a[1], c.W, c.H, o.data()); }
  else if (m == "coin" && coinAt) { FILE* f = fopen(a[1], "w"); int f0 = int(std::ceil(110.95 * fps)), f1 = 120 * fps - 1;
    fprintf(f, "{\n \"film\": \"A Tale of Two Miracles - The Heron and the Crow\",\n \"units\": \"px at 1920x1080, origin top left, y down; degrees; seconds\",\n \"theta\": \"turn about the near-horizontal axis, top edge going away. 0 heron face, 90 on edge (heron face to the sky), 180 crow face, 270 on edge (crow face up)\",\n \"roll\": \"clockwise on screen\",\n \"perspective\": \"pinhole, eye 2304 px in front of the coin centre\",\n \"thickness_over_diameter\": 0.105,\n \"shadow_last_frame\": {\"cx\": 960, \"cy\": 920, \"rx\": 375, \"ry\": 78},\n \"fps\": %d,\n \"poses\": [\n", fps);
    for (int i = f0; i <= f1; i++) { float t = std::min(T_END, i / float(fps)), h = 1 / 240.f; CoinPose p = coinAt(t), q = coinAt(std::min(T_END, t + h)), r = coinAt(t - h); float dt = std::min(T_END, t + h) - (t - h); fprintf(f, "  {\"frame\": %d, \"t\": %.5f, \"cx\": %.3f, \"cy\": %.3f, \"dia\": %.3f, \"theta\": %.3f, \"theta_mod360\": %.3f, \"roll\": %.3f, \"vx\": %.3f, \"vy\": %.3f, \"omega\": %.3f}%s\n", i, t, p.cx, p.cy, p.dia, p.theta * 180 / PI, std::fmod(p.theta * 180 / PI, 360.f), p.roll * 180 / PI, (q.cx - r.cx) / dt, (q.cy - r.cy) / dt, (q.theta - r.theta) / dt * 180 / PI, i < f1 ? "," : ""); } fprintf(f, " ]\n}\n"); fclose(f); }
  else if (m == "raw") { Canvas c(W, W * 9 / 16); for (int f = atoi(a[1]); f < atoi(a[2]); f++) { render(c, std::min(T_END, f / float(fps)), sub, shutter, o); if (fwrite(o.data(), 1, o.size(), stdout) != o.size()) return 1; } }
}
