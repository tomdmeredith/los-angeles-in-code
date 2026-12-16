// West Basin looking across toward San Pedro. The container quay follows
// the bank northwest. Its axis differs from the bridge by 118 degrees.
constexpr float kh = .058f;
const P wharf = {11.54, -38.49, 0}, portDatum = wharf + Z * .011f;
const P dockX = polar(.325f), dockY = crossp(Z, dockX);
P intoPort(P p) {
    return dockX * p.x + dockY * p.y + Z * p.z;
}
void berth(size_t begin) {
    for (size_t j = begin; j < vs.size(); j++) {
        V &v = vs[j];
        v.p = intoPort(v.p);
        v.n = intoPort(v.n);
    }
}
// A lower patch of the same terrain mesh as the relief shot. Carry the
// world coordinates in the color slot for the actual harbor water mask.
void peninsula() {
    const int side = 153;
    for (int j = -76; j <= 76; j++)
        for (int i = -76; i <= 76; i++) {
            float x = 11.54f + i * .12288f, y = -38.49f + j * .12288f;
            float dh = .12288f;
            float h = elev(x, y);
            P p = {x, y, .016f + h * .394f};
            P n = unit(
                P{elev(x - dh, y) - elev(x + dh, y), elev(x, y - dh) - elev(x, y + dh), 5.08f * dh});
            uint32_t k = vs.size();
            vertex((p - portDatum) / kh, n, {p, .11, .68, 0, 13});
            if (i > -76 && j > -76)
                ids.insert(ids.end(), {k, k - 1, k - side, k - 1, k - side - 1, k - side});
        }
}

