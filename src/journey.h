#include "joins.h"
float exposureTime;
// Editorial clock in seconds. A dolly across downtown and the run
// along the bay borrow a total of sixty frames from the empty lots.
float modelClock(float h) {
    // Spread four seconds across the bank, the two crossings and the cab.
    h -= 1.35f * ramp(30.9, 37.68, h) + ramp(47, 54.8, h) + .875f * ramp(64.3, 71.2, h) +
         .775f * ramp(71, 77.5, h);
    return h - 1.25f * ramp(17, 29, h) - 1.25f * ramp(66, 74, h) + 2.5f * ramp(85, 91.31, h);
}
#include "emblems.h"
#include "mapflight.h"
#include "wattsflight.h"
#include "bluffs.h"
// One travelling camera. Time in the model runs more slowly during
// the expanding stadium fan. Later the coast has its own civil clock.
int sourceFrame(int n) {
    return n < 181 ? min(n, 132) : n - 48;
}
float setTime(float t) {
    if (t < 7.4f)
        return t - 2 * ramp(1.72f, 7.4f, t);
    if (t < 67.f)
        return t - 2;
    if (t < 82.5f)
        return 65.f + (t - 67.f) * .788f;
    if (t < 87.5f)
        return 77.214f + (t - 82.5f) * 1.1572f;
    float day = t - 11;
    if (day < 86.15f)
        return 83.f + 3.15f * powf((day - 76.5f) / 9.65f, 3.06349f);
    return day;
}
void scene(float t) {
    if (exposureTime >= 82.5f) {
        village::bluffs(t, exposureTime - 11);
        return;
    }
    if (exposureTime >= 71.833333f) {
        boardwalk(exposureTime);
        return;
    }
    if (exposureTime >= 67.f) {
        alongBay(t, exposureTime);
        return;
    }
    int n = frame24;
    if (n < 133)
        coliseum(t, 0);
    else if (n < 756)
        downtownFlight(t);
    else if (n < 1104)
        wattsFlight(t);
    else if (n < 1182)
        terrain(t, 2);
    else
        harbor(t - 49.25);
}
float studioWeight(float t) {
    if (exposureTime >= 67.f && exposureTime < 67.873f)
        return 1 - ramp(67., 67.873, exposureTime);
    // The same world-space camera sees both scales of the coastline.
    // Trade the terrain for the timber set progressively on the approach.
    if (exposureTime >= 70.95f && exposureTime < 71.833333f)
        return ramp(70.95f, 71.80f, exposureTime);
    if (exposureTime >= 82.5f && exposureTime < 84.25f)
        return 1 - ramp(82.5, 84.25, exposureTime);
    if (t >= 133.f / 24 && t < 6.39)
        return 1 - ramp(133.f / 24, 6.39, t);
    if (t >= 32.76f && t < 33.26f)
        return WattsLens::studioWeight(t);
    if (t >= 42.116f && t < 43.383f)
        return 1 - ramp(42.116, 43.383, t);
    if (t >= 47.57 && t < 49.25)
        return ramp(47.57, 49.25, t);
    return 0;
}
void studioView(float t, const Cam &world) {
    a = {};
    a.misc = {t, 1, 100, 0};
    if (t < 7) {
        coliseum(t, 0);
        auto undo = [](P v) { return P{v.y, -v.x, v.z}; };
        a.eye = memorial::center + undo(world.eye - fieldOrigin()) / stadiumScale;
        a.f = undo(world.f);
        a.r = undo(world.r);
        a.u = undo(world.u);
        a.par.y = world.par.y / stadiumScale;
        a.par.z = world.par.z;
        return;
    }
    if ((t >= 32.76f && t < 33.26f) || (t >= 42.116f && t < 43.383f))
        return WattsLens::studioView(t, world);
    bool coast = exposureTime > 69;
    if (!coast)
        harbor(exposureTime - 51.25);
    else
        boardwalk(exposureTime);
    auto local = [&](P p) { return coast ? P{simd_dot(p, beachAxis), simd_dot(p, across), p.z} : p; };
    P o = coast ? pierOrigin() : portDatum;
    float k = coast ? ks : kh;
    a.eye = local(world.eye - o) / k;
    a.f = local(world.f);
    a.r = local(world.r);
    a.u = local(world.u);
    a.par.y = world.par.y / k;
    a.par.z = world.par.z;
}
