// The medallion: exact motion (px at 1920x1080, origin top left, seconds) and its relief designs.
#pragma once
#include "sis_kit.h"
namespace sumi {
struct CoinPose {
  float cx = 960, cy = 540, dia = 475;   // projected centre and diameter, px
  float theta = 0, omega = 0;            // radians, radians/s about `axis`. 0 = side A to the lens (emblem, later root), pi = leaf, 2 pi = root. positive: the top edge comes toward the lens
  V3 axis{1, 0, 0};                      // spin axis in view space (x right, y down, z into the picture)
  float roll = 0;                        // tilt of the axis on the picture plane, radians
  float vx = 0, vy = 0, ay = 0;          // px/s, px/s^2
  float elev = 0;                        // height above the page, world units
  float shX = 960, shY = 900, shRx = 200, shRy = 40, shSoft = .5f, shDens = .3f;   // shadow on the page, px
  float light = 0, lightAmt = 0;         // position of the highlight along the rim (-1 left .. 1 right) and its strength
  float glint = -9;                      // travelling first glint across the relief
  float alpha = 0; int front = 0;        // presence of the metal over the painting; side A: 0 = paired emblem, 1 = root (it changes only while turned away)
  float thick = .21f;                    // thickness / radius
  V3 lightDir{-.533f, -.717f, -.635f};   // direction TOWARD the key light, view space
  V3 fillDir{.38f, .60f, -.70f};         // toward the paper bounce that fills the lower planes
  float thickPx() const { return thick * .5f * dia; }
};
CoinPose coinPose(float t);
bool writeCoinJSON(const char* path);    // exact motion, last 12 poses, shadow, light and camera convention
float coinWorldRadius(float t);          // radius on the page of the closing seed / coin, world units
constexpr float COIN_END = 2303.f / 24.f, COIN_LAUNCH = 92.0f;
namespace sis {
// relief heights on the unit disc, y up the page (crown of the design at -y). 0 = field, about 1 = lip height
const Grid& reliefSeed(); const Grid& reliefLeaf(); const Grid& reliefRoot();
struct Edge { Path p; float w; };        // drawn outline of the closed-seed relief, unit disc, ordered so that the raised form lies to the left of travel
const std::vector<Edge>& seedEdges();
extern const std::vector<V2> SEAM;       // the S between the sisters, world units
float seamY(float x);                    // the same S as a function of x
}
}  // namespace sumi
