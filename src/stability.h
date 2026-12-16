#include "joins.h"
// A per-shot C1 spline evaluated at the time of every shutter sample. Convert to
// miniature space in double precision, including at the optical overlaps.
struct RoutePoint {
    double p[9];
};
void take(float when) {
    static constexpr RoutePoint rail[] = {
#include "camera.inc"
    };
    static_assert(sizeof(rail) / sizeof(rail[0]) == 2656);
    double frame = max(0., double(when) * 24. - .5);
    int i = min(2654, int(frame));
    double t = frame - i;
    int lo = 0, hi = 2655;
    for (int cut : shotCuts) {
        if (frame + .5 >= cut)
            lo = cut;
        else {
            hi = cut - 1;
            break;
        }
    }
    auto eval = [&](int j) {
        // Extrapolate just the edge tangent when the shutter is between
        // the last centre sample of one shot and the first of the next.
        if ((lo && i - 1 < lo) || (hi < 2655 && i + 2 > hi)) {
            auto point = [&](int n) {
                if (n < lo)
                    return rail[lo].p[j] + (lo - n) * (rail[lo].p[j] - rail[lo + 1].p[j]);
                if (n > hi)
                    return rail[hi].p[j] + (n - hi) * (rail[hi].p[j] - rail[hi - 1].p[j]);
                return rail[n].p[j];
            };
            double p = point(i - 1), q = point(i), r = point(i + 1), s = point(i + 2);
            return q +
                   .5 * t * ((r - p) + t * ((2 * p - 5 * q + 4 * r - s) + t * (3 * (q - r) + s - p)));
        }
        double p = rail[max(0, i - 1)].p[j], q = rail[i].p[j], r = rail[i + 1].p[j],
               s = rail[min(2655, i + 2)].p[j];
        return q + .5 * t * ((r - p) + t * ((2 * p - 5 * q + 4 * r - s) + t * (3 * (q - r) + s - p)));
    };
    P origin = O;
    double rot = 0, k = 1;
    if (a.misc.w == 3) {
        origin = pierOrigin();
        rot = .79f;
        k = ks;
    } else if (a.misc.w != 4) {
        if (exposureTime < 10) {
            origin = fieldPoint(O);
            rot = PI * .5f;
            k = stadiumScale;
        } else if (exposureTime < 47) {
            origin = floorAt(wat) + Z * .0026f;
            k = kw;
        } else {
            origin = portDatum;
            k = kh;
        }
    }
    double x = eval(0) - origin.x, y = eval(1) - origin.y;
    a.eye = P{float((x * cos(rot) + y * sin(rot)) / k), float((y * cos(rot) - x * sin(rot)) / k),
              float((eval(2) - origin.z) / k)};
    float az = eval(3) - rot, b = eval(4), roll = eval(5), lens = exp(eval(7));
    a.f = P{-sinf(az) * cosf(b), cosf(az) * cosf(b), -sinf(b)};
    P right = {cosf(az), sinf(az), 0}, up = crossp(right, a.f);
    a.r = (right * cosf(roll) + up * sinf(roll)) * lens;
    a.u = (up * cosf(roll) - right * sinf(roll)) * (lens * 16.f / 9);
    a.par.y = exp(eval(6)) / k;
    a.par.z = eval(8);
}
