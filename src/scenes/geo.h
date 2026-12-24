// The one connected geography. World units (adult = 10 units). x right, y DOWN, origin = seed = heart knot.
#pragma once
#include "../engine/studio.h"
namespace sumi::geo {
constexpr float GROUND = 170;                       // earth line at the trunk
const V2 HEART{0, 0}, FORK{30, -430}, GATE{243, 168}, LANDING{820, 174}, UNDERBELL{694, 551}, VILLAGE{480, -505}, SHRINE{95, 52}, LEAF_RELEASE{585, -533};
constexpr float PAGE_X0 = -1700, PAGE_Y0 = -1290, PAGE_Y1 = 900;   // painted paper; a silk mount continues 130 units above and below
inline Spine trunk() { return cr({{-124, 214, 186}, {-104, 150, 152}, {-74, 60, 126}, {-55, 0, 116}, {-38, -90, 104}, {-20, -200, 96}, {2, -310, 92}, {24, -400, 94}, {30, -440, 88}}); }
inline Spine limbLeft() { return cr({{26, -420, 78}, {-60, -520, 66}, {-190, -575, 54}, {-350, -600, 44}, {-520, -585, 34}, {-700, -560, 24}, {-880, -590, 13}, {-1040, -580, 4}}); }
inline Spine limbLeftHigh() { return cr({{10, -450, 54}, {-60, -640, 40}, {-170, -780, 30}, {-300, -880, 20}, {-440, -930, 9}}); }
inline Spine limbCrown() { return cr({{34, -430, 62}, {70, -580, 48}, {60, -720, 38}, {110, -850, 27}, {90, -980, 14}, {130, -1060, 5}}); }
inline Spine limbRightHigh() { return cr({{44, -460, 48}, {180, -620, 36}, {330, -720, 27}, {520, -760, 18}, {700, -800, 8}}); }
inline Spine bough() { return cr({{36, -424, 72}, {120, -470, 56}, {240, -482, 42}, {360, -478, 32}, {480, -482, 25}, {600, -498, 19}, {720, -540, 14}, {850, -560, 9}, {1000, -600, 3}}); }   // carries Hollybank
inline Spine gateRoot() { return cr({{-20, 150, 50}, {80, 158, 34}, {170, 172, 24}, {250, 186, 20}, {340, 204, 14}, {470, 218, 8}}); }                          // golden channel runs along its crest
inline Spine archRoot() { return cr({{0, 214, 62}, {180, 290, 48}, {340, 340, 42}, {480, 368, 38}, {700, 380, 34}, {900, 430, 28}, {1010, 540, 22}, {1030, 690, 14}}); }    // roof of the root city
inline Spine leftRoot() { return cr({{-60, 220, 70}, {190, 420, 44}, {330, 560, 38}, {392, 720, 26}, {420, 800, 12}}); }                                             // left jamb of the root city
inline Spine lightRoot() { return cr({{820, 175, .5f}, {826, 196, 1.1f}, {818, 240, 2.2f}, {802, 300, 3.4f}, {792, 372, 4.6f}, {764, 440, 4.6f}, {722, 500, 3.6f}, {700, 520, 2}}); } // gold travels down this one
}  // namespace sumi::geo
