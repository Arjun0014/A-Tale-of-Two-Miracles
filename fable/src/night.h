// Night: the feather, the ink that opens from it, the moon the ink never enters.
#pragma once
#include "film.h"
namespace fude {
// The finished night: brushed ink of density NIGHT (SUMIB) over the whole sheet, wound round a moon of bare paper.
// amount 0..1 scales the density of the ink. moonR <= 0: no moon. Exactly the backdrop stageNight ends on at t = 92.
void drawNight(Canvas& c, float t, float amount = 1, float moonX = MOONX, float moonY = MOONY, float moonR = MOONR);
// The crow on black: replaces the thin printed outlines of bird(CROW, .., night > 0) by dry, broken touches of white on some feathers.
// Call it on the marks before drawBird. amount 0..1; plain 1 leaves the marks exactly as they were.
void scratch(std::vector<Mark3>& marks, const Cam& cam, float amount = 1, float plain = 0);
// false: stageNight dissolves the scratches back into bird()'s own lines just before t = 92, so that the join matches crowAt4 as bird() draws it.
// true : stageNight keeps them to the end; the stage after 92 must then call scratch(marks, cam) on the crow too.
constexpr bool CROW_JOIN_DRY = true;
}  // namespace fude
