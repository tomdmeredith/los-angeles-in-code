// In bridge coordinates +x is Terminal Island. The 47 runs underneath
// the same ink line in the relief. The sculpted deck tapers to its width.
// Heights below are to the driving surface, in uncompressed bridge space.
namespace channel {
constexpr float seam = 8.912f;
P route(float x, float height) {
    float d = abs(x) - seam;
    float f = ramp(0, 8.1, d);
    bool west = x < 0;
    float bend = west ? -.491f : .697f;
    float y = bend * (d - 1.44f * (1 - expf(-max(d, 0.f) / 1.44f)));
    if (d < 0)
        return P{x, 0, height};
    // The enlarged cargo stage displaces the span south. Ease back onto
    // the 47 trace beyond the junction, compensating before the inlay.
    if (west)
        y = lerp1(y, .61f - .361f * (d - 9.2f), ramp(4.01, 9.5, d));
    else
        y += 3.31f * ramp(.176, 8.42, d);
    // Out at map scale the end tucks into the engraved relief, without
    // ever leaving a cross section in the air.
    float sill = west ? .591f : .435f;
    if (west)
        sill += .471f * ramp(7.46, 11, d);
    return P{x, y, lerp1(height, sill, f) - 1.24f * ramp(9.68, 13.78, d)};
}
float width(float x) {
    return .978f - .636f * ramp(.26, 7.87, abs(x) - seam);
}
P lateral(P dir) {
    return unit(crossp(Z, dir));
}
P perpendicular(float x, float h) {
    return lateral(route(x + .021, h) - route(x - .021, h));
}
void bed(P a, P b, P r, P s, float cap, bool lamps, int index, float t) {
    Mat flank = scale(kelp, .821), curb = scale(salt, .831);
    float w = simd_length(r), v = simd_length(s);
    P low = a - Z * min(.199f, .23f * w), end = b - Z * min(.199f, .23f * v);
    quad(a - r * .5, b - s * .5, b + s * .5, a + r * .5, hull);
    quad(low - r * .5, low + r * .5, end + s * .5, end - s * .5, flank);
    for (float j : {-1.f, 1.f}) {
        auto skin = [&](float l, float u, float z, Mat m) {
            quad(a + r * j * l + Z * z, b + s * j * l + Z * z, b + s * j * u + Z * z,
                 a + r * j * u + Z * z, m);
        };
        quad(low + r * j * .5, end + s * j * .5, b + s * j * .5, a + r * j * .5, flank);
        // Omit the freeway guard at the merge. The ramp itself has an
        // open mouth on both the surface street and the carrier.
        float dusk = ramp(13.48, 15.84, t);
        // Thin inlaid metal belongs to the deck in the working view. The
        // outgoing light travels from the lamps to the engraved arterial.
        float gleam = .24f + dusk * (1.2f + 3.28f * ramp(8.912, 13.15, abs(a.x)));
        skin(.008, .034, .005, brass);
        if (lamps)
            skin(.319, .428, .011, lit(gleam));
        else if (j < 0)
            skin(-.161, .161, .013, lit(gleam));
        if (lamps && a.x < -10.33 && a.x > -12.88 && j < 0)
            continue;
        if (!lamps && (index <= 10 || index >= 26))
            continue;
        skin(.44, .5, .004, curb);
        P x = a + r * j * .476, y = b + s * j * .476;
        float rise = min(.082f, cap * w);
        float drop = min(.082f, cap * v);
        quad(x, y, y + Z * drop, x + Z * rise, scale(kelp, 1.16));
        beam(x + Z * rise, y + Z * drop, .018, .021, steel);
        if (lamps && index % 4 == 0 && w > .32) {
            P top = x + Z * w * .376;
            tube(x, top, .012, steel, 6, .009);
            P lens = top - r * j * .112 + Z * .037;
            tube(top, lens, .009, steel, 6);
            sphere(lens, .019, lit(.27 + 3.87 * ramp(3.43, 4.56, t)), 6);
        }
    }
}
// Constant datum for both the lifting bents and the road. The saddle
// leads by a quarter turn before the lower sleeves take up the load.
float carrier(float t) {
    return .574f + 1.383f * contact(t - .036f, 2.234f, .013f);
}
const Mat granite = scale(salt, .55), slate = scale(hull, 1.9);
// Chamfer the footprint and put a light-catching arris around the top.
void casting(P p, float a, float b, float h, float cut, Mat m) {
    float u = a * .5f, v = b * .5f, lip = min(.025f, h * .28f);
    auto corner = [&](int i, float inset) {
        float x = u - inset, y = v - inset, r = cut - .586f * inset;
        P q[] = {{x - r, y, 0},   {-x + r, y, 0}, {-x, y - r, 0}, {-x, -y + r, 0},
                 {-x + r, -y, 0}, {x - r, -y, 0}, {x, -y + r, 0}, {x, y - r, 0}};
        return p + q[i % 8];
    };
    for (int i = 0; i < 8; i++) {
        P a = corner(i, 0), b = corner(i + 1, 0);
        P c = corner(i, lip) + Z * h, d = corner(i + 1, lip) + Z * h;
        quad(a, b, b + Z * (h - lip), a + Z * (h - lip), m);
        quad(a + Z * (h - lip), b + Z * (h - lip), d, c, m);
        if (i < 3)
            quad(c, d, corner(6 - i, lip) + Z * h, corner(7 - i, lip) + Z * h, m);
    }
}
void caisson(P p) {
    casting(p - Z * .19, 1.321, 2.116, .432, .262, slate);
    casting(p + Z * .236, 1.226, 2.05, .119, .224, granite);
    casting(p + Z * .35, 1.17, 1.963, .053, .199, scale(salt, .88));
    for (float s : {-1.f, 1.f}) {
        for (int j = -2; j <= 2; j++) {
            P q = p + X * s * .611 + Y * (.311f * j);
            box(q + Z * .202, .081, .148, .279, black);
            box(q + Z * .304, .087, .151, .049, j % 2 ? granite : scale(yellow, .57));
        }
        P nose = p + Y * s * .961;
        box(nose + Z * .22, .709, .161, .089, slate);
        for (float d : {-1.f, 1.f}) {
            P q = nose + X * d * .286;
            box(q + Z * .162, .137, .231, .376, black);
            box(q + Z * .282, .146, .237, .073, scale(yellow, .7));
            tube(q - Y * s * .068 + Z * .4, q - Y * s * .068 + Z * .472, .033, steel, 7);
        }
    }
}
// Follow the two shores through the relief. The return on the west
// side stops short of the working berth and leaves the inner slip open.
void seawall(P from, P to, float width) {
    P u = unit(to - from), v = crossp(Z, u);
    float run = simd_length(to - from);
    P p = (from + to) * .5;
    block(p + v * width * .5 + Z * .052, u * (run + .034), v * width, Z * .501, scale(wood, .314));
    block(p + v * width * .5 + Z * .304, u * (run + .034), v * width, Z * .044, scale(steel, .471));
    block(p + Z * .096, u * (run + .041), v * .128, Z * .431, slate);
    block(p + Z * .321, u * (run + .04), v * .162, Z * .053, granite);
    block(p + v * .19 + Z * .33, u * run, v * .023, Z * .012, scale(milk, .71));
    int bays = max(1, int(ceilf(run / .473f)));
    for (int k = 0; k < bays; k++) {
        P q = from + u * (run * (k + .5f) / bays) - v * .075;
        block(q + Z * .133, u * .114, v * .113, Z * .427, black);
        block(q + Z * .249, u * .117, v * .121, Z * .071, k % 3 ? steel : scale(yellow, .89));
        if (k % 3 == 0) {
            P bitt = q + v * .118 + Z * .345;
            tube(bitt, bitt + Z * .094, .043, brass, 7);
            tube(bitt + Z * .086, bitt + Z * .118, .064, black, 7);
        }
    }
}
void banks() {
    seawall(P{-6.483, -10.769, 0}, P{-3.61, -.657, 0}, 1.83);
    seawall(P{-3.61, -.657, 0}, P{-3.61, -.377, 0}, 1.82);
    seawall(P{-3.61, -.377, 0}, P{-8.99, 1.915, 0}, 1.026);
    seawall(P{-8.99, 1.915, 0}, P{-9.101, 3.239, 0}, .705);
    seawall(P{-9.101, 3.239, 0}, P{-3.642, 2.11, 0}, .882);
    seawall(P{-3.642, 2.11, 0}, P{-3.036, 5.489, 0}, 1.08);
    seawall(P{3.047, 3.149, 0}, P{-.926, -10.769, 0}, 1.594);
    seawall(P{9.461, 11.77, 0}, P{3.047, 3.149, 0}, 1.097);
    // Twin pipes turn down into casings at either end of the run. A
    // valved branch and articulated bunkering arm face the channel.
    for (float s : {-1.f, 1.f}) {
        P end = s > 0 ? P{2.19, -.925, 0} : P{-3.728, -.997, 0};
        P u = unit(P{-.284, -1, 0}), v = s * crossp(Z, u);
        P origin = end + v * 1.319 + Z * .419;
        for (float k : {-.077f, .077f}) {
            Mat finish = k > 0 ? steel : scale(brass, .64);
            P a = origin + v * k, b = a + u * 8.39;
            tube(a, b, .049, finish, 8);
            for (P p : {a, b}) {
                tube(p - Z * .382, p, .049, finish, 8);
                sphere(p, .058, finish, 8);
                tube(p - Z * .121, p - Z * .064, .079, slate, 8);
            }
        }
        for (int j = 0; j < 11; j++) {
            P q = origin + u * (j * .833f);
            block(q - Z * .059, u * .081, v * .341, Z * .105, slate);
            block(q - Z * .089 - v * .521, u * .018, v * 1.412, Z * .01, slate);
            for (float k : {-.077f, .077f})
                tube(q + v * k - u * .024, q + v * k + u * .024, .064, granite, 8);
        }
        P q = origin + u * (s > 0 ? 3.69 : 2.27);
        P foot = q - v * .754;
        block(foot - Z * .056, u * .901, v * .427, Z * .101, slate);
        block(foot - Z * .008, u * .837, v * .421, Z * .027, steel);
        for (float k : {-.149f, .149f}) {
            P p = foot + u * k, a = q + u * k - v * .077;
            tube(a, p, .036, brass, 8);
            tube(p, p + Z * .339, .069, steel, 8);
            tube(p + Z * .129, p + Z * .177, .098, scale(orange, .8), 10);
            tube(p + Z * .218, p + Z * .28, .083, granite, 10);
            tube(p + Z * .312, p + Z * .367, .086, slate, 10);
        }
        P hinge = foot - u * .149 + Z * .327;
        P elbow = hinge + u * .548 + Z * .492;
        P snout = elbow + u * .506 - Z * .368;
        for (P a : {hinge, elbow, snout}) {
            tube(a - v * .084, a + v * .084, .077, slate, 9);
            tube(a - v * .09, a + v * .09, .039, chrome, 8);
        }
        tube(hinge, elbow, .062, scale(yellow, .67), 8);
        tube(elbow, snout, .048, scale(yellow, .67), 8);
        tube(snout, snout - Z * .294, .038, steel, 8);
        block(snout - Z * .369, u * .177, v * .214, Z * .176, slate);
        tube(foot + u * .149 + Z * .327, mixp(hinge, elbow, .777), .026, chrome, 7);
    }
}
void bearing(P p, P r, float top) {
    if (top < .272)
        return;
    float w = simd_length(r);
    P y = unit(r), x = crossp(y, Z);
    Mat stone = scale(salt, .73);
    for (float j : {-1.f, 1.f}) {
        P foot = p + r * j * .315;
        foot.z = -.09;
        P head = foot;
        head.z = top - .089;
        float b = w * .092f;
        tube(foot, head, b * 1.15, stone, 8, b * .87);
        P collar = mixp(foot, head, .571f);
        tube(foot, collar, b * 1.369, granite, 8, b * 1.19);
        tube(collar - Z * .025, collar + Z * .021, b * 1.287, steel, 8);
        tube(head - Z * .138, head + Z * .021, b * .87, stone, 8, b * 1.436);
        block(head + Z * .066, r * .218, x * (.227 * w), Z * .058, slate);
    }
    P cap = {p.x, p.y, top - .076f};
    block(cap, r * .982, x * (w * .241), Z * .071, granite);
    block(cap - Z * .039, r * .918, x * (w * .229), Z * .026, steel);
}
void artery(int side, float h, float t) {
    constexpr int count = 64;
    for (int i = 0; i < count; i++) {
        float x = side * (seam + .207f * i), y = x + side * .207f;
        P a = route(x, h), b = route(y, h);
        P r = perpendicular(x, h) * width(x), s = perpendicular(y, h) * width(y);
        bed(a, b, r, s, .107, true, i, t);
        if (i % 5 == 0 && i < 35)
            bearing(a, r, a.z - min(.199f, width(x) * .23f));
    }
}
// Front Street arcs around the terminal. Two offset ribbons meet one
// tangent at the foot of the ramp, crossing below the freeway.
void sanPedro(float h, float t) {
    auto street = [](float u) {
        return P{-14.96f + 3.42f * u - .756f * u * u, -2.51f - 6.06f * u,
                 .384f + .066f * ramp(-.52, 1, u) - .87f * ramp(.84, 1.35, abs(u))};
    };
    auto verge = [&](float u) { return lateral(street(u + .01) - street(u - .01)) * .447; };
    for (int i = -40; i < 40; i++) {
        float u = i / 32.f, v = (i + 1) / 32.f;
        P a = street(u), b = street(v);
        P r = verge(u), s = verge(v);
        quad(a - r * .5, b - s * .5, b + s * .5, a + r * .5, hull);
        Mat inlay = lit(.37 + 1.57 * ramp(13.92, 16.11, t));
        quad(a - r * .076 + Z * .01, b - s * .076 + Z * .01, b + s * .076 + Z * .01,
             a + r * .076 + Z * .01, inlay);
        for (int j : {-1, 1}) {
            quad(a + r * j * .48, b + s * j * .48, b + s * j * .48 - Z * .409,
                 a + r * j * .48 - Z * .409, scale(salt, .63));
            if ((i < -3 || i > 4 || j < 0) && i % 2 == 0)
                beam(a + r * j * .42, b + s * j * .42, .021, .014, salt);
        }
    }
    // A shaped collector touching down tangent to Harbor Boulevard.
    auto slip = [&](float u) {
        P p = route(-10.61, h) - perpendicular(-10.61, h) * (.497f * width(-10.61));
        P q = street(.179) + Z * .004;
        float f = 1 - u;
        P a = p + P{-1.632f, -.984f, 0}, b = q + P{-.874f, 1.147f, 0};
        P r = f * f * f * p + 3.f * f * f * u * a + 3.f * u * u * f * b + u * u * u * q;
        r.z = lerp1(p.z - .014f, q.z, ramp(0, .978, u));
        return r;
    };
    auto off = [&](float u) {
        return lateral(slip(u + .001) - slip(u - .001)) * (.327f - .051f * ramp(0, 1, u));
    };
    for (int i = 0; i < 31; i++) {
        float u = i / 31.f, v = (i + 1) / 31.f;
        P a = slip(u), b = slip(v), r = off(u), s = off(v);
        bed(a, b, r, s, .094, false, i, t);
        if (i >= 8 && i % 5 == 3 && i < 24)
            bearing(a, r, a.z - simd_length(r) * .23);
    }
}
// No cars materialise on the seating roadway. Admit the first pair from
// the two approaches only after the last span seats. All stay on their
// own side, following grade and bend down to the map.
void traffic(float t, float h) {
    for (int dir : {-1, 1})
        for (int i = 0; i < 47; i++) {
            float age = t - 3.44f - .442f * i - .186f * randf(i + 611 * dir);
            float x = dir * (-21.31f + (age + 5.19f) * (11.686f / 5.19f));
            if (x * dir < -21.31 || x * dir > 21.31)
                continue;
            float w = width(x);
            P r = perpendicular(x, h), d = unit(route(x + .04, h) - route(x - .04, h)) * dir;
            P up = unit(crossp(d, r)) * dir;
            P foot = route(x, h) - r * (dir * .223f * w);
            float k = w / .978f;
            // Allow the chassis to bridge the changing slope at a panel seam.
            P p = foot + up * (k * .036f + .004f);
            block(p, d * k * .169, r * k * .079, up * k * .063, i % 6 == 0 ? orange : steel);
            block(p + up * (.041 * k), d * k * .097, r * k * .07, up * k * .031, hull);
            block(p + d * k * .085, d * k * .013, r * k * .064, up * k * .027, white);
            block(p - d * k * .084, d * k * .014, r * k * .065, up * k * .019, scarlet);
        }
}
} // namespace channel
