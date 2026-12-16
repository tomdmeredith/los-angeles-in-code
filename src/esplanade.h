// Inlaid ground plane, in stadium coordinates. +X runs north, +Y west.
// The oval walk links the east apron, the north lawn, the planting south
// of Lucas, and the swim stadium. Leave the gallery's lifting slot clear.
namespace Promenade {
const Mat bronzeTile = {{.488, .202, .086}, .56, .372}, stone = {{.549, .431, .278}, .17, .6, 0, 3},
          moss = {{.068, .177, .104}, .18, .671}, coping = {{.749, .595, .401}, .39, .359},
          pool = {{.018, .238, .273}, .631, .154, .025};
void path(P p, P q, float w) {
    P u = unit(crossp(q - p, Z));
    beam(p - Z * .113, q - Z * .113, w, .064, scale(stone, .82));
    for (int k : {-1, 1}) {
        P v = u * (w * .47f * k);
        beam(p + v - Z * .074, q + v - Z * .074, w * .062, .026, bronzeTile);
    }
}
// Low hammered tree canopies, in clusters. At this distance the warm
// rims and a few uneven facets separate the crown from its own shadow.
void tree(P p, float h, int seed) {
    P tip = p + Z * (h * .607f);
    tube(p - Z * .132, tip, .089 * sqrtf(h), walnut, 7, .058);
    for (int j = 0; j < 5; j++) {
        P v = polar(j * 2.411f + seed);
        P q = tip + v * (h * .193f) + Z * (h * (.03f + .197f * randf(13 * seed + j)));
        if (j == 4)
            q = tip + Z * (h * .236f);
        tube(tip - Z * h * .243, q, h * .039, bronze, 5, h * .018);
        float r = h * (.184f + .048f * randf(j * 413 + seed));
        sphere(q, r, scale(moss, .65f + .553f * randf(77 * j + seed)), 6, P{1.088, .983, .799});
    }
}
P edge(float a, float v) {
    return center + P{(17.863f + 2.507f * v) * sinf(a), -(20.47f + 1.122f * v) * cosf(a), 0};
}
void concourse(float t) {
    // The outer keystones answer each pair of rotating banks. The copper
    // inlay runs through the same wedges as the timber fan beneath it.
    constexpr int steps = 96;
    for (int sign : {-1, 1})
        for (int j = 0; j < steps; j++) {
            float u = PI + sign * j * bankPitch / 6, v = PI + sign * (j + 1) * bankPitch / 6;
            P a = edge(u, 0), b = edge(v, 0), c = edge(v, 1), d = edge(u, 1);
            float y = (a.y + b.y) * .5;
            if (sign == 1 && y > 13.46f && y < 27.81f)
                continue;
            Mat tile = scale(stone, .604f + .13f * randf(137 + j * sign));
            quad(a - Z * .092, b - Z * .092, c - Z * .092, d - Z * .092, tile);
            beam(a - Z * .083, b - Z * .083, .112, .064, bronzeTile);
            beam(c - Z * .064, d - Z * .064, .131, .126, coping);
            beam(a - Z * .082, d - Z * .082, .035, .024, j % 3 ? scale(walnut, .82) : brass);
            beam(edge(u, .774) - Z * .078, edge(v, .774) - Z * .078, .071, .029, bronze);
            if (j % 6 != 3)
                continue;
            P seat = edge(u, .843) - Z * .065, n = polar(u - PI * .5), across = crossp(n, Z);
            float age = t - (trip(sign) + bankPeriod * (j / 6));
            float litUp = ramp(.19f, .519f, age);
            block(seat, n * .431, across * .678, Z * .203, bronze);
            block(seat + Z * .131, n * .361, across * .577, Z * .098, stone);
            tube(seat + Z * .179, seat + Z * .279, .135, patina, 9, .108);
            sphere(seat + Z * .292, .106, lit(.22 + .781 * litUp), 8);
        }
}
void south() {
    // South side of the Coliseum. The blue lanes and parallel grandstand
    // refer to the LA84 / John C. Argue swim stadium, built for 1932.
    P hub = {-28.72f, 29.627f, 0};
    box(hub - Z * .111, 8.397, 10.927, .108, stone);
    box(hub + Y * .375 - Z * .036, 7.711, 4.374, .057, coping);
    box(hub + Y * .375 + Z * .005, 7.473, 4.134, .033, pool);
    for (int i = -3; i <= 3; i++) {
        P p = hub + Y * (.375f + .507f * i) + Z * .03;
        box(p, 7.318, .061, .017, scale(milk, .683));
        for (int s : {-1, 1})
            box(p + X * s * 3.372 + Z * .011, .576, .074, .016, crimson);
    }
    for (int i = -4; i < 4; i++) {
        P v = hub + Y * (.375 + .507 * (i + .5)) + Z * .071;
        for (int s : {-1, 1})
            box(v + X * s * 3.816, .225, .186, .131, maple);
    }
    P house = hub + Y * 4.136;
    box(house + Z * .575, 7.73, 1.87, 1.346, scale(maple, .754));
    box(house + Z * 1.276, 8.021, 2.052, .136, scale(ashlar, .816));
    box(house + Z * 1.393, 7.799, 1.856, .159, scale(patina, 1.519));
    for (int j = -5; j <= 5; j++) {
        P r = house + X * (.654 * j) - Y * .947;
        box(r + Z * .555, .38, .061, .759, patina);
        box(r + Z * 1.455, .463, .061, .244, bronzeTile);
    }
    for (int j = 0; j < 7; j++) {
        P v = hub - Y * (1.993 + .359 * j);
        float h = .121 + .184 * j;
        box(v + Z * (h * .5 - .072), 7.391, .354, h, scale(stone, .882));
        box(v + Z * (h - .041), 7.414, .353, .063, bronzeTile);
    }
    for (int j = 0; j < 5; j++)
        tree(P{-33.91f, 25.21f + j * 2.259f, 0}, 1.439 + .828 * randf(811 + j), 299 + j);
    path(P{-35.142, 22.659, 0}, P{-24.089, 22.659, 0}, 1.052);
    path(P{-24.229, 4.869, 0}, P{-24.229, 37.897, 0}, .527);
    // Low playing greens and mown strips beyond the stadium.
    for (int j = 0; j < 2; j++) {
        P p = {-29.142f, 3.72f + 12.819f * j, -.105};
        box(p, 8.207, 11.716, .075, scale(moss, .664));
        for (int l = -3; l <= 3; l++)
            box(p + Y * (l * 1.559) + Z * .044, 7.407, 1.516, .017, scale(moss, l % 2 ? .988 : .817));
        for (int k : {-1, 1}) {
            box(p + X * k * 3.782 + Z * .045, .088, 10.921, .032, scale(brass, .688));
            tree(p + Y * 4.213 * k - X * 4.994, 2.001 + randf(417 + j * 2 + k), 732 + j * 4 + k);
        }
    }
}
void grounds() {
    // Garden west of the bowl. Curving paths fork and rejoin around a
    // little circular plaza on the south end of the museum grounds.
    P c = {-6.203, 45.99, 0};
    path(P{-25.679, 38.959, 0}, P{-6.751, 38.959, 0}, 1.527);
    path(P{8.861, 38.311, 0}, P{23.107, 38.311, 0}, .835);
    path(P{-23.626, 39.528, 0}, P{-23.626, 52.116, 0}, .977);
    path(c - X * 2.689, P{-15.037, 45.99, 0}, .836);
    for (int i = 0; i < 90; i++) {
        float a = i * tau / 90, b = (i + 1) * tau / 90;
        auto bed = [&](float f) {
            return c + P{8.309f * cosf(f) - 3.242f, 5.054f * sinf(f) + .449f * sinf(3 * f), -.119};
        };
        P e = bed(a), f = bed(b);
        quad(e, f, mixp(f, c, .998), mixp(e, c, .998), scale(moss, .73 + .069 * randf(i)));
        beam(e + Z * .015, f + Z * .015, .314, .048, stone);
    }
    tube(c - Z * .128, c - Z * .041, 2.446, stone, 36);
    ring(c - Z * .019, 2.299, .144, .063, bronzeTile, 48);
    ring(c - Z * .014, 1.866, .083, .063, coping, 48);
    tube(c - Z * .04, c + Z * .048, .693, patina, 16);
    tube(c + Z * .049, c + Z * .102, .51, bronzeTile, 16, .378);
    for (int i = 0; i < 12; i++) {
        P n = polar(tau * i / 12);
        beam(c + n * .67 - Z * .017, c + n * 1.793 - Z * .017, .103, .052, i % 2 ? bronzeTile : coping);
    }
    for (int s : {-1, 1}) {
        P p = c + Y * 2.4 * s;
        for (int i = 1; i <= 32; i++) {
            float x = i / 32.f;
            P q = c + P{-16.718f * x,
                        s * (2.4f + .961f * sinf(PI * x) + 1.742f * x + 1.394f * sinf(tau * x)), 0};
            path(p, q, .509);
            p = q;
        }
        for (int j = 0; j < 5; j++)
            tree(c + P{-10.551f - 2.297f * j, s * (2.614f + 1.15f * randf(j + s * 118)), 0},
                 1.619 + .967 * randf(j + s * 684), 132 + j * 2 + s);
    }
    for (int j = -2; j <= 2; j++) {
        auto p = P{-9.767f + j * 1.909f, 41.718f + .533f * sinf(j * 2.445f), 0};
        tree(p, 1.311 + .752 * randf(j + 141), 15 + j);
    }
    // North lawn, two walks leading to the museum steps.
    for (int j = 0; j < 2; j++) {
        P p = {25.953, 22.177f + 8.593f * j, -.115};
        box(p, 2.562, 7.746, .084, scale(moss, .941));
        for (int i : {-1, 1})
            tree(p + Y * 2.441 * i + X * .214, 1.674 + randf(j * 411 + i), 232 + j * 44 + i);
    }
    path(P{24.008, 36.289, 0}, P{38.938, 36.289, 0}, 1.045);
    path(P{24.066, 26.471, 0}, P{27.238, 26.471, 0}, .719);
    path(P{24.353, 16.331, 0}, P{27.084, 16.331, 0}, .991);
    path(P{24.275, 15.522, 0}, P{38.938, 15.419, 0}, .273);
}
// East-facing frontage of Vermont. Keep it low: a quiet departure from
// the rhythm of porches and corner lots on the smaller side streets.
void frontage(P origin, int style) {
    Mat stucco = scale(ashlar, .47), cap = scale(crimson, .697);
    for (int i = 0; i < 4; i++) {
        P base = origin + X * (4.93f * i - 7.42f) - Y * .041f;
        float h = (style == 0 ? 1.017 : 1.432) + randf(884 + i + 44 * style) * .628;
        if (style == 1 && i < 2)
            h = 3.069;
        box(base + Z * h * .5, 4.736, 5.852, h, stucco);
        box(base + Z * h, 4.798, 5.931, .119, cap);
        box(base + Z * (h + .084), 4.504, 5.621, .077, scale(stone, .81));
        P doors = base - Y * 2.956;
        for (int sign : {-1, 1}) {
            P wall = base + X * (sign * 2.361f) + Z * .5 * h;
            box(wall, .132, 5.918, h + .413, scale(stone, .683));
            box(wall + Z * (h * .5 + .206), .169, 5.954, .164, cap);
            box(wall - Y * 2.98, .226, .398, h + .081, bronzeTile);
        }
        if (style == 1 && i < 2) {
            for (int j = 0; j < 6; j++)
                for (int floor = 0; floor < 3; floor++) {
                    P p = doors + X * ((j - 2.5f) * .759f) + Z * (.598 + floor * .942);
                    box(p, .436, .136, .609,
                        randf(i * 716 + j * 451 + floor) > .833 ? lit(.411) : patina);
                    box(p - Z * .311, .501, .208, .071, bronzeTile);
                    if (j % 3 == 0)
                        box(p + X * .321, .114, .171, .939, stone);
                }
            box(base + X * 1.469 + Y * .491 + Z * (h + .315), .992, 1.717, .519, scale(stone, .704));
            continue;
        }
        for (int j = -2; j <= 2; j++) {
            P p = doors + X * j * .761 + Z * h * .411;
            box(p, .711, .162, .623 * h, j == 0 ? bronzeTile : patina);
            block(p - Y * .287 + Z * h * .298, X * .758, Y * .47 - Z * .206, Z * .071,
                  i % 2 ? scale(patina, 1.893) : cap);
            box(p + Z * h * .468 - Y * .065, .708, .148, .119, j % 2 ? scale(maple, .786) : lit(.153));
        }
        for (int j = -2; j <= 2; j++)
            box(base + Y * (1.009 * j) + Z * (h + .167), 3.287, .142, .092, scale(stone, .619));
    }
}
void boulevard(float t) {
    float bed = -8.51f * ramp(7.51, 9.07, t);
    if (bed <= -8.50f)
        return;
    for (int k = -6; k <= 6; k++) {
        P p = {k * 22.64f + 4.68f, 52.857f, bed};
        box(p - Z * .094, 22.632, 1.754, .121, scale(patina, .739));
        for (int i : {-1, 1})
            box(p + Y * .776 * i - Z * .018, 22.635, .137, .067, scale(stone, .759));
        for (int i = 0; i < 9; i++)
            box(p + X * ((i - 4) * 2.517f) - Z * .017, 1.231, .057, .046, scale(brass, .721));
        for (int i = 0; i < 4; i++) {
            P base = p + X * (i * 5.161f - 7.829f) + Y * .918;
            int n = i + 157 * k;
            if (randf(n) < .612)
                tree(base, 2.032 + randf(n + 712) * 1.171, n);
            else
                palm(base, 2.986 + 1.148 * randf(n * 312 + 78), n);
        }
    }
}
// The pale double walkway continues to the north side of the 1913
// building. Foliage deliberately skirts the opening nave and rose beds.
void north() {
    // The sleeves around the rose beds are already in place before
    // their twelve sets of brass shutters rise.
    for (int side : {-1, 1}) {
        P a = {31.14f + 6.481f * side, 6.88f, 0}, b = {31.14f, 6.88f + 8.281f * side, 0};
        path(a - Y * 8.389, a + Y * 8.389, .318);
        path(b - X * 6.487, b + X * 6.487, .265);
        for (int i = 0; i < 5; i++)
            tree(a + P{.641f * side, 3.283f * i - 6.456f, 0}, .802 + .771 * randf(114 + i * 117 + side),
                 923 + i * 13 + side);
    }
    path(P{38.982, -1.613, 0}, P{38.982, 51.963, 0}, 1.205);
    path(P{32.412, 39.271, 0}, P{32.412, 51.905, 0}, .821);
    for (int i = 0; i < 9; i++) {
        P p = {36.747f, 17.93f + 2.02f * i, 0};
        tree(p, 1.788 + .746 * randf(i + 46), 441 + i);
    }
    for (int i = 0; i < 6; i++) {
        P p = {40.91f, 4.2f + 5.881f * i, 0};
        tree(p, 2.128 + randf(i + 7), 168 + i);
    }
    P yard = {35.416, 45.629, -.117};
    box(yard, 4.584, 11.518, .104, scale(moss, .967));
    for (int i = -2; i <= 2; i++)
        tree(yard + Y * 2.105 * i, 1.639 + randf(i * 711), 823 + i);
    for (int s : {-1, 1}) {
        P p = yard - X * 6.092 + Y * (s * 2.978);
        box(p, 4.862, 4.919, .098, moss);
        for (int i : {-1, 1})
            tree(p + X * 1.199 * i, 1.693 + .79 * randf(i + s * 263), 329 + s * 7 + i);
    }
    for (int i : {-1, 1}) {
        P p = {42.358f, 8.292f * i + 24.451f, -.116};
        box(p, 3.592, 15.781, .112, scale(moss, 1.183));
    }
}
// Two clipped shade trees frame the east elevation. Folded leaves
// pick up the same sun as the bronze letters behind them.
void forecourt() {
    for (int sign : {-1, 1}) {
        P p = {6.624f * sign, -4.584f, 0};
        tube(p - Z * .131, p + Z * .054, .856, bronzeTile, 28);
        tube(p + Z * .054, p + Z * .096, .761, moss, 24);
        ring(p + Z * .088, .781, .084, .089, coping, 36);
        size_t sapling = vs.size();
        P q = p + Z * 1.142 - X * .094 * sign;
        tube(p + Z * .044, q, .177, walnut, 10, .114);
        for (int i = 0; i < 7; i++) {
            float angle = .64 + tau * i / 7;
            P n = polar(angle), branch = q + n * .571 + Z * (.473 + .304 * randf(i + 4 * sign));
            tube(q - Z * .198, branch, .077, bronze, 8, .037);
            for (int k = 0; k < 3; k++) {
                P stem = branch + polar(angle + k * 1.897f) * .221 + Z * .264;
                tube(branch, stem, .046, walnut, 6, .018);
                sphere(stem, .432 + .159 * randf(i * 37 + k),
                       scale(moss, .762 + .342 * randf(i * 123 + k)), 8, P{1, .996, 1.036});
            }
        }
        P heart = q + Z * 1.014;
        sphere(heart, .922, scale(moss, .72), 16, P{1.183, 1.172, .896});
        for (int j = 0; j < 429; j++) {
            int k = j + 148 * sign;
            float a = 2.3999632f * j + .246f * randf(k * 407);
            float up = j / 279.f - .562f + .039f * (randf(k * 811) - .5f);
            float lean = 1.94f * (randf(k * 43) - .5f);
            P u = polar(a), v = crossp(Z, u);
            P normal = unit(u * sqrtf(1 - up * up) + Z * up);
            P pos =
                heart + Z * (up * .859f) + u * (sqrtf(1 - up * up) * (1.079f + .139f * randf(133 + k)));
            P w = unit(crossp(normal, v) + v * lean);
            v = crossp(w, normal);
            P tip = w * (.084f + .046f * randf(811 + k)) + normal * .039f, side = v * .082f;
            P root = pos - tip - normal * .196f;
            P ridge = pos + normal * (.018f + .026f * randf(k));
            Mat face = k % 37 ? scale(moss, .692f + .84f * randf(k * 17)) : scale(brass, .416);
            quad(root - side * .29, root + side * .29, pos - tip + side * .18, pos - tip - side * .18,
                 scale(moss, .623));
            quad(pos - tip, pos - side, pos + tip, ridge, face);
            quad(pos - tip, ridge, pos + tip, pos + side, scale(face, 1.232));
        }
        // Shorter standards let the camera see the outer arches before
        // the crane clears the trees. Scale the entire crown about its root.
        for (size_t i = sapling; i < vs.size(); i++)
            vs[i].p = p + (vs[i].p - p) * .729f;
        // Low benches outside the torches, facing the gate.
        for (int i = 0; i < 3; i++) {
            P foot = p - X * sign * (1.67f + 1.269f * i) - Y * .183f;
            for (int k : {-1, 1})
                box(foot + X * k * .374 + Z * .018, .167, .379, .272, bronzeTile);
            box(foot + Z * .182, 1.18, .484, .119, scale(stone, 1.07));
            box(foot + Z * .252, 1.196, .488, .053, coping);
        }
        // The east entry path joins the old brick apron.
        for (int i = 0; i < 8; i++) {
            P v = p + X * (1.136f + 1.292f * i) * sign + Y * i * .491f - Z * .114f;
            block(v, X * 1.274 * sign + Y * .491, Y * 1.739, Z * .094,
                  scale(stone, i % 2 ? .644 : .762));
        }
    }
}
// Southwest of the pool: the open recreation grounds. A strand of
// palms marks where the Olympic-era playing space meets Vermont.
void recreation() {
    P base = {-33.909, 45.567, -.12};
    box(base, 17.308, 10.919, .092, scale(moss, .748));
    for (int i = 0; i < 7; i++) {
        P q = base + X * (i * 2.292 - 6.867);
        box(q + Z * .061, 2.244, 9.789, .042, scale(moss, i % 2 ? .808 : .94));
        if (i % 2 == 0)
            palm(q + Y * 5.229, 3.271 + randf(i + 147), i * 86 + 723);
    }
    for (int i : {-1, 1}) {
        box(base + Y * (4.655 * i) + Z * .097, 15.991, .085, .017, scale(stone, .763));
        box(base + X * (7.995 * i) + Z * .097, .085, 9.401, .017, scale(stone, .763));
        tree(base + X * (8.907 * i), 2.272, i * 13 + 619);
    }
    path(P{-45.59, 38.959, 0}, P{-25.681, 38.959, 0}, 1.527);
    for (int i = 0; i < 5; i++) {
        P q = {-39.312f + 2.511f * i, 37.131f, 0};
        tree(q, 1.787 + randf(i + 38), 181 + i);
    }
}
void make(float t) {
    forecourt();
    recreation();
    north();
    concourse(t);
    south();
    grounds();
}
} // namespace Promenade
