#include "film.h"
namespace fude {
WEAK void paperPan(float t, float& x, float& y, float& z);
void paperClock(Canvas& c, float t) { c.px0 = 0; c.py0 = 0; c.pz = 1; c.pr = 0; if (paperPan) paperPan(t, c.px0, c.py0, c.pz); }
void drawFilm(Canvas& c, float t) {
  paperClock(c, t);
  if (t < T1) { if (stageStroke) stageStroke(c, t); } else if (t < T2) { if (stageWorld) stageWorld(c, t); } else if (t < T3) { if (stageTree) stageTree(c, t); } else if (t < T4) { if (stageNight) stageNight(c, t); } else if (stageCoin) stageCoin(c, t);
}
}  // namespace fude
