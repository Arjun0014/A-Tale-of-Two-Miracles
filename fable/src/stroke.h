#pragma once
#include "film.h"
namespace fude {
const Ks& ensoKs(); Fude ensoBrush();
Ks toScreen(const Cam& cam, const Rs& r);
void drawSplit(Canvas& c, const Ks& k, Fude f, float a, float b);   // draw a stroke of which only [a,b] is still on the paper, both ends bristly
}