namespace Breakwater {
Mat steel = {{.372, .453, .417}, .77, .296}, orange = {{1, .193, .029}, .38, .253, .144},
    scarlet = {{.553, .035, .013}, .37, .301}, chrome = {{.862, .727, .461}, .79, .197},
    kelp = {{.031, .334, .224}, .36, .28, .108}, hull = {{.013, .044, .073}, .38, .37},
    blue = {{.021, .134, .27}, .44, .325}, foam = {{.707, .817, .725}, .13, .36},
    yellow = {{1, .444, .015}, .275, .335}, salt = {{.56, .55, .431}, .16, .476},
    wick = {{1, .019, .004}, .14, .22, 4.8}, electric = {{.132, .683, .907}, .23, .213, 2.7};
Mat freight[] = {scarlet, kelp, salt, blue, orange, blue, DTLA::jade, DTLA::copper, yellow, foam, teal};
constexpr float bay = 1.006f, spacing = .407f, y0 = -1.157f, cx = .807f;
P stow(int row, int col, int level) {
    return P{cx + spacing * col, y0 + bay * row, .846f + level * .329f};
}
// The shoulders of stacked containers take the load at four castings.
// A darker contact line separates the pressed sides, even on the back row.
void castings(P center, float gap) {
    for (int i : {-1, 1})
        for (int j : {-1, 1}) {
            P corner = center + X * (i * .172f) + Y * (j * .446f) - Z * (.156f + .5f * gap);
            box(corner, .035, .067, gap + .001f, steel);
        }
}
#include "shipwright.h"
void crate(P p, Mat m, int detail) {
    // The hero box keeps its oiled veneer, the yard has rolled enamel.
    if (detail == 1)
        m = finish(m, 205);
    if (detail > 1) {
        // Preserve the contact plane at -.156. Recess the floor between
        // the side rails so its bearers catch the light on the descent.
        box(p + Z * .009, .383, .983, .294, m);
        for (int sign : {-1, 1}) {
            box(p + X * sign * .18 - Z * .147, .023, .982, .018, finish(steel, 212));
            box(p + Y * sign * .482 - Z * .147, .337, .019, .018, finish(hull, 212));
        }
        for (int k = -6; k <= 6; k++) {
            P q = p + Y * k * .0725 - Z * .146;
            box(q, .337, .015, .016, finish(steel, 211));
            box(q - Z * .008, .319, .023, .003, finish(scale(hull, 1.41), 212));
        }
    } else
        box(p, .383, .983, .312, m);
    if (!detail)
        return;
    for (int i : {-1, 1}) {
        P side = p + X * (i * .193);
        for (int k = 0; k < 12; k++)
            box(side + Y * ((k - 5.5f) * .079f), .016, .039, .266,
                scale(m, .694 + .177 * randf(k + 711 * i)));
        for (int s : {-1, 1}) {
            box(side + Z * (s * .147), .021, .991, .019, scale(m, 1.21));
            box(side + Y * (s * .482), .02, .018, .311, scale(m, .68));
        }
        P back = p + Y * (i * .493);
        for (int k : {-1, 1}) {
            box(back + X * (k * .093), .172, .011, .263, scale(m, .76));
            if (detail > 1) {
                for (int z : {-1, 1})
                    tube(back + X * (k * .093 + z * .044) + Y * i * .007 - Z * .142,
                         back + X * (k * .093 + z * .044) + Y * i * .007 + Z * .142, .005, chrome, 6);
                P panel = back + X * k * .093;
                for (int hand : {-1, 1}) {
                    P pivot = panel + X * (hand * .044f) + Y * i * .007;
                    for (float level : {-.131f, -.062f, .05f, .13f}) {
                        P cleat = pivot + Z * level;
                        box(cleat, .022, .005, .014, scale(hull, .49));
                        tube(cleat - Z * .006, cleat + Z * .006, .007, chrome, 10);
                    }
                    P crank = pivot - Z * (.029f + (hand > 0 ? .016f : 0.f)) + Y * i * .003;
                    box(crank - X * hand * .016, .044, .004, .007, steel);
                    tube(crank, crank + Y * i * .0025, .005, brass, 8);
                }
                // Keep a well behind the latch and a rolled gasket around the door.
                for (int edge : {-1, 1}) {
                    box(panel + X * edge * .084 + Y * i * .006, .005, .003, .255, gasket);
                    box(panel + Z * edge * .128 + Y * i * .006, .166, .003, .005, scale(m, .5));
                }
                box(side + Y * k * .371 + Z * .069, .022, .096, .058, milk);
                box(side + Y * k * .361 + Z * .085, .024, .062, .011, hull);
            }
        }
    }
    if (detail == 1) {
        // Pressed roof folds sit below the corner castings.
        int key = int(391 * p.x + 231 * p.y + 63 * p.z);
        for (float side : {-1.f, 1.f}) {
            box(p + X * (.176f * side) + Z * .158, .021, .968, .007, scale(m, 1.32));
            P tag = p + X * (side * .202f) + Y * (.327f * (randf(key) < .48f ? -1.f : 1.f)) + Z * .058;
            if (randf(key + 5) < .66) {
                stamp(tag, Y, Z, .144, .071, scale(plimsoll, .64f));
                stamp(tag + X * side * .0007f, Y, Z, .093, .018, hull);
            } else {
                for (int i = 0; i < 3; i++)
                    stamp(tag - Z * (i * .022), Y, Z, .086f - i * .018f, .011, plimsoll);
            }
        }
    }
    if (detail > 1) {
        for (int k = -5; k <= 5; k++)
            box(p + Z * .158 + Y * (k * .081), .341, .024, .008, scale(m, .83));
        // A return flange and recessed corner apertures, no graphic on the box.
        for (float i : {-1.f, 1.f}) {
            P side = p + X * (i * .202f);
            for (float j : {-1.f, 1.f}) {
                P edge = side + Z * (j * .144f);
                box(edge, .004, .911, .009, scale(m, 1.19));
                // Narrow brass shoe rail. The veneer terminates at a stopped
                // shoulder and a line of darker pins above the bottom sill.
                P fillet = edge - Z * j * .008;
                box(fillet, .003, .89, .0042, finish(scale(steel, .74), 212));
                for (int n = -5; n < 6; n++) {
                    P nail = fillet + Y * (n * .079f);
                    tube(nail + X * i * .001, nail + X * i * .0026, .0023, chrome, 8);
                }
                for (float k : {-1.f, 1.f}) {
                    P end = edge + Y * (k * .468f) - Z * (j * .003f);
                    box(end, .007, .054, .031, scale(chrome, .76));
                    box(end + X * i * .004, .002, .029, .012, hull);
                }
                for (int k = -4; k <= 4; k++) {
                    P rivet = edge + Y * (k * .097f);
                    tube(rivet, rivet + X * i * .004, .0036f, steel, 6);
                }
            }
        }
    }
}
void vessel(float t) {
    // A plated hull, flared stem and stepped deckhouse. A low red boot stripe reads from the sea.
    P p = P{cx, y0, 0};
    struct S {
        float y, w, z;
    };
    S hullLines[] = {{-5.25, .017, .954},  {-5.086, .304, .918}, {-4.75, .633, .86}, {-4.33, .935, .787},
                     {-3.66, 1.105, .661}, {-2.09, 1.127, .661}, {2, 1.127, .661},   {3.53, 1.104, .661},
                     {4.21, 1.023, .665},  {4.57, .87, .682},    {4.62, .02, .682}};
    auto point = [&](S s, float f, float side) {
        return p + P{s.w * side * (.805f + .195f * f), s.y * (.946f + .054f * f), s.z * f};
    };
    for (int i = 0; i < 10; i++) {
        S a = hullLines[i], b = hullLines[i + 1];
        for (float side : {-1.f, 1.f}) {
            auto shell = [&](float u, float v) { return mixp(point(a, v, side), point(b, v, side), u); };
            P q = shell(0, 1), r = shell(1, 1);
            int count = max(1, int(ceilf(simd_length(r - q) / .665f)));
            // Alternating rolled plates, copper sheer strake and oxide-red boot.
            float low = -.216;
            for (float z : {.196f, .234f, .573f, .897f, .948f, 1.f}) {
                Mat m = z < .2f ? bottom : z < .25f ? redLead : z > .90f && z < .96f ? plimsoll : enamel;
                for (int j = 0; j < count; j++) {
                    float l = float(j) / count, h = float(j + 1) / count;
                    float tone = .803f + .313f * randf(i * 547 + j * 31 + int(z * 27));
                    quad(shell(l, low), shell(l, z), shell(h, z), shell(h, low), scale(m, tone));
                }
                low = z;
            }
            tube(q, r, .022, brass, 8);
            tube(shell(0, .569f), shell(1, .569f), .011, scale(enamel, .64), 6);
            for (int j = 0; j < count; j++) {
                float u = (j + .5f) / count;
                P t = mixp(q, r, u), f = unit(r - q);
                P normal = unit(crossp(f, shell(u, 1) - shell(u, .5))) * side;
                P vertical = unit(crossp(normal, f)) * side;
                P scupper = shell(u, .793f) + normal * .004;
                if (i > 1 && i < 9 && i != 2 && i != 8) {
                    stamp(scupper, f, vertical, .152, .047, gasket);
                    stamp(scupper + vertical * .029, f, vertical, .184, .009, plimsoll);
                }
                if (i == 2 || i == 8) {
                    P hawse = shell(u, .66f);
                    tube(hawse - normal * .009, hawse + normal * .017, .083, brass, 12);
                    tube(hawse + normal * .017, hawse + normal * .021, .059, black, 12);
                }
                if ((i == 3 && j == 0) || (i == 7 && j == count - 1)) {
                    for (int k = 0; k < 6; k++) {
                        P tick = shell(u, .143f + .068f * k) + normal * .011;
                        stamp(tick, f, vertical, k % 2 ? .049 : .087, .014, plimsoll);
                    }
                }
                if (i == 5 && j == count / 2) {
                    P line = shell(u, .383) + normal * .007;
                    ring(line, .058, .012, .006, plimsoll, 22, f, vertical);
                    stamp(line, f, vertical, .241, .012, plimsoll);
                    for (int k = -1; k <= 1; k++)
                        stamp(line + f * .144 + vertical * (k * .035), f, vertical, .061, .012,
                              plimsoll);
                }
                if (i == 9)
                    continue;
                float height = i < 4 || i > 6 ? .118 : .079;
                P start = mixp(q, r, float(j) / count), end = mixp(q, r, float(j + 1) / count);
                tube(start, start + Z * ((i == 4 && j == 0) ? .118 : height), .008, steel, 6);
                if (i == 8 && j == count - 1)
                    tube(end, end + Z * height, .008, steel, 6);
                for (float z : {.54f, 1.f})
                    tube(start + Z * (height * z), end + Z * (height * z), .0068, foam, 6);
                if ((j + 2 * i) % 3 == 0) {
                    P base = t + Z * .026;
                    box(base, .053, .047, .058, steel);
                    sphere(base + Z * .047, .022, running, 8);
                }
            }
        }
        quad(point(a, 1, -1), point(a, 1, 1), point(b, 1, 1), point(b, 1, -1), scale(dark, 1.4));
    }
    for (int row = -3; row <= 2; row++)
        for (int col = -2; col <= 2; col++) {
            int seed = 452 + row * 7 + col;
            int tiers = row < 0 && abs(col) < 2 ? 2 : 2 + int(randf(seed) * 3);
            if (row == 0 && col < 0)
                tiers = 2;
            if (row == 0 && col == 0)
                tiers = 3;
            for (int i = 0; i < tiers; i++) {
                P boxCenter = stow(row, col, i);
                castings(boxCenter, i ? .017f : .029f);
                crate(boxCenter, row == 0 && col == 0 ? blue : freight[int(randf(seed * 87 + i) * 11)],
                      (abs(col) == 2 || row == -3 || i == tiers - 1) ? 1 : 0);
            }
        }
    // Four short bearing pads support the top box before pickup.
    for (float s : {-1.f, 1.f})
        for (float d : {-1.f, 1.f})
            box(stow(0, 0, 2) + X * (s * .177) + Y * (d * .447) + Z * .1645, .036, .058, .017, steel);
    P aft = p + Y * 3.215;
    for (int j = 0; j < 4; j++) {
        float z = .746 + .186 * j;
        box(aft + Z * z, 1.127, .742, .185, finish(foam, 206));
        for (float s : {-1.f, 1.f}) {
            for (int k = -2; k <= 2; k++) {
                P win = aft + P{.567f * s, .119f * k, z + .003f};
                box(win, .012, .084, .074, black);
                box(win + X * (s * .007), .006, .067, .048, (k + j) % 4 == 0 ? running : glass);
            }
            for (int k : {-1, 1}) {
                P st = aft + P{s * .578f, k * .374f, z};
                tube(st - Z * .084, st + Z * .089, .01, chrome, 6);
            }
        }
        box(aft + Z * (z + .093), 1.185, .782, .034, chrome);
        for (int k = -3; k <= 3; k++)
            box(aft + P{k * .143f, -.372f, z}, .073, .022, .063, glass);
    }
    box(aft + Z * 1.46, 1.986, .676, .142, foam);
    box(aft + Z * 1.579, 1.502, .57, .118, hull);
    for (int k = -6; k <= 6; k++)
        box(aft + P{k * .113f, -.289f, 1.581f}, .087, .016, .086, k % 5 ? glass : bulb);
    box(aft + Z * 1.662, 1.683, .649, .062, finish(foam, 206));
    for (float s : {-1.f, 1.f})
        for (int j = -2; j <= 2; j++) {
            P pane = aft + P{.754f * s, .103f * j, 1.579};
            box(pane, .011, .077, .074, j == 0 ? running : glass);
        }
    tube(aft + Z * 1.685, aft + Z * 2.305, .035, DTLA::nickel, 8, .019);
    sphere(aft + Z * 2.318, .039, wick, 8);
    P mast = aft + Z * 2.04;
    box(mast, .486, .043, .028, milk);
    P antenna = polar(t * 2.3);
    block(mast + Z * .107, antenna * .327, crossp(Z, antenna) * .055, Z * .053, foam);
    for (int i : {-1, 1}) {
        P funnel = aft + Y * .577 + X * (i * .314);
        tube(funnel + Z * .672, funnel + Z * 1.547, .137, scarlet, 12);
        tube(funnel + Z * 1.547, funnel + Z * 1.641, .144, black, 12);
        tube(funnel + Z * 1.392, funnel + Z * 1.467, .139, orange, 12);
        // Outer bridge wings have a return leg under the catwalk and
        // railings carried down to a pair of solid deck stanchions.
        P wing = aft + X * i * .922 + Z * 1.534;
        beam(wing - Z * .136, wing - X * i * .367 - Z * .383, .034, .035, foam, Y);
        for (int h = -1; h <= 1; h++) {
            P post = wing + Y * (h * .272);
            tube(post, post + Z * .106, .008, plimsoll, 8);
            if (h < 1)
                for (float dz : {.055f, .106f})
                    tube(post + Z * dz, post + Z * dz + Y * .272, .006, foam, 7);
        }
        tube(wing, wing + Z * .124, .013, brass, 12);
        sphere(wing + Z * .133, .026, i > 0 ? electric : wick, 10);
        tube(funnel + Z * 1.64, funnel + Z * 1.651, .114, gasket, 28);
        for (int v = 0; v < 4; v++) {
            P strip = funnel + Z * 1.652 + Y * ((v - 1.5f) * .038f);
            tube(strip - X * .091, strip + X * .091, .006, steel, 7);
        }
        for (int k = 0; k < 5; k++) {
            P q = p + P{.358f * i, -4.344f + .12f * k, .787f};
            tube(q, q + Z * .096, .045, gold, 8);
        }
    }
    tube(p - Y * 4.736 + Z * .853, p - Y * 4.736 + Z * 1.557, .029, foam, 8, .011);
    sphere(p - Y * 4.736 + Z * 1.57, .026, white, 8);
}
#include "approaches.h"
// The saddle band has upper and lower halves. Both rows of fasteners
// pass through the projecting flanges, clear of the main cable.
void cableBand(P b, P axis, float band, float w, Mat web, Mat edge) {
    if (band < .001f)
        return;
    P normal = unit(crossp(axis, Y));
    tube(b - axis * w, b + axis * w, .051 * band, web, 32, -1, false);
    for (float side : {-1.f, 1.f}) {
        P dir = axis * side, lip = b + dir * w;
        tube(lip - dir * (.005 * band), lip, .053 * band, edge, 32);
        tube(lip, lip + dir * (.004 * band), .053 * band, edge, 32, .049 * band);
    }
    if (band < .01f)
        return;
    P a = axis * w, u = Y * band, n = normal * band;
    for (float side : {-1.f, 1.f}) {
        P lug = b + u * (side * .049f);
        block(lug, a * 1.9, u * .031, n * .005, web);
        for (float h : {-1.f, 1.f}) {
            P face = lug + n * (h * .010f);
            block(face, a * 1.96, u * .035, n * .016, kelp);
        }
        for (float d : {-1.f, 1.f}) {
            P stud = lug + a * (d * .52f) + u * (side * .005f);
            for (float h : {-1.f, 1.f})
                tube(stud + n * (h * .017f), stud + n * (h * .021f), .012 * band, steel, 16);
            // Forged head below, flat-sided nut and a short exposed stud above.
            tube(stud - n * .021, stud - n * .028, .010 * band, steel, 6, .009 * band);
            P heel = stud + n * .021;
            for (int k = 0; k < 6; k++) {
                auto corner = [&](int i) {
                    float t = PI * i / 3;
                    return axis * (band * cosf(t)) + u * sinf(t);
                };
                P r = corner(k), s = corner(k + 1), p = heel + r * .010, q = heel + s * .010;
                P x = heel + n * .010 + r * .008, y = heel + n * .010 + s * .008;
                quad(p, q, q + n * .008, p + n * .008, chrome);
                quad(p + n * .008, q + n * .008, y, x, chrome);
                quad(x, y, heel + n * .010 + s * .004, heel + n * .010 + r * .004, steel);
            }
            tube(heel + n * .009, heel + n * .013, .005 * band, steel, 12, .0044 * band);
        }
    }
}
// The survey and the close model share one transport for the entire lift.
float weave(float g) {
    return .665f + (g - 1209.f) * (3.125f / 81.f);
}
void span(float t) {
    // Raise the saddle first, then take up the weight of the floor system.
    // A common pitch puts the cable seats, pins, truss nodes and leaves on
    // the same stations. Station 40 is the exact end of each approach.
    constexpr float pitch = channel::seam / 40, span = 19 * pitch;
    float rise = contact(t + .183, 1.99, .010);
    float deck = channel::carrier(t), peak = deck + .466 + rise * 2.449;
    Mat edge = scale(kelp, 1.34), web = scale(kelp, .64);
    for (float s : {-1.f, 1.f}) {
        P foot = X * s * span;
        channel::caisson(foot);
        // The crosshead slides between the legs. Its end shoes land under
        // both lower chords even while the floor is being seated.
        box(foot + Z * (deck - .163), .241, 1.261, .084, web);
        box(foot + Z * (deck - .201), .266, 1.294, .028, edge);
        for (float k : {-1.f, 1.f}) {
            P p = foot + Y * k * .618;
            block(p + Z * peak * .5, X * .199, Y * .182, Z * peak, web);
            for (float side : {-1.f, 1.f}) {
                box(p + Z * peak * .5 + X * side * .091, .037, .216, peak, edge);
                box(p + Z * peak * .5 + X * side * .111, .013, .149, peak, kelp);
            }
            // Fixed sockets, telescoping flanges and the collars that carry
            // the floor beams. Exposed steel slides up out of the cast shoes.
            box(p + Z * .406, .326, .318, .104, hull);
            box(p + Z * .461, .296, .281, .041, steel);
            float collar = .482f + .501f * (deck - .49f);
            box(p + Z * (.227 + collar * .5), .246, .246, collar - .453, web);
            box(p + Z * collar, .274, .264, .057, edge);
            box(p + Z * (collar + .031), .251, .252, .022, brass);
            box(p + Z * (deck - .057), .264, .246, .223, kelp);
            for (float z : {-.153f, .037f})
                box(p + Z * (deck + z), .284, .256, .029, edge);
            for (int j = 0; j < 4; j++) {
                P toe = p + X * ((j & 1) ? .128 : -.128) + Y * ((j & 2) ? .122 : -.122);
                tube(toe + Z * .477, toe + Z * .501, .02, brass, 6);
            }
            for (int i = 1; i <= 6; i++) {
                P splice = p + Z * (.454f + (peak - .454f) * i / 7);
                box(splice, .23, .221, .071, kelp);
                for (float side : {-1.f, 1.f}) {
                    P seam = splice + X * side * .119;
                    box(seam, .016, .22, .085, edge);
                    // A welded splice across the tower face. The two fillets run
                    // back to the flange tips and stop at the corners.
                    for (float z : {-.0425f, .0425f}) {
                        P toe = seam + Z * z - X * side * .002;
                        tube(toe - Y * .108, toe + Y * .108, .004, kelp, 12);
                    }
                }
            }
            // Closed saddle enclosure at each leg. The red beacon is central
            // on the crossbeam. Blue fixtures follow the suspender line.
            P seat = p + Z * peak;
            box(seat, .272, .287, .128, web);
            box(seat + Z * .066, .258, .256, .024, edge);
            box(seat + Z * .089, .213, .216, .03, kelp);
            for (float r : {-.094f, .094f}) {
                P u = seat + X * r + Y * k * .102;
                box(u - Z * .483 * rise, .019, .021, .951 * max(.002f, rise), edge);
                box(seat + X * r + Z * .105, .011, .206, .009, steel);
            }
        }
        // Three separate lattice bands. Keep the lower band under the
        // roadway and the centre band clear of four lanes.
        for (int j = 0; j < 3; j++) {
            float rail = j == 0 ? deck * .568f
                                : deck + (j == 1 ? .264f + .35f * rise * 2.449f : (peak - deck) * .921f);
            float thick = j == 0 ? min(.391f, deck * .237f) : min(.388f, (peak - deck) * .133f);
            P p = foot + Z * rail;
            for (int sign : {-1, 1}) {
                P cap = p + Z * (.5 * sign * thick);
                box(cap, .181, 1.237, .058, kelp);
                box(cap + Z * sign * .029, .204, 1.25, .018, edge);
            }
            for (int k = -1; k < 2; k++)
                for (int sign : {-1, 1}) {
                    P q = p + Y * k * .37;
                    P d = Y * .185 + Z * (.5 * thick * sign);
                    beam(q - d, q + d, .043, .045, edge, X);
                    if (sign > 0)
                        box(q, .053, .088, .078, kelp);
                }
        }
        for (int i : {-1, 1})
            for (int j = 2; j < 16; j++) {
                P p = foot + Y * i * .711 + Z * (peak * j / 16);
                tube(p - Y * i * .009, p + Y * i * .019, .022, web, 8);
                sphere(p + Y * i * .021, .015,
                       Mat{{.019, .166, 1.}, .34, .32, .08f + 3.16f * ramp(2.801f, 3.212f, t)}, 8);
            }
        box(foot + Z * (peak - .044), .116, 1.19, .053, kelp);
        for (float z : {peak, deck + .264f + .35f * rise * 2.449f + .195f * rise}) {
            P beacon = foot + Z * z;
            tube(beacon - Z * .031, beacon + Z * .041, .052, web, 16, .04);
            tube(beacon + Z * .041, beacon + Z * .102, .034, wick, 16, .031);
            for (float h : {.043f, .074f, .104f})
                tube(beacon + Z * h, beacon + Z * (h + .006), .036, steel, 18);
        }
    }
    // Slabs seat on the transverse steel floor beams as the two lines of
    // suspenders take the load. Two lanes and a shoulder on each side.
    float u = sat((t - .665f) / 2.432f);
    float reach = 19 * (.681f * u + .319f * ease(u));
    auto lead = [&](float n) {
        return abs(n) <= 19 ? reach - abs(n) : reach - (40 - abs(n)) * 19.f / 21.f;
    };
    for (int i = -40; i < 40; i++) {
        float x = (i + .5f) * pitch;
        P root = X * (x - .5f * pitch) + Z * deck;
        box(root - Z * .054, .038, 1.013, .137, web);
        box(root + Z * .016, .061, 1.011, .019, edge);
        float seat = ramp(-1.37f, .43f, lead(i + .5f));
        P panel = X * x + Z * (deck + .071f - .037f * (1 - seat));
        float h = .008f + .074f * seat;
        // Each integral road panel rises from its bay, clear of the edge truss.
        box(panel, pitch * .993, .866, h,
            Mat{mixp(P{.024, .036, .041}, P{.159, .173, .154}, seat), .086, .62});
        float top = panel.z + h * .5f;
        box(X * x + Z * (top + .018f), pitch, .029, .036, channel::granite);
        for (float j : {-1.f, 1.f}) {
            P line = X * x + Z * (top + .0015f);
            box(line + Y * (.4f * j), pitch, .012, .002, foam);
            box(line + Y * (.21f * j), pitch * .621, .009, .002, salt);
        }
    }
    for (float side : {-1.f, 1.f}) {
        P start = Y * side * .478 + Z * deck;
        box(start - Z * .103, 2 * channel::seam, .079, .05, web);
        box(start - Z * .13, 2 * channel::seam, .092, .018, edge);
        box(start + Z * .071, 2 * channel::seam, .086, .077, kelp);
        box(start + Z * .115, 2 * channel::seam, .092, .021, edge);
        box(start + Z * .192, 2 * channel::seam, .024, .023, steel);
        auto cord = [&](int i) {
            float f = abs(i) / 19.f;
            float h = f < 1 ? .166f + .834f * f * f : powf((40 - abs(i)) / 21.f, 1.486f);
            return start + X * (i * pitch) + Y * side * .033 + Z * (.214f + (peak - deck - .214f) * h);
        };
        // A fine pilot line traces the main cable. Illustrated build order:
        // from midspan and the anchorages toward the tower saddles.
        for (int i = -40; i <= 40; i++) {
            P q = start + X * (i * pitch), b = cord(i);
            if (i < 40) {
                P d = cord(i + 1);
                float l = lead(i), r = lead(i + 1);
                P root = l > r ? b : d, end = l > r ? d : b;
                float length = sat(max(l, r) / abs(l - r));
                P joint = mixp(root, end, length);
                if (length < .9999f)
                    tube(joint, end, .004, steel, 6, -1, false);
                if (length > .0001f) {
                    // tube() keeps the wrap in cable space. Its axial coordinate
                    // starts at zero on the fixed end as the live end pays out.
                    tube(root, joint, .037, finish(kelp, 220), 32, -1, true);
                    tube(root + Z * .032, joint + Z * .032, .007, scale(edge, 1.49), 6, -1, false);
                }
                float tilt = (i % 2 ? .081f : -.081f);
                beam(q + Z * (tilt - .021), q + X * pitch - Z * (tilt + .021), .039, .036, edge, Y);
            }
            box(q + Z * .149, .025, .027, .09, kelp);
            P node = q + Y * side * .033;
            if (abs(i) == 40) {
                box(node + Z * .147, .163, .129, .209, web);
                tube(node + Z * .2, node + Z * .244, .069, brass, 8);
            } else if (abs(i) != 19) {
                // Drop the paired wires out of the band to meet the vertical
                // sockets on the floor truss. Keep both ends engaged at full length.
                float age = lead(i);
                float snap = ramp(.042f, .881f, age);
                P foot = node + Z * .072;
                box(foot, .061, .046, .094, web);
                if (age > -.209f) {
                    P axis = unit(cord(i + 1) - cord(i - 1));
                    float band = ramp(-.21f, .34f, age);
                    float w = .0003f + .0537f * band;
                    cableBand(b, axis, band, w, web, edge);
                    for (float d : {-1.f, 1.f}) {
                        P under = b - X * (d * .017f) - Z * .025;
                        P toe = foot - X * (d * .017f);
                        if (snap > .0001f)
                            tube(under, mixp(under, toe, snap), .008, steel, 12);
                    }
                }
            }
            // Small, cool lights on the real bridge, no added flame or trail.
            if (abs(i) % 3 == 0 && abs(i) != 39) {
                float up = ramp(.261f, .817f, lead(i));
                if (up > .001f) {
                    P lens = b + Z * .079 * up;
                    P stem = Z * up;
                    tube(b, lens - stem * .014, .014 * up, web, 20);
                    tube(lens - stem * .014, lens - stem * .006, .014 * up, kelp, 24, .021 * up);
                    tube(lens - stem * .006, lens - stem * .002, .021 * up, steel, 24);
                    tube(lens - stem * .002, lens, .019 * up, web, 24);
                    float live = ramp(.49, 1.52, lead(i));
                    sphere(lens, .018 * up, Mat{{.012, .112, 1.}, .37, .206, .12f + live * 6.46f}, 24);
                }
            }
        }
    }
    for (int side : {-1, 1})
        channel::artery(side, deck + .11, t);
    channel::sanPedro(deck + .11, t);
    channel::traffic(t, deck + .11);
}
constexpr float baseX = -1.551f;
// Four equal links per leg. Drive the knee, so the moving deck slows
// under its own weight as the two toggles come into line.
float kneeAngle(int index, float t) {
    // Constant-length links share a single shaft angle. Take up the
    // load through the middle of the stroke. The last travel drives the
    // toggle home. Slope at the beginning of ring-down matches the drive.
    float age = t - .039f - .382f * (1 - index);
    float u = sat(age / 1.94f), j = max(0.f, age - 1.94f);
    float x =
        u + .049f * ramp(.196f, .501f, u) - .101f * ramp(.552f, .739f, u) + .052f * ramp(.745f, 1.f, u);
    float travel =
        x * x * (2.35f - 1.35f * x) + (.65f / (19.f * 1.94f)) * sinf(j * 19.f) * expf(-j * 11.f);
    return acosf(1.256f / 3.891f) * (1 - travel);
}
P portal(int index, float t) {
    return P{baseX, y0 + index * bay * 2.975f, .439f + 3.891f * cosf(kneeAngle(index, t))};
}
#include "drayage.h"
float departure(float t) {
    float f = max(0.f, t - 12.856f);
    if (f > 2.46f)
        f = 2.46f + .47f * (1 - expf(-(f - 2.46f) / .47f));
    return .766f * f * f / (1.f + .325f * f);
}
P load(float t) {
    float up = contact(t - 6.211f, 1.656f, .027f), carry = ramp(7.946, 10.212, t);
    float lag = .173 * sinf((t - 8.016) * 4.22) * ramp(7.957, 8.38, t) * (1 - ramp(9.38, 10.19, t));
    float v = sat((t - 10.273f) / 1.537f);
    // Lower smoothly, brake before contact. The last few inches go into the springs.
    float descent = 2.6565f * (v * v * (2.82f - 1.82f * v));
    P load = stow(0, 0, 3) + Z * (1.524f * up - descent) - X * (3.67f * carry - lag);
    if (t >= 11.810f)
        load.z = trailerDeck(t) + .1565f;
    return load - Y * departure(t);
}
// Corner castings stay on the box. A slot through the top lip lets the
// short head through end-on, then catches it when it turns across the slot.
constexpr float lockX = .143f, lockY = .447f, seat = .174f;
void sockets(P cargo) {
    for (float s : {-1.f, 1.f})
        for (float d : {-1.f, 1.f}) {
            P shoe = cargo + X * (s * lockX) + Y * (d * lockY);
            for (float k : {-1.f, 1.f}) {
                box(shoe + X * (k * .026) + Z * .161, .01, .056, .010, hull);
                box(shoe + Y * (k * .024) + Z * .161, .042, .008, .010, hull);
                box(shoe + X * (k * .020) + Z * .170, .022, .056, .008, steel);
                box(shoe + Y * (k * .022) + Z * .170, .018, .012, .008, steel);
            }
        }
}
#include "bearing.h"
// One folded pair at each end. When the deck has taken the weight the
// spring throws the arms up and turns the four heads out of engagement.
void spreader(float t, P shoe, P carrier, P e, P n) {
    float close = ramp(6.118, 6.210, t);
    float release = ramp(11.843, 12.021, t);
    float recoil = max(0.f, t - 12.021f);
    float angle = .085f + 1.132f * (ramp(5.247, 5.611, t) - close + release) +
                  .117f * expf(-18 * recoil) * sinf(43 * recoil);
    float turn = .5f * PI * (close - release);
    // The open arms stand briefly against the sky. Take up the bow in
    // the four unloaded lines before the head leaves the corner castings.
    float slack = ramp(11.810, 11.918, t) * (1 - ramp(12.021, 12.168, t));
    for (float d : {-1.f, 1.f}) {
        P sill = shoe + Y * (d * lockY);
        block(sill + n * .031, e * .358, Y * .075, n * .055, hull);
        block(sill + n * .059, e * .353, Y * .079, n * .009, yellow);
        P side = shoe + e * (d * .141f);
        block(side + n * .031, e * .033, Y * .825, n * .042, steel);
        for (float k : {-1.f, 1.f})
            block(side + n * (.031 + k * .022), e * .061, Y * .824, n * .009, yellow);
        for (float s : {-1.f, 1.f}) {
            P axis = e * s, foot = sill + axis * lockX;
            block(foot + n * .012, e * .062, Y * .059, n * .024, brass);
            tube(foot - n * .010, foot + n * .001, .005, chrome, 10);
            block(foot - n * .0115, (Y * cosf(turn) + e * sinf(turn)) * .027,
                  (e * cosf(turn) - Y * sinf(turn)) * .013, n * .007, brass);
            P hinge = foot + axis * .041 + n * .036;
            P arm = n * sinf(angle) - Y * (d * cosf(angle));
            P tip = hinge + arm * .139;
            tube(hinge - axis * .015, hinge + axis * .010, .032, brass, 36);
            tube(hinge + axis * .010, hinge + axis * .012, .032, finish(brass, 211), 36, .029);
            beam(hinge, tip, .031, .017, orange, e);
            beam(tip - arm * .058, tip, .033, .019, milk, e);
            tube(tip - axis * .011, tip + axis * .011, .018, hull, 16);
            tube(tip - axis * .012, tip + axis * .012, .012, brass, 12);
            // Keep the same .021 end plane on the hinge. The bronze sleeve
            // turns with the arm, the socket screw seats against a steel washer.
            tube(hinge + axis * .012, hinge + axis * .013, .024, gasket, 36);
            tube(hinge + axis * .013, hinge + axis * .015, .022, steel, 36, .021, false);
            tube(hinge + axis * .015, hinge + axis * .0157, .021, steel, 36, .019, false);
            tube(hinge + axis * .0157, hinge + axis * .019, .019, chrome, 36, -1, false);
            tube(hinge + axis * .019, hinge + axis * .021, .019, chrome, 72, .01485, false);
            socketFace(hinge + axis * .021, axis, n, .55, chrome, gasket, finish(gasket, 212));
            P lamp = foot + n * .067;
            tube(lamp - n * .006, lamp + n * .003, .021, hull, 12);
            tube(lamp + n * .003, lamp + n * .017, .017, close - release > .5f ? electric : bulb, 12,
                 .014);
            // Swaged ends and a small bow in the unloaded lines. Both ends
            // stay pinned through trolley travel, pendulum lag and spring rebound.
            P eye = sill + axis * .088 + n * .061;
            P head = carrier + axis * .095 + Y * (d * .369) - n * .112;
            P prev = eye;
            for (int j = 1; j <= 10; j++) {
                float u = j * .1f;
                P q = mixp(eye, head, u) + axis * (.103f * slack * sinf(PI * u));
                if (j == 1)
                    tube(eye, mixp(eye, q, min(.64f, .057f / simd_length(q - eye))), .022, chrome, 10,
                         .014);
                tube(prev, q, .0105, dark, 9, -1, false);
                prev = q;
            }
            tube(head, head + unit(eye - head) * .021, .021, brass, 10, .013);
        }
    }
}
void gantry(float t, int index) {
    size_t painted = vs.size();
    float y = y0 + index * bay * 2.975f;
    P p = portal(index, t);
    float knee = kneeAngle(index, t);
    float lift = contact(t - .592 - .341 * (1 - index), 2.139, .013);
    float fold = contact(t - 2.045 - .496 * (1 - index), 2.337, .016);
    float open = contact(t - 1.035 - .451 * (1 - index), 2.056, .009);
    constexpr float arm = 4.637f, halfArm = arm * .5f;
    float theta = 1.375f * (1 - fold), outer = theta - 3.047f * (1 - open);
    P e = X * cosf(theta) + Z * sinf(theta), n = Z * cosf(theta) - X * sinf(theta);
    P out = X * cosf(outer) + Z * sinf(outer), up = Z * cosf(outer) - X * sinf(outer);
    // Park the red-and-white outer leaf nose down, back against the
    // yellow heel. The hinge lies under the rail so that the trusses clear.
    P joint = p + e * halfArm - n * .325, elbow = joint + up * .325;
    P end = elbow + out * halfArm;
    for (float side : {-1.f, 1.f}) {
        P pivot = p + Y * side * .721;
        P rear = pivot - X * (2.388f - .348f * cosf(knee));
        for (int i = 0; i < 2; i++) {
            P foot = P{baseX - 2.388f * i, y + .721f * side, .439f};
            box(foot, .446, .495, .197, orange);
            for (float j : {-1.f, 1.f}) {
                P c = foot + Y * .169 * j;
                tube(c - X * .219, c + X * .219, .109, dark, 12);
                tube(c - X * .236, c + X * .236, .07, chrome, 12);
                for (float sign : {-1.f, 1.f}) {
                    P axle = c + X * (sign * .236f);
                    tube(axle, axle + X * sign * .009, .051, hull, 10);
                    tube(axle, axle + X * sign * .016, .023, brass, 6);
                    for (int stud = 0; stud < 6; stud++) {
                        float angle = tau * stud / 6.f;
                        P lug = axle + (Z * cosf(angle) + Y * sinf(angle)) * .039f;
                        tube(lug + X * sign * .008, lug + X * sign * .013, .0056f, steel, 6);
                    }
                }
            }
            P end = i ? rear : pivot;
            // Fold into the empty bay outside the truck lane. The rear legs
            // rake inwards, so derive their hinge axes from the sloping chord.
            P chord = unit(end - foot);
            P pin = unit(crossp(chord, P{i ? .81f : -.81f, .585f * side, 0}));
            if (pin.x < 0)
                pin = -pin;
            P swing = crossp(pin, chord) * (-side * .25f * hypotf(3.891f, .348f * i) * sinf(knee));
            P prev = foot;
            for (int j = 1; j <= 4; j++) {
                P next = mixp(foot, end, j * .25f) + (j % 2 ? swing : O);
                P d = unit(next - prev);
                beam(prev, next, j < 3 ? .252 : .218, j < 3 ? .213 : .184, j < 3 ? scarlet : orange,
                     pin);
                // Paired rub strips and inspection plates ride the links themselves.
                // The fasteners are kept between the knuckles as the knees fold.
                P mid = (prev + next) * .5f, rib = unit(crossp(d, pin));
                float reach = simd_length(next - prev) * .246f;
                for (float sign : {-1.f, 1.f}) {
                    P face = mid + pin * (sign * (j < 3 ? .107f : .092f));
                    for (float flank : {-1.f, 1.f}) {
                        P web = face + rib * (flank * (j < 3 ? .10f : .084f));
                        block(web, d * reach * 2, rib * .019, pin * .013,
                              scale(j < 3 ? scarlet : orange, .66));
                    }
                    P panel = face + d * (j == 3 ? .093f : 0.f);
                    Mat redOxide = scale(j < 3 ? scarlet : orange, .62);
                    redOxide.glow = 0;
                    P outAxis = pin * sign;
                    block(panel, rib * .114, d * .239, pin * .003, hull);
                    block(panel + outAxis * .004, rib * .109, d * .234, pin * .007, redOxide);
                    // Raised folded edges and a stamped recess with an oil level sight.
                    for (int edge : {-1, 1}) {
                        block(panel + outAxis * .008 + rib * (edge * .051), rib * .004, d * .217,
                              pin * .002, redOxide);
                        block(panel + outAxis * .008 + d * (edge * .11), rib * .102, d * .004,
                              pin * .002, redOxide);
                    }
                    P well = panel + outAxis * .008;
                    block(well, rib * .045, d * .139, pin * .002, scale(redOxide, .48));
                    block(well + outAxis * .0015, rib * .035, d * .133, pin * .002, redOxide);
                    block(well + outAxis * .003, rib * .014, d * .106, pin * .002, hull);
                    for (int tick = 0; tick < 7; tick++)
                        block(well + outAxis * .004 + d * ((tick - 3) * .014) + rib * .011,
                              rib * (tick % 3 ? .005 : .009), d * .0017, pin * .001, chrome);
                    for (int flange : {-1, 1})
                        for (int bolt : {-1, 1}) {
                            P stud = panel + rib * (flange * .039f) + d * (bolt * .094f);
                            tube(stud + outAxis * .007, stud + outAxis * .009, .009, hull, 20);
                            tube(stud + outAxis * .009, stud + outAxis * .013, .0079, steel, 6, .007);
                            tube(stud + outAxis * .013, stud + outAxis * .014, .0069, chrome, 6, .0058);
                        }
                }
                if (j == 3)
                    for (int k = 0; k < 3; k++) {
                        P band = prev + d * (.107 + .058 * k);
                        beam(band, band + d * .029, .279, .231, k == 2 ? chrome : foam, pin);
                    }
                if (j < 4) {
                    Mat cover = j == 2 ? scarlet : orange;
                    cover.glow = 0;
                    cover.c *= .76f;
                    tube(next - pin * .129, next + pin * .129, .134, cover, 64);
                    for (float sign : {-1.f, 1.f}) {
                        P ax = pin * sign;
                        tube(next + ax * .129, next + ax * .134, .134, cover, 64, .129);
                        tube(next + ax * .134, next + ax * .135, .098, dark, 48);
                        for (int k = 0; k < 10; k++) {
                            float a = tau * k / 10;
                            P b = next + ax * .134 + (d * cosf(a) + rib * sinf(a)) * .113f;
                            tube(b, b + ax * .003, .0071, dark, 12);
                            tube(b + ax * .003, b + ax * .006, .0059, chrome, 6, .005);
                        }
                    }
                    tube(next - pin * .148, next + pin * .148, .082, brass, 56);
                    tube(next - pin * .154, next + pin * .154, .043, chrome, 6);
                }
                prev = next;
            }
            // Keep the full aisle clear. A short telescoping knee on each
            // shoulder rides the third knuckle instead of crossing the truck bay.
            // The lower pin folds out with the link and the upper one stays on
            // the underside of the header. The piston has a fixed outer sleeve.
            P bearing = mixp(foot, end, .75f) + swing;
            P shoulder = end + X * (i ? .602f : -.602f) - Z * .183;
            P axis = Y * side;
            // Offset leaves room for the opposite pin when the neighbouring
            // gantry is folded on its own rail.
            // Shared plane for both bearings. The folded cheek reaches .191 in Y.
            // The low edge of the recess sits at .195, clear throughout the stroke.
            P toe = bearing + axis * .138;
            P crown = shoulder + axis * .138;
            P stem = unit(crown - toe);
            box(shoulder + Z * .042, .183, .158, .161, scarlet);
            // The rod sweeps out of the plane of the knuckle. A spherical
            // support lets the upper eye swivel to stay square to the piston.
            P trunnion = unit(axis - stem * simd_dot(axis, stem));
            tube(shoulder, crown - axis * .021, .042, brass, 48);
            sphere(crown - axis * .021, .049, steel, 40);
            tube(crown - trunnion * .067, crown - trunnion * .058, .079, steel, 64, .085);
            tube(bearing, toe - axis * .021, .076, brass, 48);
            // Two nested stages share the travel. The inner .338 rod stays
            // engaged even at full extension, with the collar inside the bay.
            P lower = crown - stem * .384;
            P upper = lower - stem * ((simd_length(crown - toe) - .45f) * .5f);
            // The rod slides through a captive dark wiper, followed by a
            // chased brass gland. The two keep the same seat through travel.
            tube(upper, toe, .033, steel, 32);
            tube(upper, upper - stem * .006, .046, hull, 32, .041);
            tube(upper - stem * .006, upper - stem * .009, .041, brass, 32, .039);
            tube(upper - stem * .009, upper - stem * .013, .039, gasket, 32, .035);
            for (int band = 0; band < 3; band++) {
                P score = lower + stem * (.009f + band * .009f);
                tube(score, score + stem * .003, .072, band == 1 ? gasket : brass, 40);
            }
            tube(lower, upper, .047, scale(steel, 1.17), 32);
            tube(upper + stem * .03, upper, .051, brass, 12);
            // Neck the socket into its casting behind the lip of the eye.
            P neck = crown - stem * .104f;
            tube(crown, neck, .037, scarlet, 48, .064);
            tube(neck, lower, .064, scarlet, 48);
            tube(neck, neck - stem * .005, .0645, steel, 48, .066);
            tube(neck - stem * .005, neck - stem * .022, .066, scarlet, 48);
            tube(neck - stem * .022, neck - stem * .024, .066, steel, 48, .064);
            tube(lower + stem * .036, lower, .071, chrome, 48);
            serviceEye(toe, axis, stem);
            serviceEye(crown, trunnion, stem);
        }
        P head = pivot - X * (.283 + 1.402 * (1 - lift)) + Z * (.312 + lift * 2.54);
        // The mast head rises from its cradle just ahead of the machine room.
        for (int k = 0; k < 2; k++) {
            P leg = pivot - X * (k * 2.127);
            beam(leg, head, .122, .142, orange, Y);
            tube(leg + Y * side * .066, head + Y * side * .066, .021, chrome, 6);
            for (int i = 1; i < 5; i++)
                box(mixp(leg, head, i * .199), .147, .158, .053, foam);
        }
        for (int k = 1; k <= 9; k++) {
            float f = k * .091;
            P b = mixp(pivot, head, f), c = mixp(pivot - X * 2.127, head, f + .089);
            beam(b, c, .041, .054, scarlet, Y);
            if (k % 2)
                beam(c, mixp(pivot, head, f + .089), .039, .042, orange, Y);
        }
        beam(pivot - X * 3.149, pivot, .194, .305, orange, Y);
        beam(pivot - X * 3.149 + Z * .131, pivot + Z * .131, .202, .039, chrome, Y);
        tube(head, pivot - X * 3.121 + Z * .201, .036, steel, 8);
        // Service gallery outboard of the machine room and clear of the
        // two revolving cheeks. The skirt, brackets and handrails ride the lift.
        P aisle = pivot - X * .513 + Y * (side * .331f) + Z * .119;
        for (int i = 0; i <= 8; i++) {
            P post = aisle - X * (i * .323f);
            box(post + Z * .101, .018, .019, .213, scale(foam, .79));
            box(post - Z * .019 - Y * side * .093, .033, .222, .031, steel);
            if (i != 8) {
                P mid = post - X * .1615;
                box(mid - Y * side * .086, .32, .188, .023, scale(steel, .7));
                box(mid + Z * .017, .326, .023, .063, scarlet);
                box(mid + Z * .109, .325, .012, .013, steel);
                box(mid + Z * .202, .326, .017, .017, yellow);
            }
        }
        // Mercury-vapor lamps pick out the safe edge of the service gallery.
        for (int k = 0; k < 6; k++) {
            P q = pivot - X * (k * .414 + .308) + Y * (side * .148) + Z * .172;
            box(q, .275, .043, .035, k % 2 ? lit(2.27) : foam);
        }
        // Pay each stay over the knuckle while folded. Once the direct
        // lead clears the roller, lift off it without a jump in the wire.
        P roller = joint + Y * side * .721 + (n + up) * .197;
        tube(roller - Y * side * .128, roller + Y * side * .034, .056, brass, 10);
        beam(joint + Y * side * .626, roller - Y * side * .023, .069, .047, orange, Y);
        float reeved = 0;
        for (float f : {.55f, .936f}) {
            P tip = elbow + Y * side * .721 + out * (arm * (f - .5f)) + up * .22;
            P direct = mixp(head, tip, sat((roller.x - head.x) / (tip.x - head.x)));
            // The outer stay drives the witness mark on the mast sheave.
            if (f > .9f)
                reeved = direct.z < roller.z ? simd_length(head - roller) + simd_length(roller - tip)
                                             : simd_length(head - tip);
            if (direct.z < roller.z) {
                tube(head, roller, .021, chrome, 8);
                tube(roller, tip, .021, chrome, 8);
            } else
                tube(head, tip, .021, chrome, 8);
            tube(tip - Y * side * .129, tip + Y * side * .022, .043, orange, 8);
            tube(tip, tip + up * .071, .044, brass, 8);
        }
        P cheek = joint + Y * side * .591;
        for (P axis : {n, up})
            beam(cheek, cheek + axis * .239, .105, .056, scarlet, Y);
        tube(cheek - Y * .073, cheek + Y * .073, .121, scarlet, 16);
        tube(cheek - Y * .081, cheek + Y * .081, .076, chrome, 12);
        tube(cheek - Y * .086, cheek + Y * .086, .048, brass, 6);
        // The inboard shelf of an underslung runway carries the trolley.
        // The two bearings on each side ride 0.068 above the shelf surface.
        auto runway = [&](P root, P along, P normal, float length) {
            P web = root + Y * (side * .552f) - normal * .208;
            P ledge = root + Y * (side * .512f) - normal * .28;
            beam(web, web + along * length, .161, .028, steel, Y);
            beam(ledge, ledge + along * length, .024, .144, chrome, Y);
        };
        runway(p, -X, Z, 1.689f);
        for (int leaf = 0; leaf < 2; leaf++) {
            P along = leaf ? out : e, normal = leaf ? up : n;
            runway(leaf ? elbow : p, along, normal, halfArm);
            P armRoot = (leaf ? elbow : p) + Y * side * .591;
            beam(armRoot - normal * .147, armRoot + along * halfArm - normal * .147, .091, .034, steel,
                 Y);
            for (int j = 0; j < 6; j++) {
                int k = j + 6 * leaf;
                P q = armRoot + along * (j * arm / 12), b = q + along * (arm / 12);
                auto m = k >= 7 && k % 2 ? foam : k >= 7 ? scarlet : yellow;
                beam(q - normal * .046, b - normal * .046, .137, .179, m, Y);
                beam(q + normal * .194, b + normal * .194, .072, .06, m, Y);
                beam(q + normal * .036, b + normal * .174, .038, .04, k % 2 ? chrome : blue, Y);
                if (k % 3 == 0) {
                    beam(q + normal * .034, q + normal * .193, .041, .036, m, Y);
                    P point = q - normal * .164 + Y * side * .069;
                    block(point, along * .177, Y * .092, normal * .042, black);
                    block(point - normal * .022, along * .159, Y * .077, normal * .028, lit(2.26));
                }
            }
        }
        // A capped trunnion, with the crank pinned to the inboard leaf.
        P drive = pivot + Y * (side * .184);
        tube(pivot, drive, .246, scarlet, 72);
        // A recessed face with fixed through-bolts and a moving index.
        // Keep the studs behind the crank, including at full recoil.
        tube(drive, drive + Y * side * .011, .228, scale(scarlet, .52), 72);
        for (int k = 0; k < 12; k++) {
            float angle = tau * (k + .5f) / 12;
            P stud = drive + (X * cosf(angle) + Z * sinf(angle)) * .212;
            tube(stud + Y * side * .011, stud + Y * side * .024, .012, steel, 6);
        }
        tube(drive, drive + Y * side * .041, .191, steel, 72);
        tube(drive + Y * side * .041, drive + Y * side * .047, .191, chrome, 72, .184);
        tube(drive + Y * side * .047, drive + Y * side * .048, .142, scale(hull, 1.31), 72);
        P crank = drive + Y * side * .076;
        beam(crank, crank + e * .289, .149, .055, orange, Y);
        tube(crank + e * .257, crank + e * .257 + Y * side * .051, .049, brass, 8);
        tube(crank + e * .257 + Y * side * .051, crank + e * .257 + Y * side * .059, .025, chrome, 6);
        block(crank + e * .162 + Y * side * .03, e * .04, Y * .009, n * .133, foam);
        tube(drive, drive + Y * (side * .125), .115, scarlet, 60, .084);
        tube(drive + Y * side * .125, drive + Y * side * .128, .084, scale(scarlet, .69), 60, .078);
        tube(drive + Y * side * .128, drive + Y * side * .13, .068, hull, 60);
        tube(drive + Y * side * .13, drive + Y * side * .134, .065, steel, 60, .061);
        tube(drive + Y * side * .134, drive + Y * side * .143, .057, brass, 6);
        tube(drive + Y * side * .143, drive + Y * side * .147, .057, chrome, 6, .051);
        tube(head - Y * .126, head + Y * .126, .153, orange, 20);
        tube(head - Y * .151, head + Y * .151, .083, brass, 12);
        P axis = Y * side;
        P face = head + axis * .151;
        tube(head + axis * .126, face, .118, hull, 18);
        tube(face, face + axis * .009, .108, brass, 18);
        float spin = reeved / .133f;
        for (int k = 0; k < 5; k++) {
            float a = spin + tau * k * .2f;
            P d = X * cosf(a) + Z * sinf(a);
            block(face + axis * .013 + d * .071, d * .065, axis * .012, crossp(d, axis) * .023,
                  k ? steel : foam);
        }
        tube(face + axis * .009, face + axis * .027, .044, chrome, 6);
        tube(head + Z * .149, head + Z * .176, .044, steel, 10);
        sphere(head + Z * .201, .046, wick, 10);
    }
    for (int i = 0; i <= 5; i++) {
        P b = i < 3 ? p + e * (arm * i * .2) : elbow + out * (arm * (i * .2 - .5));
        block(b, (i < 3 ? e : out) * .074, Y * 1.229, (i < 3 ? n : up) * .093, i == 5 ? foam : scarlet);
    }
    box(p - X * 2.61 + Z * .319, 1.011, 1.394, .601, foam);
    box(p - X * 2.61 + Z * .622, 1.098, 1.465, .077, scarlet);
    box(p - X * 2.62 + Z * .409, .832, 1.408, .212, blue);
    for (int i = 0; i < 8; i++)
        box(p - X * (2.24 + .103 * i) + Z * .415, .017, 1.424, .222, chrome);
    block(end, out * .136, Y * 1.413, up * .293, orange);
    for (int s : {-1, 1}) {
        sphere(end + Y * s * .606 + up * .193, .058, bulb, 10);
        block(end + Y * s * .476 + out * .072, out * .019, Y * .286, up * .191, foam);
    }
    // Hold the carriage inside the heel until the outer rail locks.
    float cart = index == 0 ? cx - baseX - 3.67 * ramp(7.946, 10.212, t) : 1.891 + index * .549;
    P axle = p + e * lerp1(.391f, cart, ramp(3.13, 4.631, t - .496 * (1 - index)));

    P blocktop = load(t) + Z * (seat + 2.04f * ramp(12.168, 13.61, t)) + Y * departure(t);
    P carrier = axle - n * .2;
    block(carrier, e * .518, Y * .814, n * .155, scarlet);
    block(carrier - n * .067, e * .451, Y * .794, n * .092, steel);
    for (float s : {-1.f, 1.f})
        for (float d : {-1.f, 1.f}) {
            P u = carrier + e * s * .146 + Y * d * .464;
            tube(u - Y * d * .084, u + Y * d * .034, .026, steel, 12);
            tube(u - Y * .029, u + Y * .029, .068, brass, 20);
            tube(u - Y * .032, u + Y * .032, .041, chrome, 12);
        }
    if (index == 0) {
        P bottom = mixp(carrier - n * .225, blocktop, ramp(5.103, 6.118, t));
        spreader(t, bottom, carrier, e, n);
        crate(load(t), finish(yellow, 210), 2);
        sockets(load(t));
    }
    // Locate the existing red enamel on the gantry alone.
    for (size_t j = painted; j < vs.size(); ++j) {
        V &v = vs[j];
        if (v.m.w == 0 && v.c.x > .18 && v.c.y < v.c.x * .37f && v.c.z < v.c.x * .14f && v.m.x < .5 &&
            v.m.z < .16)
            v.m.w = 207;
    }
}
// The flared side has a straight midbody between stations -2.09 and
// +2.00. Four rubbing faces follow that flare, each on two rubber cones.
constexpr float bittX = -1.216f;
void berthFurniture() {
    auto face = [](float z) { return cx - 1.127f * (.805f + .195f * z / .661f); };
    for (float station : {-1.66f, -.555f, .555f, 1.66f}) {
        float y = y0 + station;
        P low = {face(.111f), y, .111f}, high = {face(.531f), y, .531f};
        P tangent = high - low, normal = unit(crossp(Y, tangent));
        P center = (low + high) * .5f;
        block(center - normal * .066f, tangent, Y * .49, normal * .092f, steel);
        for (int k = -2; k <= 2; k++)
            block(center - normal * .011f + Y * (.094f * k), tangent * .981f, Y * .088f, normal * .022f,
                  hull);
        for (int k : {-1, 1}) {
            P socket = P{-1.145f, y + k * .122f, .219f};
            box(socket, .037, .233, .255, orange);
            P end = center + Y * (k * .122f) - normal * .085f;
            tube(socket, end, .106, black, 10, .081f);
            tube(socket, mixp(socket, end, .074f), .115, steel, 10);
            tube(mixp(socket, end, .894f), end, .093, brass, 10);
        }
    }
    // Fairleads on the gunwale send bow, stern and spring lines over
    // the edge and around the same capped bitts already cast into the quay.
    auto line = [&](P fairlead, int bitt) {
        P head = fairlead + Z * .062;
        tube(fairlead - Z * .021, head + Z * .023, .034f, steel, 10);
        tube(head + Z * .017, head + Z * .036, .048f, brass, 10);
        P post = {bittX, bitt * .942f - 5.592f, .394f};
        for (float side : {-1.f, 1.f}) {
            P last = head + Y * (side * .034f);
            for (int i = 1; i <= 12; i++) {
                float u = i / 12.f;
                P next =
                    mixp(head, post, u) + Y * (side * (.034f + .021f * u)) - Z * (.197f * u * (1 - u));
                tube(last, next, .011, scale(milk, .69), 6, -1, false);
                last = next;
            }
        }
        for (int i = 0; i < 8; i++) {
            float alpha = .5f * PI + i * PI / 8;
            tube(post + polar(alpha) * .055f, post + polar(alpha + PI / 8) * .055f, .011,
                 scale(milk, .69), 6, -1, false);
        }
    };
    line(P{cx - .935f, y0 - 4.33f, .787f}, 0);
    line(P{cx - 1.127f, y0 - 2.09f, .661f}, 1);
    line(P{cx - 1.127f, y0 + 2.f, .661f}, 8);
    line(P{cx - 1.023f, y0 + 4.21f, .665f}, 10);
}
void quay(float t) {
    berthFurniture();
    P deck = {-4.674, -.583, .1019};
    // Continue the truck lane around the apron and back into the aisle
    // left between stacks. A low striped curb fronts the water.
    box(P{-4.08, -6.399, .101}, 5.234, 1.264, .403, scale(wood, .43));
    box(P{-4.08, -6.399, .301}, 5.234, 1.264, .084, steel);
    for (int k = 0; k < 26; k++) {
        P foot = {-6.592f + .2f * k, -6.99f, .386f};
        box(foot, .198, .074, .087, k % 2 ? yellow : hull);
        if (k % 5 == 0)
            tube(foot, foot + Z * .131, .034, steel, 6);
    }
    for (int i = 0; i < 27; i++) {
        float u = i / 27.f, v = (i + 1.f) / 27;
        auto line = [](float u) { return P{-2.77f - 3.461f * u, -5.819f - .762f * sinf(PI * u), .35f}; };
        beam(line(u), line(v), .034, .012, milk);
        if (i % 2 == 0)
            beam(line(u) - Y * .146, line(v) - Y * .146, .048, .012, yellow);
    }
    box(deck, 6.998, 10.376, .403, scale(wood, .43));
    box(deck + Z * .2, 7.003, 10.398, .084, steel);
    box(deck + X * 3.417, .173, 10.429, .437, hull);
    for (int i = 0; i < 33; i++) {
        P q = P{-1.181f, i * .314f - 5.592f, .17f};
        box(q, .093, .278, .324, i % 2 ? hull : yellow);
        if (i % 3 == 0) {
            P post = {bittX, q.y, q.z};
            tube(post, post + Z * .296, .053, brass, 12);
            tube(post + Z * .264, post + Z * .311, .079, black, 12);
            box(q - X * .014, .171, .121, .079, lit(2.17));
        }
    }
    for (float x : {baseX, baseX - 2.388f}) {
        box(P{x, deck.y, .359}, .113, 10.31, .047, black);
        box(P{x, deck.y, .385}, .057, 10.32, .019, chrome);
        for (int i = 0; i < 44; i++)
            box(P{x, deck.y + i * .237f - 5.088f, .344f}, .237, .053, .019, brass);
    }
    for (int i = 0; i < 7; i++)
        for (int j = -4; j < 5; j++) {
            if (i == 3 || j == 0)
                continue;
            int id = 113 * i + j;
            float f = randf(id + 44);
            int h = i == 0 ? min(2, 1 + int(4 * f)) : 1 + int(4 * f);
            for (int k = 0; k < h; k++) {
                P q = {-4.825f - i * .471f, y0 + .604f + j * 1.102f, .511f + k * .329f};
                castings(q, k ? .017f : .0111f);
                crate(q, freight[int(randf(id * 314 + k + 2) * 11)],
                      i == 0 || i == 2 || i == 4 || j == -4 || abs(j) == 1);
                if (k == h - 1)
                    for (int z = -2; z <= 2; z++)
                        box(q + Z * .157 + Y * z * .181, .319, .049, .01,
                            scale(freight[int(randf(id * 314 + k + 2) * 11)], .65));
            }
        }
    size_t start = vs.size();
    tractor(t, departure(t));
    float travel = departure(t);
    for (; start < vs.size(); start++)
        vs[start].p.y -= travel;
    for (int i = 0; i < 4; i++) {
        P p = P{-2.77f, -5.16f + i * 2.749f, .343f};
        box(p, .034, 2.29, .002, milk);
        for (int k = 0; k < 9; k++)
            box(p + X * .241 + Y * (k * .26 - 1), .091, .112, .002, yellow);
    }
}
#include "berths.h"
#include "westBasinRoofs.h"
} // namespace Breakwater
void harborEmblem(float t) {
    using namespace Breakwater;
    size_t first = vs.size();
    quay(t);
    vessel(t);
    for (int i = -1; i <= 1; i++)
        gantry(t, i);
    railhead::yards(t);
    berth(first);
    // These lots follow map north, not the rotated quay. They clear the
    // bottom of the gate on the way up the coast.
    if (displayGate >= 1290 && displayGate < 1786)
        westLots::draw();
}
namespace Breakwater {
void backlot(float t) {
    size_t first = vs.size();
    span(t);
    channel::banks();
    // The smaller bunkering tanks sit inland of the western pipe rack.
    // Across the channel the container yard turns with the seawall.
    railhead::tankFarm(P{-7.425, -2.766, .349}, -.277, 2, 3, .819);
    railhead::stacks(P{11.617, 8.69, .334}, .924, 4, 6, 3, 123, t, true);
    railhead::stacks(P{6.903, 3.279, .346}, .924, 3, 4, 2, 137, t);
    railhead::stacks(P{9.067, -3.681, .347}, -.382, 3, 6, 2, 168, t);
    float deck = channel::carrier(t);
    for (float side : {-1.f, 1.f}) {
        // A continuous low sill rather than a row of columns on one slab.
        // Three stepped plinths meet the individual pairs of lift cylinders.
        P p = X * (side * 7.251);
        channel::casting(p - Z * .094, 5.442, 1.827, .41, .231, channel::granite);
        for (int k = 0; k < 3; k++) {
            P q = p + X * side * (.863f - k * 1.122f);
            channel::casting(q + Z * .308, .624, 1.209, .058, .119, steel);
            channel::bearing(q, Y * .967f, deck - .167);
            box(q + Z * (deck - .149), .191, 1.024, .047, scale(kelp, .78));
        }
        for (float j : {-1.f, 1.f}) {
            P sill = p + Y * j * .797;
            box(sill + Z * .329, 4.983, .049, .041, channel::slate);
            for (int i = 0; i < 14; i++) {
                P q = sill + X * ((i - 6.5f) * .358f);
                box(q + Z * .351, .224, .041, .016, i % 2 ? channel::granite : scale(yellow, .47));
            }
        }
    }
    P westEast = polar(-.164f), north = crossp(Z, westEast);
    auto spanDirection = [&](P v) { return westEast * v.x + north * v.y + Z * v.z; };
    for (size_t i = first; i < vs.size(); i++) {
        V &v = vs[i];
        v.p = P{3.87, -11.89, 0} + spanDirection(v.p);
        v.p.z *= .717f;
        v.n = unit(spanDirection(v.n) + Z * v.n.z * (1 / .717f - 1));
    }
}
} // namespace Breakwater
View dockView(float t) {
    using namespace Breakwater;
    // Arrive on the same side of the ship as the audience remains on
    // through touchdown. The bridge holds one side of the composition.
    float arc = ramp(0, 5.71f, t), raise = ramp(.09f, 3.75f, t);
    P p = {-1.031f + .795f * arc, .55f - 1.707f * arc, 1.397f + 3.084f * raise};
    P offset =
        polar(.403f - .626f * ramp(0.f, 5.8f, t)) * (18.51f - 4.68f * arc) + Z * (8.31f - 7.11f * raise);
    View basin{p, offset, 1.48, .013, -.018f + .026f * arc};
    // The middle lifting frame is in motion by the time the boom
    // clears the horizon. Follow the wires down onto the brass box.
    P b = load(t);
    // Leave room for the last tip to clear the skyline, then take
    // up the slack in the same move as the trolley.
    float tip = ramp(1.56, 3.48, t) * (1 - ramp(4.76, 6.39, t));
    basin.p.z += .484f * tip;
    basin.lens -= .193f * tip;
    float board = ramp(4.417, 7.011, t);
    View hook{b + Z * .118f, P{2.731, -.398, .692}, 1.662, .016, -.014};
    View v = swing(basin, hook, board);
    float run = ramp(6.36, 8.659, t);
    float tilt = ramp(7.062, 10.146, t);
    View pickup{b + Z * (.118f - .155f * run),
                P{1.731f - .247f * tilt, -.168f + .111f * tilt, .123f - .38f * tilt},
                1.372f - .294f * tilt, .009f, -.019f + .034f * tilt};
    v = swing(v, pickup, run);
    // Follow the container below its rail, then roll around the nose of
    // the cab. The camera, tires and box follow the very same departure.
    float down = ramp(9.51, 11.703, t), coast = ramp(11.78, 14.26, t);
    P c = {-2.863f, -1.536f - .049f * coast - departure(t) * .755f, .648};
    View caught{c, P{.91f + .057f * coast, -.235f - 1.738f * coast, .278f - .113f * coast},
                .802f + .873f * coast, .006f, -.009f - .016f * coast};
    v = swing(v, caught, down, ramp(10.921, 11.703, t));
    // Look over the load to find its destination. Let the camera come
    // to rest independently of the wheels as the weight comes down.
    float reach = ramp(8.05, 10.552, t) * (1 - ramp(10.552, 12.064, t));
    // Hold the boom against the sky before taking up the weight.
    float cargoHeight = b.z - .042f - .054f * sinf(PI * ramp(10.62, 11.821, t)) - .403f * reach;
    v.p.z = lerp1(v.p.z, cargoHeight, ramp(3.926f, 6.78f, t));
    v.d += P{.154, -.046, .618} * reach;
    v.lens -= .217 * reach;
    v.p.z = lerp1(v.p.z, .651f, ramp(11.665, 11.824, t) * (1 - ramp(12.031, 12.74, t)));
    float lift = ramp(13.18, 16.99, t);
    View overhead{P{-.859f, -1.634f, 1.521f}, P{.02, -19.71, 12.32}, 1.273, .009, .033};
    View exit = swing(v, overhead, lift, ramp(13.31, 16.931, t), 1.202);
    exit.d.y -= 1.08f * powf(sinf(PI * lift), 2.f);
    exit.d.x -= .39f * sinf(PI * ramp(13.16, 15.82, t));
    // The bridge passes below us. Rise in the gap between the legs before
    // crossing the abutment and keep the tractor framed between the rails.
    float vault = ramp(13.11, 15.26, t) * (1 - ramp(15.26, 17.025, t));
    float plane = hypotf(exit.d.x, exit.d.y);
    float climbing = ramp(13.08, 15.21, t);
    float tiltOut = (.798f - .24f * ramp(15.21, 17.025, t));
    exit.d.z = lerp1(exit.d.z, plane * tanf(tiltOut), climbing);
    exit.d.y -= .29f * vault;
    // Once the bridge passes under the lens, bring the horizon back.
    // Pivot around the pier, keeping exactly the same focal distance.
    if (t > 14.11f) {
        P ground = {exit.d.x, exit.d.y, 0};
        float pitch = atan2f(exit.d.z, simd_length(ground)) - .279f * ramp(14.11f, 16.783f, t);
        exit.d = (unit(ground) * cosf(pitch) + Z * sinf(pitch)) * simd_length(exit.d);
    }
    return exit;
}
View loadView(float t) {
    View v = dockView(t);
    v.p = intoPort(v.p);
    v.d = intoPort(v.d);
    return v;
}
void harbor(float t) {
    using namespace Breakwater;
    outdoors(1.58);
    float fly = ramp(10.06, 12.72, t);
    a.atmo = {4.72f, 1.068f, .024f - .013f * fly, 13.6f + 12.3f * fly};
    a.light = {0, .254, .157, .102};
    sun(P{-.888, .425, .376}, Z * 1.8, 13.88);
    peninsula();
    box(-Z * .158, 465, 465, .293, {{.011, .116, .143}, .49, .167, 0, 2});
    backlot(t + 3.09f * (1 - ramp(.7f, 10.f, t)));
    harborEmblem(t);
    View v = loadView(t);
    v.expose();
    P hub = intoPort(portal(-1, t) - Y * .825);
    float u = ramp(-.012, 1.971, t);
    float k = ramp(1.481, 3.251, t), m = ramp(4.994, 6.726, t), j = ramp(10.09, 11.87, t),
          g = ramp(14.241, 15.95, t);
    P fill = mixp(hub + P{.562f - .985f * u, -1.41f, 1.102f}, P{3.562, -4.711, 9.734}, k);
    fill = mixp(fill, v.p + P{1.07f, -1.23f, .812f}, m);
    // Keep the warm work light in the aisle while the truck rolls away.
    // Lift between the two gantries before moving out over the boom.
    // A direct line to the high fill swept the lamp through the front leg.
    P aisle = intoPort(P{-2.234f, -2.647f, 1.46f + 6.71f * ramp(13.284, 15.213, t)});
    fill = mixp(fill, aisle, ramp(12.88, 13.583, t));
    a.lamp = mixp(fill, P{3.01, -4.411, 8.17}, ramp(14.47, 15.95, t));
    a.light.x = lerp1(lerp1(lerp1(1.39, 25.5, k), 1.537 + 1.023 * j, m), 26, g);
}
