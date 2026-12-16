// x east, y north. Offsets in km in a local tangent approximation.
const P expo = {10.3435, -9.54, 0}, dt = {13.68, -5.39, 0}, wat = {14.665, -17.895, 0},
        sm = {-9.18, -9.97, 0}, bluff = {-11.43, -6.34, 0};
P floorAt(P p) {
    p.z = elev(p.x, p.y);
    return p;
}
// Sample the same triangular grid as the relief, continuously, so the
// optical centre never steps through cell heights during long runs.
P groundAlong(P p) {
    constexpr float step = .16384f;
    float i = p.x / step, j = (p.y + 16.f) / step;
    float x = floorf(i) * step, y = floorf(j) * step - 16.f;
    float u = i - floorf(i), v = j - floorf(j);
    float a = elev(x, y), b = elev(x + step, y), c = elev(x, y + step), d = elev(x + step, y + step);
    p.z = u + v <= 1 ? a + (b - a) * u + (c - a) * v : d + (c - d) * (1 - u) + (b - d) * (1 - v);
    return p;
}
constexpr float stadiumScale = .0226f;
P fieldOrigin() {
    return floorAt(expo) + Z * .0128f;
}
P fieldVector(P v) {
    return P{-v.y, v.x, v.z};
}
P fieldPoint(P v) {
    return fieldOrigin() + fieldVector(v - memorial::center) * stadiumScale;
}
void exposition(float t) {
    auto i = vs.size();
    memorial::monument(t);
    memorial::apron(t);
    memorial::gardens(t);
    memorial::westside(t);
    for (; i < vs.size(); i++) {
        V &v = vs[i];
        v.p = fieldPoint(v.p);
        v.n = fieldVector(v.n);
    }
}
struct Piece {
    float x, y, u, v, k;
};
void ways(float time, P target, float visible, float plateTime) {
    static const vector<Piece> road = [] {
        vector<Piece> pieces;
        for (int j = -117; j < 0; ++j)
            for (int i = -34; i <= 60; ++i) {
                float x = i * .28f, y = j * .184f;
                if (relief::seaDistance(x, y) < -.18f)
                    pieces.push_back({x, y, 1, 0, -1});
            }
        return pieces;
    }();
    int c = 0;
    for (auto s : road) {
        c++;
        P p = {s.x, s.y, 0}, q = {s.u, s.v, 0};
        float d = simd_length(p - expo);
        if (time < 30.3 && p.x > expo.x - .733 && p.x < expo.x + .603 && p.y > expo.y - .51 &&
            p.y < expo.y + .866)
            continue;
        if (abs(s.x - target.x) > visible * 1.45 + 1 || abs(s.y - target.y) > visible * 1.33 + 1)
            continue;
        if (time > 74.68f && simd_length(p - bluff) < 5.52f)
            continue;
        if (time < 31.12f && simd_length(p - dt) < 2.49f && s.k <= 0)
            continue;
        if (time > 39 && time < 66 && simd_length(p - wharf) < 1.54f)
            continue;
        if (s.k < 0) {
            // Same clock as Relief::district, including the optical overlap.
            float overlap = simd_length(p - expo) < 10.92f ? ramp(11.51f, 12.02f, plateTime) : 1.f;
            if (overlap <= 0)
                continue;
            // The southbound flight is carried by the inlaid streets.
            if (p.y < -11.25f)
                continue;
            if (time > 59.f && time < 66.25f && simd_length(p - P{-.233f, -17.299f, 0}) < .86f)
                continue;
            // Woodblocks sit alongside actual local streets, keeping the skew of each grid.
            float birth = 1.846 + .292 * d + randf(c) * .67;
            if (time < birth || simd_length(p - dt) < 1.1 || simd_length(p - wat) < .89 ||
                simd_length(p - wharf) < 1.57 || simd_length(p - bluff) < .89 ||
                simd_length(p - sm) < .78)
                continue;
            float r = contact(time - birth, .726, .03) * overlap;
            P u = {s.u, s.v, 0}, v = crossp(Z, u);
            for (int side : {-1, 1})
                for (int j = 0; j < 3; j++) {
                    int seed = 9 * c + 3 * side + j;
                    P center = floorAt(p + u * (j - 1) * .055 + v * side * (.047 + .016 * randf(c)));
                    float h = (.009f + randf(seed) * .024f) * r;
                    if (h < .002f)
                        continue;
                    block(center + Z * (h * .5 - .011), u * .047, v * .073, Z * (h + .032),
                          scale(citySeal::walnut, .58 + randf(seed + 21)));
                    block(center + Z * (h + .006), u * .051, v * .08, Z * .008,
                          scale(j == 0   ? citySeal::oxidized
                                : j == 1 ? brass
                                         : wood,
                                .537));
                }
            continue;
        }
    }
}
// Removable insets in the model. A shot can swing from street to machine
// without swapping a marker for an unrelated object.
constexpr float ks = .026f, kw = .0098f;
P beachAxis = polar(.79), across = crossp(Z, beachAxis);
P shorePos(P v) {
    return beachAxis * v.x + across * v.y + Z * v.z;
}
P pierOrigin() {
    return sm - beachAxis * .446 + Z * .058;
}
// The bay, bluff and pier share the same surveyed ridges at both
// scales. A narrow landing cut seats the boardwalk in the beach.
void fitShore(size_t first, bool local) {
    auto into = [](P p) { return P{simd_dot(p, beachAxis), simd_dot(p, across), p.z}; };
    for (size_t j = first; j < vs.size(); j++) {
        auto &v = vs[j];
        // Relax the 3.5x vertical exaggeration only above the settled foothills.
        // Both stages deform the same vertices. Protect the graded village.
        if (v.p.z > .42f && exposureTime > 67.f) {
            float k = ramp(67.f, 68.7f, exposureTime) * (1 - ramp(84.35f, 87.f, exposureTime));
            k *= ramp(1.6f, 2.8f, simd_length(P{v.p.x + 11.1936f, v.p.y + 6.0098f, 0}));
            float r = v.p.z - .42f;
            float s = .44f * k;
            v.p.z -= s * r * r / (r + .23f);
            v.n = unit(P{v.n.x, v.n.y, v.n.z / (1 - s * (1 - .0529f / ((r + .23f) * (r + .23f))))});
        }
        P d = v.p - pierOrigin();
        P r = into(d) / ks;
        float cut = (1 - ramp(23, 36, r.x)) * (1 - ramp(24, 36, abs(r.y)));
        r.z = lerp1(r.z, min(r.z, -1.84f), cut);
        if (local) {
            v.p = r;
            v.n = into(v.n);
            v.m.w = 10;
            v.c = P{.13, .178, .193};
        } else
            v.p.z = pierOrigin().z + ks * r.z;
    }
}
void oceanRelief() {
    size_t begin = vs.size();
    land(4);
    fitShore(begin, true);
}
#include "inlays.h"
#include "basin.h"
#include "southbay.h"
#include "oceanPark.h"
void plate(float t, P target, float visible) {
    outdoors(.93);
    sun(P{-.889, -.311, .293}, target, max(1.24f, visible * 1.06f));
    a.atmo = {3.29, .58, .021, 5};
    a.light = {0, .093, .085, .057};
    if (t > 49) {
        a.atmo = {2.41, .539, .014, 6};
        a.light = {0, .052, .051, .073};
    }
    a.misc.w = 4;
    size_t relief = vs.size();
    land(4);
    if (t > 40 && t < 74) {
        for (size_t j = relief; j < vs.size(); j++) {
            V &v = vs[j];
            float r = simd_length(P{v.p.x - wharf.x, v.p.y - wharf.y, 0});
            float q = (1 - ramp(9.8, 15, r)) * ramp(41, 46, t) * (1 - ramp(69.7, 72, t));
            v.p.z *= 1 - .606f * q;
            v.n = unit(P{v.n.x, v.n.y, v.n.z / (1 - .606f * q)});
        }
    }
    // Bed the Watts streets in the terrain as we rise out of the
    // local coordinates. The insert ends before the next built parcel.
    if (t > 42.12f && t < 48.f) {
        float seat = ramp(42.12f, 43.07f, t) * (1 - ramp(45.f, 48.f, t));
        float level = floorAt(wat).z + .0026f - .122f * kw;
        for (size_t k = relief; k < vs.size(); k++) {
            V &v = vs[k];
            P d = simd_abs(v.p - wat);
            if (d.x > .96f || d.y > .96f)
                continue;
            float g = seat * (1 - ramp(.667f, .96f, max(d.x, d.y)));
            v.p.z = lerp1(v.p.z, level, g);
            v.n = unit(mixp(v.n, Z, g));
        }
    }
    if (t > 64 && t < 83.45)
        fitShore(relief, false);
    // Extend open water below the surveyed surface. Keep the last edge
    // well beyond the visible horizon on the run across the bay.
    bool bay = exposureTime >= 67.f && exposureTime < 71.833333f;
    if (bay)
        box(-Z * .341, 320, 320, .6, {{.011, .053, .078}, .45, .127, 0, 2});
    else
        box(-Z * .341, 126, 97, .6, scale(dark, .28));
    if (bay)
        SouthBay::draw(t);
    Basin::crossing(t, relief);
    Relief::district(t);
    // While approaching Santa Monica the shore already has fitted relief.
    // The downtown walnut blocks sit on the raw elevation, so here they
    // would float above the compressed bluffs and leave black islands.
    if (!bay)
        ways(t - 2.81 - 1.53 * (1 - ramp(10.3, 14.45, t)), target, visible, t);
    else
        breeze::draw(relief);
    if (t < 33.16 && (t < 14.64 || t > 22.21))
        exposition(t);
    auto place = [&](P p, P origin, float scale, auto draw, bool pier = false) {
        if (simd_length(target - p) > visible * 1.76 + 2.4)
            return;
        size_t k = vs.size();
        Q save = a.light;
        P l = a.lamp;
        draw();
        a.light = save;
        a.lamp = l;
        for (size_t j = k; j < vs.size(); j++) {
            V &v = vs[j];
            if (pier) {
                v.p = shorePos(v.p);
                v.n = shorePos(v.n);
            }
            v.p = v.p * scale + origin;
        }
    };
    if (t > 4.44 && t < 33.16)
        street::buildings(t);
    if (t > 29 && t < 49.1)
        place(wat, floorAt(wat) + Z * .0026f, kw, [&]() { Rodia::place(t < 34 ? 0 : t - 34); });
    if (t > 43.28 && t < 69.42)
        place(wharf, portDatum, kh, [&]() {
            harborEmblem(t < 49.25 ? 0.f : t - 49.25f);
            Breakwater::backlot(
                displayGate >= 1128 && displayGate < 1209 ? Breakwater::weave(displayGate) : t - 49.25f);
        });
    if (t > 64 && t < 83.45)
        place(
            sm, pierOrigin(), ks,
            [&]() {
                float b = pierClock(exposureTime);
                promenade(b);
                if (b > 2.73)
                    pierDeck(b - 4);
                if (b > 5) {
                    midway(b - 4);
                    bigwheel(b);
                }
            },
            true);
}
void flight(float t, P center, float size, float pitch, float az, float roll, float lens,
            float ap = .022) {
    float rad = pitch * PI / 180;
    P eye = center + Z * (size * sinf(rad)) + polar(az - PI * .5) * size * cosf(rad);
    plate(t, center, max(1.44f, size * 1.184f));
    cam(eye, center, lens, 0, ap, roll);
    a.par.x = min(.019f, .026f * size);
    float v = ramp(4.25, 5.64, t) * ramp(3.61, .51, size);
    a.lamp = center + P{-.13, -.24, .338} * min(1.89f, size);
    a.light.x = .173 * v * min(2.72f, size * size);
}
#include "downtownflight.h"
void terrain(float t, int part) {
    if (part == 0) {
        downtownFlight(t);
    } else if (part == 2) {
        float g = ramp(42.97, 45.84, t), q = ramp(43.36, 49.03, t), k = ramp(46.97, 49.53, t);
        P c = mixp(wat, wharf, q);
        c.x += 1.34 * sinf(q * PI);
        c = groundAlong(c) + Z * (.46 - .342 * g + .15 * k) +
            P{-.0165, -.047, .071} * (1 - ramp(43.32, 44.64, t));
        View start{c,
                   (Z * sinf(38 * PI / 180) + polar(PI * .5 - .171f - .094f * q) * cosf(38 * PI / 180)) *
                       (1.58 * expf(1.57 * g)),
                   1.416f - .27f * g, .019, -.008f + .11f * g - .031f * q};
        View pier = loadView(0);
        pier.p = portDatum + pier.p * kh;
        pier.d *= kh;
        View v = swing(start, pier, ramp(45.999, 49.25, t), ramp(47.16, 49.25, t));
        plate(t, v.p, simd_length(v.d) * 1.184f);
        v.expose();
        a.par.x = .019;
    }
}
View earthPier(float day) {
    View v = pierLens(day);
    v.p = pierOrigin() + shorePos(v.p) * ks;
    v.d = shorePos(v.d) * ks;
    v.focus *= ks;
    return v;
}
void alongBay(float t, float day) {
    // Continuous transforms at both scale changes, including the shutter.
    View port = loadView(day - 51.25);
    port.p = portDatum + port.p * kh;
    port.d *= kh;
    port.focus *= kh;
    View strand = earthPier(day);
    // Trace the bay from the peninsula into the curve at Redondo,
    // with the bright strip of beach on the right side of the frame.
    float pick = ramp(67, 68.95, day), run = ramp(67.47, 71.183, day);
    float arrive = ramp(69.199, 71.809, day);
    P target = mixp(port.p, strand.p, run);
    target.x -= 3.993f * sinf(run * PI);
    float yaw = .599f - .232f * run;
    P back = polar(yaw - PI * .5f) * (11.689f - 4.43f * run) + Z * (3.84f - 2.281f * run);
    View bay{target, back, 1.413, .014, -.027f - .025f * sinf(run * PI)};
    View view = swing(swing(port, bay, pick, 1), strand, arrive, 0);
    if (arrive >= 1)
        view = strand;
    plate(t, view.p, simd_length(view.d) * 1.67f);
    view.expose();
    a.atmo.x += 1.11 * (1 - pick);
    a.atmo.z = .044 + .057 * pick;
    a.par.x = min(.012f, .016f * simd_length(view.d));
}
