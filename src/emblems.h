// Los Angeles Memorial Coliseum, east elevation. The peristyle is cut from
// maple, with recessed brass joints, bronze reliefs and a dark flared burner.
namespace memorial {
const Mat maple = {{.81, .554, .297}, .144, .462, 0, 3}, ashlar = {{.79, .651, .425}, .115, .513, 0, 3},
          walnut = {{.171, .063, .019}, .16, .424, 0, 3}, patina = {{.026, .096, .093}, .654, .329},
          crimson = {{.358, .034, .009}, .28, .361}, bronze = {{.327, .135, .051}, .822, .278};
#include "bowlcraft.h"
void inscription() {
    // Stroke lettering shares its outlines with the signs on Hill Street.
    auto line = [](float z, string text, float spacing, float height) {
        civicworks::nameplate(P{0, -.706f, z - .005f}, text, spacing, height, walnut);
        civicworks::nameplate(P{0, -.723f, z}, text, spacing, height, bronze);
    };
    line(4.715f, "LOS ANGELES", .205f, .181f);
    line(4.385f, "MEMORIAL", .232f, .196f);
    line(4.055f, "COLISEUM", .214f, .181f);
}
void plaque(P p, float r) {
    box(p, .69 * r, .035, r, bronze);
    box(p - Y * .024, .621 * r, .024, .909 * r, patina);
    for (int k : {-1, 1}) {
        box(p - Y * .041 - Z * k * r * .409, r * .597, .019, .014, gold);
        tube(p - Y * .031 + X * k * .253 * r, p - Y * .056 + X * k * .253 * r, .015, gold, 6);
    }
    P q = p - Y * .045 + Z * r * .128;
    tube(q, q - Y * .038, r * .199, bronze, 16, r * .161);
    for (int i = 0; i < 4; i++)
        box(p - Y * .042 - Z * (.147 + .056 * i) * r, (i == 3 ? .294 : .403) * r, .016, .009, brass);
}
// A continuous vault, including the visible intrados and the solid infill
// to the top of the spandrel. No radial gaps between voussoirs.
void arch(P p, float radius, float spring, float halfWidth, float depth, float height) {
    P c = p + Z * spring;
    foundry::voussoirs(c, radius, depth);
    for (int k : {-1, 1}) {
        P q = p + X * k * (halfWidth + radius) * .5;
        box(q + Z * spring * .5, halfWidth - radius + .004, depth, spring, maple);
        box(q + Z * .117, halfWidth - radius + .029, depth + .055, .232, bronze);
        box(q + Z * spring, halfWidth - radius + .077, depth + .082, .053, ashlar);
        box(q + Z * (spring + .038), halfWidth - radius + .063, depth + .073, .025, gold);
    }
    for (int i = 0; i < 32; i++) {
        float angle = i * PI / 32, next = (i + 1) * PI / 32;
        P u = X * cosf(angle) + Z * sinf(angle), v = X * cosf(next) + Z * sinf(next);
        P a = c + u * radius, b = c + v * radius, d = p + X * u.x * radius + Z * height,
          e = p + X * v.x * radius + Z * height;
        P y = Y * depth * .5;
        quad(a - y, b - y, e - y, d - y, ashlar);
        quad(b + y, a + y, d + y, e + y, maple);
        quad(a - y, a + y, b + y, b - y, i % 4 ? walnut : bronze);
        quad(d - y, e - y, e + y, d + y, maple);
        for (int k = 0; k < 3; k++) {
            P inset = Y * (k * depth * .385 - depth * .391);
            beam(a + inset, b + inset, .046, .044, k == 1 ? brass : milk, Y);
        }
    }
    for (int k : {-1, 1}) {
        P q = c + X * k * (halfWidth + radius) * .5;
        box(q + Z * (height - spring) * .5, halfWidth - radius + .006, depth + .002, height - spring,
            ashlar);
    }
    ring(c - Y * (depth * .5 + .022), radius + .047, .072, .057, ashlar, 38, X, Z, 0, PI);
    ring(c - Y * (depth * .5 + .049), radius + .086, .011, .015, brass, 38, X, Z, 0, PI);
}
// Concave quarter-round returns where the pylon steps down to each wing.
void returnCurve(P start, float r, float depth) {
    for (int j = 0; j < 2; j++) {
        float side = j ? 1 : -1;
        auto edge = [&](float u) {
            return X * side * (start.x + r * (1 - cosf(u))) + Y * start.y +
                   Z * (start.z + r * (1 - sinf(u)));
        };
        for (int i = 0; i < 18; i++) {
            P a = edge(i * PI / 36), b = edge((i + 1) * PI / 36), c = a, d = b;
            c.z = d.z = start.z - .001;
            P y = Y * depth * .5;
            quad(a - y, b - y, d - y, c - y, ashlar);
            quad(b + y, a + y, c + y, d + y, ashlar);
            quad(a + y, b + y, b - y, a - y, maple);
            beam(a - y, b - y, .021, .024, gold, Y);
        }
    }
}
// Narrow courses on the pylon, under the relief letters. Expose the
// darker end grain in the joints instead of drawing a grid on top.
void tesserae() {
    for (int row = 0; row < 13; row++) {
        float z = 3.203f + .139f * row;
        float reach = z < 4.184f ? .987f : 1.734f;
        for (int col = -8; col <= 8; col++) {
            int n = 9 + col + row * 85;
            float x = (col + .485f * (row % 2)) * .25f;
            float l = max(-reach, x - .1231f), r = min(reach, x + .1231f);
            if (r - l < .025f)
                continue;
            float d = .0048f + .0051f * randf(177 + n);
            P p = X * ((l + r) * .5f) + Z * z - Y * (.685f + .472f * d);
            box(p, r - l, .0018f + d, .136, scale(ashlar, .889f + .172f * randf(n)));
        }
    }
}
// A die-struck bronze collar. The outer roll, flutes and stone seat share
// their edges. Only the middle of each flute sinks into the metal.
void crestCollar(P cap) {
    struct Cut {
        float radius, depth, sink;
        Mat finish;
    };
    const Mat umber = scale(bronze, .46f);
    const Cut profile[] = {
        {.080, -.002, 0, bronze},   {.080, .001, 0, bronze},    {.079, .003, 0, bronze},
        {.0765, .005, 0, brass},    {.074, .0053, 0, brass},    {.072, .004, 0, bronze},
        {.071, .0025, 0, umber},    {.069, .0025, 0, umber},    {.066, .006, .002, bronze},
        {.059, .009, .005, bronze}, {.052, .010, .003, bronze}, {.049, .010, 0, bronze},
        {.047, .009, 0, umber},     {.045, .009, 0, umber},     {.045, .017, 0, brass},
        {.044, .019, 0, gold},      {.041, .021, 0, gold},      {.036, .021, 0, brass},
        {.034, .024, 0, bronze},    {.033, .033, 0, brass},     {.031, .037, 0, gold},
        {.028, .0375, 0, bronze}};
    constexpr int steps = 20 * 8;
    auto relief = [&](Cut c, int i) {
        float a = tau * (i % steps) / steps;
        float scallop = sinf(PI * (i % 8) / 8);
        return (X * cosf(a) + Z * sinf(a)) * c.radius - Y * (c.depth - c.sink * scallop);
    };
    for (int j = 1; j < size(profile); j++) {
        auto lo = profile[j - 1], hi = profile[j];
        uint32_t base = vs.size();
        for (int i = 0; i <= steps; i++) {
            P across = relief(hi, i) - relief(lo, i);
            for (auto c : {lo, hi}) {
                P v = relief(c, i);
                P tangent = relief(c, i + 1) - relief(c, i + steps - 1);
                vertex(cap + v, unit(crossp(tangent, across)), hi.finish);
                vs.back().dist = {v.x, v.z, -v.y, -1};
            }
            if (i) {
                uint32_t k = base + 2 * i;
                ids.insert(ids.end(), {k - 2, k, k - 1, k - 1, k, k + 1});
            }
        }
    }
}
// Two cheeks of a countersunk screw meet a recessed slot floor.
void crestScrew(P p, float angle) {
    tube(p, p - Y * .017, .027, bronze, 36);
    tube(p - Y * .017, p - Y * .020, .027, brass, 36, .024);
    tube(p - Y * .020, p - Y * .021, .021, scale(bronze, .31f), 36);
    P along = X * cosf(angle) + Z * sinf(angle), side = crossp(along, Y);
    for (float sign : {-1.f, 1.f}) {
        auto edge = [&](int i, float radius, float depth) {
            float u = (i - 10) * .1f * acosf(.0018f / radius);
            return -Y * depth + radius * (along * sinf(u) + side * sign * cosf(u));
        };
        auto face = [&](P a, P b, P c, P d, Mat finish) {
            P n = unit(crossp(b - a, d - a));
            uint32_t k = vs.size();
            for (P v : {a, b, c, d}) {
                vertex(p + v, n, finish);
                vs.back().dist = {v.x, v.z, -v.y, -1};
            }
            ids.insert(ids.end(), {k, k + 1, k + 2, k, k + 2, k + 3});
        };
        auto foot = [&](int i) { return edge(i, .019, .0205); };
        auto rim = [&](int i) { return edge(i, .019, .025); };
        auto top = [&](int i) { return edge(i, .016, .027); };
        for (int i = 0; i < 20; i++) {
            face(foot(i), foot(i + 1), rim(i + 1), rim(i), bronze);
            face(rim(i), rim(i + 1), top(i + 1), top(i), gold);
        }
        face(foot(0), foot(20), rim(20), rim(0), bronze);
        face(rim(0), rim(20), top(20), top(0), brass);
        // Cap each side as a circular segment, leaving the slot open.
        uint32_t base = vs.size();
        for (int i = 0; i <= 20; i++) {
            P v = top(i);
            vertex(p + v, -Y, gold);
            vs.back().dist = {v.x, v.z, -v.y, -1};
            if (i > 1)
                ids.insert(ids.end(), {base, base + i - 1, base + i});
        }
    }
}
void gateway(float t) {
    tesserae();
    arch(O, .72, 2.287, 1.74, 1.371, 4.96);
    box(-Z * .082, 3.796, 1.487, .168, walnut);
    box(-Y * .683 - Z * .118, 3.827, 1.224, .239, bronze);
    for (int i = 0; i < 3; i++) {
        P h = -Z * (.276 + .103 * i) - Y * (1.059 + .195 * i);
        box(h, 2.475 + .128 * i, .569, .121, maple);
        box(h - Y * .283, 2.481 + .128 * i, .015, .021, gold);
    }
    for (int k : {-1, 1}) {
        P q = X * k * 1.244 - Y * .698;
        box(q + Z * 2.041, .445, .249, 4.082, ashlar);
        box(q + Z * 2.314, .462, .272, .052, maple);
        box(q + Z * 2.292, .474, .277, .017, gold);
        box(q + Z * 4.084, .474, .266, .038, maple);
        box(q + Z * 4.109, .452, .254, .017, gold);
        box(q + Z * .079, .474, .302, .158, bronze);
        foundry::pilaster(q);
        plaque(q - Y * .132 + Z * 1.051, .559);
        for (int j : {-1, 1})
            box(q + X * j * .212 - Y * .131 + Z * 2.07, .015, .014, 3.948, brass);
        P lamp = X * 1.36 * k - Y * 1.074;
        tube(lamp, lamp + Z * .875, .081, maple, 14, .073);
        tube(lamp + Z * .877, lamp + Z * .932, .097, bronze, 14);
        P globe = lamp + Z * 1.025;
        float warm = ramp(.792f, 1.011f, t);
        sphere(globe, .103, lit(.231f + 1.437f * warm), 16);
        ring(globe, .103, .013, .011, brass, 20);
        tube(globe + Z * .098, globe + Z * .132, .047, bronze, 12, .014);
        for (int i = 0; i < 4; i++) {
            P n = polar(i * PI * .5f + .371f);
            ring(globe, .104, .009, .008, bronze, 11, n, Z, -PI * .424, PI * .424);
        }
        tube(lamp, lamp + Z * .147, .114, bronze, 12, .089);
        ring(lamp + Z * .18, .083, .021, .024, gold, 16);
        box(X * 1.783 * k + Z * 1.782, .107, 1.114, 3.564, ashlar);
    }
    box(Z * 4.985, 3.013, 1.396, .093, ashlar);
    box(Z * 4.958, 3.502, 1.418, .031, maple);
    box(Z * 4.939, 3.496, 1.404, .014, gold);
    box(Z * 5.131, 2.107, 1.415, .243, ashlar);
    box(Z * 5.262, 2.114, 1.422, .024, gold);
    returnCurve(P{1.048, 0, 5.031}, .22, 1.388);
    returnCurve(P{1.837, 0, 2.927}, .514, .914);
    foundry::cornice();
    inscription();
    // Transverse joints between courses of cut stone.
    for (int j = 0; j < 4; j++)
        for (int sign : {-1, 1}) {
            float z = 4.864f - .327f * j;
            float inset = j == 3 ? 1.181f : 1.407f;
            box(X * sign * (inset + .158) - Y * .686 + Z * z, .308, .009, .008, scale(walnut, .83));
        }
    // The little fan over the arch is a working model of the bowl.
    // Each vane turns in a different plane under a single brass cap.
    P crest = P{0, -.725, 3.353};
    for (int j = -8; j <= 8; j++) {
        float open = contact(t + .023f, .492f, .027f);
        float theta = j * (.023f + .139f * open);
        P n = X * sinf(theta) + Z * cosf(theta), u = crossp(Y, n);
        P pin = crest - Y * (.0045f * (j + 8));
        Mat m = j % 2 ? brass : gold;
        m.glow = .17f * ramp(-.05f, .16f, t) * (1 - ramp(.45f, .71f, t));
        // One folded ridge per vane, entirely within its plane of travel.
        float length = j % 2 ? .319f : .353f;
        P toe = pin + n * .073, tip = pin + n * length;
        P l = toe - u * .011, r = toe + u * .011, top = tip + n * .019;
        P a = tip - u * .021, b = tip + u * .021;
        quad(l, toe - Y * .0035, tip - Y * .0035, a, m);
        quad(toe - Y * .0035, r, b, tip - Y * .0035, scale(m, .712));
        quad(a, tip - Y * .0035, b, top, brass);
        // Chased flutes on each leaf. The little enamel inset is compressed
        // behind its neighbour until the fan opens over the gateway.
        P bead = tip - n * .026 - Y * .004;
        tube(bead, bead - Y * .0027, .0127, bronze, 12, .0108);
        tube(bead - Y * .0027, bead - Y * .0033, .0088, j % 2 ? patina : milk, 14, .0077);
        for (int side : {-1, 1}) {
            P shoulder = toe + u * (side * .0078f) + n * .058f - Y * .0028;
            P finial = bead + u * (side * .014f) - n * .019f;
            tube(shoulder, finial, .0012, gold, 5, .0017);
        }
    }
    P cap = crest - Y * .093;
    ring(cap, .122, .039, .027, gold, 24, X, Z, 0, PI);
    tube(crest + Y * .043, cap + Y * .002, .08, bronze, 160);
    crestCollar(cap);
    box(crest - Y * .018, .763, .132, .032, bronze);
    box(crest - Y * .049 - Z * .032, .638, .077, .043, brass);
    box(crest - Y * .046 - Z * .071, .488, .068, .046, bronze);
    for (int k : {-1, 1}) {
        P p = crest + X * (k * .354) - Y * .071;
        crestScrew(p, k < 0 ? .63f : -.34f);
    }
    const Mat ink = {{.006, .091, .119}, .54, .154, 0, 216};
    // A sunstone held in the bezel by the five brass crimping tabs.
    tube(cap - Y * .037, cap - Y * .041, .029, ink, 36, .026);
    sphere(cap - Y * .04, .024, ink, 32, P{1, .393, 1});
    for (int j = 0; j < 5; j++) {
        P n = X * cosf(tau * j / 5) + Z * sinf(tau * j / 5);
        sphere(cap - Y * .042 + n * .025, .0034, gold, 8);
    }
    for (int i = 0; i < 25; i++) {
        float v = (i + .5f) * PI / 25;
        P n = X * cosf(v) + Z * sinf(v);
        tube(cap - Y * .014 + n * .106, cap - Y * .014 + n * (i % 3 == 0 ? .137 : .123), .0019, bronze,
             6);
    }
    for (int side : {-1, 1}) {
        P leaf = crest - Y * .089 + X * side * .229;
        box(leaf, .175, .009, .019, ink);
        for (int v = -3; v <= 3; v++) {
            P e = leaf - Y * .005 + X * v * .024;
            box(e, .003, .003, .018, gold);
        }
    }
}
void wings(float t) {
    for (int k : {-1, 1})
        for (int j = 0; j < 7; j++) {
            float angle = k * (j + .5) * .087;
            P p = X * k * (1.834 + 15.41 * sinf(abs(angle))) + Y * (15.41 * (1 - cosf(angle)));
            size_t start = vs.size();
            arch(p, .467, 1.342, .682, .988, 2.885);
            box(p - Z * .076, 1.442, 1.099, .163, walnut);
            box(p - Y * .547 - Z * .054, 1.422, .057, .043, brass);
            block(p - Y * .438 - Z * 1.127, X * .211, Y * .202, Z * 1.99, bronze);
            block(p - Y * .542 - Z * 1.118, X * .107, Y * .051, Z * 1.986, gold);
            for (int i = 0; i < 3; i++)
                box(p + Z * (2.847 + i * .031), 1.369, 1.028 + .022 * i, .036, i == 1 ? brass : ashlar);
            for (int i = 0; i < 5; i++)
                box(p - Y * .499 + Z * (2.018 + .159 * i), 1.343, .008, .006, scale(maple, .599));
            plaque(p + X * k * .673 - Y * .504 + Z * .58, .341);
            box(p - Y * .501 + Z * 2.276, 1.353, .031, .033, maple);
            box(p - Y * .522 + Z * 2.244, 1.353, .014, .011, gold);
            // The castings tip up in pairs before their staffs telescope.
            float startAt = .031f + .109f * j + (k > 0 ? .022f : 0.f);
            float seat = contact(t - startAt, .714, .014);
            float mast = contact(t - startAt - .434, .447, .026);
            P flag = p + X * k * .661 + Z * 2.935;
            tube(flag - Z * .017, flag + Z * .063, .057, bronze, 12, .034);
            size_t flags = vs.size();
            tube(flag, flag + Z * 1.161, .016, bronze, 8, .01);
            sphere(flag + Z * 1.166, .026, gold, 10);
            for (int h = 0; h < 3; h++)
                tube(flag + Z * (.06 + h * .512), flag + Z * (.108 + h * .512), .024, gold, 9, .021);
            // Each staff pulls the leading selvage first. The tip catches up in
            // the same breeze as the flame, with slack towards the lower corner.
            auto corner = [&](int i, int j) {
                float u = i / 12.f, v = j * .25f;
                float wave = 7.973f * u - 5.824f * t - j * .213f + .867f * p.x;
                float spread = .039f + .961f * ramp(0, .462f, t - startAt - .421f - .041f * u);
                float reach = .55f * spread * u;
                return flag +
                       Z * (1.112f - .267f * v +
                            u * (.047f * sinf(wave + .567f) - .086f * (1 - .356f * v))) +
                       X * reach +
                       Y * (u * spread * (.102f * sinf(wave) + .053f * cosf(3.8f * t + j * .62f)));
            };
            for (int i = 0; i < 12; i++)
                for (int j = 0; j < 4; j++) {
                    Mat cloth = i == 0              ? gold
                                : (j == 3 && i < 9) ? scale(ashlar, .81f)
                                                    : (k < 0 ? crimson : patina);
                    quad(corner(i, j), corner(i + 1, j), corner(i + 1, j + 1), corner(i, j + 1),
                         scale(cloth, .967 + .22 * randf(131 + j + 61 * i)));
                }
            for (size_t i = flags; i < vs.size(); i++)
                vs[i].p.z = flag.z + (vs[i].p.z - flag.z) * (.018f + .982f * mast);
            if (j == 6) {
                P end = p + X * k * 1.47;
                box(end + Z * 1.498, 1.573, 1.091, 3.063, maple);
                for (int n = 0; n < 3; n++)
                    box(end + Z * (3.05 + .079 * n), 1.702 - .106 * n, 1.241 - .062 * n, .081,
                        n == 1 ? gold : bronze);
                plaque(end - Y * .556 + Z * 1.85, .86);
            }
            civicworks::pivot(start, p, X, 1.543f * (1 - seat));
            for (size_t i = start; i < vs.size(); i++)
                vs[i].p.z -= .491f * (1 - seat);
            for (int side : {-1, 1}) {
                P a = p + X * side * .584 - Y * .493;
                tube(a - X * .109, a + X * .109, .087, bronze, 16);
                tube(a - X * .063, a + X * .063, .093, gold, 12);
                box(a - Z * .077, .263, .222, .159, walnut);
            }
            civicworks::pivot(start, p, Z, angle);
        }
}
P torch(float t) {
    P b = Z * 5.264;
    box(b + Z * .124, 1.159, .906, .246, maple);
    box(b + Z * .261, .823, .783, .076, ashlar);
    box(b + Z * .352, .625, .663, .118, ashlar);
    tube(b + Z * .412, b + Z * 1.923, .253, maple, 16, .168);
    for (int j = 0; j < 16; j++) {
        P u = polar((j + .5) * tau / 16), v = crossp(Z, u);
        P foot = b + Z * .417 + u * .262, top = b + Z * 1.898 + u * .177;
        quad(foot - v * .038, foot + v * .038, top + v * .026, top - v * .026, ashlar);
        tube(foot, top, .021, j % 4 ? milk : gold, 6, .012);
        tube(foot - v * .035, top - v * .024, .01, bronze, 6, .007);
    }
    P stem = b + Z * 1.874;
    tube(stem, stem + Z * .067, .208, bronze, 32, .174);
    tube(stem + Z * .067, stem + Z * .546, .17, patina, 36, .196);
    for (int j = 0; j < 60; j++) {
        P u = polar(j * tau / 60);
        tube(stem + u * .193 + Z * .505, stem + u * .194 + Z * .518, .0045, gold, 5);
    }
    for (int j = 0; j < 18; j++) {
        P n = polar(j * tau / 18);
        tube(stem + n * .172 + Z * .071, stem + n * .197 + Z * .548, .009, bronze, 6);
    }
    for (int j = 0; j < 3; j++)
        tube(stem + Z * (.048 + .023 * j), stem + Z * (.065 + .023 * j), .184, j == 1 ? gold : bronze,
             32);
    tube(stem + Z * .53, stem + Z * .616, .202, bronze, 36, .261);
    tube(stem + Z * .615, stem + Z * .687, .261, patina, 36, .287);
    ring(stem + Z * .679, .276, .034, .031, gold, 44);
    foundry::burner(stem);
    P ember = stem + Z * .692;
    // Folded gold tongues around a warm opal wick.
    float kindle = ramp(1.327, 1.538, t);
    if (kindle < .001)
        return ember;
    sphere(ember + Z * .037, .196 * kindle, lit(7.18), 32, P{1, .952f, 1.226f});
    for (int i = 0; i < 14; i++) {
        P n = polar(tau * i / 14), v = crossp(Z, n);
        float phase = t * 4.189 + 2.323 * i;
        float height = (.473 + .242 * randf(321 + i) + .096 * sinf(phase)) *
                       (1 + .51 * expf(-powf((t - 1.574) * 8, 2)));
        auto curve = [&](float u) {
            return ember + n * (.149 - .076 * u) * kindle + Z * u * height * kindle +
                   X * u * (.039 + .061 * sinf(phase + u * 3.4)) + Y * (.043 * u * cosf(phase + 2 * u));
        };
        auto breadth = [kindle](float u) {
            return .001f + kindle * .062f * (1 - u * u) * (.852f + .4f * sinf(PI * u));
        };
        for (int j = 0; j < 9; j++) {
            float a = j / 9.f, b = (j + 1) / 9.f;
            P l = curve(a), r = curve(b);
            P d = v * breadth(a), e = v * breadth(b);
            P ridge = l + n * breadth(a) * .44, tip = r + n * breadth(b) * .44;
            quad(l - d, ridge, tip, r - e, lit(3.271 - 2.42 * a));
            quad(l + d, ridge, tip, r + e, Mat{{1, .684, .282}, .17, .274, 2.434f - 1.71f * a});
        }
    }
    return ember;
}

// Looking through the east gate, with the south press gallery at our left.
const P center = Y * 18.764;
P rim(float angle, float layer, float z) {
    // A rounded rectangle at field level leaves an actual running lane
    // beyond both end zones. The existing upper concourse is elliptical.
    float x = sinf(angle), y = -cosf(angle);
    float f = powf(abs(x * x * x) + abs(y * y * y), -1.f / 3);
    return center + P{(9.31f * f * (1 - layer) + 17.341f * layer) * x,
                      (13.17f * f * (1 - layer) + 20.126f * layer) * y, z};
}
constexpr int banks = 16;
const float bankPitch = (PI - .763f) / banks, bankPeriod = .1152f;
float trip(int side) {
    return 1.796f + (side > 0 ? .027f : 0.f);
}
#include "esplanade.h"
void apron(float t) {
    Promenade::make(t);
    // East forecourt apron and the old brick walkway.
    for (int i = -17; i <= 17; i++) {
        P p = P{.913f * i, -1.892f + (.0235f * i * i), -.156};
        box(p, .908, 4.06, .113, i % 2 ? scale(maple, .34) : scale(maple, .38));
        box(p - Y * 1.907 + Z * .063, .909, .035, .022, gold);
        if (abs(i) < 13 && i % 3 == 0) {
            P q = p - Y * 1.647 + Z * .063;
            tube(q, q + Z * .044, .158, bronze, 12);
            tube(q + Z * .044, q + Z * .173, .103, patina, 14, .064);
            sphere(q + Z * .193, .076, lit(.494 + 1.116 * ramp(1.46, 1.99, t)), 10);
        }
    }
    for (int k : {-1, 1})
        for (int j = 0; j < 9; j++) {
            P p = P{k * (12.674f + 1.224f * j), 2.75f * j - 3.371f, -.123};
            box(p, .889, .889, .132, bronze);
            palm(p, 2.491 + 1.434 * randf(3127 + j + 21 * k), j * 13 + k);
            tube(p + Y * 1.07, p + Y * 1.07 + Z * 1.834, .039, brass, 8);
            sphere(p + Y * 1.07 + Z * 1.854, .126, lit(1.07), 10);
        }
    // The same curbs and double row of palms follow the field onto the large map.
    for (int side : {-1, 1})
        for (int j = 0; j < 26; j++) {
            P p = {side * 23.36f, 1.642f * j - 4.f, -.189f};
            box(p, .916, 1.639, .215, scale(ashlar, .341));
            box(p - X * .43 * side + Z * .107, .041, 1.641, .046, bronze);
            if (j % 4 == 2)
                palm(p, 2.5 + 2.33 * randf(j * 711 + side), j * 7 + side);
        }
}
#include "parkmuseums.h"
void gardens(float t) {
    museums(t);
    t = 3.57f + (t - 5.174f) * 1.275f;
    float open = ramp(3.57, 4.625, t);
    if (open <= 0)
        return;
    Mat hedge = {{.067, .235, .134}, .08, .73};
    P hub = {31.14, 6.88, -.09};
    float path = ramp(3.59, 4.904, t);
    box(hub - Z * .119, 12.36 * path, 15.97 * path, .291, scale(maple, .47));
    // Four gravel walks part the beds. The branches are inlaid before
    // the first row of flowers is lifted off the garden floor.
    for (int k = 0; k < 4; k++) {
        P r = polar(k * PI * .5);
        float reach = (k % 2 ? 7.87 : 6.13) * path;
        block(hub + r * reach * .5 + Z * .046, r * reach, crossp(Z, r) * .316, Z * .037, ashlar);
    }
    for (int i = 0; i < 12; i++) {
        P x = polar((i + .5) * PI / 6), y = crossp(Z, x);
        for (int j = 0; j < 3; j++) {
            float g = contact(t - 3.755 - .205 * j - .037 * (i % 3), .572, .015);
            if (g < .001f)
                continue;
            P m = hub + x * (2.37 + j * 1.181);
            P hinge = m - x * .493;
            tube(hinge - y * .39, hinge + y * .39, .066, brass, 8);
            size_t first = vs.size();
            block(m + Z * .083, x * .986, y * (.918 + j * .556), Z * .139, scale(brass, .53));
            block(m + Z * .219, x * .92, y * (.894 + j * .531), Z * .191, hedge);
            for (int k = 0; k < 7; k++) {
                P p = m + Z * .337 + x * (randf(k + 144 * i + 39 * j) - .5) * .79 +
                      y * (randf(k + 201 * i + 57 * j) - .5) * (.743 + j * .431);
                float bloom = ramp(3.988 + .216 * j + .03 * k, 4.514 + .216 * j + .03 * k, t);
                if (bloom > .001) {
                    Mat petal = k % 3 == 0 ? milk : k % 2 ? crimson : scale(red, .9);
                    petal.glow = .657f * bloom;
                    sphere(p, .132f * bloom, petal, 8);
                }
            }
            // Three concentric ranks tip down around transverse pins.
            civicworks::pivot(first, hinge, y, 1.57f * (1 - g));
        }
    }
    size_t water = vs.size();
    tube(hub, hub + Z * .179, 1.55, ashlar, 36);
    tube(hub + Z * .181, hub + Z * .192, 1.398, patina, 36);
    tube(hub + Z * .197, hub + Z * .707, .473, bronze, 16, .212);
    tube(hub + Z * .708, hub + Z * .838, .351, brass, 24, .671);
    float spray = ramp(4.271, 5.011, t);
    for (int k = 0; k < 12 && spray > .001; k++) {
        P r = polar(k * PI / 6);
        P last = hub + Z * .859;
        for (int j = 1; j <= 12; j++) {
            float u = j / 12.f;
            P v = hub + r * u * 1.239 + Z * (.859 + u * (1.922 - 2.566 * u));
            tube(last, v, .019, lit(.76), 5);
            last = v;
        }
    }
    for (; water < vs.size(); water++) {
        V &v = vs[water];
        v.p.z -= 1.753 * (1 - open);
        if (v.m.z > 0 && v.p.z > hub.z + .845f)
            v.p.z = hub.z + .845f + (v.p.z - hub.z - .845f) * spray;
    }
    for (int j = 0; j < 7; j++) {
        P p = P{26.15f + j * 1.188f, 37.779f, float(-.079 - 4.4 * (1 - ramp(3.57, 4.51, t - .057 * j)))};
        palm(p, 2.42 + randf(j) * 1.04, 512 + j);
    }
}
void westside(float t) {
    float settle = ramp(7.51, 9.07, t);
    if (settle == 1)
        return;
    // Two ranks per block, built around a back alley. The wider avenues
    // line up across several blocks. Every street has its own parcel rhythm.
    Promenade::boulevard(t);

    // The low reverse angle from the field sees over the south gallery.
    // Carry the same parcels round the corner, across the swim stadium.
    // Cull those blocks at the two hard cuts, outside this shutter range.
    int firstRow = (displayGate >= 51 && displayGate < 96) ? -18 : 0;
    for (int row = firstRow; row < 12; row++)
        for (int local = -7; local <= (row < 0 ? -3 : 7); local++) {
            bool south = row < 0;
            int j = south ? -1 - row : row;
            int seed = 441 * j + 19 * local + (south ? 9601 : 0);
            float offset = local * 22.64f + (south ? 14.96f : 4.68f) + floorf(j / 3.f) * 1.91f;
            // Retreat from the outside in. Individual blocks become engraving
            // as the lens rises. Keep the first two rows long enough to carry
            // the geometry through the change from studio to atlas.
            float distance = .56f * abs(offset) / 166 + .44f * j / 11.f;
            float early = 2.274f * distance + .34f * randf(seed);
            float drop = ramp(7.51f - early, 9.07f - early, t);
            if (drop == 1)
                continue;
            float bed = -.108f - 8.51f * drop;
            P base = {offset, south ? 46.36f - 9.42f * j : 57.72f + 9.42f * j, bed};
            Mat sidewalk = scale(ashlar, .126 + .081 * randf(seed));
            box(base - Z * .082, 20.88, 7.645, .195, sidewalk);
            box(base + Z * .027, 20.43, 7.13, .033, scale(patina, .205));
            for (int edge : {-1, 1}) {
                box(base + Y * edge * 3.788 + Z * .022, 20.811, .062, .028, scale(brass, .39));
                box(base + X * edge * 10.415 + Z * .022, .061, 7.505, .028, scale(brass, .39));
            }
            if ((j == 0 && (local == 1 || local == -2)) || (j == 2 && local == -1) ||
                (j == 1 && local == 0)) {
                Promenade::frontage(base, local > 0 || j == 2);
                continue;
            }
            for (int side : {-1, 1}) {
                int lots = randf(seed + side * 241) < .52f ? 5 : 6;
                float pitch = 20.11f / lots;
                for (int i = 0; i < lots; i++) {
                    int n = 7301 * j + 263 * local + 57 * side + i + (south ? 102413 : 0);
                    P foot = base + X * ((i + .5f - lots * .5f) * pitch + .389f * (randf(n) - .5f)) +
                             Y * (side * 1.784f + .431f * (randf(n + 361) - .5f)) - Z * .152;
                    float h = (.716f + randf(341 + n) * .741f) * (.843f + .353f * randf(seed - 342));
                    float type = randf(n + 378);
                    if (type < .272f || randf(seed + 33) < .139f) {
                        if (type < .092f)
                            palm(foot, 2.172 + randf(n * 11) * 3.311, n + 719);
                        else if (j < 6) {
                            float peak = .971 + .873 * randf(n + 17);
                            tube(foot, foot + Z * peak, .083, walnut, 6);
                            for (int k = 0; k < 3; k++) {
                                P bud =
                                    foot + Z * (peak - .231 * randf(n + k)) + polar(k * 2.09 + n) * .359;
                                sphere(bud, .564 + .264 * randf(n + 48 * k),
                                       scale(green, .153 + .44 * randf(n + 12 * k)), 6, P{1, 1, 1.18});
                            }
                        }
                        continue;
                    }
                    size_t parcel = vs.size();
                    Mat wall = scale(n % 3 == 0 ? maple : ashlar, .178 + .306 * randf(n));
                    Mat clay = scale(n % 4 == 0   ? patina
                                     : n % 4 == 1 ? crimson
                                                  : walnut,
                                     .388 + .388 * randf(n + 18));
                    if (type > .824f && j < 7) {
                        // A two-storey courtyard with an inset stair and a tiled west wing.
                        float cornice = h * 1.683;
                        box(foot + Y * .617 + Z * cornice * .5, 2.63, 1.01, cornice, wall);
                        box(foot + Y * .617 + Z * cornice, 2.718, 1.082, .118, clay);
                        for (int sign : {-1, 1}) {
                            P arm = foot + X * sign * .927 - Y * .504;
                            box(arm + Z * cornice * .5, .776, 1.36, cornice, wall);
                            box(arm + Z * cornice, .881, 1.437, .137, clay);
                            for (int floor = 0; floor < 2; floor++) {
                                P window = arm - Y * .692 + Z * (cornice * (.301 + .441 * floor));
                                box(window, .467, .032, .343,
                                    randf(n * 31 + floor + sign) > .883f ? lit(.366) : patina);
                                box(window - Z * .185, .613, .133, .055, bronze);
                            }
                        }
                        box(foot + Y * .095 + Z * .465, .655, .106, .882, patina);
                        box(foot - Y * .661 + Z * .212, .556, 1.429, .078, scale(ashlar, .558));
                    } else if (type < .593) {
                        box(foot + Z * h * .5, 1.93, 2.06, h, wall);
                        P ridge = foot + Z * (h + .413);
                        for (int side : {-1, 1}) {
                            P eave = foot + X * (1.092 * side) + Z * h;
                            block((ridge + eave) * .5, eave - ridge, Y * 2.264, Z * .087, clay);
                            for (float face : {-1.f, 1.f}) {
                                P edge = Y * face * 1.031;
                                quad(ridge + edge, eave + edge, foot + Z * h + edge, foot + Z * h + edge,
                                     wall);
                            }
                            box(foot + X * side * .52 - Y * 1.043 + Z * h * .59, .35, .04, .361,
                                randf(n + side) > .78 ? lit(.676) : patina);
                        }
                        box(foot - Y * 1.128 + Z * h * .788, 1.39, .431, .084, clay);
                        box(foot + X * .646 + Y * .461 + Z * (h + .211), .173, .214, .662, wall);
                    } else {
                        float high = h * (type > .915 ? 1.89f : 1.17f);
                        box(foot + Z * high * .5, 2.274, 1.736, high, wall);
                        box(foot + Z * high, 2.362, 1.822, .083, clay);
                        if (type > .915)
                            box(foot + X * .411 + Z * (high + .119), .71, .756, .288, wall);
                        else
                            box(foot - Y * .954 + Z * high * .66, 2.28, .363, .112, clay);
                        for (int side : {-1, 1})
                            for (int row = 0; row < (type > .915 ? 2 : 1); row++)
                                box(foot + X * side * .564 - Y * .884 +
                                        Z * high * (type > .915 ? .313 + .415 * row : .41),
                                    .788, .046, .28,
                                    randf(n + side * 12 + row) > .81 ? lit(.43) : patina);
                    }
                    // The far rank faces the next street. Both roofs have a closed gable.
                    if (side > 0)
                        civicworks::pivot(parcel, foot, Z, PI);
                }
            }
        }
}
void exterior(float t) {
    box(center - Z * .712, 625, 625, 1.147, scale(walnut, .609));
    apron(t);
    gardens(t);
    westside(t);
}
void field(float t) {
    // The field and the service apron share an inlaid perimeter. The east
    // throat stays open, with the central aisle through to the peristyle.
    const Mat grass = {{.038, .182, .138}, .197, .432};
    for (int k = 0; k < 112; k++) {
        float a = tau * k / 112, b = tau * (k + 1) / 112;
        auto turf = [&](float angle, float across, float along) {
            float s = sinf(angle), c = -cosf(angle);
            float r = powf(abs(s * s * s) + abs(c * c * c), -1.f / 3);
            return center + P{across * r * s, along * r * c, .017};
        };
        P u = turf(a, 7.31, 11.572), v = turf(b, 7.31, 11.572);
        P p = rim(a, -.004, .037), q = rim(b, -.004, .037);
        quad(u, v, mixp(v, center, .67), mixp(u, center, .67), grass);
        quad(p, q, v, u, k % 2 ? scale(patina, 1.328) : scale(patina, 1.569));
        beam(u + Z * .01, v + Z * .01, .058, .027, brass);
        beam(p, q, .093, .089, bronze);
        if (min(a, tau - b) > .69f) {
            P r = rim(a, 1.005, -.102), s = rim(b, 1.005, -.102);
            quad(p, q, s, r, k % 2 ? scale(walnut, .811) : scale(walnut, .727));
            // Before their shutters rise the bays read as routed slots. These
            // light strokes belong to the veneer, flush with the sliding covers.
            for (float f : {.155f, .823f}) {
                P u = mixp(p, r, f) + Z * .008, v = mixp(q, s, f) + Z * .008;
                beam(u, v, .085, .013, scale(ashlar, .424));
            }
            beam(r, s, .129, .084, brass);
            if (k % 2 == 0)
                beam(p, r, .094, .019, brass);
        }
    }
    for (int k = -10; k <= 10; k++) {
        float z = -.084;
        P p = {k * .483f, .99f, z}, q = p + Y * (6.612f + .129f * abs(k));
        beam(p, q, .473, .156, k % 2 ? scale(maple, .53) : scale(maple, .47));
        if (abs(k) == 10)
            beam(p + Z * .091, q + Z * .091, .094, .041, gold);
    }
    for (int k : {-1, 1}) {
        for (int i : {-1, 0, 1}) {
            P bench = center + X * 6.167 * k + Y * i * 2.636;
            box(bench + Z * .088, .383, 2.386, .201, bronze);
            box(bench + Z * .212, .432, 2.476, .083, maple);
            box(bench + Z * .266, .396, 2.313, .043, crimson);
        }
        for (int i = -6; i <= 6; i++) {
            P wall = center + X * k * 6.983 + Y * i * .943;
            box(wall + Z * .13, .124, .917, .239, patina);
            box(wall + Z * .26, .142, .939, .042, gold);
        }
    }
    for (int i = -4; i < 5; i++)
        box(center + Y * i * 1.784 + Z * .057, 9.05, 1.77, .037, scale(grass, (i % 2) ? .87f : 1.143f));
    for (int i = -49; i <= 49; i++)
        if (i % 10 != 0)
            for (int k : {-1, 1}) {
                P hash = center + X * k * 1.138 + Y * i * .1784 + Z * .093;
                box(hash, .149, .036, .016, ashlar);
                box(hash + X * k * 3.142, .129, .036, .016, ashlar);
            }
    // First light at the center of the field, in the same motif as the pylon.
    P mark = center + Z * .113;
    float show = contact(t - 2.121, .422, .019);
    tube(mark - Z * .123, mark + Z * .031, 1.16, crimson, 44);
    ring(mark + Z * .061, 1.131, .062, .059, gold, 52);
    ring(mark + Z * .069, .976, .024, .043, maple, 42);
    for (int i = 0; i < 24; i++) {
        P d = polar(tau * i / 24), v = crossp(Z, d), c = mark + Z * .082;
        quad(c + d * .334 - v * .077, c + d * (i % 2 ? .697 : .884), c + d * .334 + v * .077,
             c + d * .236, gold);
    }
    tube(mark + Z * .053, mark + Z * .122, .314, gold, 22);
    sphere(mark + Z * .124, .224, lit(.536 + 3.2 * show * (1 - ramp(2.633, 3.429, t))), 14,
           P{1, 1, .371});
    for (int j = -4; j <= 4; j++)
        box(center + Y * j * 1.784 + Z * .085, 9, .106, .034, ashlar);
    for (int j : {-1, 1}) {
        box(center + X * j * 4.512 + Z * .081, .066, 21.37, .024, ashlar);
        box(center + Y * j * 9.813 + Z * .091, 9, 1.784, .019, crimson);
        float pole = contact(t - 2.31, .621, .027);
        P post = center + Y * j * 10.682 + Z * (.087 - 1.834 * (1 - pole));
        tube(post, post + Z * .617, .039, gold, 8);
        tube(post + Z * .617 - X * .481, post + Z * .617 + X * .481, .025, gold, 8);
        for (int n : {-1, 1}) {
            P bar = post + Z * .617 + X * n * .482;
            tube(bar, bar + Z * 1.073, .022, gold, 8);
        }
    }
}
void gallery(float t) {
    // Scholarship Tower. Two runners lift a stack of thin decks outside
    // the sweep of the seats. The rooms open from the bottom up, then
    // the carriage slides in over the rim as the last bank seats itself.
    if (t < 2.29f)
        return;
    const Mat glazing = {{.042, .161, .204}, .53, .215, .127}, frame = {{.879, .754, .533}, .22, .345},
              shadow = {{.041, .026, .023}, .32, .376};
    float lift = contact(t - 2.29, .761, .011);
    float push = contact(t - 3.679, .608, .009);
    // Clear the aisle finials before the carriage rolls over them.
    float z = -1.52f + 6.796f * lift + .194f * ramp(3.412, 3.671, t);
    float run = 3.686f * push;
    float x = -18.462f + run;
    float h[4] = {z};
    for (int k = 0; k < 3; k++)
        h[k + 1] = h[k] + .221f + .577f * contact(t - 2.625 - .135 * k, .415, .013);
    for (int sign : {-1, 1}) {
        P base = center - X * 18.834 + Y * (sign * 4.15f);
        if (z > .21f) {
            // Recessed stair cores rise with the carriage. The telescoping
            // brass ram bears on the front of each core, clear of the seats.
            P core = base - X * 1.066;
            float height = z - .123f;
            box(core + Z * (.5f * height), 1.38, 1.741, height, scale(maple, .623));
            box(core + X * .709 + Z * (.5f * height), .061, 1.607, height, patina);
            for (int flank : {-1, 1}) {
                P rib = core + Y * flank * .782;
                box(rib + X * .768 + Z * (.5f * height), .191, .128, height, frame);
                box(rib - X * .625 + Z * (.5f * height), .153, .167, height, bronze);
            }
            for (int n = 0; n < 4; n++) {
                P landing = core + Z * (height - .18f - 1.25f * n);
                box(landing, 1.531, 1.904, .099, bronze);
                box(landing + X * .775, .038, 1.802, .038, gold);
            }
            P stay = core - X * .144 - Y * (sign * .858f);
            // Paired shoes bear against the rear rail, leaving a central gap
            // between the two inner pivots, even on the first inch of travel.
            P toe = stay - Z * .329, head = stay - Y * (sign * 3.092f) + Z * (z - .241f);
            if (sign > 0) {
                P sill = stay - Y * 3.292 - X * .223 + Z * (z - .183);
                box(sill, .116, 6.692, .223, patina);
                box(sill + X * .057 - Z * .108, .039, 6.707, .044, brass);
            }
            foundry::scissors(toe, head);
            P axle = base + Z * (z - .186);
            tube(base - Z * .16, base + Z * (z * .61), .235, bronze, 14);
            tube(base + Z * (z * .58), axle, .157, brass, 12);
            tube(base + Z * (z * .56), base + Z * (z * .61), .254, gold, 14);
            tube(base + Z * (z * .542), base + Z * (z * .56), .278, patina, 16, .265);
            tube(base + Z * (z * .608), base + Z * (z * .624), .207, bronze, 16, .177);
            for (int n = 0; n < 4; n++) {
                P a = base + Z * (z * (.114 + .104 * n));
                tube(a, a + Z * (z * .019), .245, brass, 16, .239);
            }
            box(axle + X * run * .5, .615 + run, .328, .226, patina);
            tube(axle + X * run - Y * .226, axle + X * run + Y * .226, .129, brass, 12);
        }
    }
    // Eight short chords carry the shallow arc of the upper press level.
    // Its two lower balconies step out toward the field. The club seats
    // sit behind the middle lip, in the shade of the projecting glass.
    constexpr int spans = 8;
    auto front = [&](int i, int deck) {
        float y = (i - 4) * 1.60f;
        return center + P{x + .016f * y * y - (deck == 0 ? .17f : deck == 1 ? .09f : 0.f), y, h[deck]};
    };
    for (int k = 0; k < 4; k++) {
        for (int i = 0; i < spans; i++) {
            P a = front(i, k), b = front(i + 1, k), p = (a + b) * .5;
            P v = b - a;
            // Oblique ends meet at a common transverse cut.
            block(p - X * 1.234, X * 2.468, v, Z * .152, frame);
            block(p + X * .025 - Z * .044, X * .053, v, Z * .037, gold);
            block(p - X * 1.212 + Z * .085, X * 2.404, v, Z * .023, k == 3 ? walnut : bronze);
            if (k == 3)
                continue;
            Mat strip = crimson;
            strip.glow = .071 + .58 * ramp(3.041 + .019 * (7 - i), 3.146 + .019 * (7 - i), t);
            if (k == 0)
                block(p + X * .061 + Z * .022, X * .025, v, Z * .089, strip);
            float gap = h[k + 1] - h[k] - .16f;
            float light = ramp(2.941 + .021 * (7 - i) + .037 * k, 3.147 + .021 * (7 - i) + .037 * k, t);
            P mid = p + Z * (gap * .5 + .077);
            block(mid - X * 1.645, X * 1.47, v, Z * gap, shadow);
            for (int j = 0; j < 4; j++) {
                P q = mid + v * ((j - 1.5f) / 4);
                float warmth = randf(41 * i + 11 * j + 93 * k);
                Mat pane =
                    k == 2 ? scale(glazing, .86 + .49 * warmth) : scale(patina, .57 + .61 * warmth);
                if (warmth > .67 && (k != 2 || i == 3 || i == 4)) {
                    pane.c = mixp(pane.c, P{1, .485, .135}, light * .67);
                    pane.glow = light * (.266 + .622 * warmth);
                }
                P glass = q - X * (k == 2 ? .124 : .657);
                block(glass, X * .059, v * .251, Z * gap, pane);
                block(glass + v * .12 + X * .057, X * .083, v * .019, Z * gap, bronze);
                if (k == 1) {
                    block(q - X * .368 - Z * (gap * .18), X * .195, v * .223, Z * (gap * .285f),
                          crimson);
                    block(q - X * .451, X * .052, v * .224, Z * (gap * .462f), scale(crimson, 1.57));
                }
            }
            for (int end : {-1, 1})
                if ((end == -1 && i == 0) || (end == 1 && i == spans - 1)) {
                    P flank = mid + v * (end * .498f);
                    // Glazed returns turn with the same chord as the balcony.
                    for (int j = 0; j < 5; j++) {
                        P lite = flank - X * (.309 + .471 * j);
                        block(lite, X * .469, v * .017, Z * gap,
                              scale(glazing, .73 + .44 * randf(j * 43 + k)));
                    }
                    block(flank - X * 1.248 + Z * (gap * .21), X * 2.402, v * .029, Z * (gap * .047),
                          brass);
                    for (int j = 0; j <= 5; j++)
                        block(flank - X * (.074 + .471 * j), X * .051, v * .043, Z * gap, brass);
                }
            block(mid - X * .136 - v * .485, X * .122, v * .036, Z * gap, k == 2 ? bronze : frame);
            if (k < 2) {
                // Short stanchions sit on the moving balcony, below the trip rail.
                for (int post = -1; post <= 1; post++) {
                    P start = mid - X * .038 + v * (post * .274);
                    block(start - Z * (gap * .353), X * .065, v * .029, Z * (gap * .32), bronze);
                }
                block(mid - X * .037 - Z * (gap * .316), X * .046, v, Z * (gap * .177), patina);
                block(mid - X * .037 - Z * (gap * .215), X * .052, v, Z * .023, brass);
                block(mid - X * .038 - Z * (gap * .276), X * .071, v, Z * (gap * .044),
                      scale(maple, .81));
            }
        }
    }
    // The service terrace telescopes out of the rear fascia. It keeps
    // the stair cores connected to the press level as it rolls forward.
    float depth = run - 1.12f;
    if (depth > .004f)
        for (int i = 0; i < spans; i++) {
            P a = front(i, 3), b = front(i + 1, 3), v = b - a;
            P mid = (a + b) * .5 - X * (2.468 + .5 * depth);
            block(mid - Z * .034, X * depth, v, Z * .119, maple);
            block(mid + Z * .034, X * depth, v, Z * .028, walnut);
            block(mid - X * (depth * .5), X * .093, v, Z * .161, bronze);
            block(mid - v * .481 + Z * .061, X * depth, v * .021, Z * .038, brass);
            P foot = mid - X * (depth * .5 - .069) - Z * .094;
            block(foot - Z * ((h[3] - h[0]) * .5), X * .115, v * .056, Z * (h[3] - h[0]), bronze);
            block(foot - Z * (h[3] - h[0]) + X * depth * .5, X * depth, v, Z * .152, maple);
        }
    // Low louvred shade across the club terrace. The two banks of lamps
    // lie face up in their recesses until the top floor is open.
    float open = contact(t - 3.044, .301, .017);
    for (int i = 0; i < spans; i++) {
        P a = front(i, 3), b = front(i + 1, 3), v = b - a, p = (a + b) * .5;
        P post = a - X * 1.22 + Z * .101;
        float reach = .077f + .348f * open;
        for (int end : {-1, 1}) {
            if (end == 1 && i != spans - 1)
                continue;
            P foot = post + (end == 1 ? v : O);
            tube(foot, foot + Z * reach, .042, bronze, 8);
        }
        P canopy = p - X * 1.45 + Z * (reach + .101);
        block(canopy, X * 1.079, v, Z * .057, maple);
        block(canopy + X * .541, X * .054, v, Z * .077, brass);
        for (int n = -2; n <= 2; n++)
            block(canopy + X * (n * .21) + Z * .044, X * .039, v, Z * .033, bronze);
    }
    for (int sign : {-1, 1}) {
        float angle = contact(t - 3.012 - .039 * sign, .293, .022);
        for (int i = (sign < 0 ? 1 : 5); i < (sign < 0 ? 3 : 7); i++) {
            P a = front(i, 3), b = front(i + 1, 3), v = b - a;
            P pin = (a + b) * .5 - X * .259 + Z * .173;
            tube(pin - v * .5, pin + v * .5, .078, bronze, 10);
            size_t rack = vs.size();
            block(pin + Z * .252, X * .111, v * .984, Z * .467, patina);
            for (int j = 0; j < 6; j++) {
                float glow = ramp(3.161 + .019 * (7 - i), 3.267 + .019 * (7 - i), t);
                for (int row : {-1, 1}) {
                    P lamp = pin + v * ((j - 2.5f) / 6) + Z * (.254 + .109 * row);
                    tube(lamp + X * .051, lamp + X * .109, .095, brass, 8);
                    tube(lamp + X * .107, lamp + X * .124, .076, lit(.17 + 4.84 * glow), 10);
                }
            }
            civicworks::pivot(rack, pin, unit(v), -1.446f * (1 - angle) + .169f * angle);
        }
    }
}
// Distances along each rail are in banks. The first pair of shoes is
// already loaded in the cradle. Each subsequent shoe trips on centre.
P railAt(int side, float i, float offset = 0) {
    float a = PI + side * i * bankPitch;
    return rim(a, 0, .082) - P{sinf(a), -cosf(a), 0} * (1.03f - offset);
}
float runnerIndex(float run) {
    // Accelerate smoothly out of the cradle, then brake against a spring
    // buffer. The travel stays linear between the first and last shoes.
    float index = clamp(run + .50f, .5f, 16.58f);
    if (run < .60f)
        index = .50f + .60f * powf(sat((run + .60f) / 1.20f), 2);
    if (run > 15.52f)
        index = 16.58f - .56f * powf(1 - sat((run - 15.52f) / 1.12f), 2);
    return index;
}
float bankAge(float t, int side, int k) {
    return t - (trip(side) + k * bankPeriod);
}
float bankHome(int k) {
    return k == banks - 1 ? .479f : .344f;
}
constexpr float coreRadius = .443f, buttonRadius = .122f;
struct TripShoe {
    P button, peg, nose;
    float stroke;
};
TripShoe seatTrip(int side, int k, float age, P wheel, P forward) {
    float i = k + .5f;
    P button = railAt(side, i);
    P peg = rim(PI + side * i * bankPitch, -.037, .095);
    // The pressure button fits between the two tyres. Follow the underside
    // of the fluted barrel down to dead centre, then latch below the track.
    float rest = wheel.z - coreRadius - buttonRadius;
    float run = simd_dot(wheel - button, forward);
    float r = coreRadius + buttonRadius;
    float lead = k ? min(.291f, r - sqrtf(max(0.f, r * r - run * run))) : 0;
    float load = ramp(-.462f, -.292f, age);
    float release = ramp(0, .081f, age);
    button.z = lerp1(-.087f, rest + (age < 0 ? lead : 0), load * (1 - release));
    // The slotted shoe releases its outer stud. Its tongue rises against
    // the actual aisle bearing, then drops back when the carriage is home.
    float stroke = .361f * release * (1 - ramp(bankHome(k), bankHome(k) + .123f, age));
    P tangent = unit(railAt(side, k + .001f) - railAt(side, k - .001f));
    P pin = rim(PI + side * k * bankPitch, 0, .224f);
    // Offset the two tongues at the shared first pin onto opposite cheeks.
    P nose = pin - crossp(tangent, Z) * (side * .301f) + tangent * .125f;
    nose.z += stroke - .361f;
    return {button, peg, nose, stroke};
}
void relay(float t, int side) {
    float run = (t - trip(side)) / bankPeriod, index = runnerIndex(run);
    P wheel = railAt(side, index) + Z * .602;
    P forward = unit(railAt(side, index + .001) - railAt(side, index - .001));
    float alive = ramp(1.701f, 1.872f, t) * (1 - ramp(16.58f, 18.97f, run));
    float roll = 0;
    for (int j = 0; j < 136; j++) {
        float i = j * .125f, b = i + .125f;
        P p = railAt(side, i), q = railAt(side, b);
        roll += simd_length(q - p) * sat((index - i) * 8);
        float age = index - i;
        float heat = alive * ramp(-.04f, .31f, age) * (1 - ramp(.57f, 3.61f, age));
        Mat inlay = patina;
        inlay.glow = heat * 1.22f;
        inlay.c = mixp(inlay.c, P{.64, .214, .072}, heat);
        beam(p - Z * .062, q - Z * .062, .817, .112, inlay);
        for (int edge : {-1, 1}) {
            P a = railAt(side, i, .273f * edge), b = railAt(side, i + .125f, .273f * edge);
            Mat rail = gold;
            rail.glow = heat * 5.12f;
            tube(a, b, .087, rail, 8, -1, false);
        }
        if (j % 8 == 4 && j < 8 * banks) {
            int k = j / 8;
            float age = bankAge(t, side, k);
            auto [button, peg, nose, stroke] = seatTrip(side, k, age, wheel, forward);
            beam(p, peg, .187, .077, brass);
            tube(peg - Z * .122, peg + Z * .133, .169, bronze, 12);
            if (button.z + buttonRadius > .076f) {
                if (button.z > p.z)
                    tube(p, button, .094, bronze, 12);
                sphere(button, buttonRadius, gold, 12);
            }
            P head = peg + Z * stroke;
            tube(head + Z * .089, head + Z * .141, .18, brass, 14, .163);
            sphere(head + Z * .134, .142, lit(heat * 3.41f), 10);
            if (stroke > 0) {
                tube(peg + Z * .078, head + Z * .095, .115, brass, 12);
                P heel = {peg.x, peg.y, nose.z};
                Mat tongue = gold;
                tongue.glow = heat * 2.41f;
                beam(heel, nose, .161, .121, tongue);
                tube(nose - Z * .084, nose + Z * .067, .108, bronze, 14);
                tube(nose + Z * .066, nose + Z * .087, .097, tongue, 14, .086);
            }
        }
    }
    // Two bright rims on a turned spool. Both rims bear on the rails.
    P p = wheel, f = forward, n = crossp(f, Z);
    // Cut shallow flutes into the glass between the running tires. The
    // figure rotates with the axle rather than sliding across its surface.
    Mat core = {{1.f, .496f, .126f}, .094f, .243f, .148f + alive * 4.8f, 222};
    for (int j = 0; j < 56; j++) {
        auto radial = [&](int i) {
            float theta = roll / .515f + tau * i / 56;
            return (f * sinf(theta) + Z * cosf(theta)) * (i % 2 ? coreRadius : .429f);
        };
        P b = p + radial(j), e = p + radial(j + 1);
        quad(b - n * .217, e - n * .217, e + n * .217, b + n * .217, scale(core, j % 2 ? .91 : 1.f));
    }
    for (int k : {-1, 1}) {
        P hub = p + n * k * .273;
        P out = n * k;
        // A turned tire with a shallow crown, dark enamel down its outer
        // shoulder, a stepped return and a brass retaining bead at the lens.
        tube(hub - out * .074, hub - out * .051, .464, brass, 56, .502);
        tube(hub - out * .051, hub - out * .033, .502, scale(gold, 1.12), 56, .515);
        tube(hub - out * .033, hub + out * .027, .515, scale(brass, 1.28), 56);
        tube(hub + out * .027, hub + out * .037, .515, patina, 56, .508);
        tube(hub + out * .037, hub + out * .061, .508, gold, 56, .495);
        foundry::wheel(hub, f, n, k, roll / .515f);
        tube(hub + out * .115, hub + out * .127, .207, bronze, 40, .194);
        tube(hub + out * .126, hub + out * .139, .182, gold, 40, .17);
        tube(hub + out * .138, hub + out * .159, .159, lit(.11f + alive * 2.49f), 40, .137);
        tube(hub + out * .159, hub + out * .17, .137, lit(.11f + alive * 4.17f), 40, .091);
    }
    // The last short roll compresses the brass buffer at the gate.
    P end = railAt(side, 16.58f);
    P axis = unit(railAt(side, 16.581f) - railAt(side, 16.579f));
    P back = end + axis * .812 + Z * .287;
    float travel = max(0.f, .079f + simd_dot(p - end, axis));
    P pad = back - axis * (.233f + .079f - travel) + Z * .315;
    block(back, crossp(axis, Z) * 1.056, axis * .194, Z * .652, bronze);
    block(pad, crossp(axis, Z) * .793, axis * .128, Z * .323, gold);
    tube(pad, back + Z * .315, .123, patina, 12);
}
// Sixteen leaf pairs. The aisle is a hinge from the track to the upper
// concourse. Each rising leaf tips down against the shoulder of its neighbor.
void terraces(float t) {
    constexpr int count = banks, facets = 4, rows = 24;
    const float step = bankPitch;
    for (int side : {-1, 1})
        relay(t, side);
    for (int k = 0; k < count; k++)
        for (int side : {-1, 1}) {
            float age = bankAge(t, side, k);
            if (age <= 0)
                continue;
            float start = PI + side * k * step, edge = start + side * step;
            float tall = .39 + .61 * ramp(.801, 1.461, min(edge, tau - edge));
            float z = 4.799 * tall;
            size_t first = vs.size();
            auto point = [&](float a, float u, float h) { return rim(a, u, z * h + .024); };
            const float close = contact(age - .139, .421, .028);
            const float lift = ramp(k == count - 1 ? .153f : 0.f, bankHome(k), age);
            float flash = ramp(.125, .323, age) * (1 - ramp(.431, .686, age));
            float answer = t - trip(side) - 2.244f - (count - 1 - k) * .061f;
            float litRim = ramp(.008, .168, answer) * (1 - ramp(.22, .43, answer));
            for (int i = 0; i < facets; i++) {
                float a = start + side * i * step / facets, b = a + side * step / facets;
                for (int j = 0; j < rows; j++) {
                    float q = float(j) / rows, r = float(j + 1) / rows;
                    Mat paint = scale(crimson, 1.461f + .771f * randf(j + 911 * k + 321 * i));
                    P A = point(a, q, r), B = point(b, q, r), C = point(b, r, r), D = point(a, r, r);
                    quad(A, B, C, D, paint);
                    quad(A - Z * z / rows, A, B, B - Z * z / rows, j % 8 ? scale(crimson, .84) : walnut);
                    // The last part of the deck stroke trips a row of folded backs.
                    // Open from the field out, exposing the red velvet a row at a time.
                    // Front boxes and top rail use fixed benches. The two tunnel mouths
                    // and their landings need a three-row break either side of the aisle.
                    if (j > 3 && j < 23 && (i == 2 || (abs(j - 8) > 1 && abs(j - 16) > 1))) {
                        P u = mixp(A, D, .61), v = mixp(B, C, .61);
                        float stop = contact(age - .47f - .0115f * (j - 4), .174f, .019f);
                        float angle = (1.017f - stop) * 1.486f;
                        P radial = unit(crossp(v - u, Z)) * side;
                        P back = Z * cosf(angle) - radial * sinf(angle);
                        P roll = Z * sinf(angle) + radial * cosf(angle);
                        // Narrow strips of shadow break up the long rakes. The curled lip
                        // of each seat picks up a travelling highlight as the brass turns.
                        int seats = i == 0 ? 1 : (j > 11 ? 3 : 2);
                        float left = i == 0 ? .625f : .015f, right = i == 3 ? .72f : .985f;
                        for (int n = 0; n < seats; n++) {
                            float l = left + (right - left) * (n + .034f) / seats;
                            float r = left + (right - left) * (n + .966f) / seats;
                            P a = mixp(u, v, l), b = mixp(u, v, r);
                            P topA = a + back * .119f, topB = b + back * .119f;
                            Mat velvet =
                                scale(crimson, 1.094f + .971f * randf(13 * j + 41 * k + 81 * i + n));
                            quad(a, b, topB, topA, velvet);
                            quad(topA, topB, topB + roll * .027f, topA + roll * .027f, scale(red, .944));
                            quad(a + roll * .027f, b + roll * .027f, topB + roll * .027f,
                                 topA + roll * .027f, bronze);
                            // Close the exposed ends of each bent back. All three folds
                            // share the existing hinge, including while the bank is rising.
                            quad(a, topA, topA + roll * .027f, a + roll * .027f, walnut);
                            quad(b, topB, topB + roll * .027f, b + roll * .027f, walnut);
                        }
                    }
                    if (i == 0) {
                        // Pairs of sockets sit on each aisle tread. The brass returns fold
                        // out in short lengths between landings with the last rows of seats.
                        if (j == 3 || j == 11 || j == 19) {
                            P left = mixp(A, B, .316f);
                            P tail = point(a, (j + 3.86f) / rows, (j + 4.f) / rows);
                            P end = mixp(tail, point(b, (j + 3.86f) / rows, (j + 4.f) / rows), .316f);
                            P head = mixp(left, mixp(D, C, .316f), .24f) + Z * .139f;
                            P heel = end + Z * .139f;
                            float angle =
                                1.36f * (1 - contact(age - .49f - .0115f * (j - 4), .187f, .018f));
                            P elbow = Z * (.11f + .204f * cosf(angle)) +
                                      unit(heel - head) * (.171f * sinf(angle));
                            Mat stock = scale(brass, 1.37);
                            for (P leg : {head, heel}) {
                                tube(leg - Z * .022, leg + Z * .025, .04, bronze, 9, .031);
                                tube(leg, leg + elbow, .019, stock, 9);
                                sphere(leg + elbow, .026, stock, 8);
                            }
                            tube(head + elbow, heel + elbow, .022, scale(gold, .93), 9);
                        }
                        quad(A + Z * .139, mixp(A, B, .581) + Z * .139, mixp(D, C, .581) + Z * .139,
                             D + Z * .139, ashlar);
                        quad(A + Z * .139, mixp(A, B, .581) + Z * .139, mixp(A, B, .581) - Z * .089,
                             A - Z * .089, bronze);
                        if (j == 8 || j == 16) {
                            P mouth = mixp(mixp(A, B, .44), mixp(D, C, .44), .5);
                            box(mouth + Z * .162, .486, .408, .252, black);
                            box(mouth + Z * .298, .502, .443, .035, maple);
                        }
                    }
                    if (j % 8 == 7) {
                        // A second, fainter reflection runs down the two balcony rails.
                        float lag = answer - .005f * (23 - j);
                        Mat trim = gold;
                        trim.glow =
                            flash * .731 + 3.7f * ramp(.023, .165, lag) * (1 - ramp(.179, .317, lag));
                        beam(D + Z * .108, C + Z * .108, .064, .082, trim);
                    }
                }
            }
            // Only the thin seating deck swings. The deep wooden trusses ride
            // straight up in their own sockets, clear of the neighboring sections.
            P anchor = point(start, 0, 0);
            P hinge = unit(point(start, 1, 1) - anchor);
            civicworks::pivot(first, anchor + Z * .266, hinge, side * (1 - close) * 1.134f);
            for (int i = 0; i < facets; i++) {
                float a = start + side * i * step / facets, b = a + side * step / facets;
                P A = point(a, 1, 1), B = point(b, 1, 1);
                quad(A - Z * (z + .261), B - Z * (z + .261), B, A, i % 3 ? scale(maple, .62) : bronze);
                beam(A, B, .215, .176, maple);
                Mat light = gold;
                light.glow = 7.59f * litRim;
                beam(A + Z * .126, B + Z * .126, .238, .115, light);
            }
            auto border = [&](float angle, bool first) {
                P a = point(angle, 0, 0), b = point(angle, 1, 1);
                P d = Z * .164;
                quad(a - Z * .282, b - Z * (z + .281), b, a, first ? bronze : scale(walnut, .826));
                if (!first) {
                    P offset = unit(crossp(Z, b - a)) * side * .029;
                    for (int j = 1; j <= 6; j++) {
                        P toe = mixp(a, b - .281 * Z - z * Z, j / 6.f), tip = mixp(a, b, j / 6.f);
                        beam(toe + offset, tip + offset, .054, .083, brass, unit(b - a));
                        if (j == 6)
                            continue;
                        P elbow = mixp(a, b, (j + 1) / 6.f);
                        beam(toe + offset, elbow + offset, .054, .069, bronze, unit(b - a));
                    }
                }
                beam(a + d, b + d, .115, .227, first ? bronze : maple);
                Mat trim = gold;
                trim.glow = flash * 4.62;
                beam(a + d * 1.67, b + d * 1.67, .108, .062, trim);
                tube(b - Z * (z + .202), b + Z * .263, .104, bronze, 10);
                if (first) {
                    tube(a + Z * .112, a + Z * .248, .214, bronze, 12);
                    sphere(a + Z * .259, .095, trim, 10);
                }
            };
            border(start, true);
            border(edge, false);
            for (size_t j = first; j < vs.size(); j++)
                vs[j].p.z -= (1 - lift) * (z + 4.13f);
            // Once both runners are home the lamps answer in reverse order.
            // Keep even the unlit glass attached to the moving upper rail.
            // Leave the sliding press-room carriage a clear sweep.
            if (side > 0 && abs(cosf(edge)) * 20.126f < 6.48f)
                continue;
            float g = contact(answer, .247, .018);
            P base = point(edge, 1, 1) + Z * (.19 - (1 - lift) * (z + 4.13f));
            tube(base, base + Z * (.071 + .417 * g), .078, patina, 8);
            sphere(base + Z * (.116 + .417 * g), .184, lit(3.1 * g + 6.67 * litRim), 12);
        }
}
void monument(float t) {
    field(t);
    terraces(t);
    gallery(t);
    float lift = contact(.603f + .888f * t, 1.382, .008);
    size_t from = vs.size();
    gateway(t);
    // The nested column starts up before the capstone comes to rest.
    float u = contact(t - .35, .941, .016);
    size_t column = vs.size();
    torch(t);
    for (size_t i = column; i < vs.size(); i++) {
        V &v = vs[i];
        v.p.z = 5.264 + max(0.f, v.p.z - 5.264f - (1 - u) * 2.602f);
    }
    ring(Z * 5.298, .386, .057, .086, bronze, 48);
    for (int k = 0; k < 3; k++)
        ring(Z * (5.324 + (.163 + .359 * k) * u), .261 - .028 * k, .035, .057, gold, 32);
    for (size_t i = from; i < vs.size(); i++)
        vs[i].p.z -= (1 - lift) * 5.417f;
    wings(t);
}
struct Pose {
    P eye, aim;
    float lens, aperture, roll;
};
Pose openingPose(float t) {
    float lead = ramp(-.42, 1.793, t);
    float crane = ramp(1.594, 3.153, t), lift = ramp(1.943, 3.487, t), climb = ramp(2.66, 5.894, t),
          leave = ramp(4.638, 7.337, t);
    float a = -.393 + .437 * lead + .191 * crane - .448 * climb - .798 * leave;
    float inclination = -.078f + .132f * lead + .441f * crane + .261f * climb + .506f * leave;
    float radius = 4.18 + 9.518 * lead + 19.21 * crane + 5.61 * lift + 3.272 * climb + 34.847 * leave;
    P aim = P{-.146f + .146f * lead, .111f + 11.814f * crane + 2.33f * lift + 2.101f * climb,
              .141f + 4.312f * lead - 2.059f * crane - .51f * climb};
    aim.z += .557f * sinf(lead * PI) + .275f * (1 - ramp(0, .752, t));
    // The last pair of seating banks locks before we leave the field.
    float widen = ramp(2.22, 4.613, t), pan = ramp(4.37, 5.892, t);
    aim += P{.746, 2.419, .29} * widen + P{6.37, 2.908, .106} * pan;
    radius += 9.32 * widen + 5.09 * pan;
    inclination += .094 * widen;
    P eye = aim + (polar(a - PI * .5) * cosf(inclination) + Z * sinf(inclination)) * radius;
    return {eye, aim, 1.791f - .433f * lead - .116f * crane + .074f * climb,
            .016f - .011f * lead - .004f * lift, -.164f + .174f * lead + .081f * crane - .109f * climb};
}
} // namespace memorial
void coliseum(float t, int part) {
    using namespace memorial;
    if (part == 2)
        t = 5.54;
    outdoors(1.331);
    auto view = openingPose(t);
    float light = ramp(1.674, 3.191, t), flame = ramp(1.31, 1.58, t), start = ramp(-.161, 1.483, t);
    float dist = simd_length(view.eye - view.aim);
    a.atmo = {2.71f + .311f * light, .731f + .281f * light, .019f - .008f * light, dist * .861f};
    a.light = {0, .109, .079, .083};
    sun(P{-.826, -.448, .526}, mixp(P{-.741, 1.2, 2.41}, center + X * 6.2, light),
        12.63 + 22.62 * light);
    memorial::exterior(t);
    memorial::monument(t);
    cam(view.eye, view.aim, view.lens, dist - .739f * (1 - light), view.aperture, view.roll);
    a.lamp = mixp(P{-1.943, -1.993, 1.967}, P{1.723, -3.681, 5.24}, start);
    a.lamp = mixp(a.lamp, P{.252, -.791, 7.953}, flame);
    a.lamp = mixp(a.lamp, P{-4.31, 16.04, 10.49}, light);
    a.light.x = 2.781 + 3.345 * start + 3.831 * flame + 103.2 * light;
}
