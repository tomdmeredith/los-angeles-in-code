// Satellite yards recede at a smaller scale than the working berth.
// All dimensions here are in dock axes. The shop floor, track ballast
// and tank bunds are sunk through the same relief in both camera spaces.
namespace railhead {
const Mat patina = {{.115, .204, .204}, .52, .49}, concrete = {{.241, .214, .169}, .18, .571},
          oxide = {{.531, .128, .037}, .49, .357}, rail = {{.554, .383, .216}, .81, .267};
void foundation(P p, P u, P v) {
    block(p - Z * .294, u, v, Z * .496, scale(wood, .295));
    block(p - Z * .034, u * 1.006, v * 1.006, Z * .068, concrete);
}
// A moving rubber-tyred gantry straddles the aisle. Both trucks and
// the overhead girder share a single travel distance along the block.
void straddle(P p, P u, P v, float h, float half) {
    P deck = p + Z * h;
    for (float s : {-1.f, 1.f}) {
        P foot = p + v * (s * half);
        block(foot + Z * .097, u * .749, v * .106, Z * .054, oxide);
        for (float d : {-1.f, 1.f}) {
            P axle = foot + u * (d * .289) + Z * .061;
            tube(axle - v * .061, axle + v * .061, .061, hull, 8);
            tube(axle - v * .064, axle + v * .064, .034, rail, 8);
            P high = foot + u * (d * .196) + Z * h;
            beam(axle + Z * .058, high, .073, .082, oxide, v);
            beam(mixp(axle, high, .74), high, .078, .087, scale(foam, .78), v);
            block(high, u * .105, v * .15, Z * .134, oxide);
        }
        block(foot + Z * (h * .52), u * .478, v * .067, Z * .079, oxide);
        block(foot + Z * h, u * .468, v * .123, Z * .134, oxide);
        block(deck + u * (.196 * s), u * .098, v * (half * 2 + .239f), Z * .107, oxide);
        block(deck + u * (.196 * s) + Z * .067, u * .109, v * (half * 2 + .233f), Z * .029, rail);
    }
    P cab = deck + v * (half - .168);
    block(cab, u * .291, v * .228, Z * .211, patina);
    block(cab + Z * .088, u * .322, v * .241, Z * .038, scale(foam, .75));
    block(cab + Z * .147, u * .102, v * .078, Z * .079, lit(1.5));
}
void stacks(P p, float angle, int rows, int bays, int tiers, int id, float t, bool cranes = false) {
    P u = polar(angle), v = crossp(Z, u);
    float half = rows * .143f + .111f;
    foundation(p, u * (.726f * bays + .158f), v * (2 * half + .172f));
    for (float d : {-1.f, 1.f}) {
        P lane = p + v * (d * half);
        block(lane + Z * .002, u * (.721 * bays), v * .024, Z * .004, scale(milk, .53));
        for (int k = 0; k < bays; k++)
            block(lane + u * ((k - bays * .5f + .5f) * .726f) + Z * .002, u * .359, v * .061, Z * .005,
                  rail);
    }
    for (int i = 0; i < bays; i++)
        for (int j = 0; j < rows; j++) {
            int seed = 1093 * id + 41 * i + 17 * j;
            float f = randf(seed);
            if (f < .076f)
                continue;
            int count = 1 + int((tiers - .0001f) * f);
            P base = p + u * ((i - bays * .5f + .5f) * .726f) + v * ((j - rows * .5f + .5f) * .286f);
            for (int k = 0; k < count; k++) {
                P q = base + Z * (.104f + .208f * k);
                Mat m = scale(freight[int(10.99f * randf(seed + 3 * k + 129))],
                              .36f + .204f * randf(seed + k + 10));
                m.rough = .491f + .132f * randf(seed + 2 * k);
                block(q, u * .689, v * .253, Z * .208, m);
                if (j == 0 || j == rows - 1) {
                    for (float s : {-1.f, 1.f})
                        block(q + u * (s * .291), u * .038, v * .259, Z * .202, scale(m, .61));
                }
                if (k == count - 1) {
                    block(q + Z * .107, u * .636, v * .219, Z * .008, scale(m, 1.19));
                    block(q + Z * .11 + u * .203, u * .081, v * .228, Z * .008, scale(m, .67));
                }
            }
        }
    if (cranes)
        straddle(p + u * ((bays * .363 - .649) * sinf(.218f * t + id)), u, v, .208f * tiers + .179f,
                 half);
}
// Fixed-roof tanks, pressure rings and a shared pipe chase along the
// service side. Tone down the porcelain so the hoist remains the key.
void tankFarm(P p, float angle, int n, int rows, float pitch) {
    P u = polar(angle), v = crossp(Z, u);
    foundation(p, u * (n * pitch + .084f), v * (rows * pitch + .225f));
    P chase = p - v * (.5 * rows * pitch + .036f) + Z * .133;
    for (float s : {-1.f, 1.f}) {
        P end = chase + u * (.5 * n * pitch * s);
        tube(chase + v * (s * .037) - u * (.5 * n * pitch),
             chase + v * (s * .037) + u * (.5 * n * pitch), .024, rail, 7);
        block(end - Z * .062, u * .073, v * .148, Z * .132, patina);
    }
    for (int i = 0; i < n; i++)
        for (int j = 0; j < rows; j++) {
            float r = pitch * .416f, h = pitch * (.71f + .21f * randf(i + 138 * j));
            float x = pitch * (i - .5f * n + .5f);
            P foot = p + u * x + v * (pitch * (j - .5f * rows + .5f) + .071f), top = foot + Z * h;
            Mat paint = scale((i + 3 * j) % 5 ? foam : steel, .632f);
            tube(foot, top, r, paint, 18);
            tube(foot, foot + Z * .068, r + .019, patina, 18);
            tube(top - Z * .051, top, r + .012, rail, 18);
            tube(top, top + Z * (r * .27), r, scale(paint, 1.16), 18, r * .169f);
            tube(top + Z * (r * .267), top + Z * (r * .388), r * .135f, patina, 9);
            if (!j) {
                P end = chase + u * x;
                tube(end, foot + Z * .133 - v * (r - .006), .038, oxide, 8);
                tube(foot - v * r + Z * .133, top - v * r, .018, rail, 7);
            }
        }
}
// Western lead north of Knoll Hill. Sampled from TIGERweb feature 59345.
// The centerline drives both the rail head and the two truck pivots of
// each well car. A short rigid consist would cut through the first bend.
void intermodal(float t) {
    static const P lead[] = {
        {-21.61, 5.98, 0},  {-21.88, 6.51, 0},  {-22.16, 7.26, 0},  {-22.37, 8.36, 0},
        {-22.38, 9.13, 0},  {-22.29, 9.87, 0},  {-22.08, 10.68, 0}, {-21.74, 11.38, 0},
        {-21.35, 11.93, 0}, {-20.72, 12.53, 0}, {-19.81, 13.25, 0}, {-16.75, 15.45, 0},
        {-15.31, 16.29, 0}, {-12.08, 17.79, 0}, {-10.27, 18.63, 0}, {-9.11, 19.21, 0},
        {-8.37, 19.66, 0},  {-7.54, 20.24, 0},  {-6.15, 21.30, 0},  {-4.93, 22.43, 0},
        {-3.82, 23.65, 0},  {-2.52, 25.35, 0},  {-1.49, 27.08, 0},  {-.88, 28.5, 0}};
    constexpr int count = sizeof(lead) / sizeof(lead[0]);
    float chainage[count] = {};
    for (int i = 1; i < count; i++)
        chainage[i] = chainage[i - 1] + simd_length(lead[i] - lead[i - 1]);
    auto at = [&](float m) {
        int i = 1;
        while (i < count - 1 && m > chainage[i])
            ++i;
        return mixp(lead[i - 1], lead[i], (m - chainage[i - 1]) / (chainage[i] - chainage[i - 1])) +
               Z * .387;
    };
    for (int i = 1; i < count; i++) {
        P a = at(chainage[i - 1]), b = at(chainage[i]);
        beam(a - Z * .316, b - Z * .316, .364, .515, scale(wood, .345));
        beam(a - Z * .067, b - Z * .067, .381, .041, concrete);
        for (float s : {-1.f, 1.f}) {
            auto edge = [&](float m) {
                return at(m) + unit(crossp(at(m + .119) - at(m - .119), Z)) * (s * .093) - Z * .013;
            };
            beam(edge(chainage[i - 1]), edge(chainage[i]), .036, .026, rail);
        }
    }
    for (float m = .08; m < chainage[count - 1]; m += .222f) {
        P u = unit(at(m + .08) - at(m - .08));
        block(at(m) - Z * .036, u * .079, crossp(Z, u) * .315, Z * .023, scale(wood, .31));
    }
    P last = O;
    for (int i = 0; i <= 9; i++) {
        float m = 9.41f + .91f * clamp(t, 0.f, 20.18f) - i * .909f;
        P a = at(m - .277), b = at(m + .277), u = unit(b - a), v = crossp(Z, u), p = (a + b) * .5f;
        for (P axle : {a, b}) {
            P c = axle + Z * .054;
            tube(c - v * .136, c + v * .136, .054, hull, 10);
            tube(c - v * .14, c + v * .14, .031, rail, 8);
        }
        block(p + Z * .136, u * .802, v * .287, Z * .059, patina);
        if (i)
            beam(p + u * .381 + Z * .131, last, .055, .043, rail);
        last = p - u * .381 + Z * .131;
        if (i) {
            for (int k = 0; k < 1 + (i % 4 != 0); k++) {
                P crate = p + Z * (.2655f + .2f * k);
                // Enamel traffic in burnt orange, yellow and sea green. Avoid a
                // continuous neutral roof in the foreshortened view down the spur.
                const Mat well[] = {orange, kelp, yellow, blue, scarlet, teal, orange, kelp, yellow};
                Mat m = well[(i - 1 + k * 2) % 9];
                m.glow += .073f;
                m.rough = .458f;
                block(crate, u * .71, v * .249, Z * .2, m);
                if (k == int(i % 4 != 0))
                    for (int j = -4; j <= 4; j++)
                        block(crate + Z * .103 + u * (j * .067), u * .035, v * .225, Z * .006,
                              scale(m, 1.22));
                for (float s : {-1.f, 1.f})
                    block(crate + u * (s * .331), u * .021, v * .255, Z * .197, scale(m, .61));
            }
        } else {
            P cab = p + u * .205;
            block(p - u * .133 + Z * .302, u * .516, v * .178, Z * .273, orange);
            for (float side : {-1.f, 1.f}) {
                block(p - u * .133 + Z * .234 + v * (side * .092), u * .512, v * .008, Z * .056, yellow);
                block(cab + Z * .382 + v * (side * .125), u * .194, v * .009, Z * .086, hull);
            }
            block(p - u * .131 + Z * .446, u * .524, v * .198, Z * .021, scarlet);
            block(cab + Z * .289, u * .273, v * .248, Z * .247, yellow);
            block(cab + Z * .439, u * .243, v * .226, Z * .059, hull);
            block(cab + Z * .487, u * .281, v * .248, Z * .038, orange);
            block(cab + u * .153 + Z * .307, u * .088, v * .183, Z * .197, oxide);
            block(cab + u * .197 + Z * .357, u * .018, v * .096, Z * .033, lit(3.61));
        }
    }
}
// The two tank pads share a pipe rack. Carry it around the nose of
// the spur rather than running straight through the rail alignment.
void returnMain() {
    P a = P{6.11, 2.46, .367} - polar(.5) * .757 - crossp(Z, polar(.5)) * .793;
    P b = P{4.48, 4.65, .358} - polar(.32) * .568 - crossp(Z, polar(.32)) * .604;
    P bends[] = {
        a, P{5.485, 1.252, .367}, P{4.63, 1.902, .367}, P{4.39, 2.719, .364}, P{3.965, 3.537, .359}, b};
    for (int i = 0; i < 6; i++) {
        P p = bends[i];
        if (i < 5)
            tube(p, bends[i + 1], .052, rail, 9);
        sphere(p, .071, oxide, 8);
        if (i > 0 && i < 5) {
            tube(p - Z * .458, p - Z * .061, .052, patina, 8);
            box(p - Z * .068, .144, .141, .041, steel);
        }
    }
}
void yards(float t) {
    stacks(P{-9.65, 1, .263}, 1.5708, 5, 7, 4, 11, t, true);
    stacks(P{-15.4, 6.3, .249}, -.08, 5, 8, 2, 22, t);
    stacks(P{-16.1, 12.7, .27}, .215, 4, 7, 2, 36, t);
    stacks(P{-6.85, 12.4, .269}, .053, 6, 11, 4, 17, t, true);
    stacks(P{-6.9, 16.51, .277}, 1.63, 4, 4, 2, 14, t);
    stacks(P{-3.25, 18.03, .274}, 1.7, 6, 9, 3, 15, t);
    stacks(P{-.51, 19.67, .262}, 1.7, 5, 11, 3, 44, t, true);
    stacks(P{13.51, 17.7, .248}, .94, 2, 5, 2, 56, t);
    stacks(P{9.06, 11.96, .245}, .98, 2, 5, 3, 57, t);
    stacks(P{18, -6.89, .249}, .445, 5, 7, 3, 33, t);
    stacks(P{24, -4.36, .251}, .417, 5, 8, 4, 74, t, true);
    stacks(P{26, -6.87, .251}, .432, 5, 7, 2, 80, t);
    stacks(P{12.18, -8.96, .246}, .353, 2, 5, 3, 9, t);
    stacks(P{2, -18.86, .251}, .716, 3, 8, 2, 41, t);
    tankFarm(P{6.11, 2.46, .234}, .5, 2, 2, .757);
    tankFarm(P{4.48, 4.65, .225}, .32, 2, 2, .568);
    tankFarm(P{16.84, 5.33, .22}, .43, 3, 1, .676);
    tankFarm(P{17.67, 3.95, .22}, .43, 3, 1, .768);
    tankFarm(P{13.14, -.11, .218}, .53, 1, 1, .97);
    tankFarm(P{12.17, -18.21, .242}, .016, 5, 2, .839);
    returnMain();
    intermodal(t);
}
} // namespace railhead
