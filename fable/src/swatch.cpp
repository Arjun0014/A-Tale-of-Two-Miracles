// studies: not part of the film
#include "bird.h"
using namespace fude;
int main(int ac, char** av) {
  initFude(); std::string mode = av[1]; int W = ac > 3 ? atoi(av[3]) : 1920; Canvas c(W, W * 9 / 16); Cam cam; cam.f = 1500; cam.p = {0, 0, -10}; cam.set();
  if (mode == "flap") { for (int i = 0; i < 12; i++) { Pose p; p.phase = i % 6 / 6.f * 2 * PI; p.pos = {-4.6f + (i % 6) * 1.85f, i < 6 ? 1.7f : -1.7f, 0}; p.scale = .5f; p.yaw = .35f; p.pitch = .05f; drawBird(c, cam, bird(i < 6 ? HERON : CROW, p, cam)); } }
  if (mode == "heads") { Pose p; p.fold = 1; p.legs = 1; p.amp = .5f; p.pitch = .55f; p.scale = 3.4f; p.yaw = .1f; p.pos = {-4.6f, -2.0f, 0}; p.tail = .1f; p.neck = .8f; p.beak = .4f; drawBird(c, cam, bird(HERON, p, cam)); p.scale = 4.2f; p.pos = {4.6f, -1.6f, 0}; p.yaw = PI - .1f; p.beak = 0; drawBird(c, cam, bird(CROW, p, cam)); }
  if (mode == "big") { Pose p; p.phase = .7f; p.pos = {-1.9f, .9f, 0}; p.scale = 1.05f; p.yaw = .45f; p.pitch = .10f; p.roll = .15f; drawBird(c, cam, bird(HERON, p, cam)); p.pos = {2.1f, -1.0f, 0}; p.phase = 1.9f; p.yaw = 2.7f; drawBird(c, cam, bird(CROW, p, cam)); }
  if (mode == "perch") { for (int i = 0; i < 8; i++) { Pose p; p.fold = i % 4 == 0 ? 1.f : i % 4 == 1 ? 1.f : i % 4 == 2 ? .5f : 0.f; p.legs = 1; p.amp = .5f; p.phase = .5f; p.neck = i % 4 == 1 ? .1f : .8f; p.pos = {-3.9f + (i % 4) * 2.6f, i < 4 ? 1.5f : -1.7f, 0}; p.scale = .8f; p.yaw = i % 4 == 1 ? PI : .1f; p.pitch = .55f; p.flare = i % 4 == 3 ? 1.f : 0.f; p.tail = .1f; drawBird(c, cam, bird(i < 4 ? HERON : CROW, p, cam)); } }
  c.flush(); std::vector<uint8_t> o; c.finish(o); writePNG8(av[2], c.W, c.H, o.data());
}
