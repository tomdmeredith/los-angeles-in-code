// Figueroa and 12th. The shell is round, the inside oval. The blade
// points along the long axis toward Star Plaza (+X, northeast).
namespace starPlaza {
const Mat ivory = {{.851, .746, .514}, .214, .356, 0, 3}, silver = {{.773, .748, .631}, .499, .257},
          ink = {{.029, .055, .092}, .58, .294}, glassWall = {{.024, .137, .165}, .571, .179},
          cobalt = {{.021, .047, .311}, .376, .258, .248}, lacquer = {{.288, .044, .014}, .379, .327};
Mat edge(float amount) {
    return {{.082, .303, .966}, .313, .317, .064f + amount};
}
void slide(size_t from, float z) {
    for (size_t i = from; i < vs.size(); ++i)
        vs[i].p.z += z;
}
void floorboards(float s) {
    float lift = contact(s + .042, .421, .011);
    size_t first = vs.size();
    tube(-Z * .263, Z * .081, 1.195, citySeal::walnut, 64);
    tube(Z * .079, Z * .091, 1.178, ink, 64);
    box(Z * .102, 1.305, .677, .022, citySeal::maple);
    for (int k : {-1, 1}) {
        box(X * k * .462 + Z * .119, .299, .184, .016, citySeal::lacquer);
        ring(X * k * .319 + Z * .133, .098, .015, .012, ivory, 14);
    }
    box(Z * .125, .019, .683, .009, ivory);
    ring(Z * .132, .148, .013, .014, milk, 20);
    for (int j = 0; j < 8; j++) {
        float h = .162 + j * .058;
        auto row = [&](float a, float u) {
            return P{(.727f + .041f * u) * cosf(a), (.443f + .066f * u) * sinf(a), h};
        };
        for (int i = 0; i < 40; i++) {
            float a = i * tau / 40, b = a + tau / 40;
            P l = row(a, j), r = row(b, j);
            quad(l, r, row(b, j + 1), row(a, j + 1), i % 5 == 0 ? gold : j % 3 ? lacquer : ink);
            quad(l - Z * .061, r - Z * .061, r, l, ink);
        }
    }
    slide(first, -.691f * (1 - lift));
}
// A leaning glass drum and the two split shells around the entrance.
// The inclined gold escalators are visible through the mullions.
void skin(float s) {
    const int n = 80;
    for (int i = 0; i < n; i++) {
        float a = tau * i / n, b = tau * (i + 1) / n, m = (a + b) * .5f;
        float wing = fabsf(m - 4.473f);
        float age = s - .054f - .37f * (1 - cosf(m - 5.01f)) * .5f;
        if (age < 0)
            continue;
        float key = contact(age, .578, .012), spark = ramp(.247, .632, age);
        size_t start = vs.size();
        bool lobby = wing < .641f;
        auto shell = [&](float angle, float z, float extra = 0.f) {
            return polar(angle) * (1.133f + .126f * z + extra) + Z * z;
        };
        auto band = [&](float lo, float hi, float out, Mat finish) {
            quad(shell(a, lo, out), shell(b, lo, out), shell(b, hi, out), shell(a, hi, out), finish);
        };
        band(-.26, .182, 0, citySeal::walnut);
        band(.182, .928, 0, glassWall);
        for (int k = 0; k < 7; k++) {
            float z = .189 + .102 * k;
            Mat tint = scale(glassWall, 1.176f + .422f * randf(i * 14 + k));
            tint.glow = spark * (.285f + .353f * randf(11 * k + i));
            if ((k == 2 || k == 5) && lobby)
                tint = edge(.197 * spark);
            band(z, z + .093, .006, tint);
            band(z + .09, z + .102, .012, k % 2 ? silver : ink);
        }
        if (lobby) {
            float steps = (m - 3.834f) / 1.278f;
            for (int j = 0; j < 2; j++) {
                float y = .212f + .265f * j;
                float za = y + (j ? 1 - steps : steps) * .282f;
                beam(shell(a, za, .019), shell(b, za + (j ? -.018 : .018), .019), .028, .045, brass);
                beam(shell(a, za + .03, .021), shell(b, za + .03 + (j ? -.018 : .018), .021), .016, .013,
                     lit(.682f * spark));
            }
            band(.108, .202, .018, scale(ink, 1.2));
            band(.173, .201, .028, lit(.795 * spark));
            band(.216, .273, .024, ink);
            band(.277, .295, .025, cobalt);
        }
        P post = shell(a, .025, .027), cap = shell(a, .931, .027);
        beam(post, cap, i % 4 ? .014 : .028, .026, i % 4 ? brass : silver, Y);
        // The matte cheeks lean out from the glass, opening on the west lobby too.
        if (!lobby && (m < .417f || m > 1.151f) && (m < 2.738f || m > 3.372f)) {
            float lo = .237 + .117 * (1 + cosf(3 * m + .17f));
            if (m > 5.142f)
                lo = .287;
            float hi = .941 + .079 * cosf(2 * m);
            for (int k = 0; k < 5; k++) {
                float u = lo + (hi - lo) * k / 5, v = lo + (hi - lo) * (k + 1) / 5;
                band(u, v - .004, .061, scale(ivory, 1 - .022 * (k % 2)));
            }
            beam(shell(a, hi, .055), shell(b, hi, .055), .074, .026, silver);
            beam(shell(a, lo, .055), shell(b, lo, .055), .074, .022, gold);
        }
        band(.902, .937, .032, ink);
        band(.929, .952, .034, edge(.794 * spark));
        band(.924, 1.024, -.113, silver);
        beam(shell(a, 1.018, -.113), shell(b, 1.018, -.113), .039, .028, brass);
        if (i % 2 == 0)
            sphere(shell(a, .961, .046), .019, edge(.891 * spark), 6);
        quad(shell(a, .943, .037), shell(b, .943, .037), polar(b) * 1.063 + Z * .925,
             polar(a) * 1.063 + Z * .925, silver);
        if (lobby) {
            // Curved blue brow above the Figueroa glass. No lettering or insignia.
            auto arc = [&](float x) {
                return .938f + .218f * max(.013f, 1 - powf((x - 4.473f) / .671f, 2));
            };
            P left = shell(a, arc(a), .038), right = shell(b, arc(b), .038);
            quad(shell(a, .936, .037), shell(b, .936, .037), right, left, cobalt);
            beam(left, right, .024, .025, gold);
        }
        slide(start, -1.231f * (1 - key));
    }
}
// The separate rounded corner at Star Plaza. The white prow sweeps out
// ahead of the concourse, then the two balconies slide into its sides.
void entry(float s) {
    float u = contact(s - .227, .689, .015), v = contact(s - .493, .627, .022);
    size_t start = vs.size();
    P tip = {1.781, -.401, 0};
    P left = {1.073, -.969, 0}, right = {1.091, .173, 0};
    for (int k = 0; k < 4; k++) {
        float z = .049f + .172f * k;
        P a = tip + Z * z, b = left + Z * z, c = right + Z * z;
        tube(a - Z * .069, a + Z * .136, .137 + .012 * k, glassWall, 18);
        tube(a + Z * .087, a + Z * .107, .141 + .012 * k, edge(.544), 18);
        tube(a + Z * .122, a + Z * .182, .15 + .012 * k, silver, 18);
        quad(b, a, c, b - X * .109, ink);
        for (P end : {b, c}) {
            P outer = a + unit(crossp(Z, end - a)) * ((end.y > a.y) ? -.141 : .141);
            quad(end, outer, outer + Z * .153, end + Z * .153, k == 1 ? cobalt : glassWall);
            if (k < 3) {
                P light = Z * .083;
                beam(end + light, outer + light, .02, .026, k == 1 ? edge(.843) : lit(.678));
            }
            beam(outer + Z * .155, end + Z * .155, .084, .036, k == 1 ? gold : ivory);
            for (int j = 0; j < 6; j++) {
                P p = mixp(outer, end, (j + .5f) / 6);
                box(p + Z * .077, .032, .032, .161, j % 3 ? brass : milk);
            }
        }
    }
    P shade = tip + Z * .768;
    quad(left + Z * .552, shade - Y * .172, shade + Y * .17, right + Z * .608, ivory);
    beam(left + Z * .552, shade - Y * .172, .062, .077, gold);
    beam(shade - Y * .172, shade + Y * .17, .061, .066, ink);
    slide(start, -.871 * (1 - u));
    start = vs.size();
    for (int k = 0; k < 2; k++) {
        P l = {1.103f, -.224f, .207f + .179f * k}, r = {1.224f, .462f, .207f + .179f * k};
        beam(l, r, .176, .178, glassWall);
        beam(l + Z * .104, r + Z * .104, .27, .042, ivory);
        beam(l + Z * .127, r + Z * .127, .282, .024, brass);
    }
    for (size_t i = start; i < vs.size(); i++) {
        vs[i].p.x -= .503 * (1 - v);
        vs[i].p.z -= .618 * (1 - u);
    }
}
// The two halves of the roof travel up on edge, then close in a
// wave from the south end. The glass and its truss share a hinge.
const float radius = 1.174f;
P point(float x, float u, int side) {
    float y = sqrtf(max(.00001f, radius * radius - x * x)) * u * side;
    return P{x, y, 1.369f - .269f * (x * x + y * y)};
}
float wingAngle(float x, float s, int side) {
    float age = s - 1.58f - .411f * (x + radius) / (2 * radius) - (side < 0 ? .178f : 0.f);
    return -side * 1.026f * (1 - contact(age, .929f, .011f));
}
void bars(float s) {
    for (int i = -7; i <= 7; i++)
        for (int side : {-1, 1}) {
            float x = i * .149f;
            float age = s - .306f - (i + 7) * .034f - (side < 0 ? .043f : 0.f);
            if (age < 0)
                continue;

            size_t start = vs.size();
            for (int k = 0; k < 6; k++) {
                P l = point(x, k / 6.f, side), r = point(x, (k + 1) / 6.f, side);
                beam(l, r, .033, .036, gold);
                beam(l - Z * .108, r - Z * .108, .026, .031, ink);
                beam(k % 2 ? l : r, (k % 2 ? r : l) - Z * .108, .022, .023, brass);
            }
            P hinge = point(x, 1, side);
            tube(hinge - X * .035, hinge + X * .035, .046, brass, 8);
            civicworks::pivot(start, hinge, X, wingAngle(x, s, side));
            slide(start, -2.374f * (1 - ramp(.03, .661, age)));
        }
}
// The two roof skins slide in from opposite eaves. A solar bank sits
// along each of the outside arcs, short at the ends, broad at center.
void roof(float s) {
    for (int i = -24; i < 24; i++) {
        float x = radius * i / 24.f, y = radius * (i + 1) / 24.f;
        float m = (x + y) * .5f;
        for (int side : {-1, 1}) {
            size_t start = vs.size();
            float age = s - 1.003f - .576f * (m + radius) / (2 * radius) - (side < 0 ? .071f : 0.f);
            if (age <= 0)
                continue;
            float a = ramp(0, .618, age);
            for (int k = 0; k < 8; k++) {
                float u = 1.f - a * k / 8.f, v = 1.f - a * (k + 1) / 8.f;
                P l = point(x, u, side) + Z * .021, r = point(y, u, side) + Z * .021;
                P p = point(y, v, side) + Z * .021, q = point(x, v, side) + Z * .021;
                quad(l, r, p, q, i % 3 ? silver : ivory);
                if (k == 0) {
                    beam(l + Z * .008, r + Z * .008, .044, .065, silver);
                    beam(l + Z * .043, r + Z * .043, .026, .018, gold);
                }
                if (i % 3 == 0)
                    beam(l, q, .012, .014, gold);
                if (k == 7)
                    beam(q, p, .026, .031, ivory);
            }
            if (fabsf(m) < 1.026f && age > .313) {
                float u = .931, v = .929 - .36 * ramp(.313, .666, age) * (.913 - .147 * cosf(m * 3.4));
                P z = Z * .043;
                float gap = i % 6 ? .003f : .011f;
                quad(point(x + gap, u, side) + z, point(y - gap, u, side) + z,
                     point(y - gap, v, side) + z, point(x + gap, v, side) + z, i % 6 ? ink : glassWall);
            }
            civicworks::pivot(start, point(m, 1, side), X, wingAngle(m, s, side));
        }
    }
}
void spine(float s) {
    float height = contact(s - 1.921, .819, .014), extend = contact(s - 2.52, .678, .014);
    size_t start = vs.size();
    P joint = {1.311f, 0, 1.146f};
    tube(joint - Z * 1.225, joint + Z * .014, .145, glassWall, 22);
    tube(joint, joint + Z * .104, .097, ink, 16);
    P rear = -X * 1.101 + Z * 1.153;
    tube(rear - Z * 1.17, rear, .132, ink, 18);
    tube(rear - Z * .076, rear, .168, silver, 18);
    for (int i = 0; i < 4; i++)
        tube(joint - Z * (i * .214), joint - Z * (i * .214 - .033), .157, ivory, 22);
    for (int k = 0; k < 36; k++) {
        auto rail = [&](float u, int side) {
            float x = -1.135 + u * (2.51 + .457 * extend);
            float breadth = (.102 + .163 * sinf(u * PI)) * (1 - powf(u, 4));
            float h = 1.491 - .218 * powf((x - .077) / 1.257, 2);
            return P{x, side * (.006f + breadth), h};
        };
        float u = k / 36.f, v = (k + 1) / 36.f;
        P l = rail(u, 1), r = rail(u, -1), p = rail(v, -1), q = rail(v, 1);
        quad(l, r, p, q, scale(cobalt, .66));
        float chase = expf(-powf((s - 2.237 - u * .948) * 7.319, 2));
        for (int j : {-1, 1}) {
            P a = j < 0 ? r : l, b = j < 0 ? p : q;
            P bottom = Z * (.169 * (1 - u * u * u) + .019);
            quad(a, b, b - bottom, a - bottom, cobalt);
            beam(a, b, .019, .024, gold);
            beam(a - bottom, b - bottom, .021, .022, edge(.729 + chase * 2.934));
            if (k % 2 == 0)
                sphere(a + Z * .018, .017, lit(.235 + chase * 4.113), 6);
        }
    }
    slide(start, -1.536 * (1 - height));
}
} // namespace starPlaza
void staples(float T) {
    float s = T - 22.25f;
    if (s <= 0)
        return;
    size_t first = vs.size();
    // The first contact marks center court before the rakers rise.
    float strike = ramp(.019, .071, s) * (1 - ramp(.193, .394, s));
    tube(-Z * .037, Z * (.163 * strike + .004), .081, lit(.227 + strike * 3.78), 16);
    starPlaza::floorboards(s);
    starPlaza::skin(s);
    starPlaza::entry(s);
    starPlaza::bars(s);
    starPlaza::roof(s);
    starPlaza::spine(s);
    // Keep the circular bowl southwest of the tapered projection toward L.A. Live.
    sports.fix(first, P{.161, -.024, 0});
}
