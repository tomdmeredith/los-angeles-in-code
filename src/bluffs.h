// The coast under the Palisades. Coordinates in km, north up.
// The small buildings are type studies on a street grid, never damage records.
namespace village {
struct Group {
    float x, y, angle, phase, style, modelScale;
};
const P focus = {-11.1936, -6.0098, 0};
Mat stucco = {{.858, .657, .395}, .15, .54}, rafters = {{.924, .426, .102}, .157, .459, 0, 3},
    tile = {{.58, .112, .037}, .22, .43}, siding = {{.271, .441, .39}, .36, .42},
    slate = {{.055, .116, .139}, .39, .39};
// Pull the exaggerated vertical relief down at the construction scale.
// Use identical surveyed vertices and the same diagonal for streets,
// terrace ground, stages and the lamp. Fall off toward the canyon.
float groundZ(float x, float y) {
    float d = hypotf(x - focus.x, y - focus.y);
    float factor = .093f + .907f * ramp(.563f, 1.42f, d);
    return .34845f + (elev(x, y) - .34845f) * factor;
}
void gradeRelief(size_t first) {
    for (size_t i = first; i < vs.size(); ++i) {
        auto &v = vs[i];
        if (v.m.w == 1 && abs(v.p.x - focus.x) < 1.43 && abs(v.p.y - focus.y) < 1.43) {
            v.p.z = groundZ(v.p.x, v.p.y);
            float h = .041;
            v.n = unit(P{groundZ(v.p.x - h, v.p.y) - groundZ(v.p.x + h, v.p.y),
                         groundZ(v.p.x, v.p.y - h) - groundZ(v.p.x, v.p.y + h), 2 * h});
        }
    }
}
P inlay(P p) {
    float d = .04096f * 4;
    float x = floorf(p.x / d) * d, y = floorf((p.y + 16) / d) * d - 16;
    float a = (p.x - x) / d, b = (p.y - y) / d;
    float c = groundZ(x + d, y), e = groundZ(x, y + d);
    p.z = a + b <= 1 ? groundZ(x, y) * (1 - a - b) + c * a + e * b
                     : groundZ(x + d, y + d) * (a + b - 1) + c * (1 - b) + e * (1 - a);
    return p;
}
#include "lamplight.h"
// Original scale models after the Pacific Palisades edition of the Foothill
// Catalog. The street-facing rooms are enlarged. The narrow plans fold back
// around open courts. No individual parcel or drawing is reproduced.
namespace Homes {
const Mat lime = {{.938, .807, .578}, .04, .65}, trim = {{.956, .86, .681}, .19, .47},
          marine = {{.067, .235, .314}, .187, .43}, clay = {{.747, .211, .073}, .061, .618},
          leaf = {{.155, .315, .201}, .046, .632}, gray = {{.181, .204, .208}, .109, .529};
void window(P p, P right, float w, float h, int panes, float glow, bool bright = false) {
    P face = crossp(right, Z);
    Mat jamb = bright ? trim : scale(wood, .49);
    block(p + face * .027, right * (w + .114), Z * (h + .131), face * .081, jamb);
    // Cross from reflected sky to transmitted lamplight over the same dimmer.
    float hot = ramp(0, .098f, glow);
    Mat pane = {P{.028, .098, .131} * (1 - hot) + P{.68, .293, .089} * hot, .51f - .334f * hot,
                .21f + .169f * hot, glow};
    block(p + face * .076, right * w, Z * h, face * .026, pane);
    for (int k = 1; k < panes; k++)
        block(p + right * (w * (float(k) / panes - .5)) + face * .106, right * .033, Z * h, face * .046,
              jamb);
    for (int i : {-1, 1})
        block(p + Z * (h * .174 * i) + face * .106, right * w, Z * .031, face * .039, jamb);
    block(p + face * .077 - Z * (h * .5 + .049), right * (w + .192), Z * .067, face * .186, trim);
}
void sprig(P p, int seed) {
    for (int j = 0; j < 11; j++) {
        P d = polar(j * 2.399 + seed);
        P v = d * (.079 + .207 * randf(j + seed)) + Z * (.107 + .309 * randf(j + seed * 18));
        P lat = crossp(Z, d) * .076;
        Mat m = j % 3 == 1 ? scale(leaf, 1.48) : leaf;
        quad(p, p + v * .443 + lat, p + v, p + v * .443 - lat, m);
    }
}
// Each plane follows the wall axis. A round clay cap laps the ends of
// adjacent pans. Broken horizontal courses distinguish the painted roofs.
void gable(P p, P ridgeDir, float span, float breadth, float fall, Mat wall, int finish) {
    P across = crossp(ridgeDir, Z);
    P top = p + Z * (span * fall);
    for (int i : {-1, 1}) {
        P mid = p + ridgeDir * (i * breadth * .5);
        quad(mid - across * span, mid + across * span, mid + across * .008 + Z * span * fall,
             mid - across * .008 + Z * span * fall, wall);
        P edge = across * i - Z * fall, d = unit(edge);
        P n = unit(across * (fall * i) + Z);
        float wide = span + .124, len = breadth + .24;
        Mat cover = finish == 0 ? scale(clay, .89) : gray;
        block(top + edge * (wide * .5) + n * .037, edge * wide, ridgeDir * len, n * .083, cover);
        for (int j : {-1, 1}) {
            P u = top + ridgeDir * (len * .5 * j);
            block(u + edge * (wide * .5), edge * wide, ridgeDir * .079, n * .123,
                  finish == 0 ? clay : trim);
        }
        if (finish == 0) {
            int cols = int(ceilf(len / .168)), rows = int(ceilf(wide / .336));
            for (int k = 0; k <= cols; k++) {
                P start = top + ridgeDir * (len * (float(k) / cols - .5)) + n * .082;
                Mat red = scale(clay, .735 + .576 * randf(62 + k * 17 + i));
                tube(start, start + edge * wide, .058, red, 7, .069);
            }
            for (int k = 1; k < rows; k++) {
                P q = top + edge * (wide * k / rows) + n * .096;
                block(q, d * .028, ridgeDir * len, n * .028, scale(clay, .493));
            }
        } else
            for (int j = 1; j < 9; j++) {
                P q = top + edge * (wide * j / 9) + n * .083;
                block(q, d * .034, ridgeDir * len, n * .035, scale(gray, .534));
            }
        block(top + edge * wide - Z * .031, ridgeDir * len, d * .092, n * .158,
              finish == 0 ? scale(wood, .763) : trim);
    }
    tube(top - ridgeDir * (breadth * .5 + .155) + Z * .122,
         top + ridgeDir * (breadth * .5 + .155) + Z * .122, .095, finish == 0 ? clay : gray, 9);
}
void cottage(float day) {
    // Warm white stucco, a blue entry behind a post, a front room and
    // the return across the side court. Rounded tiles give way to a low parapet.
    box(P{0, .108, .13}, 4.175, 5.621, .236, scale(cement, 1.23));
    box(P{0, -.511, 1.124}, 3.905, 2.52, 1.88, lime);
    box(P{.967, -1.964, 1.135}, 1.949, 1.445, 1.896, scale(lime, 1.07));
    box(P{.593, 1.215, 1.13}, 2.719, 1.144, 1.91, lime);
    box(P{0, 2.164, 1.124}, 3.904, 1.248, 1.88, lime);
    box(P{0, 2.164, 2.113}, 4.012, 1.354, .161, scale(lime, 1.08));
    box(P{0, 2.164, 2.198}, 3.718, 1.072, .043, scale(cement, .739));
    for (int side : {-1, 1})
        box(P{0, 2.164f + .634f * side, 2.201}, 4.021, .098, .103, clay);
    box(P{.593, 1.21, 2.064}, 2.83, 1.33, .111, scale(lime, .79));
    gable(P{0, -.511, 2.056}, X, 1.263, 3.92, .415, lime, 0);
    gable(P{.967, -1.866, 2.078}, Y, .986, 1.70, .416, lime, 0);
    // Cover the setback with a lean-to, cut shorter than the projecting room.
    P beamEnd = P{-.992, -2.59, 1.889};
    for (float x : {-1.864f, -.102f}) {
        P q = {x, -2.493, 0};
        box(q + Z * 1.063, .104, .107, 1.68, scale(wood, .73));
        box(q + Z * .313, .173, .169, .22, scale(cement, 1.37));
        box(q + Z * 1.823, .185, .184, .091, wood);
    }
    box(beamEnd, 2.049, .159, .136, wood);
    for (int j = 0; j <= 13; j++) {
        P p = P{-1.997f + .157f * j, -2.708f, 2.012};
        tube(p, p + Y * 1.041 + Z * .346, .071, scale(clay, .91 + .32 * randf(j)), 8, .065);
    }
    block(P{-.976, -2.18, 2.151}, X * 2.103, Y * 1.059 + Z * .346, Z * .089, clay);
    // Timber door and three inset lights under the eaves.
    box(P{-.789, -1.795, 1.018}, .932, .108, 1.654, scale(wood, .51));
    box(P{-.789, -1.862, 1.018}, .803, .049, 1.557, marine);
    for (int i = -1; i <= 1; i++) {
        box(P{-.789f + .207f * i, -1.901, 1.441}, .156, .024, .474, glass);
        box(P{-.789f + .207f * i, -1.90, .70}, .173, .035, .711, scale(marine, 1.51));
    }
    sphere(P{-.512, -1.934, .924}, .056, brass, 10);
    box(P{-1.432, -1.883, 1.418}, .132, .125, .214, lit(.29));
    box(P{-1.432, -1.893, 1.549}, .176, .159, .058, brass);
    // The room comes on in the distance before the approach passes the cottage.
    float l = ramp(78.32, 78.534, day), turn = ramp(78.618, 78.911, day);
    window(P{.968, -2.689, 1.138}, X, 1.108, 1.196, 4, 2.39 * l);
    for (float side : {-.71f, .71f})
        window(P{-1.958f, -.56f + side, 1.119f}, -Y, .506, .999, 2, (side < 0 ? 1.83f : .71f) * turn);
    window(P{-1.958, 2.113, 1.134}, -Y, .615, 1., 2, 0);
    window(P{-.78, 1.192, 1.13}, -Y, .673, 1.48, 2, .43 * turn);
    for (int i : {-1, 1})
        for (int j : {-1, 1}) {
            P q = P{.961f + i * .102f, -2.708f, 2.109f + j * .096f};
            tube(q, q - Y * .067, .057, scale(tile, .38), 8);
        }
    box(P{-1.727, -2.054, .381}, .323, .316, .268, marine);
    sprig(P{-1.727, -2.054, .492}, 213);
    sprig(P{-1.537, 1.082, .252}, 14);
    for (int j = 0; j < 3; j++) {
        P p = {.401f + j * .624f, -2.973f - .161f * (j % 2), -.449f};
        tube(p - Z * .21, p + Z * .217, .191, scale(clay, .741), 12, .257);
        tube(p + Z * .214, p + Z * .274, .287, clay, 12);
        sprig(p + Z * .249f, 56 + j * 22);
    }
}
void lowHouse(int style) {
    bool salt = style == 1;
    Mat wall = salt ? scale(marine, 1.62) : trim;
    float y = salt ? -1.963 : -1.289;
    box(P{0, 0, 1.101}, 4.03, -2 * y, 1.863, wall);
    gable(P{0, 0, 2.031}, X, -y, 4.033, salt ? .481 : .387, wall, 1);
    if (!salt) {
        box(P{.927, -1.719, 1.077}, 2.17, 1.081, 1.839, trim);
        gable(P{.927, -1.919, 1.973}, Y, 1.087, 1.02, .415, trim, 1);
        box(P{0, 1.861, 1.03}, 3.978, 1.326, 1.767, trim);
        gable(P{0, 1.862, 1.888}, X, .664, 3.978, .361, trim, 1);
        box(P{.665, 1.368, 1.037}, 2.339, .692, 1.732, trim);
        box(P{.665, 1.368, 1.944}, 2.39, .74, .121, gray);
        box(P{-.99, -1.708, .178}, 1.967, 1.033, .153, cement);
        for (float x : {-1.82f, -.249f})
            box(P{x, -2.064, 1.02}, .091, .089, 1.678, wood);
        block(P{-.99, -1.799, 1.892}, X * 2.083, Y * .875 + Z * .29, Z * .112, gray);
    }
    float entry = salt ? .514 : -.823;
    box(P{entry, y - .042f, 1.056}, .665, .095, 1.658, salt ? tile : wood);
    for (float x : {-1.421f, -.458f, 1.429f}) {
        if (!salt && x < 0)
            continue;
        P p = P{x, salt ? y : -2.265f, 1.182};
        window(p, X, .543, 1.093, 2, 0, true);
        if (salt)
            for (int sign : {-1, 1})
                box(p + X * .373 * sign - Y * .055, .13, .076, 1.217, dark);
    }
    for (int j = -1; j <= 1; j++)
        window(P{-2.021f, .865f * j, 1.134f}, -Y, .432, .98, 2, 0, true);
}
} // namespace Homes

#include "pacificcraft.h"
// The open door travels flat against the inside of the left stud wall.
// Its hinge pin and the fixed end of the closer ride that same sill.
void frontDoor(P foot, P up, P inward, float day) {
    const P pin = foot + inward * .31 + Y * .126;
    // The open frame gives the street face a soft blue sky reflection.
    Mat blue = scale(Homes::marine, 3.14), pale = scale(wood, 1.28);
    blue.glow = .062f * ramp(83.74, 84.73, day);
    blue.k = 208;
    finish::scantling(foot + inward * .19 + Y * .061 + up * 1.035, up * 2.07, inward * .236, Y * .15,
                      pale);
    // The spring unwinds once the wall reaches its stop. Decelerate
    // through the last quarter turn, then push the latch home.
    float swing = .899f * ramp(84.167, 84.831, day) + .101f * ramp(84.831, 84.989, day);
    float angle = swing * .5f * PI;
    P across = Y * cosf(angle) + inward * sinf(angle);
    P face = inward * cosf(angle) - Y * sinf(angle);
    auto panel = [&](float x, float h, float z, float w, float tall, float thick, Mat m) {
        block(pin + across * x + up * h + face * z, across * w, up * tall, face * thick, m);
    };
    // Three upper lights, as on the painted door next door.
    panel(.505, 1.012, .047, .994, 1.917, .089, blue);
    // Three interleaved knuckles. The middle leaf swings into the jamb
    // reveal as the two shorter ones stay with the fixed stile.
    for (float h : {.277f, 1.603f, 1.879f}) {
        P center = pin + up * h;
        tube(center - up * .091, center + up * .091, .021, finish::iron, 12);
        tube(center - up * .036, center + up * .036, .039, brass, 16);
        for (int s : {-1, 1}) {
            P d = up * s;
            tube(center + d * .039, center + d * .084, .039, finish::washer, 16);
            tube(center + d * .084, center + d * .095, .035, brass, 16, .023);
            P tab = center + d * .061 - inward * .034;
            block(tab, inward * .063, Y * .035, up * .036, finish::washer);
        }
        panel(.045, h, .015, .068, .063, .021, brass);
        panel(.062, h, .094, .079, .125, .011, finish::washer);
        for (int s : {-1, 1}) {
            P screw = center + across * .063 + up * (.037 * s) + face * .099;
            tube(screw, screw + face * .006, .014, brass, 10, .012);
            block(screw + face * .006, across * .018, up * .004, face * .002, finish::iron);
        }
    }
    Mat pane = scale(glass, 3.91f);
    pane.glow = .116 * ramp(84.37, 84.77, day);
    pane.k = 209;
    // A coved bead follows the six openings. Mitres share vertices so
    // only the actual bevel breaks the reflection of the street lamp.
    auto bead = [&](float x, float h, float w, float tall, float trim, float z, Mat enamel) {
        auto surround = [&](float edge, float depth, int k) {
            return pin + across * (x + (k == 0 || k == 3 ? -1 : 1) * (w * .5 + edge)) +
                   up * (h + (k < 2 ? -1 : 1) * (tall * .5 + edge)) + face * depth;
        };
        for (int k = 0; k < 4; k++) {
            int j = (k + 1) % 4;
            P a = surround(trim, z, k), b = surround(trim, z, j);
            quad(surround(trim + .004, .0913, k), surround(trim + .004, .0913, j), b, a,
                 scale(enamel, .707));
            quad(a, b, surround(.0, .098, j), surround(.0, .098, k), enamel);
        }
    };
    for (int i = -1; i < 2; i++) {
        float x = .505f + .27f * i;
        // Four ground facets around a flat light. The outer shoulder sits
        // underneath the glazing bead. Only the slopes catch the passing sky.
        auto corner = [&](float inset, float depth, int k) {
            return pin + across * (x + (k == 0 || k == 3 ? -1 : 1) * (.096f - inset)) +
                   up * (1.542f + (k < 2 ? -1 : 1) * (.267f - inset)) + face * depth;
        };
        for (int k = 0; k < 4; k++) {
            int j = (k + 1) % 4;
            quad(corner(0, .0985, k), corner(0, .0985, j), corner(.017, .105, j), corner(.017, .105, k),
                 pane);
        }
        quad(corner(.017, .105, 0), corner(.017, .105, 1), corner(.017, .105, 2), corner(.017, .105, 3),
             pane);
        bead(x, 1.542, .189, .53, .021, .124, scale(blue, 1.115));
        panel(x, .632, .094, .187, .848, .014, scale(blue, .609));
        bead(x, .632, .179, .841, .024, .116, scale(blue, .982));
    }
    // Turned escutcheon and keeper. The barrel is keyed into the stile.
    P spindle = pin + across * .872 + up * .957;
    Mat old = scale(brass, .727);
    panel(.872, .899, .097, .109, .282, .019, old);
    tube(spindle + face * .105, spindle + face * .122, .076, finish::washer, 20, .068);
    tube(spindle + face * .122, spindle + face * .13, .052, old, 20, .041);
    tube(spindle + face * .13, spindle + face * .184, .031, finish::washer, 16);
    tube(spindle + face * .152, spindle + face * .216, .049, brass, 20, .069);
    tube(spindle + face * .216, spindle + face * .237, .069, finish::washer, 20, .053);
    tube(spindle + face * .237, spindle + face * .24, .048, brass, 20, .043);
    tube(spindle - up * .123 + face * .105, spindle - up * .123 + face * .113, .021, dark, 10);
    panel(.872, .817, .109, .015, .033, .008, dark);
    for (float h : {.779f, 1.024f}) {
        P screw = pin + across * .872 + up * h + face * .106;
        tube(screw, screw + face * .006, .011, finish::washer, 10, .009);
        block(screw + face * .006, across * .014, up * .003, face * .002, finish::iron);
    }
    float bolt = ramp(84.989, 85.057, day);
    panel(1.004, .957, .043, .008, .175, .065, finish::washer);
    panel(.963 + .05 * bolt, .957, .04, .068, .061, .04, brass);
    // Both brass arms have fixed length. The knuckle folds into the
    // room between the stud and the inner face of the door.
    P root = foot + inward * .135 + Y * .618 + up * 1.823;
    P tip = pin + across * .504 - face * .043 + up * 1.823;
    P d = tip - root;
    P joint =
        (tip + root) * .5 + unit(crossp(up, d)) * sqrtf(.423f * .423f - .25f * simd_length_squared(d));
    block(root - inward * .017, inward * .085, Y * .168, up * .138, brass);
    panel(.504, 1.823, -.021, .176, .114, .057, brass);
    beam(root, joint, .065, .037, gold, up);
    beam(joint + up * .041, tip + up * .041, .065, .037, brass, up);
    for (P p : {root, joint, tip}) {
        tube(p - up * .042, p + up * .069, .038, finish::washer, 12);
        tube(p + up * .069, p + up * .08, .049, brass, 16, .044);
        tube(p + up * .08, p + up * .095, .027, finish::iron, 6, .024);
    }
}
#include "sillwork.h"
#include "crews.h"
#include "frontage.h"
#include "sites.h"
#include "terraces.h"
#include "returns.h"
void houses(float t, float day) {
    const auto &all = district().homes;
    localLights(day);
    Terraces::build(all);
    int i = -1;
    for (auto s : all) {
        ++i;
        P origin = inlay(P{s.x, s.y, 0});
        float R = simd_length(P{origin.x - focus.x, origin.y - focus.y, 0});
        if (R > 1.73)
            continue;
        bool center = R < .0001;
        groundWork(i, s, origin, R);
        if (i > 1 && s.style < .113f && !(i < 36 && activeCrew(i)))
            continue;
        if (i > 1)
            gardenReturns(i, s, origin, R);
        P ex = polar(s.angle), ey = crossp(Z, ex);
        size_t first = vs.size();
        if (i > 1) {
            neighbors(i, s, day, R);
            cornerWork(i, day);
            for (size_t j = first; j < vs.size(); j++) {
                V &v = vs[j];
                auto turn = [&](P p) { return ex * p.x + ey * p.y + Z * p.z; };
                v.p = origin + Z * .000196 + turn(v.p) * s.modelScale;
                v.n = turn(v.n);
            }
            continue;
        }
        // Keep the two foreground homes on the original workbench clock.
        bool complete = i == 1;
        float g = center ? (day - 82.541f) * .7f
                         : (day - 76.38f - s.phase * 2.37f - min(R, .98f) * 1.376f) * .81f;

        float wall = contact(g, .94, .041);
        float l = ramp(86.124 + R * 1.17, 86.204 + R * 1.17, t);
        float w = 3.21 + 1.08 * randf(i + 544), len = 3.91 + 1.11 * randf(i + 239);
        if (complete) {
            w = 3.754;
            len = i == 1 ? 5.078 : 4.696;
        }
        float H = (2.38 + .72 * randf(i + 411)) * wall;

        Mat bronze = scale(brass, .723);
        // Footing is keyed down into the sloping board. Set it slightly
        // wider than the sill to leave a contact line on the reveal.
        box(-Z * 1.93, w + .657, len + .55, 3.91, scale(ash, .49));
        for (int side : {-1, 1}) {
            if (center) {
                // Continue the sill over the feed slot. The lower face is at .117.
                box(X * side * (.5 * w + .169) + Z * .135, .143, len + .439, .036, scale(ash, .48));
            } else
                box(X * side * (.5 * w + .169) + Z * .104, .143, len + .439, .098, scale(ash, .48));
            box(Y * side * (.5 * len + .152) + Z * .104, w + .47, .141, .097, scale(ash, .51));
        }
        // Paired lengths of timber and sawhorses on some builds.
        if (center || i == 1) {
            // Follow the actual relief from the foot of each stoop to the street.
            P start = {i == 1 ? -.798f : -.747f, float(-len * .5 - (center ? 1.129 : .696)), -.04f};
            if (center) {
                box(P{0, -len * .5f - .259f, -.334}, w + .181, .603, .862, cement);
                for (int i = 0; i < 4; i++) {
                    P t = {0, -len * .5f - .0295f - .153f * i, .104};
                    finish::scantling(t, X * (w + .193), Y * .151, Z * .072,
                                      scale(wood, .783 + .085 * randf(633 + i)));
                    for (float pos : {-1.538f, .085f, 1.621f})
                        finish::peg(t + X * pos + Z * .036, Z, .013);
                }
            }
            P finish = center ? P{.316, -6.182, 0} : P{-.95, -5.843, 0};
            auto step = [&](float u) {
                P p = mixp(start, finish, u);
                p.x -= (center ? .247f : .115f) * sinf(u * PI);
                P ground = inlay(origin + (ex * p.x + ey * p.y) * s.modelScale);
                p.z = (ground.z - origin.z - .000196) / s.modelScale + .063;
                // Run the last flag up to the back of the surveyed sidewalk.
                if (center)
                    p.z += .019f * ramp(.875f, 1.f, u);
                return p;
            };
            for (int j = 0; j < 8; j++) {
                P x = step((j + .022) / 8), y = step((j + .98) / 8);
                // Butt-jointed walk. Width is measured across the lot. No
                // overhangs at the bend or pointed end across the sidewalk.
                finish::flagstone(x, y, .742f, .071f, j);
            }
            float foot = step(0).z;
            if (center)
                finish::threshold(start.x, -len * .5f, foot);
            else
                for (int j = 0; j < 6; j++) {
                    float level = .235f + (foot - .235f) * j / 6.f;
                    box(P{start.x, float(-len * .5 - .121 - j * .118), level - .456f}, 1.53, .127, .912,
                        scale(cement, .87));
                }
            // A matching blue pot from the cottage, already waiting on the new step.
            if (center) {
                P urn = {1.253f, float(-len * .5 - .921), .0f};
                urn.z =
                    (inlay(origin + (ex * urn.x + ey * urn.y) * s.modelScale).z - origin.z - .000196) /
                    s.modelScale;
                tube(urn - Z * .106, urn + Z * .163, .177, scale(cement, .786), 14, .211);
                // The foot, belly, recessed neck and rolled lip share the same
                // throwing axis. The clay along the rim shows through the slip.
                Mat slip = Homes::marine;
                slip.rough = .27;
                tube(urn + Z * .163, urn + Z * .204, .182, scale(slip, .82), 28, .192);
                tube(urn + Z * .204, urn + Z * .267, .192, slip, 28, .229);
                tube(urn + Z * .267, urn + Z * .461, .229, slip, 28, .276);
                tube(urn + Z * .461, urn + Z * .528, .276, slip, 28, .271);
                tube(urn + Z * .528, urn + Z * .542, .271, scale(slip, .743), 28, .299);
                tube(urn + Z * .542, urn + Z * .581, .299, scale(slip, 1.52), 28, .303);
                tube(urn + Z * .581, urn + Z * .598, .303, scale(slip, 1.34), 28, .289);
                tube(urn + Z * .598, urn + Z * .602, .286, scale(Homes::clay, .79), 28, .276);
                tube(urn + Z * .602, urn + Z * .608, .256, scale(wood, .267), 28);
                Homes::sprig(urn + Z * .602, 213);
                Homes::sprig(urn + Z * .592, 271);
            }
            // A board along the side clears the hinge radius of the two walls.
            if (center) {
                finish::magazine(day, w, len);
                finish::site(s, origin, ex, ey);
                finish::bench();
                for (int j : {-1, 1}) {
                    P bench = P{-2.741f, j * .893f, .501f};
                    // The bearer meets both planks at .62 - .107/2.
                    finish::scantling(bench + Z * .00475, X * .862, Y * .102, Z * .1215, wood);
                    for (int pos : {-1, 1}) {
                        P q = bench + X * (.287 * pos);
                        for (int foot : {-1, 1}) {
                            finish::timber(q, q - Z * .99 + Y * (foot * .29), .082, .071, rafters, X);
                            P end = q - Z * .249 + Y * (foot * .073) + X * (pos * .036);
                            tube(end, end + X * (pos * .025), .022, finish::washer, 8);
                        }
                        finish::scantling(q - Z * .249 + X * (pos * .046), Y * .246, X * .021, Z * .059,
                                          wood);
                        P bolt = q + Z * .0655;
                        tube(bolt, bolt + Z * .007, .032, finish::iron, 12);
                        tube(bolt + Z * .007, bolt + Z * .016, .022, finish::washer, 6);
                    }
                }
                for (int i : {-1, 1})
                    finish::scantling(P{-2.74f + .09f * i, .014, .62}, Y * 2.419, X * .154, Z * .107,
                                      wood);
            }
        }
        if (i % 4 == 2 && !complete && s.style <= .59 && !activeCrew(i)) {
            for (int j = 0; j < 4; j++)
                box(P{1.006f + .219f * j, -.19f, .184f}, .169, len * .741, .15, wood);
            for (int j : {-1, 1}) {
                P bench = P{-.794f, j * .938f, .639f};
                box(bench, 1.162, .093, .109, wood);
                for (int k : {-1, 1})
                    for (int l : {-1, 1}) {
                        P u = bench + X * (.414 * k);
                        beam(u, u - Z * .529 + Y * (l * .218), .069, .071, rafters, X);
                    }
            }
        }
        if (center) {
            box(Z * .106, w + .61, len + .49, .012, scale(cement, .71 + .19 * s.phase));
            for (int side : {-1, 1})
                box(Y * side * (.5 * len + .021) + Z * .053, w + .61, .433, .086, scale(ash, .74));
            box(-X * (w * .5 + .117) + Z * .053, .361, len + .49, .086, scale(ash, .74));
        } else
            box(Z * .051, w + .61, len + .49, .122, scale(cement, .71 + .19 * s.phase));
        for (int j = -1; j <= 1; j++)
            box(P{j * w * .237f, 0, .115f}, .027, len + .44, .013, ash);
        if (!center && i != 1)
            for (int k = 0; k < 3; k++)
                box(-Y * (len * .5 + .251 + k * .21) + Z * (.061 - .066 * k), 1.56, .27, .137, cement);
        if (complete) {
            if (i == 1) {
                Homes::cottage(day);
                finish::rosettes(P{-.797, -2.816, .162}, Z, 10);
            } else
                Homes::lowHouse((i == 6 || i == 21 || i == 117) ? 1 : 2);
        } else if (activeCrew(i))
            crews(i, day, w, len);
        else if (s.style > .59 || center) {
            // Recess stud assemblies in the slab. Bring both into view before lifting.
            float tray = center ? ramp(-1.237, -.934, g) : ramp(-.484, -.017, g);
            // A stud wall pivots on its long sill. End walls close across it in sequence.
            for (int sign : {-1, 1}) {
                P foot = X * sign * w * .5 + Z * (.192 - .376 * (1 - tray) +
                                                  (sign > 0 ? .176 : 0.) * (1 - ramp(.33, .91, g)));
                float theta = PI * .5 * contact(g - (sign == -1 ? .167 : 0), .96, .023);
                P up = -X * sign * cosf(theta) + Z * sinf(theta), side = crossp(Y, up);
                // At close range run the lattice out from the sill before rotation.
                float run =
                    center ? ramp(sign > 0 ? -1.013f : -.796f, sign > 0 ? -.143f : .007f, g) : 1.f;
                float height = 2.38 + .72 * randf(i + 411);
                // A sliding sleeve holds each header on its own half of the slab
                // until it has cleared the opposite panel. Complete the extension at 64°.
                float folded = .5f * w - .179f;
                float extend = ramp(.087f, 1.127f, theta);
                float safe = folded / max(.1f, cosf(theta));
                height = min(safe, folded + (height - folded) * extend);
                if (run < 1)
                    height *= .003 + .997 * run;
                for (int j = -4; j <= 4; j++) {
                    float yy = j * len / 8;
                    if (j != 0) {
                        P low = foot + Y * yy;
                        Mat fir = scale(rafters, .844 + .211 * randf(117 + j * 4 + sign));
                        finish::scantling(low + up * (height * .5), up * height, Y * .119, side * .153,
                                          fir);
                        if (abs(j) == 4) {
                            // Short sleeves travel with the lower ends. Guide the second
                            // section out of the ferrule as the wall clears the opposite rail.
                            float reach = min(height * .41f, folded * .43f);
                            finish::scantling(low + up * (reach * .5), up * reach, Y * .14, side * .174,
                                              scale(fir, .805));
                            if (reach > .091f) {
                                P stop = low + up * (reach - .038f);
                                block(stop, Y * .148, side * .186, up * .073, finish::iron);
                                tube(stop - Y * .077, stop + Y * .077, .026, finish::washer, 10);
                            }
                        }
                    }
                    if (abs(j) > 1)
                        block(foot + Y * (yy - (j > 0 ? .0625 : -.0625) * len) + up * (height * .497),
                              up * .084, Y * (len * .123), side * .124, wood);
                }
                for (float h : {0.f, 1.f}) {
                    P cap = foot + up * (height * h);
                    finish::scantling(cap, Y * (len + .127), up * .131, side * .159, wood);
                    if (h > 0) {
                        for (int j = -4; j <= 4; j++)
                            if (j != 0)
                                finish::peg(cap + Y * (j * len / 8) + up * .0655, up);
                    }
                }
                block(foot + up * height * .822, Y * (len * .25), side * .149, up * .126, wood);
                tube(foot - Y * len * .529, foot + Y * len * .529, .084, scale(brass, .77), 16);
                for (int k : {-1, 1}) {
                    P hub = foot + Y * (k * len * .529);
                    tube(hub - Y * (k * .084), hub, .113, finish::iron, 16);
                    tube(hub, hub + Y * (k * .018), .076, finish::washer, 16, .069);
                    tube(hub + Y * (k * .018), hub + Y * (k * .034), .043, finish::iron, 6);
                }
                if (center && sign < 0)
                    frontDoor(foot - Y * len * .5 - Z * (.12 * (1 - run)), up, side, day);
            }
            if (H > .002) {
                for (int k : {-1, 1}) {
                    P base = Y * k * len * .5 + Z * .19;
                    bool entry = center && k < 0;
                    for (int j = -3; j <= 3; j++)
                        if (j != 0 && (!entry || j > 0))
                            finish::scantling(base + X * j * w / 6 + Z * H * .5, Z * H, X * .121,
                                              Y * .117, scale(rafters, .92 + .146 * randf(83 + j)));
                    P header = base + Z * H;
                    finish::scantling(header, X * (w + .19), Y * .141, Z * .112, wood);
                    for (int j = -3; j <= 3; j++)
                        if (j != 0 && (!entry || j > 0))
                            finish::peg(header + X * j * w / 6 - Y * .0705, -Y);
                    // Inset return clips mate with the side plates only after both
                    // headers have risen. Hook the outer corner and put a pin through.
                    for (int j : {-1, 1}) {
                        float set = ramp(84.177, 84.351, day);
                        if (set <= .001)
                            continue;
                        P stop = header + X * (j * w * .5);
                        box(stop + Y * (k * .081) + Z * (.064 - .097 * set), .128, .025, .194 * set,
                            finish::iron);
                        box(stop + Y * (k * .011) + Z * .066, .13, .15, .023 * set, finish::iron);
                        P end = stop + Y * (k * .093);
                        if (set > .42)
                            tube(end, end + Y * (k * .017), .029 * ramp(.42, 1, set), finish::washer, 8);
                    }
                    if (!entry) {
                        // The diagonal is halved into the crossing stud. Fit the bolt and
                        // square plate to the same intersection while the frame extends.
                        P from = base - X * w * .5, to = base - X * .63 + Z * H;
                        finish::timber(from, to, .089, .127, rafters, Y);
                        float fraction = (w / 6.f) / (w * .5f - .63f);
                        P joint = mixp(from, to, fraction) - Y * .064;
                        box(joint - Y * .006, .083, .013, .083, finish::iron);
                        tube(joint - Y * .012, joint - Y * .023, .029, finish::washer, 12, .027);
                        tube(joint - Y * .023, joint - Y * .035, .019, finish::bronze, 6);
                    } else {
                        // The strike jamb seats just before the left panel lands.
                        float j = ramp(83.463, 84.121, day);
                        if (j > .001) {
                            finish::scantling(base - X * .299 + Y * .051 + Z * H * .5 * j, Z * (H * j),
                                              X * .127, Y * .176, rafters);
                            if (H * j > 1.28f) {
                                P catchAt = base - X * .3625 + Y * .085 + Z * .959;
                                box(catchAt, .009, .104, .187, finish::washer);
                                box(catchAt - X * .005, .004, .051, .076, finish::iron);
                                for (int s : {-1, 1}) {
                                    P screw = catchAt + Z * (.069 * s) - X * .004;
                                    tube(screw, screw - X * .004, .011, finish::bronze, 8);
                                }
                            }
                            float run = ramp(83.885, 84.153, day);
                            if (run > .001)
                                box(base - X * (.299 + .571 * run) + Y * .051 + Z * 2.068 * j,
                                    1.142 * run, .175, .14, wood);
                        }
                    }
                }
                if (center) {
                    // Two roof directions. Raise a low transverse ridge and a projecting
                    // front room. Leave the rafters open to the sky.
                    float a = contact(day - 83.977, .753);
                    P front = Y * (-len * .5);
                    if (a > .003) {
                        for (float x : {.085f, 1.619f})
                            box(front + X * x - Y * .414 + Z * (.153 + H * .5 * a), .104, .102, H * a,
                                rafters);
                        for (float h : {.68f, 1.93f, 2.413f})
                            box(front + X * (.85 + .799 * (1 - a)) - Y * .414 + Z * (.198 + h * a),
                                1.658 * a, .128, .091, wood);
                        for (float x : {.085f, 1.619f}) {
                            float back = ramp(84.487, 84.831, day);
                            P rail = front + X * x + Y * (-.207 + .283 * back) + Z * (.198 + H * a);
                            finish::scantling(rail, Y * (.578 + .566 * back), X * .143, Z * .109, wood);
                        }
                        finish::sash(front, a, day);
                        // Seat the near end of the main trusses on the return header.
                        // Extend from the standing wall. Catch the second wall as it seats.
                        float reach = ramp(84.000f, 84.151f, day);
                        float fill = reach;
                        if (fill > 0)
                            box(front + X * (w * .5 * (1 - fill)) + Y * .637 + Z * (.198 + H), w * fill,
                                .159, .119, wood);
                    }
                    const float posts[] = {-1.688f, -.869f, .046f, 1.343f, 1.688f};
                    for (int j = 0; j < 5; j++) {
                        float t = contact(day - 84.141 - .117 * j, .665);
                        if (t < .0001f)
                            continue;
                        P crown = X * posts[j] + Y * .597 + Z * (H + .249 + .882 * t);
                        for (int k : {-1, 1}) {
                            P heel = X * posts[j] + Y * (k < 0 ? (-len * .5 + .637) : len * .5) +
                                     Z * (H + .249);
                            finish::timber(heel, mixp(heel, crown, ramp(0, .52, t)), .106, .115, wood,
                                           X);
                            finish::saddle(heel, X, -Y, .068);
                            finish::strap(crown, heel, X, .053f, ramp(.52, .935, t));
                        }
                        float span = ramp(.42, .935, t);
                        if (span > .001) {
                            float from = j == 0 ? .114f : (posts[j] - posts[j - 1]) * .5f;
                            float to = j == 4 ? .114f : (posts[j + 1] - posts[j]) * .5f;
                            finish::scantling(crown + X * ((to - from) * .5 * span),
                                              X * ((to + from - .003) * span), Y * .126, Z * .122, wood);
                            float cuff = ramp(.42, .671, t);
                            if (cuff > .001) {
                                box(crown + Z * .008, .164 * cuff, .142, .139, finish::iron);
                                finish::peg(crown + Z * .0775, Z, .025 * cuff);
                            }
                        }
                    }
                    for (int j = 0; j < 3; j++) {
                        float r = contact(day - 84.68 - .123 * j, .592);
                        if (r < .001f)
                            continue;
                        P q = front + X * .851 + Y * (.637 - j * .541) + Z * (H + .248);
                        for (int sign : {-1, 1}) {
                            P heel = q + X * (sign * .767f);
                            finish::saddle(heel, Y, X * sign, .064);
                            finish::timber(heel, mixp(heel, q + Z * .47 * r, ramp(0, .557, r)), .084,
                                           .103, wood, Y);
                            finish::strap(q + Z * .47 * r, heel, Y, .042f, ramp(.557, .94, r));
                        }
                        if (r > .52) {
                            P peak = q + Z * .47 * r;
                            finish::scantling(peak, Y * (.538 * ramp(.49, .94, r)), X * .115, Z * .118,
                                              wood);
                            float cuff = ramp(.557, .77, r);
                            if (cuff > .002f) {
                                box(peak, .128, .083 * cuff, .131, finish::iron);
                                finish::peg(peak + Z * .0655, Z, .021f * cuff);
                            }
                            // Collar tie below the ridge, mortised into the two rafters.
                            float tie = ramp(.54, .95, r);
                            if (tie > .001) {
                                P center = q + Z * .235 * r - Y * .065;
                                finish::scantling(center, X * (.923 * tie), Y * .034, Z * .073,
                                                  scale(wood, .843));
                                for (int k : {-1, 1})
                                    finish::peg(center + X * (.3835 * k * tie) - Y * .017, -Y, .017);
                            }
                        }
                    }
                    // The return carries the porch beam across the opening. Only
                    // once the post catches it can the three rafter tails slide out.
                    float post = ramp(84.463, 84.916, day), span = ramp(84.682, 84.916, day);
                    if (post > .001) {
                        P foot = front - X * 1.542 - Y * .441 + Z * .14;
                        finish::scantling(foot + Z * (1.003 * post), Z * (2.006 * post), X * .11,
                                          Y * .11, wood);
                        box(foot + Z * (.077 * post), .164, .16, .154 * post, scale(cement, 1.24));
                        box(foot + Z * (.166 * post), .149, .15, .024 * post, finish::iron);
                        box(foot + Z * (1.975 * post), .158, .152, .062 * post, scale(wood, .76));
                    }
                    if (span > .001) {
                        P end = front + X * .085 - Y * .441 + Z * 2.201;
                        finish::scantling(end - X * (.84 * span), X * (1.68 * span), Y * .143, Z * .11,
                                          wood);
                        float knee = ramp(84.916, 85.109, day);
                        if (knee > .001)
                            for (int k : {-1, 1}) {
                                P top = end - X * (k < 0 ? 1.627 : 0);
                                P bottom = top - Z * .326;
                                finish::timber(bottom, bottom + (Z - X * k) * (.309 * knee), .078, .083,
                                               scale(wood, .793), Y);
                                finish::peg(top - Y * .0715, -Y);
                            }
                    }
                    for (int j = 0; j < 3; j++) {
                        float reach = ramp(84.916 + j * .044, 85.086 + j * .044, day);
                        if (reach > .001) {
                            P seat = front + X * (-1.537f + .747f * j) + Y * .637 + Z * 2.682;
                            P tail = seat - (Y * 1.157 + Z * .411) * reach;
                            finish::timber(seat, tail, .088, .099, wood, X);
                            if (reach > .891f) {
                                float toe = ramp(.891, 1, reach);
                                box(tail + Y * .078 - Z * .021, .121, .092, .067 * toe,
                                    scale(wood, .737));
                            }
                        }
                    }
                } else {
                    for (int j = -2; j <= 2; j++) {
                        float progress = contact(g - .984 - .056 * (j + 2), .634);
                        if (progress < .002)
                            continue;
                        bool cross = i % 3 != 0;
                        P axis = cross ? X : Y;
                        P slope = cross ? Y : X;
                        float span = cross ? len : w;
                        P peak = axis * ((cross ? w : len) * j * .25) + Z * (H + .23);
                        for (int side : {-1, 1}) {
                            P u = peak + slope * (side * span * .528);
                            beam(u,
                                 mixp(u, peak + Z * span * (.158 + .05 * randf(47 * i)) * progress,
                                      ramp(0, .42, progress)),
                                 .117, .131, wood, axis);
                        }
                    }
                }
            }
        } else if (i % 4 == 0)
            for (int j = 0; j < 3; j++)
                box(X * (j * .31 - .31) + Z * .252, .28, 2.46, .251, scale(wood, .6));
        if (complete || (activeCrew(i) && i % 3 == 2)) {
            // Cut-stone pavers between a pair of low planted borders.
            float h = -len * .5f - .725f;
            for (int sign : {-1, 1}) {
                P m = {float((.5 * w + .221) * sign), h, -.016f};
                box(m - Z * .09, .616, .621, .226, scale(cement, .699));
                for (int k = 0; k < 4; k++) {
                    P pt = m + X * (.153 * (k - 1.5)) + Y * (randf(8 * i + k) - .5) * .241;
                    sphere(pt + Z * .123, .111 + .097 * randf(i * 3 + k),
                           scale(Homes::leaf, .46 + .741 * randf(31 * i + k)), 8);
                }
            }
        }
        if (center) {
            P foot = lightPost + Z * ((curbPoint(s).z - origin.z - .000196f) / s.modelScale);
            lalux(foot, day - 84.632f, l * 23.2f, true);
        }
        for (size_t j = first; j < vs.size(); j++) {
            V &v = vs[j];
            auto turn = [&](P p) { return ex * p.x + ey * p.y + Z * p.z; };
            v.p = origin + Z * .000196 + turn(v.p) * s.modelScale;
            v.n = turn(v.n);
        }
    }
}

P landing() {
    return inlay(focus) + P{.013, .001, .0061};
}
void bluffs(float t, float day) {
    if (day < 81.05f) {
        View wheel = earthPier(day + 11);
        // Keep the horizon coming off the wheel. Come over the bluff on
        // one tangent and use the lit neighbor to lead the eye to the sill.
        float crane = ramp(71.5, 74.52, day), along = ramp(72.31, 76.35, day);
        // The street stays in the same quadrant as we bend round the ridge.
        // Reduce translation before the camera closes to workbench scale.
        P aim = mixp(wheel.p, landing(), along);
        aim.x -= .359 * sinf(along * PI);
        aim.z += .153 * sinf(along * PI);
        View shore{aim, P{.434f, -1.359f, .968f}, 1.346, .012, -.033f};
        View lots{inlay(focus) + P{-.023, -.073, .017}, P{.092, -.41, .459}, 1.479, .005, -.054};
        View door{landing(),
                  (Z * sinf(.437f) + polar(.154 - PI * .5) * cosf(.437f)) * (.148f * lensScale), 1.619,
                  .014, -.117};
        View v = swing(wheel, shore, crane, 1);
        float bank = ramp(73.849, 77.224, day);
        v = swing(v, lots, bank, ramp(74.73, 76.778, day));
        float close = ramp(77.118, 81.05, day);
        v = swing(v, door, close, ramp(77.71, 80.898, day));
        float morning = ramp(72.417, 76.416, day);
        plate(t, v.p, 4.614f - 2.93f * morning);
        v.expose();
        a.par.x = lerp1(min(.004f, simd_length(v.d) * .025f), .004f, close);
        a.light = {0, .025f + .033f * morning, .036f + .032f * morning, .063f + .026f * morning};
        a.atmo = {1.72f - .01f * morning, .391f + .051f * morning, .066f - .039f * morning, 1.11};
        a.misc.y = 1 + morning * 5.218 + .81 * sin(PI * along);
        sun(mixp(P{-.817, .353, .288}, P{-.807, -.311, .536}, morning), v.p, 3.84f - 2.12f * morning);
        a.lamp = streetLamp();
        if (day > 71.55f) {
            gradeRelief(0);
            lanes();
            houses(t, day);
        }
        return;
    }
    float k = ramp(86.104, 88.954, day), l = ramp(84.83, 86.64, t), night = ramp(86.74, 91.583, t),
          drift = ramp(87.01, 96.862, t);
    float slide = ramp(81.05, 83.91, day), lift = ramp(82.68, 88.34, day);
    float z = .148 - .042 * slide + .015 * ramp(82.39, 85.13, day);
    z *= expf(2.236 * k + .364 * night + .106 * drift);
    P last = inlay(focus) + Z * (.026f * lensScale - .00155f) +
             P{-.046f * k + .054f * night, -.061f * k - .088f * night, 0} * lensScale;
    P c = mixp(landing(), last, slide);
    // Tilt into the curb as the last rafter seats. Hold the globe between
    // the sill and the street in the same frame before the city recedes.
    float stoop = ramp(84.041, 85.566, day) * (1 - ramp(86.552, 87.895, day));
    c.y -= .0293f * stoop * lensScale;
    z *= (1.f - .103f * stoop) * lerp1(lensScale, 1.f, ramp(86.88, 91.31, day));
    P shift = streetLamp() - (inlay(focus) + P{.007623, .001537, .03953} * lensScale + Z * .001f);
    c += shift * ramp(84.351, 87.893, day);
    // Restore the registration beneath the O as the radius returns to
    // district scale. Until the tilt, frame the last wall and its sill.
    c += P{-.043f * k + .054f * night, -.061f * k - .088f * night, 0} * (1 - lensScale) *
         ramp(86.88, 91.31, day);

    c.z -= .0076 * lensScale * sinf(PI * slide);
    float pitch = .437f * 180 / PI + (74 - .437f * 180 / PI) * lift + 12 * night;
    float az = .154 - .167 * slide - .112 * sinf(PI * slide) + .131 * lift - .096 * night;
    flight(t, c, z, pitch, az, -.117 + .127 * lift, 1.619 - .326 * k,
           .014 - .007 * k + .004 * night - .009 * stoop);
    a.par.x = min(.004f, z * .025f);
    a.atmo = {1.71f + 1.978f * l - 2.124f * night - 1.05f * stoop, .442f + .196f * l - .219f * night,
              .027f, 1.11};
    a.light = {0, .058, .068, .089};
    a.lamp = streetLamp();
    a.misc.y = 6.218;
    sun(P{-.807, -.311, .536}, c, 1.72);
    gradeRelief(0);
    lanes();
    houses(t, day);
}
} // namespace village
