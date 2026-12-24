// Sheet registry + helpers shared by every scene file.
#pragma once
#include "compose.h"
namespace sumi {
struct SheetJob { std::string name; BBox bb; float sc; std::function<void(Painter&)> paint; };   // sc: texels per world unit
std::vector<SheetJob>& jobs();
struct Reg { Reg(const char* n, BBox bb, float sc, std::function<void(Painter&)> f) { jobs().push_back({n, bb, sc, std::move(f)}); } };
std::shared_ptr<Sheet> sheet(const std::string& name);   // cached; aborts with a clear message if it has not been baked
bool haveSheet(const std::string& name);
Layer sheetLayer(const std::string& name, float elev, float order, float opac = 1);
// draw a Painter live for this frame, sized to what the camera sees on plane `elev` inside bb
Layer liveLayer(const Painter& p, const Scene& s, BBox bb, float elev, float order, float over = 1.3f);
void addPassages(Scene& s, float t);      // every passage appends its layers
Cam filmCam(float t);
Scene filmScene(float t);
extern int gSub;                            // subframes of the current render (Scene::sub is set to this before passages run)
extern int gW, gH;                         // output size of the current render (used to size live layers)
}  // namespace sumi
