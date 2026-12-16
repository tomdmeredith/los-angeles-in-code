// Hill Street and the civic skyline. Local +Y runs uphill.
namespace citySeal {
const Mat walnut = {{.256, .071, .014}, .146, .41, 0, 3}, maple = {{.819, .468, .208}, .154, .39, 0, 3},
          ceramic = {{.834, .692, .44}, .127, .484}, oxidized = {{.026, .137, .131}, .574, .283},
          lacquer = {{.334, .032, .007}, .32, .28}, obsidianTrim = {{.022, .039, .041}, .417, .32};
void situate(size_t begin, P pos, P stretch, P origin = O, float floor = -10) {
    for (size_t i = begin; i < vs.size(); i++) {
        V &v = vs[i];
        v.p = pos + (v.p - origin) * stretch;
        v.p.z = max(floor, v.p.z);
        v.n = unit(v.n / stretch);
    }
}
#include "terminal.h"
void cable(float t) {
    const P base = {0, -4.134, 2.421}, stretch = {.441, .254, .287};
    size_t first = vs.size();
    civicworks::gantry(7.21 + t * 2.894); // Both coaches have running rails at rest.
    situate(first, base, stretch, O, .81);
    // Both cars share the cable and the gate release. Give the passing
    // loop a little more of the run, with a soft brake beyond the cut.
    float u = sat((t - 1.669f) / 3.018f);
    float r = ease(u) + .62f * u * u * (1.f - u) * (1.f - u) * (1.f - 2.f * u);
    float run = 11.89f - 23.78f * r;
    // Use the chord between axles for each carriage. After compressing the
    // track, orient the rigid car in the resized curve, without shearing it.
    for (int sign : {-1, 1}) {
        float y = run * sign;
        size_t begin = vs.size();
        civicworks::tram(y, sign);
        for (size_t i = begin; i < vs.size(); i++)
            vs[i].p.z += .056f;
        P origin = track(y, sign), a = track(y - 1.33f, sign), b = track(y + 1.33f, sign);
        float yaw = atanf((track(y + 1, sign).x - track(y - 1, sign).x) * .5f);
        float angle = atan2f((b.x - a.x) * stretch.x, (b.y - a.y) * stretch.y);
        if (fabs(y) > 9.34f) {
            situate(begin, base, stretch, O, .815);
            continue;
        }
        P pos = base + (a + b) * .5f * stretch;
        civicworks::pivot(begin, origin, Z, yaw);
        situate(begin, pos, stretch, origin, .815);
        civicworks::pivot(begin, pos, Z, -angle);
        // Cant the chassis in the track plane. A rotation about vertical alone
        // buries the inside wheels where the two tracks diverge.
        float slope = grade * stretch.z / stretch.y;
        for (size_t i = begin; i < vs.size(); i++) {
            P r = vs[i].p - pos;
            float si = sinf(angle), co = cosf(angle);
            float dy = r.y * (1 - co) - r.x * si;
            vs[i].p.z += dy * slope;
            vs[i].n = unit(vs[i].n - P{-si, 1.f - co, 0} * slope * vs[i].n.z);
        }
    }
    first = vs.size();
    civicworks::gate(O, 5.188 + t * 2.337, t, false);
    situate(first, P{0, -8.291, .901}, P{.504, .587, .537});
    dispatch(t);
    for (int side : {-1, 1}) {
        for (int i = 0; i < 5; i++) {
            float y = -6.684 + 1.327 * i;
            P p = P{side * 1.171f, y, .896};
            float h = 1.027 + i * .386;
            tube(p, p + Z * h, .153, oxidized, 12, .113);
            for (int k = 0; k < 3; k++)
                tube(p + Z * (h - k * .055), p + Z * (h - k * .055 + .033), .148, brass, 12);
            sphere(p + Z * (h + .109), .118, lit(.16 + 1.832 * ramp(1.54, 1.79, t - i * .168)), 10);
        }
    }
}
} // namespace citySeal
// Join the incoming tangent to the circular pass at matching velocity.
// The aircraft is already approaching as the eye settles on the skyline.
P approach(float t, float e, float l, P *actual = nullptr) {
    float d = t - 27.25f, leg = min(0.f, d + .812f), arc = .65f * (d - leg);
    float yaw = atan2f(5.356f * sinf(arc), 5.356f * cosf(arc) - 5.36f * leg);
    P ship = {-.93f + 8.24f * sinf(arc), -12.41f + 8.24f * (1 - cosf(arc)),
              7.94f - .26f * sinf(d * 1.3f)};
    ship += polar(arc) * (5.356f * leg) - X * (2.68f * leg * leg);
    // The camera completes the old arc as the aircraft banks south.
    // Both arcs share a tangent and a speed of 8.24 × .65 at the join.
    P position = ship;
    constexpr float turn = .35f, heading = turn * .65f, rate = .789f;
    if (d > turn) {
        // Roll out onto a southbound heading, then let the survey camera
        // overtake the flight. Keep the model moving until it leaves frame.
        float south = (heading + PI * .5) / rate;
        yaw = heading - rate * min(d - turn, south);
        position.x = -.93f + 8.24f * sinf(heading) + (5.356f / rate) * (sinf(heading) - sinf(yaw));
        position.y = -12.41f + 8.24f * (1 - cosf(heading)) +
                     (5.356f / rate) * (cosf(yaw) - cosf(heading)) - 5.356f * max(0.f, d - turn - south);
    }
    DTLA::astar(t, position, yaw,
                -.154 - .079 * e + .49 * ramp(.17, .83, d) - .258 * ramp(1.84, 2.73, d),
                -.078 + .101 * l);
    if (actual)
        *actual = position;
    return ship;
}
#include "blocks.h"
#include "springStreet.h"
namespace street {
#include "clearances.h"
struct Lot {
    P p;
    float angle, k;
    P exaggeration = {1, 1, 1};
    P orient(P v) const {
        P x = polar(angle);
        return v.x * x + v.y * crossp(Z, x) + Z * v.z;
    }
    P at(P v) const { return p + orient(v) * k; }
    void fix(size_t index, P from = O, float offset = 0) const {
        // Keep every roof pin. Widen the Downtown silhouettes into the alleys,
        // with less room at the twins and the shared plaza on Grand Avenue.
        const P scale = exaggeration * lease(p);
        for (size_t j = index; j < vs.size(); ++j) {
            V &v = vs[j];
            v.p = at((v.p - from + Z * offset) * scale);
            v.n = unit(orient(v.n / scale));
            v.p.z = max(p.z - .019f, v.p.z);
        }
    }
};
const P lower = {0, -8.291, .901};
const Lot hill = {{13.85198, -5.42674, .3471}, .8653, .01052},
          hall = {{14.5087, -5.1412, .3199}, .611, .036},
          bank = {{13.4399, -5.4305, .3527}, -.13, .0788, {1.33, 1.33, 1.182}},
          grand = {{12.876, -5.5349, .319}, .6, .0772, {1.23, 1.23, 1.143}},
          sports = {{12.2721, -6.317, .2582}, .605, .094, {1.19, 1.19, 1.255}},
          town = {{13.624, -5.39, .327}, 0, .082};
#include "towers.h"
#include "concert.h"
#include "bonaventure.h"
#include "staples.h"
#include "knoll.h"
void station(float t) {
    using namespace citySeal;
    size_t idx = vs.size();
    cable(t);
    knoll();
    for (int j : {-1, 1}) {
        for (int i = 0; i < 32; i++) {
            float h = .145 + i * .0882;
            P p = lower + P{j * 1.438f, .15f + .251f * i, 0};
            box(p + Z * (h * .5 - .62), .66, .256, h + 1.23, scale(ceramic, .53));
            box(p + Z * h, .742, .259, .043, i % 4 ? maple : brass);
            if (i % 4 == 2) {
                tube(p + Z * h + X * j * .303, p + Z * (h + .485) + X * j * .303, .039, oxidized, 7);
                sphere(p + Z * (h + .512) + X * j * .303, .051, gold, 9);
            }
        }
        P p = lower + X * j * 1.738 + Z * .485;
        beam(p, p + Y * 8.056 + Z * 2.84, .067, .068, gold);
    }
    box(lower + Z * (-.48), 3.32, 1.176, 1.012, walnut);
    // Carry the stair and the flank beds down through the Hill Street
    // grade. The bottom riser is scribed into the sidewalk on both sides.
    for (int j = 0; j < 12; j++) {
        P q = lower - Y * (.507 + .093 * j) - Z * (.008 + .068 * j);
        float width = 3.314f + .042f * j;
        box(q - Z * .858, width, .106, 1.712, scale(ceramic, .67));
        box(q, width + .019, .119, .031, ceramic);
        for (int sign : {-1, 1}) {
            P lip = q + X * sign * (width * .5 + .089);
            box(lip - Z * .703, .194, .127, 1.594, scale(walnut, .856));
            box(lip + Z * .095, .207, .131, .051, maple);
            if (j % 3 == 0)
                tube(lip + Z * .109, lip + Z * .509, .018, brass, 7);
        }
    }
    for (int sign : {-1, 1}) {
        P a = lower + X * sign * 1.746 - Y * .507 + Z * .506;
        beam(a, a + X * sign * .233 - Y * 1.041 - Z * .76, .053, .058, brass);
    }
    // A skirt and a course of caps tie the stairs to the sloping walk.
    for (int i = -7; i < 8; i++) {
        P q = lower + X * i * .286f - Y * 1.528f - Z * .781f;
        box(q - Z * .536, .287, .276, 1.055, scale(ceramic, .577));
        box(q, .284, .25, .033, scale(civicworks::granite, .84));
    }
    box(lower + Y * 8.58 + Z * 1.05, 3.2, 1.56, 3.745, walnut);
    for (int i = 0; i < 9; i++)
        box(lower + Y * 8.46 + X * (i - 4) * .361 + Z * 2.93, .34, 1.63, .041, ceramic);
    // Terraced beds stepping up beside the staircase.
    for (int j = 0; j < 9; j++) {
        float h = .047 + j * .319;
        P p = lower + P{-2.993f, .547f + j * .906f, h};
        box(p - Z * 1.92, 2.438, .928, 3.88, scale(ceramic, .61));
        box(p + Z * .071, 2.47, .948, .116, scale(walnut, .53));
        box(p + Z * .151, 2.305, .806, .079, scale(oxidized, .374));
        // Bronze-edged stone risers and folded agave leaves among the palms.
        for (int row = 0; row < 4; row++) {
            P lip = p - Y * .468f - Z * (.249f + row * .383f);
            box(lip, 2.435, .038, .033, scale(walnut, .72));
            for (int x = -1; x <= 1; x++)
                box(lip + X * (.72 * x + .32 * (row % 2)) + Z * .189, .017, .027, .345,
                    scale(walnut, .72));
        }
        for (int i = 0; i < 6; i++) {
            P q = p + X * (.366 * i - .893) + Y * (.42 * (randf(47 * j + i) - .5));
            float height = .119 + .16 * randf(j * 177 + i);
            float rr = .103 + .086 * randf(380 * j + 83 * i);
            if ((i + 2 * j) % 3 != 0) {
                P root = q + Z * .186;
                for (int k = 0; k < 14; k++) {
                    float angle = k * 2.39996f + 1.83f * randf(i + j * 6);
                    float t = k / 14.f;
                    P direction = polar(angle), tan = crossp(Z, direction);
                    float w = rr * (.28 - .13 * t);
                    P tip = root + direction * rr * (1.29 - .95 * t) + Z * height * (.41 + 1.37 * t);
                    P centre = mixp(root, tip, .54f) + Z * .039;
                    P ridge = centre + Z * .038 - direction * .021;
                    Mat leaf = scale(k % 3 ? oxidized : green, .493 + .76 * randf(j * 73 + k + i));
                    for (int side : {-1, 1})
                        quad(root, centre + tan * w * side, tip, ridge,
                             side == 1 ? leaf : scale(leaf, 1.31));
                }
            } else
                for (int k = 0; k < 4; k++) {
                    auto tip = q + Z * (.212 + .38 * height) + polar(k * 2.399 + 2.14 * i) * rr * .69f;
                    sphere(tip, rr * .791,
                           scale(k % 3 ? green : oxidized, .33 + .64 * randf(39 * j + i + 17 * k)), 6,
                           P{1, 1.23f, height / .179f});
                }
            if (i == 3 && j % 3 == 0)
                palm(q, 1.061 + randf(j + 171), j * 19);
        }
        box(p + X * 1.187 + Z * .2, .082, .917, .216, scale(maple, .61));
    }
    hill.fix(idx, lower);
}
void civic(float t) {
    using namespace citySeal;
    size_t first = vs.size();
    box(-Z * .328, 10.91, 4.61, .689, walnut);
    box(Z * .062, 10.82, 4.44, .111, ceramic);
    civicworks::springStreet();
    float n = t * 4.08;
    size_t start = vs.size();
    civicworks::arcade(n * 1.147);
    // The central block starts inside the podium. First the flanking
    // lintels slide apart, then the folded lift rises through the center.
    // Two rows of small fan palms flank the Spring Street portico.
    // Unfurl the fronds with a little lag as the entablature clears them.
    for (int side : {-1, 1})
        for (int j = 0; j < 3; j++) {
            float beat = n - 3.981f - j * .861f - (side < 0 ? .208f : 0.f);
            float stem = civicworks::latch(beat, 0, 3.21), fan = civicworks::latch(beat, 2.161, 2.51);
            P foot = X * side * (2.03f + .972f * j) - Y * 1.619 + Z * .052;
            box(foot - Z * .069, .642, .631, .169, scale(ceramic, .83));
            box(foot, .527, .516, .053, scale(walnut, .78));
            if (stem > .002f) {
                size_t from = vs.size();
                palm(foot, 1.325f + .198f * randf(7 * j + side), 70 + 13 * j + side);
                for (size_t k = from; k < vs.size(); k++) {
                    P d = vs[k].p - foot;
                    float spread = .091f + .909f * fan;
                    vs[k].p = foot + P{d.x * spread, d.y * spread, d.z * stem};
                }
            }
        }
    size_t core = vs.size();
    civicworks::liftTower(n);
    size_t crown = vs.size();
    civicworks::cupola(n);
    for (size_t i = start; i < vs.size(); i++) {
        V &v = vs[i];
        P d = i < crown ? P{1.146, 1.08, 1.224} : P{1.433, 1.301, 1.224};
        if (i >= core)
            v.p.z -= 3.92f * (1 - contact(t, .973f, .011f));
        v.p = v.p * d + Z * .114;
        v.n = unit(v.n / d);
    }
    hall.fix(first);
}
void buildings(float T) {
    city(T);
    // The track, steps, station, parked cars and stowed sign are already
    // part of this block. Only the gate unfolds as we come down Hill Street.
    float hillTime = max(0.f, T - 13.793f);
    // The sign begins rising just inside the cut. The counterweight starts
    // on the overshoot, then the loop carries the two cars past one another.
    if (displayGate >= 328 && displayGate < 395)
        hillTime = .258f + (displayGate - 328) * (2.078f / 67);
    if (displayGate >= 395 && displayGate < 450)
        hillTime = 2.336f + (displayGate - 395) * (2.039f / 55);
    station(hillTime);
    if (T < 11.05)
        return;
    float raise = ramp(11.05, 13.33, T);
    size_t mark = vs.size();
    civic(max(0.f, T - 18.121f));
    if (raise < 1)
        for (; mark < vs.size(); mark++)
            vs[mark].p.z -= .231 * (1 - raise);
    if (T < 22.02)
        return;
    // The light granite shaft rises as a single piece. Only then do the
    // alternating sets of setbacks and the fluted lantern clear the collar.
    auto i = vs.size();
    // Start the lantern while the last of the concert hall brow is closing.
    float bankTime = T - 2.78f;
    DTLA::crown(max(0.f, (bankTime - 22.454f) * 2.5f) * DTLA::beat);
    box(-Z * .092, 1.543, 1.247, .216, citySeal::walnut);
    bank.fix(i, O, -4.551 * (1 - DTLA::seat((bankTime - 21.237) / 1.526)));
    i = vs.size();
    // The west side joins the skyline in a second wave as the lens clears the crown.
    float west = 22.89f + max(0.f, T - 27.13f) * 1.36f;
    DTLA::grand((2.86f + max(0.f, west - 22.57f) * .93f) * DTLA::beat);
    grand.fix(i, P{-5.22, -3.8, 0}, -1.65 * (1 - DTLA::seat((min(T, west) - 22.281) / .997)));
    if (T >= 22.25) {
        district(T);
        concert(T);
        bonaventure(T);
        if (T >= 22.887f)
            staples(22.25f + max(0.f, T - 27.28f) * 1.91f);
    }
}
} // namespace street
