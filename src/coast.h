// Each group of three bents picks up the next section of the road.
// Pair the upper and lower spokes around the wheel axle.
constexpr float pierBeat = 1.0625;
float contact(float age, float time, float kick = .053f) {
    float u = sat(age / time);
    float j = max(0.f, age - time);
    return u * u * (2.35f - 1.35f * u) + kick * sinf(j * 33) * expf(-j * 14);
}
void cog(P p, P n, P u, float r, float d, int teeth, float angle, Mat m) {
    P v = crossp(n, u);
    tube(p - n * d * .5, p + n * d * .5, r * .27, m, 28);
    ring(p, r * .864, r * .163, d, m, teeth * 3, u, v);
    for (int i = 0; i < teeth; i++) {
        float b = tau * i / teeth + angle;
        P a = u * cosf(b) + v * sinf(b), s = crossp(n, a);
        block(p + a * r * .962, s * r * 2.96 / teeth, n * d, a * r * .114, m);
        if (i % 4 == 0) {
            block(p + a * r * .52, s * r * .136, n * d * .72, a * r * .61, m);
            tube(p + a * r * .746 - n * d * .6, p + a * r * .746 + n * d * .6, r * .032, dark, 8);
        }
    }
}
void oceanRelief();
#include "strand.h"
void pierSky(float b) {
    outdoors(.96);
    a.atmo = {2.44, .475, .029, 3};
    a.light = {0, .395, .213, .143};
    a.misc.w = 3;
    sun(P{-.82, .465, .237}, P{0, 1, 1}, 26);
    box(-Z * 1.907, 650, 650, .40, {{.009, .071, .092}, .59, .22, 0, 2});
    oceanRelief();
    promenade(b);
    float night = ramp(8.97, 11.79, b);
    a.light = {0, .186f - .178f * night, .105f - .094f * night, .075f - .054f * night};
    a.atmo = {3.9f - 1.89f * night, .584f - .194f * night, .018f - .0095f * night, 6.5f};
}
// Seven iron-bound boards accordion onto each bent. They arrive with
// the pile, unfold through one scroll, then lock against the next shoe.
// A pointed tongue at every pin clears its neighbour even at full fold.
namespace Boardwalk {
const Mat spindle = {{.397, .327, .226}, .802, .278, 0, 211};
const Mat oiled = {{.088, .134, .133}, .638, .349};
const Mat recess = {{.087, .047, .022}, .484, .408, 0, 212};
// The south stringer is open on the camera side. Two rebated timbers
// retain the sliding bar. The stud is fixed to the bar, so its position
// in the slot records the difference in height of the neighbouring piles.
void stringer(P pin, P other, Mat timber) {
    P u = unit(other - pin), up = crossp(u, Y);
    auto piece = [&](float x0, float x1, float y, float z, float depth, float h, Mat m) {
        block(pin + u * ((x0 + x1) * .5f) - Y * y + up * z, u * (x1 - x0), Y * depth, up * h, m);
    };
    piece(.038, .814, -.056, 0, .023, .146, oiled);
    for (int s : {-1, 1}) {
        piece(.046, .8, 0, .062 * s, .132, .042, timber);
        piece(.089, .776, .056, .04 * s, .024, .017, spindle);
    }
    piece(.071, .104, .004, 0, .149, .168, oiled);
    piece(.762, .82, .003, 0, .156, .173, oiled);
    piece(.805, .824, .003, 0, .162, .181, spindle);
    float reach = simd_length(other - pin);
    piece(reach - .921, reach - .014, 0, 0, .078, .079, brass);
    piece(reach - .915, reach - .055, .04, 0, .004, .036, scale(brass, .54));
    P stud = other - u * .889 - Y * .04;
    tube(stud, stud - Y * .037, .024, oiled, 10);
    tube(stud - Y * .036, stud - Y * .048, .044, spindle, 12, .041);
    tube(stud - Y * .048, stud - Y * .065, .028, brass, 6, .025);
}
// The bent standard and the stay below it have continuous round
// sections. Sweep them about the vertical socket as one casting.
void crook(P foot, P out, float scale, Mat paint, bool stay) {
    int steps = stay ? 8 : 18, sides = stay ? 6 : 8;
    float r = (stay ? .0085f : .018f) * scale;
    P across = crossp(Z, out);
    for (int i = 0; i <= steps; i++) {
        float t = float(i) / steps;
        P center, normal;
        if (stay) {
            center = foot + (out * (.36f * t) + Z * (.189f * t * (1 - t) - .012f)) * scale;
            normal = unit(Z * .36f - out * (.189f * (1 - 2 * t)));
        } else {
            normal = Z * sinf(t * PI) - out * cosf(t * PI);
            center = foot + (out + normal) * (.18f * scale);
        }
        for (int k = 0; k <= sides; k++) {
            float angle = k * tau / sides;
            P n = normal * cosf(angle) + across * sinf(angle);
            vertex(center + n * r, n, paint);
            if (i && k) {
                uint32_t b = vs.size() - 1, a = b - sides - 1;
                ids.insert(ids.end(), {a - 1, a, b, b, b - 1, a - 1});
            }
        }
    }
}
void standard(P p, float lift, Mat glass) {
    float shaft = 1.351f * lift - .231f;
    if (shaft <= 0)
        return;
    P elbow = p + Z * shaft;
    tube(p, elbow, .032, green, 10, .024, false);
    float open = ramp(.113, .54, lift);
    // Swing out over the water until the shade clears the handrail.
    // The globe comes back over the rail on its original light mark.
    float yaw = 1.19f * (1 - ramp(.407, .967, lift));
    P out = -X * cosf(yaw) - Y * sinf(yaw);
    P socket = elbow + out * (.36f * open);
    auto turn = [&](P base, float z0, float z1, float r0, float r1, Mat m) {
        tube(base + Z * (z0 * open), base + Z * (z1 * open), r0 * open, m, 12, r1 * open);
    };
    turn(elbow, -.112, -.051, .026, .037, green);
    turn(elbow, -.051, -.035, .039, .039, spindle);
    turn(elbow, -.035, .018, .031, .025, oiled);
    crook(elbow, out, open, green, false);
    crook(elbow, out, open, oiled, true);
    turn(socket, .017, -.024, .022, .031, oiled);
    turn(socket, -.024, -.04, .038, .038, spindle);
    turn(socket, -.04, -.073, .036, .077, green);
    turn(socket, -.073, -.084, .077, .092, brass);
    turn(socket, -.084, -.096, .092, .086, oiled);
    sphere(socket - Z * (.152f * open), .069 * open, glass, 14);
}
// On the approach each bay rises a fraction before its neighbour.
// Connect both ends of the three rails to the actual moving collars.
void balustrade(P p, float lift, float next, bool lamp, Mat iron) {
    P cap = p + Z * (.476f * lift);
    tube(p, cap, .036, iron, 10, .029);
    tube(p, p + Z * (.029f * lift), .075, oiled, 12, .07);
    tube(p + Z * (.029f * lift), p + Z * (.121f * lift), .058, green, 10, .038);
    tube(cap - Z * (.019f * lift), cap + Z * (.018f * lift), .042, spindle, 10, .039);
    for (int k = 1; k <= 3; k++) {
        float h = k * .15f;
        P a = p + Z * (lift * h), b = p - X * 1.04f + Z * (next * h);
        tube(a, b, k == 3 ? .022 : .014, k == 3 ? scale(milk, .82) : brass, 8, -1, false);
        tube(a - Z * (.021 * lift), a + Z * (.021 * lift), .041, oiled, 10);
    }
    if (lamp)
        tube(cap, cap + Z * (.062 * lift), .041, green, 10, .032);
}
// A shouldered pin in a dark bush. All three diameters share a centre,
// including at the steepest position of the pile linkage.
void axleEnd(P p, P out, float r) {
    tube(p - out * (.043 * r), p + out * (.14 * r), r, oiled, 20, r * .944);
    tube(p + out * (.14 * r), p + out * (.22 * r), r * .774, spindle, 20, r * .731);
    tube(p + out * (.22 * r), p + out * (.237 * r), r * .619, recess, 16);
    tube(p + out * (.237 * r), p + out * (.377 * r), r * .506, brass, 6, r * .464);
    tube(p + out * (.377 * r), p + out * (.415 * r), r * .299, spindle, 12, r * .25);
}
P pivot(P bed) {
    return bed + Z * .373f;
}
void leaf(int j, float b, P bed, float width, Mat iron, bool hatch = false) {
    float age = b + .097f - j * .046f;
    const float pitch = (1.04f - (hatch && (j == 18 || j == 20) ? .079f : 0.f)) / 7.f;
    float open = ramp(0, .224, age);
    float fold = 1.10f * (1 - open);
    float swing = 1.133f * open * abs(1 - contact(age - .224f, .316f, .021f));
    P pin = pivot(bed), span = Y * (width * .5f);
    // Three panels form a sliding hatch for the axle. The panel first
    // drops below the deck, then runs north into the pocket under the cafe.
    if (hatch) {
        float travel = ramp(1.559, 1.806, b) * (1 - ramp(2.334, 2.756, b));
        float sink = ramp(1.463, 1.558, b) * (1 - ramp(2.758, 2.973, b));
        if (j == 18)
            pin -= X * .079f;
        pin -= Z * .03f;
        pin += Y * (3.54f * travel) - Z * (.165f * sink);
    }
    for (int k : {-1, 1}) {
        P p = pin + span * k;
        if (!hatch && !(j >= 18 && j <= 20 && p.y > -.92f && p.y < 0))
            box(p - Y * k * .039 - Z * .139, .115, .115, .295, iron);
        tube(p - Y * k * .13, p + Y * k * .039, hatch ? .042 : .065, brass, 12);
        if (!hatch && k < 0) {
            axleEnd(p - Y * .039, -Y, .053);
            P nose = p - Y * .022;
            box(nose - Z * .157, .144, .021, .223, oiled);
            tube(nose + Y * .011, nose - Y * .012, .072, oiled, 16);
            for (float h : {.127f, .222f})
                tube(nose - Z * h - Y * .01, nose - Z * h - Y * .024, .023, spindle, 8);
        } else
            tube(p + Y * k * .036, p + Y * k * .061, .041, gold, 6);
    }
    // Through shafts, bedplates and knuckle links. Each link shares the
    // same two pivot centres as its timber. No growing or stretching panels.
    tube(pin - span, pin + span, .026, iron, 8, -1, false);
    if (!hatch && (j < 18 || j > 20))
        for (float fraction : {-.66f, -.31f, 0.f, .31f, .66f})
            box(pin + span * fraction - Z * .149, .101, .069, .286, brass);
    for (int i = 0; i < 7; i++) {
        float angle = swing + (i % 2 ? fold : -fold);
        P u = -X * cosf(angle) + Z * sinf(angle), n = crossp(Y, u);
        P next = pin + u * pitch;
        Mat timber = scale(wood, .39f + randf(j * 43 + i) * .391f);
        P edge[] = {pin,  pin + u * .036 + n * .016,  next - u * .036 + n * .016,
                    next, next - u * .036 - n * .016, pin + u * .036 - n * .016};
        for (int v = 0; v < 6; v++) {
            P c = edge[v], d = edge[(v + 1) % 6];
            quad(c - span, c + span, d + span, d - span, timber);
        }
        for (int k : {-1, 1}) {
            P offset = k * (span + Y * (i % 2 ? .028f : .009f));
            block((pin + next) * .5 + offset, u * pitch, Y * .018, n * .041, i % 2 ? brass : iron);
            if (i != 6) {
                P shaft = next + k * span;
                tube(shaft - Y * k * .006, shaft + Y * k * .044, .024, brass, 8);
                tube(shaft + Y * k * .044, shaft + Y * k * .051, .015, iron, 6);
            }
            P nail = (pin + next) * .5 + span * (k * .94f) + n * .016;
            tube(nail, nail + n * .004, .012, iron, 6);
        }
        if (bed.y - width * .5f < -5.08f) {
            P center = (next + pin) * .5f - span - Y * .04;
            block(center, u * (pitch - .009f), Y * .023, n * .039, scale(brass, .74f + .22f * (i % 2)));
            P end = center - Y * .012;
            tube(end, end - Y * .007, .014, gold, 8);
        }
        pin = next;
    }
}
} // namespace Boardwalk
void pierDeck(float b) {
    Mat iron = {{.052, .047, .031}, .53, .39}, salted = {{.275, .127, .047}, .16, .56, 0, 3};
    // The pleasure pier shares the side of the long, narrow municipal pier.
    for (int j = 0; j <= 46; j++) {
        float x = 20.17 - j * 1.04;
        float mark = .044 * j + .16;
        float lead = .612f * (1 - ramp(7, 16, j));
        float up = contact(b - mark + .36 + lead, .36, .051);

        if (up < .002)
            continue;
        float h = -.44 - (1 - up) * 2.28;
        int lo = j < 26 ? -3 : j < 39 ? 2 : 0, hi = j < 39 ? 3 : 5;
        float cy = .77 * (lo + hi) - .22, wide = 1.54 * (hi - lo) + .62;
        bool trunk = j == 19 || j == 20;
        for (int k = lo; k <= hi; k++) {
            if (trunk && k >= -2 && k < 2)
                continue;
            P top = P{x, 1.54f * k - .22f, h};
            tube(top - Z * 3.11, top, .112, scale(salted, .56 + randf(318 + j * 42 + k) * .48), 10,
                 .141);
            for (float z : {-.34f, -.13f})
                tube(top + Z * z, top + Z * (z + .055), .151, iron, 10);
            if (k == lo || k == hi) {
                P collar = top - Z * .192;
                tube(collar - Y * .202, collar + Y * .202, .046, gold, 6);
                tube(collar - Y * .21, collar + Y * .21, .019, iron, 8);
                // The first seven frames begin moving well before the later row.
                float wave = b - mark + lead + .16f;
                if (wave > 0 && wave < .82) {
                    float weight = ramp(0, .124, wave) * (1 - ramp(.261, .82, wave));
                    // At the ends of the ripple, subpixel faces can round to zero area.
                    if (weight > .002f)
                        ring(P{x, top.y, -1.688f}, .164 + .63 * wave, .034 * weight, .012 * weight,
                             scale(milk, .68), 30);
                }
            }
            if (k < hi && j % 2 == 0 && (!trunk || k >= 2)) {
                P bot = top - Z * 1.23;
                beam(bot - X * .066, top - X * .066 + Y * 1.54, .062, .126, salted, X);
                beam(bot + X * .066 + Y * 1.54, top + X * .066, .06, .112, brass, X);
                P joint = (bot + top) * .5 + Y * .77;
                tube(joint - X * .141, joint + X * .141, .041, iron, 8);
            }
            if (j > 0 && k == lo && j != 26 && j != 39) {
                P link =
                    top + X * 1.04 +
                    Z * ((contact(b - mark + .404 + .612 * (1 - ramp(7, 16, j - 1)), .36, .051) - up) *
                         2.28);
                beam(top - Z * .13 - Y * .052, link - Z * 1.14 - Y * .052, .087, .097, iron, Y);
                beam(top - Z * 1.14 + Y * .052, link - Z * .13 + Y * .052, .071, .09, brass, Y);
                P pin = (top + link) * .5 - Z * .635;
                tube(pin - Y * .122, pin + Y * .12, .052, brass, 10);
                Boardwalk::axleEnd(pin - Y * .12, -Y, .056);
                // Lower band anchors the diagonal. The bearing follows its own
                // pile, not the interpolated centre of the bay.
                P heel = top - Z * 1.14;
                tube(heel - Z * .075, heel + Z * .075, .137, iron, 12);
                tube(heel, heel - Y * .156, .053, brass, 12);
                Boardwalk::axleEnd(heel - Y * .156, -Y, .062);
            }
        }
        P bed = P{x, cy, h + .051f};
        if (!trunk)
            box(bed, .31, wide, .192, salted);
        else {
            // The pair of short transoms leave the full travel clear. A pair
            // of deep header beams carries their load to the adjoining pile rows.
            for (auto part : {P{-5.15, -4.57, 0}, P{2.72, 4.71, 0}}) {
                P at = {x, (part.x + part.y) * .5f, bed.z};
                box(at, .31, part.y - part.x, .192, salted);
                box(at - Z * .128, .338, part.y - part.x, .071, iron);
            }
            if (j == 20)
                for (float y : {-4.712f, 2.967f})
                    box(bed + P{.52f, y - cy, -.226f}, 3.12, .185, .233, salted);
        }
        // A continuous fascia under the fold makes the leading transom
        // readable against dark water. On the changing slope the iron tongue
        // slides in its sleeve. Both ends ride the actual cap centres.
        if (j > 0 && j != 26 && j != 39) {
            float prev =
                contact(b - (mark - .044f) + .36f + .612f * (1 - ramp(7, 16, j - 1)), .36, .051);
            for (float side : {-1.f, 1.f}) {
                P pin = bed + Y * ((wide * .5f - .064f) * side) - Z * .048;
                P other = pin + X * 1.04f + Z * ((prev - up) * 2.28f);
                if (side < 0 && j < 26)
                    Boardwalk::stringer(pin, other, scale(salted, 1.91));
                else {
                    P rod = unit(other - pin) * .836f;
                    beam(pin, pin + rod, .126, .136, scale(salted, 1.91), Y);
                    beam(other, other - rod, .092, .099, brass, Y);
                }
                tube(pin - Y * .095, pin + Y * .095, .086, iron, 10);
                P bolt = pin + Y * side * .094;
                tube(bolt, bolt + Y * side * .027, .047, gold, 10);
                if (side < 0) {
                    tube(bolt - Y * .027, bolt - Y * .047, .031, brass, 6);
                    P end = bolt - Y * .049;
                    block(end, X * .041, Y * .007, Z * .009, iron);
                    for (int k = 0; k < 6; k++) {
                        P point = bolt + (X * cosf(k * tau / 6) + Z * sinf(k * tau / 6)) * .068;
                        tube(point, point - Y * .009, .0085, gold, 6);
                    }
                }
            }
        }
        // End the wide deck on a real transom. The first narrow bay is
        // carried on the side of the pier, leaving a guarded seaward overlook.
        auto returnRail = [&](float a, float z) {
            float lift = contact(b - (.492 + j * .046), .25);
            if (lift < .001f)
                return;
            float span = z - a;
            int posts = max(1, int(ceilf(span / 1.04f)));
            for (int k = 0; k <= posts; k++) {
                P p = {x, a + span * k / posts, 0};
                tube(p, p + Z * (.49f * lift), .024f, iron, 8);
                tube(p + Z * (.472f * lift), p + Z * (.508f * lift), .034f, brass, 8);
            }
            for (int k = 1; k <= 3; k++)
                box(P{x, (a + z) * .5f, k * .15f * lift}, .023, span, .021, k == 3 ? milk : brass);
        };
        if (j == 26) {
            box(P{x, -1.30f, h + .051f}, .306, 7.70, .191, salted);
            tube(P{x, -5.15f, h + .424f}, P{x, 2.55f, h + .424f}, .029, brass, 8);
            float prior = contact(b - mark + .404f, .36, .051);
            for (int k = -3; k < 2; k++) {
                P end = {x, 1.54f * k - .22f, h};
                P origin = end + X * 1.04f + Z * ((prior - up) * 2.28f);
                beam(origin - Z * 1.12, end, .093, .109, iron, Y);
                beam(origin, end, .078, .101, salted, Y);
                tube(end - Y * .093, end + Y * .093, .083, brass, 8);
                box(end + Z * .264, .123, .131, .303, iron);
            }
            returnRail(-5.095, 2.605);
        }
        if (j == 39) {
            returnRail(-.475, 2.605);
            returnRail(4.655, 7.735);
        }
        if (j == 46) {
            returnRail(-.475, 7.735);
            continue;
        }
        if (j >= 18 && j <= 20) {
            auto panel = [&](float y0, float y1, bool cover = false) {
                Boardwalk::leaf(j, b, P{bed.x, (y0 + y1) * .5f, bed.z}, y1 - y0, iron, cover);
            };
            panel(-5.15f, -4.46f);
            panel(-4.33f, -1.0f, true);
            panel(-.87f, 4.71f);
        } else
            Boardwalk::leaf(j, b, bed, wide, iron);
        for (int k : {-1, 1}) {
            float rail = contact(b - (.492 + j * .046), .25);
            if (rail < .001)
                continue;
            P p = P{x, cy + k * (wide * .5f - .055f), 0};
            if (k < 0 && j < 26) {
                Boardwalk::balustrade(p, rail, contact(b - (.492 + (j + 1) * .046), .25), j % 2 == 0,
                                      iron);
                if (j % 2 == 0)
                    Boardwalk::standard(p, rail,
                                        lit(.23 + 4.3 * ramp(j * .046 + .9, j * .046 + 1.17, b)));
                continue;
            }
            tube(p, p + Z * .476 * rail, .024, iron, 8);
            for (int l = 1; l <= 3; l++)
                box(p - X * .52 + Z * (.15 * l * rail), 1.038, .023, .021, l == 3 ? milk : brass);
            if (j % 2 == 0) {
                float neck = 1.351f * rail - .231f;
                if (neck > 0)
                    tube(p, p + Z * neck, .025, green, 8);
                float rise = ramp(.113, .54, rail);
                if (rise < .001)
                    continue;
                size_t neckStart = vs.size();
                P m = p + Z * neck - X * .18;
                ring(m, .18, .028, .029, green, 12, X, Z, 0, PI);
                tube(m - X * .18, m - X * .18 - Z * .096, .023, brass, 8, .083);
                sphere(m - X * .18 - Z * .152, .069,
                       lit(.23 + 4.3 * ramp(j * .046 + .9, j * .046 + 1.17, b)), 10);
                for (size_t n = neckStart; n < vs.size(); n++) {
                    P hinge = p + Z * neck;
                    vs[n].p = hinge + (vs[n].p - hinge) * rise;
                }
            }
        }
    }
    // The seaward return of the Looff Hippodrome shares the rise of
    // the paired arcades on the south front. The coaster clears this wall.
    float f = contact(b - .7, .718);
    if (f <= .004f)
        return;
    Mat blue = {{.015, .125, .182}, .39, .34};
    const P face = {14.87f, -.93f, 0};
    size_t first = vs.size();
    for (int j = -2; j <= 2; j++) {
        P base = face + Y * (j * .572f);
        for (int k : {0, 1}) {
            P w = base + Z * (.505f + 1.133f * k);
            box(w - X * .028, .059, .396, .638, blue);
            tube(w + Z * .317 - X * .057, w + Z * .317, .198, blue, 14);
            box(w - X * .059, .016, .303, .586, lit(.312 + .48 * randf(57 + j * 7 + k)));
            tube(w + Z * .289 - X * .069, w + Z * .289 - X * .057, .151, lit(.51), 12);
            box(w - X * .072, .012, .019, .621, brass);
            box(w + Z * .218 - X * .074, .019, .374, .031, blue);
            box(w - Z * .33 - X * .042, .11, .446, .067, limestone);
        }
        box(base + Y * .266 - X * .036 + Z * 1.15, .078, .061, 2.278, limestone);
    }
    for (float h : {1.207f, 2.314f})
        box(face - X * .048 + Z * h, .109, 3.01, .074, green);
    for (size_t i = first; i < vs.size(); i++) {
        vs[i].p.z *= f;
        P n = vs[i].n;
        vs[i].n = unit(P{n.x * f, n.y * f, n.z});
    }
}
#include "park.h"
// Keep the axle roughly east-west in the county coordinate system.
P rimVector(P v) {
    constexpr float skew = .346;
    P h = polar(skew);
    return h * v.x + crossp(Z, h) * v.y + Z * v.z;
}
constexpr float firstTurn = 9.65f;
// Spun cups beneath the coloured lenses. The flange stops just short
// of its neighbours, leaving daylight between successive lamps.
void wheelLens(P seat, float rise, float radius, float open, Mat glass) {
    P center = seat - Y * (rise * open);
    tube(seat, center, radius * .73f * open, Boardwalk::oiled, 12, radius * 1.056f * open, false);
    tube(center, center - Y * (radius * .157f * open), radius * 1.056f * open, Boardwalk::spindle, 12,
         radius * .963f * open, false);
    sphere(center, radius * open, glass, 12);
}
// The hanging floor and the sunshade swing together on the through pin.
// Build at full size so the folded canopy and the floor stay concentric.
void wheelCar(P hub, float drop, float sway, Mat paint, Mat navy, Mat chalk) {
    size_t first = vs.size();
    P floor = hub - Z * .78;
    const Mat edge = scale(paint, .58), trim = scale(chalk, .82);
    auto course = [&](float from, float to, float r, float r1, Mat m) {
        tube(floor + Z * from, floor + Z * to, r, m, 8, r1, false);
    };
    // A pressed apron with a turned-under shoe, a rolled top edge and
    // narrow reinforcing beads at the corners of the eight panels.
    tube(floor - Z * .046, floor - Z * .023, .156, edge, 16, .202);
    course(-.023, .006, .201, .279, navy);
    course(.006, .036, .279, .302, edge);
    course(.036, .273, .302, .383, paint);
    course(.273, .292, .383, .397, edge);
    course(.292, .318, .397, .397, milk);
    course(.318, .328, .397, .369, trim);
    tube(floor + Z * .328, floor + Z * .352, .369, navy, 8, .351);
    tube(floor + Z * .669, floor + Z * .687, .403, navy, 8, .427);
    course(.687, .701, .427, .427, trim);
    course(.701, .718, .427, .401, edge);
    course(.718, .766, .401, .152, paint);
    tube(floor + Z * .766, hub, .152, navy, 8, .105);
    for (int j = 0; j < 8; j++) {
        P d = polar(j * PI / 4), f = polar((j + .5f) * PI / 4);
        tube(floor + d * .305 + Z * .038, floor + d * .388 + Z * .281, .009, edge, 6, -1, false);
        tube(floor + d * .399 + Z * .718, floor + d * .148 + Z * .767, .008, edge, 6, -1, false);
        P post = floor + f * .312;
        tube(post + Z * .35, post + Z * .674, .011, navy, 7, -1, false);
        tube(post + Z * .35, post + Z * .386, .019, Boardwalk::spindle, 8, .013);
        P next = floor + polar((j + 1.5f) * PI / 4) * .312;
        tube(post + Z * .439, next + Z * .439, .009, trim, 6, -1, false);
    }
    for (int s : {-1, 1}) {
        P axle = hub + Y * (.261 * s);
        tube(axle - Y * .044, axle + Y * .044, .067, navy, 12);
        tube(axle + Y * (.044 * s), axle + Y * (.065 * s), .065, Boardwalk::spindle, 12, .061);
        for (int side : {-1, 1}) {
            P shoe = floor + Y * (.279 * s) + X * (.113 * side) + Z * .35;
            tube(axle, shoe, .014, navy, 7);
        }
    }
    float width = .044f + .956f * ramp(0, .741, drop);
    float angle = atanf(sway / .78f) * ramp(0, .741, drop);
    auto turn = [&](P p) {
        return P{p.x * cosf(angle) - p.z * sinf(angle), p.y, p.z * cosf(angle) + p.x * sinf(angle)};
    };
    for (size_t j = first; j < vs.size(); j++) {
        auto &v = vs[j];
        v.p = hub + turn((v.p - hub) * P{width, width, drop});
        v.n = unit(turn(v.n * P{drop, drop, width}));
    }
}
void bigwheel(float b) {
    P c = P{-.364f, -2.794f, 0};
    float radius = 3.61;
    // The guide box arrives on the same tide as the shoulder pilings.
    // Keep the heavy crosshead below the hatch until the slider is clear.
    if (b <= 4.64f)
        return;
    float hoist = ramp(4.64, 5.13, b);
    P pit = P{-.11, -2.665, -2.418f - 2.01f * (1 - hoist)};
    box(pit, 2.75, 3.339, .09, dark);
    for (int side : {-1, 1}) {
        P guide = pit + X * side * 1.345;
        box(guide + Z * 1.055, .058, 3.36, 2.11, scale(green, .62));
        P fascia = pit + Y * side * 1.657;
        box(fascia + Z * 1.055, 2.712, .053, 2.11, scale(wood, .34));
        for (int k = -5; k <= 5; k++) {
            P rib = fascia + X * (k * .24f) + Y * side * .037;
            box(rib + Z * 1.056, .047, .046, 2.115, scale(brass, .48));
        }
        for (float height : {.12f, 1.05f, 1.97f})
            box(fascia + Z * height + Y * side * .061, 2.711, .036, .059, green);
        for (int end : {-1, 1}) {
            P post = guide + Y * end * 1.537;
            tube(post, post + Z * 2.119, .051, brass, 8);
        }
    }
    if (b <= 5.45f)
        return;
    float unlock = ramp(5.444, 5.918, b);
    float lift = contact(b - 5.959, 1.124, .031);
    float seat = ramp(5.997, 6.248, b);
    float elevator = ramp(5.779, 6.089, b);
    c.z = lerp1(-1.26f, .44f, elevator) + 4.33f * lift;
    size_t original = vs.size();
    // A travelling crosshead takes the axle from the well. The four side
    // members lock on before the head drops away through the same slot.
    if (b < 6.50f) {
        float retreat = ramp(6.231f, 6.426f, b);
        // Park below the opaque water surface while the hatch is still open.
        P head = {c.x, c.y, lerp1(c.z - .265f, -1.932f, retreat)};
        box(head, 1.894f, .394f, .171f, green);
        box(head - Z * .066f, 1.937f, .407f, .055f, brass);
        for (int sign : {-1, 1}) {
            P shoe = head + X * sign * .793f;
            P foot = {shoe.x, shoe.y, -2.363f};
            float height = shoe.z - foot.z;
            tube(foot - Z * .016f, shoe - Z * .065f, .091f, gold, 16);
            tube(foot, foot + Z * (height * .706f), .134f, green, 16);
            tube(foot + Z * (height * .706f - .063f), foot + Z * (height * .706f), .156f, brass, 16);
            tube(shoe - Z * .176f, shoe - Z * .073f, .152f, brass, 16);
            beam(head + X * sign * .218f, shoe - Z * (height * .38f), .063f, .085f, gold, Y);
            tube(shoe - Y * .18f, shoe - Y * .224f, .071f, gold, 10);
        }
    }
    a.light.x = (1.26 + 2.18 * ramp(9.6, 10.9, b)) * seat;
    // Two opposed pairs of runners stop on either side of the working slot.
    for (int j : {-1, 1})
        for (int side : {-1, 1}) {
            P edge = {c.x + side * 2.133f, c.y + j * 1.11f, .034f};
            box(edge, .864 * unlock, .693 * unlock, .068, scale(dark, 1.31));
            box(edge + Z * .055, .821 * unlock, .587 * unlock, .047, scale(wood, .527));
            box(edge + Y * j * .303 * unlock + Z * .072, .831 * unlock, .041 * unlock, .035, brass);
            for (int end : {-1, 1})
                tube(edge + X * end * .367 * unlock + Z * .073,
                     edge + X * end * .367 * unlock + Z * .097, .037 * unlock, gold, 6);
        }
    Mat chalk = {{.854, .734, .512}, .31, .349}, hibiscus = {{.72, .024, .009}, .34, .243},
        lemon = {{1, .566, .021}, .28, .29}, navy = {{.033, .044, .062}, .24, .32};
    // Finish raising all four bearings before the struts leave the runners.
    float bearing = ramp(5.918f, 5.997f, b);
    if (bearing > .001f)
        for (int s : {-1, 1}) {
            for (int j : {-1, 1}) {
                P b0 = P{c.x + s * 2.13f, c.y + j * 1.14f, .197f}, b1 = c + Y * j * .633f;
                b1 = mixp(b0, b1, seat);
                size_t socket = vs.size();
                box(b0 - Z * .069, .587, .54, .091, dark);
                // Fork cheeks in the runner, with room between for the rising strut.
                for (int side : {-1, 1}) {
                    P root = b0 + Y * (side * .194);
                    box(root - Z * .036, .354, .093, .137, green);
                    tube(root - Y * .047, root + Y * .047, .158, green, 24);
                    Boardwalk::axleEnd(root + Y * (side * .047), Y * side, .129);
                }
                tube(b0 - Y * .203, b0 + Y * .203, .077, Boardwalk::spindle, 16);
                if (bearing < 1.f)
                    for (size_t n = socket; n < vs.size(); n++) {
                        V &v = vs[n];
                        v.p.z = .076f + (v.p.z - .076f) * bearing;
                        v.n = unit(P{v.n.x * bearing, v.n.y * bearing, v.n.z});
                    }
                if (seat <= .001f)
                    continue;
                // Keep the key, guide strips and clamp on the inclination of
                // their own tube. The sliding key follows a slot in the upper member.
                P dir = unit(b1 - b0), across = unit(crossp(dir, Z)), wide = crossp(across, dir);
                P end = mixp(b0, b1, .64);
                beam(b0, b1, .166, .19, chalk);
                beam(b0, end, .194, .213, green);
                float deploy = ramp(0, .32, seat);
                if (deploy > .001) {
                    block(end - dir * (.047 * deploy), dir * (.094 * deploy), across * .239, wide * .251,
                          Boardwalk::oiled);
                    block(end - dir * (.024 * deploy), dir * (.024 * deploy), across * .244, wide * .255,
                          Boardwalk::spindle);
                    float grip = ramp(6.91, 7.151, b);
                    P shoe = end - dir * (.093 * deploy);
                    for (int flank : {-1, 1}) {
                        P side = across * flank;
                        P key = shoe + side * .102;
                        block(key - dir * (.11 * deploy), dir * (.29 * deploy), wide * .092,
                              across * .029, Boardwalk::oiled);
                        tube(key, key + side * (.046 - .022 * grip), .041, Boardwalk::spindle, 12, .037);
                        tube(key + side * (.045 - .022 * grip), key + side * (.061 - .022 * grip), .026,
                             brass, 6);
                        P low = mixp(b0, b1, .076);
                        P high = mixp(b0, b1, .544);
                        for (int lip : {-1, 1}) {
                            P d = side * .096 + wide * (lip * .083);
                            block((low + high) * .5 + d, high - low, across * .026, wide * .022,
                                  scale(green, 1.44));
                        }
                        // Dark rebates expose the polished centre of the sliding member.
                        P base = mixp(b0, b1, .635), top = mixp(b0, b1, .96);
                        block((top + base) * .5 + side * .083, top - base, across * .004, wide * .059,
                              scale(chalk, .389));
                        block((top + base) * .5 + side * .086, top - base, across * .005, wide * .031,
                              Boardwalk::spindle);
                    }
                }
                for (int k = 0; k < 6; k++) {
                    P m = mixp(b0, b1, .098 + k * .087);
                    tube(m - across * .106, m + across * .106, .034, Boardwalk::oiled, 12);
                    tube(m - across * .115, m + across * .115, .023, Boardwalk::spindle, 6);
                }
            }
        }

    tube(c - Y * 1.452f, c + Y * 1.452f, .186, brass, 36);
    for (int s : {-1, 1}) {
        P journal = c + Y * (s * .633f);
        tube(journal - Y * .092, journal + Y * .092, .241, green, 36);
        for (int j : {-1, 1}) {
            P edge = journal + Y * (j * .092);
            tube(edge, edge + Y * (j * .021), .243, Boardwalk::spindle, 36, .219);
        }
    }
    float release = max(b - firstTurn, 0.f),
          ang = (release - .205f * (1 - exp(-release / .205f))) * (pierBeat / 1.25) * tau / 24;
    // Two flanged hubs with sockets for the ten opposing pairs of spokes.
    for (int s : {-1, 1}) {
        P p = c + Y * s * 1.082f;
        tube(p - Y * s * .353, p, .317, scale(chalk, .84), 40, .381);
        tube(p - Y * s * .128, p + Y * s * .054, .511, hibiscus, 48);
        tube(p + Y * s * .054, p + Y * s * .071, .512, scale(chalk, .94), 48, .489);
        for (int k = 0; k < 20; k++) {
            float v = ang + tau * k / 20;
            P n = X * cosf(v) + Z * sinf(v);
            P tie = p + n * .483;
            P root = c + Y * s * .464 + n * .275;
            tube(root, tie, .036, chalk, 10, .051);
            tube(tie + Y * s * .072, tie + Y * s * .081, .019, Boardwalk::oiled, 8);
        }
        tube(p, p + Y * s * .246, .441, hibiscus, 48, .393);
        tube(p + Y * s * .102, p + Y * s * .124, .432, scale(hibiscus, .453), 48, .428);
        tube(p + Y * s * .238, p + Y * s * .252, .403, scale(brass, .776), 48, .396);
        tube(p + Y * s * .252, p + Y * s * .266, .38, Boardwalk::oiled, 48, .375);
        float catchLight = ramp(9.84, 10.13, b) * (1 - ramp(10.25, 11., b));
        tube(p + Y * s * .246, p + Y * s * .28, .361,
             lit(.23 + 1.89 * catchLight + ramp(10.72, 11., b) * 1.25), 48);
        ring(p + Y * s * .28, .291, .023, .036, gold, 45, X, Z);
        P h = p + Y * s * .31;
        for (int j = 0; j < 32; j++) {
            float z = ang + j * PI / 16;
            P n = X * cosf(z) + Z * sinf(z);
            block(h + n * .217, n * (j % 4 ? .088 : .138), crossp(Y, n) * .017, Y * .015, brass);
        }
        tube(h, h + Y * s * .025, .145, green, 36, .14);
        tube(h + Y * s * .025, h + Y * s * .031, .134, Boardwalk::recess, 36);
        tube(h + Y * s * .031, h + Y * s * .043, .118, Boardwalk::spindle, 36, .111);
        tube(h + Y * s * .043, h + Y * s * .068, .087, brass, 8, .078);
        tube(h + Y * s * .068, h + Y * s * .071, .052, Boardwalk::spindle, 20, .044);
        tube(h + Y * s * .071, h + Y * s * .074, .033, dark, 8);
        for (int j = 0; j < 24; j++) {
            P d = X * cosf(j * PI / 12) + Z * sinf(j * PI / 12);
            float arrival = 9.674f + .153f * (1.f - d.z);
            sphere(h + d * .316, .028, lit(.35 + 2.7 * ramp(arrival, arrival + .064, b)), 8);
        }

        for (int j = 0; j < 8; j++) {
            P v = X * cosf(j * PI / 4 + ang) + Z * sinf(j * PI / 4 + ang);
            tube(p + v * .386, p + v * .386 + Y * s * .237, .037, brass, 6);
        }
    }

    for (int i = 0; i < 20; i++) {
        float phase = i % 2 ? -(i + 1) * .5f : i * .5f;
        float mark = 6.971f + .081f * i;
        float f = contact(b - mark, .626, .129);
        if (f < .001)
            continue;
        float z = tau * phase / 20 + PI * .5 + ang;
        P u = X * cosf(z) + Z * sinf(z), v = Z * cosf(z) - X * sinf(z);
        P hub = c + u * (.45 + (radius - .45) * f);
        float radiusNow = simd_length(hub - c);
        float rim = contact(b - mark - .52, .41, .037);
        // Lamps repeat the two-handed opening of the fan. The outer string
        // only receives power when the tip of its spoke has lit.
        float live = 10.157f + .024f * abs(phase);
        float glow = ramp(live + .478f, live + .645f, b);
        for (int s : {-1, 1}) {
            P p = c + Y * s * .464;
            tube(p + u * .19, p + u * radiusNow, .033, chalk, 7);
            tube(p + u * .21, p + u * (.26 + .32 * f), .068, brass, 8);
            for (int k : {-1, 1}) {
                tube(p + v * (.255 * k), p + u * radiusNow, .016, chalk, 6);
                if (rim > .01) {
                    for (float r : {.49f, .802f, .956f, 1.f}) {
                        P a0 = p + u * r * radiusNow;
                        P a1 = p + (u * cosf(.15708 * rim) + v * k * sinf(.15708 * rim)) * r * radiusNow;
                        tube(a0, a1, r > .9 ? .037 : .024, chalk, 7);
                        if (r == 1)
                            tube(p + u * radiusNow * .791, a1, .021, chalk, 6);
                    }
                }
            }
            if (s == -1) {
                for (int k = 0; k < 21; k++) {
                    float dist = .61f + .14f * k;
                    float open = ramp(dist, dist + .106f, radiusNow);
                    if (open < .01f)
                        break;
                    float power = ramp(live + .022f * k, live + .155f + .022f * k, b);
                    float chase = .5 + .5 * cosf(phase * 1.885 + k * .392 - 6.6 * b);
                    Mat l =
                        k % 6 == 0
                            ? lit(power * 4.68)
                            : Mat{mixp(P{1.05, .016, .044}, P{.047, .27, 1.22}, ramp(.31, .74, chase)),
                                  .17, .14, power * (4.17f + chase * 6.56f)};
                    // Program the lamps against the horizon as individual spokes turn.
                    float horizon = ramp(10.58f, 10.93f, b);
                    float wave = u.z * dist + .106f * sinf(2.33f * u.x * dist - 2.77f * b);
                    P dusk = mixp(P{.035, .239, .954}, P{1., .156, .044}, ramp(-.36, .34, wave));
                    float sun = expf(-abs(wave) * 3.41f);
                    l.c = mixp(l.c, mixp(dusk, P{1, .727, .354}, sun), horizon);
                    l.glow = lerp1(l.glow, power * (4.84 + sun * 8.38), horizon);
                    wheelLens(p + u * dist, .048, .061, open, l);
                }
                for (int h = -5; h <= 5; h++) {
                    float offset = .02856f * h;
                    float open = ramp(abs(offset), abs(offset) + .013f, .15708f * rim) *
                                 ramp(3.514f, 3.6f, radiusNow);
                    if (open < .01f)
                        continue;
                    P w = u * cosf(offset) + v * sinf(offset);
                    Mat bulb = {{.99, .339, .063},
                                .11,
                                .254,
                                glow * (3.32f + 1.507f * sinf(2.f * phase + offset * 5.f - 5.21f * b))};
                    wheelLens(p + w * radiusNow, .062, .0475, open, bulb);
                    if (h && h % 2 == 0)
                        wheelLens(p + w * radiusNow * .804, .055, .045, open, lit(2.5 * glow));
                }
            }
        }
        tube(hub - Y * .512, hub + Y * .512, .052, brass, 8);
        float drop = contact(b - mark - .741, .293, .09);
        if (drop < .001)
            continue;
        float swing = .14 * sinf((b - mark) * 8.7) * expf(-max(0.f, b - mark - 1.18f) * 2.3f) +
                      .021 * sinf(z * 3 + b);
        Mat paint = int(abs(phase)) % 2 ? hibiscus : lemon;
        wheelCar(hub, drop, swing, paint, navy, chalk);
    }
    for (size_t j = original; j < vs.size(); j++) {
        V &v = vs[j];
        v.p = c + rimVector(v.p - c);
        v.n = rimVector(v.n);
    }
    a.lamp = c + rimVector(-Y * 1.58 + X * .73);
}
float pierClock(float day) {
    return 4.f + (day - 71.5f) * .88f;
}
View pierLens(float day) {
    float b = pierClock(day);
    // The camera keeps pace with the leading planks, then the wheel
    // lifts into the same patch of sky. Preserve a single side of the pier.
    float run = ramp(3.386, 7.057, b);
    P c = {-.364f, -2.794f, 4.77f};
    View deck{P{14.71f - 16.033f * run, .137f + .842f * run, -.106f + 1.138f * run},
              P{-6.673f + 5.271f * run, -21.44f - 4.77f * run, 6.072f + 5.832f * run}, 1.392, .011,
              -.021f + .032f * run};
    float toWheel = ramp(5.631, 8.664, b), slide = ramp(6.391, 9.236, b);
    View grow{c + rimVector(P{-.171f, -.282f, .489f - .31f * slide}),
              rimVector(P{-2.87f + 3.641f * slide, -10.38f - .95f * slide, 2.918f - 4.106f * slide}),
              1.471, .015, .014f - .037f * slide};
    View v = swing(deck, grow, toWheel);
    float wide = ramp(8.749, 11.391, b), coast = ramp(10.76, 14.19, b);
    View lights{
        P{.53f + 1.678f * coast, -1.871f + .882f * coast, 3.94f - 1.53f * coast},
        rimVector(P{-1.516f - 7.824f * coast, -14.414f - 7.132f * coast, -1.319f + 3.053f * coast}),
        1.366f - .177f * coast, .014f, -.013f + .031f * coast};
    v = swing(v, lights, wide);
    float ascent = ramp(12.233, 15.069, b);
    View leave{P{.46, 1.017, 1.214}, P{1.663, -24.5, 9.221}, 1.249, .012, -.036};
    return swing(v, leave, ascent);
}
void boardwalk(float day) {
    float b = pierClock(day);
    pierSky(b);
    pierDeck(b - 4);
    midway(b - 4);
    bigwheel(b);
    View v = pierLens(day);
    float k = ramp(6.29, 7.68, b), night = ramp(9.4, 11.849, b);
    a.lamp = mixp(v.p + P{1.62, -4.97, 6.33}, a.lamp, k);
    a.light.x = lerp1(36.1, a.light.x, k);
    a.atmo.y += .144 * (1 - k);
    a.atmo.x *= 1 - .438f * night;
    a.atmo.w += 6.5f * (1 - k);
    v.expose();
}
