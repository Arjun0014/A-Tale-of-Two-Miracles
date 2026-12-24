// miracles: bake | plate | still | strip | render
#include <omp.h>
#include <sys/stat.h>
#include <chrono>
#include <map>
#include "engine/studio.h"
namespace sumi {
int gW = 1920, gH = 1080, gSub = 4;
std::vector<SheetJob>& jobs() { static std::vector<SheetJob> j; return j; }
static std::string cachePath(const std::string& n) { const char* d = std::getenv("SUMI_CACHE"); return std::string(d ? d : "cache") + "/" + n + ".sheet"; }
static std::map<std::string, std::shared_ptr<Sheet>> gS;
bool haveSheet(const std::string& n) { if (gS.count(n)) return true; struct stat st; return stat(cachePath(n).c_str(), &st) == 0; }
std::shared_ptr<Sheet> sheet(const std::string& n) { auto it = gS.find(n); if (it != gS.end()) return it->second; auto s = loadSheet(cachePath(n)); if (!s) { std::fprintf(stderr, "sheet '%s' not baked. run: bin/miracles bake %s\n", n.c_str(), n.c_str()); std::exit(2); } return gS[n] = s; }
Layer sheetLayer(const std::string& n, float elev, float order, float op) { Layer l; l.tex = sheet(n); l.elev = elev; l.order = order; l.opac = op; return l; }
Layer liveLayer(const Painter& p, const Scene& s, BBox bb, float elev, float order, float over) {
  View v(s.cam(s.t), gW, gH); BBox w = v.bounds(elev, 48); w.x0 = std::max(w.x0, bb.x0); w.y0 = std::max(w.y0, bb.y0); w.x1 = std::min(w.x1, bb.x1); w.y1 = std::min(w.y1, bb.y1); Layer l; l.elev = elev; l.order = order; if (w.x1 <= w.x0 || w.y1 <= w.y0) { l.opac = 0; return l; }
  float sc = v.zoomAt(elev) * over; float m = std::max(w.x1 - w.x0, w.y1 - w.y0) * sc; if (m > 4200) sc *= 4200 / m; Canvas c(w.x0, w.y0, w.x1, w.y1, sc); p.render(c, s.threads); l.tex = liveSheet(c, 2); return l;
}
__attribute__((weak)) bool writeCoinJSON(const char* path);
Scene filmScene(float t) { Scene s; s.t = t; s.goldT = t; s.sub = gSub; s.cam = filmCam;
  if (gSub >= 4) {  // slow pans keep crisp ink (short shutter), fast moves get a long shutter and enough samples that neighbours sit within ~2 px
    float dt = 1.f / 24, v = 0; View a(filmCam(t - dt * .5f), 1920, 1080), b(filmCam(t + dt * .5f), 1920, 1080); for (float u : {200.f, 960.f, 1720.f}) for (float w : {120.f, 540.f, 960.f}) { V2 p; if (a.onPlane(u, w, 0, p)) { V3 q = b.project({p.x, p.y, 0}); v = std::max(v, std::hypot(q.x - u, q.y - w)); } float e = a.P.z * .28f; if (a.onPlane(u, w, e, p)) { V3 q = b.project({p.x, p.y, e}); v = std::max(v, .85f * std::hypot(q.x - u, q.y - w)); } }
    float bud = smooth(68.2f, 68.8f, t) * smooth(73.4f, 72.8f, t); s.shutter = std::max(lerp(.20f, .42f, smooth(14, 60, v)), std::max(.36f * bud, .40f * smooth(91.8f, 92.2f, t))); v *= 1 + 1.6f * bud; s.sub = std::min(30, std::max(gSub, int(std::ceil(v * s.shutter / 1.7f)))); }
  addPassages(s, t); std::stable_sort(s.layers.begin(), s.layers.end(), [](const Layer& a, const Layer& b) { return a.order < b.order; }); return s; }
}  // namespace sumi
using namespace sumi;
static double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static bool match(const std::string& pat, const std::string& n) { if (pat == "all") return true; if (!pat.empty() && pat.back() == '*') return n.compare(0, pat.size() - 1, pat, 0, pat.size() - 1) == 0; return pat == n; }
static void shot(const Scene& s, int W, int H, const std::string& out) { std::vector<float> f(size_t(W) * H * 3); renderScene(s, W, H, f.data()); std::vector<uint8_t> o(f.size()); toRGB8(f.data(), W * H, o.data(), W); writePNG(out, W, H, o.data()); }
int main(int ac, char** av) {
  std::vector<std::string> a(av + 1, av + ac); auto opt = [&](const char* k, float d) { for (size_t i = 0; i + 1 < a.size(); i++) if (a[i] == k) { float v = std::atof(a[i + 1].c_str()); a.erase(a.begin() + i, a.begin() + i + 2); return v; } return d; };
  float q = opt("--q", 1), Wf = opt("--w", 1920), sub = opt("--sub", 0), th = opt("--threads", 0); if (th > 0) omp_set_num_threads(int(th)); if (a.empty()) { std::puts("bake|list|plate|still|strip|render"); return 1; } std::string cmd = a[0]; double T0 = now();
  if (cmd == "list") { for (auto& j : jobs()) std::printf("%-28s %6.0f x %-6.0f  x[%.1f %.1f] y[%.1f %.1f] sc %.2f %s\n", j.name.c_str(), (j.bb.x1 - j.bb.x0) * j.sc, (j.bb.y1 - j.bb.y0) * j.sc, j.bb.x0, j.bb.x1, j.bb.y0, j.bb.y1, j.sc, haveSheet(j.name) ? "" : "(unbaked)"); return 0; }
  if (cmd == "bake") { int n = 0; for (auto& j : jobs()) { bool m = false; for (size_t i = 1; i < a.size(); i++) m |= match(a[i], j.name); if (!m) continue; double t = now(); Painter p; j.paint(p); double t1 = now(); Canvas c(j.bb.x0, j.bb.y0, j.bb.x1, j.bb.y1, j.sc * q); p.render(c); double t2 = now(); saveSheet(cachePath(j.name), c); std::printf("%-26s %5dx%-5d %7zu marks  paint %.1fs raster %.1fs pack %.1fs\n", j.name.c_str(), c.w, c.h, p.marks.size(), t1 - t, t2 - t1, now() - t2); std::fflush(stdout); n++; } std::printf("baked %d in %.1fs\n", n, now() - T0); return n ? 0 : 1; }
  if (cmd == "plate") {  // plate names(comma) out.png [x0 y0 x1] : sheets stacked on bare paper, top-down
    std::vector<std::string> names; std::string t; for (char ch : a[1] + ",") { if (ch == ',') { if (!t.empty()) names.push_back(t); t.clear(); } else t += ch; } Scene s; auto s0 = sheet(names[0]); float x0 = a.size() > 3 ? std::atof(a[3].c_str()) : s0->x0, y0 = a.size() > 4 ? std::atof(a[4].c_str()) : s0->y0, x1 = a.size() > 5 ? std::atof(a[5].c_str()) : s0->x1; int W = int(Wf), H = a.size() > 5 ? W * 9 / 16 : int(W * (s0->y1 - s0->y0) / (s0->x1 - s0->x0)); Cam c; c.z = 1920.f / (x1 - x0); c.x = (x0 + x1) / 2; c.y = y0 + (x1 - x0) * H / W / 2; s.cam = [c](float) { return c; }; s.sub = sub > 0 ? int(sub) : 4; s.shutter = 0; for (auto& n : names) s.layers.push_back(sheetLayer(n, 0, 0)); shot(s, W, H, a[2]); std::printf("plate %.2fs\n", now() - T0); return 0; }
  gW = int(Wf); gH = gW * 9 / 16; auto frameT = [](const std::string& f) { return f.back() == 's' ? float(std::atof(f.c_str())) : float(std::atof(f.c_str())) / 24.f; };
  if (sub > 0) gSub = int(sub); else if (cmd == "strip") gSub = 2;
  if (cmd == "still") { for (size_t i = 1; i + 1 < a.size(); i += 2) { double t = now(); Scene s = filmScene(frameT(a[i])); double t1 = now(); shot(s, gW, gH, a[i + 1]); std::printf("still %s build %.2fs comp %.2fs layers %zu\n", a[i].c_str(), t1 - t, now() - t1, s.layers.size()); } return 0; }
  if (cmd == "strip") {  // strip f0 f1 step cols out.png : contact sheet
    int f0 = int(frameT(a[1]) * 24 + .5f), f1 = int(frameT(a[2]) * 24 + .5f), st = std::atoi(a[3].c_str()), cols = std::atoi(a[4].c_str()); int n = (f1 - f0) / st + 1, rows = (n + cols - 1) / cols; int W = gW, H = gH, g = 4; std::vector<uint8_t> o(size_t(W + g) * cols * (H + g) * rows * 3, 40); size_t SW = size_t(W + g) * cols; std::vector<float> f(size_t(W) * H * 3); std::vector<uint8_t> b(f.size());
    for (int i = 0; i < n; i++) { Scene s = filmScene((f0 + i * st) / 24.f); renderScene(s, W, H, f.data()); toRGB8(f.data(), W * H, b.data(), W); for (int y = 0; y < H; y++) std::memcpy(&o[((size_t(i / cols) * (H + g) + y) * SW + size_t(i % cols) * (W + g)) * 3], &b[size_t(y) * W * 3], size_t(W) * 3); } writePNG(a[5], int(SW), (H + g) * rows, o.data()); std::printf("strip %d frames %.1fs\n", n, now() - T0); return 0; }
  if (cmd == "cam") {  // camera audit: apparent speed at the frame centre and at the edge, in px per frame at 1920
    for (int i = 0; i < 2304; i += a.size() > 1 ? std::atoi(a[1].c_str()) : 12) { Cam p = filmCam(i / 24.f), n = filmCam((i + 1) / 24.f); float pan = std::hypot(n.x - p.x, n.y - p.y) * p.z, zm = (n.z / p.z - 1) * 100; std::printf("%4d %5.2fs x %8.2f y %8.2f z %7.2f pitch %.2f | pan %6.1f px/f  zoom %+5.1f %%/f  edge %6.1f\n", i, i / 24.f, p.x, p.y, p.z, p.pitch, pan, zm, pan + std::fabs(zm) * 9.6f); } return 0; }
  if (cmd == "coinjson") { if (!writeCoinJSON || !writeCoinJSON(a.size() > 1 ? a[1].c_str() : "out/coin.json")) { std::fprintf(stderr, "coin export unavailable\n"); return 4; } return 0; }
  if (cmd == "render") {  // render f0 f1(exclusive) : raw rgb24 frames on stdout for the encoder
    int f0 = std::atoi(a[1].c_str()), f1 = std::atoi(a[2].c_str()); std::vector<float> f(size_t(gW) * gH * 3); std::vector<uint8_t> b(f.size()); for (int i = f0; i < f1; i++) { double t = now(); Scene s = filmScene(i / 24.f); renderScene(s, gW, gH, f.data()); toRGB8(f.data(), gW * gH, b.data(), gW); if (std::fwrite(b.data(), 1, b.size(), stdout) != b.size()) return 3; if (i % 24 == 0) std::fprintf(stderr, "frame %d  %.2fs\n", i, now() - t); } std::fflush(stdout); std::fprintf(stderr, "rendered %d-%d in %.1fs\n", f0, f1, now() - T0); return 0; }
  return 1;
}
