// Cut stone inserts set into the maple carcass. The narrow faces at the
// front of each voussoir catch a second line of light inside the cornice.
namespace foundry {
const Mat travertine = {{.817, .679, .457}, .147, .482}, ochre = {{.595, .387, .206}, .242, .41};
void voussoirs(P spring, float radius, float depth) {
    const bool wide = radius > .6f;
    const int count = wide ? 19 : 13;
    const float step = PI / count;
    P root = spring - Y * (depth * .5);
    auto section = [&](float a, float r, float d) {
        return root + (X * cosf(a) + Z * sinf(a)) * r - Y * d;
    };
    for (int j = 0; j < count; j++) {
        bool key = j == count / 2;
        float lo = step * (j + .025f), hi = step * (j + .975f);
        float t = key ? .097f : .065f + .007f * randf(j + 11 * count);
        float s = radius + (key ? -.012f : .012f), e = radius + (key ? .171f : wide ? .123f : .103f);
        P a = section(lo, s, t), b = section(hi, s, t), c = section(hi, e, t), d = section(lo, e, t);
        Mat face = scale(travertine, .88f + .202f * randf(119 + 13 * j + count));
        quad(a, b, c, d, key ? maple : face);
        P back = Y * (t + .002f);
        quad(a, a + back, b + back, b, key ? brass : maple);
        quad(c, c + back, d + back, d, ochre);
        for (auto pair : {make_pair(a, d), make_pair(b, c)})
            quad(pair.first, pair.second, pair.second + back, pair.first + back, ochre);
        // A bevel swept across the same die cut, clear of the radial joints.
        quad(a, b, section(hi, s + .018f, t + .011f), section(lo, s + .018f, t + .011f),
             key ? gold : ashlar);
        quad(section(lo, s + .018f, t + .011f), section(hi, s + .018f, t + .011f),
             section(hi, s + .036f, t), section(lo, s + .036f, t), key ? bronze : maple);
        if (key) {
            P pin = (a + c) * .5 - Y * .002;
            tube(pin + Y * .009, pin - Y * .016, .041, bronze, 12, .035);
            tube(pin - Y * .015, pin - Y * .023, .023, gold, 8);
        }
    }
    // Returned mouldings at each side of the arch terminate at the plinth.
    for (int sign : {-1, 1}) {
        P a = root + X * (sign * (radius + .054f));
        float h = spring.z - .267f;
        box(a - Z * (h * .5 + .027) - Y * .011, .101, .041, h, travertine);
        box(a - Z * (h * .5 + .027) - Y * .033 + X * sign * .034, .016, .015, h, ochre);
        box(a - Z * .061 - Y * .016, .122, .058, .057, maple);
    }
}
void pilaster(P p) {
    // Each flute is concave. The uncut reeds and eased ends are part of
    // the same moulding so the carved panel never reads as vertical paint.
    for (auto span : {make_pair(1.443f, 2.176f), make_pair(2.436f, 3.976f)}) {
        float lo = span.first, hi = span.second;
        for (int i = -2; i <= 2; i++) {
            P left = p + X * (.074f * i - .037f);
            for (int n = 0; n < 5; n++) {
                auto edge = [&](int j, float z) {
                    float u = j * .2f;
                    return left + X * (.074f * u) + Z * z - Y * (.161f - .026f * sinf(PI * u));
                };
                P a = edge(n, lo), b = edge(n + 1, lo), c = edge(n + 1, hi), d = edge(n, hi);
                quad(a, b, c, d, scale(travertine, .94 + .032 * i));
                quad(a, b, b + Y * .04 - Z * .037, a + Y * .04 - Z * .037, maple);
                quad(d, c, c + Y * .04 + Z * .037, d + Y * .04 + Z * .037, ashlar);
            }
        }
        for (int j : {-1, 1})
            box(p + X * (.187 * j) + Z * ((lo + hi) * .5) - Y * .141, .019, .052, hi - lo + .027, maple);
    }
    for (float z : {1.382f, 2.237f, 2.371f, 4.039f}) {
        box(p - Y * .147 + Z * z, .415, .053, .045, maple);
        box(p - Y * .167 + Z * (z - .019), .407, .026, .016, brass);
    }
    box(p - Y * .033 + Z * 4.083, .486, .315, .046, travertine);
    box(p - Y * .002 + Z * .181, .473, .306, .069, maple);
}
void cornice() {
    // A stepped cap protects the inscription. Short teeth turn the corner
    // only at the parapet, keeping a blank margin around the type.
    box(Z * 4.946, 3.502, 1.478, .049, maple);
    box(Z * 4.918, 3.477, 1.445, .021, bronze);
    box(Z * 5.042, 2.148, 1.433, .041, travertine);
    box(Z * 5.077, 2.124, 1.431, .021, ochre);
    box(Z * 5.229, 2.149, 1.468, .039, maple);
    for (int j = -9; j <= 9; j++) {
        P a = X * (.107 * j) - Y * .716 + Z * 5.15;
        box(a, .071, .041, .118, scale(travertine, .89 + .16 * randf(j + 17)));
    }
}
void burner(P stem) {
    // Stamp eighteen petals from two folds of sheet. Their seams line up
    // with the copper staves on the green collar below.
    for (int j = 0; j < 18; j++) {
        float a = j * tau / 18, b = (j + 1) * tau / 18;
        P l = polar(a), r = polar(b), n = polar((a + b) * .5);
        P foot = stem + Z * .521, lip = stem + Z * .664;
        P p = foot + l * .204, q = foot + r * .204, y = lip + l * .287, z = lip + r * .287;
        P ridge = foot + n * .221, tip = lip + n * .306;
        quad(p, ridge, tip, y, scale(brass, .79 + .23 * randf(j + 33)));
        quad(ridge, q, z, tip, bronze);
        quad(p, ridge, q, foot + n * .185, bronze);
        quad(y, tip, z, lip + n * .261, brass);
        tube(foot + l * .196 - Z * .057, foot + l * .209, .015, brass, 7, .021);
        tube(foot + l * .209, foot + l * .222, .012, gold, 8);
    }
    tube(stem + Z * .477, stem + Z * .502, .207, brass, 36, .21);
    tube(stem + Z * .529, stem + Z * .552, .212, bronze, 36, .219);
    tube(stem + Z * .661, stem + Z * .688, .306, gold, 42, .302);
}
// Put the two scissor blades on opposite shoulders of the same pin.
// The links retract with the rising core. Each end has its own bush.
void scissors(P toe, P head) {
    P rise = Z * (head.z - toe.z), pin = (toe + head) * .5;
    for (int side : {-1, 1}) {
        P plane = X * (side * .074f), l = toe + plane, r = head + plane;
        if (side < 0) {
            l += rise;
            r -= rise;
        }
        beam(l, r, .151, .126, scale(bronze, 1.162), X);
        beam(l + X * .063, r + X * .063, .066, .019, brass, X);
        for (P q : {l, r}) {
            // Both high shoes reach back to the common sill. Extend the
            // spindle, not the larger end bearing, across the blade spacing.
            if (q.z > pin.z)
                tube(q - X * (.233f + side * .074f), q, .071, brass, 10);
            tube(q - X * .085, q + X * .092, .137, bronze, 12);
            tube(q + X * .089, q + X * .122, .094, gold, 12, .077);
        }
    }
    tube(pin - X * .17, pin + X * .181, .214, patina, 16);
    tube(pin + X * .174, pin + X * .239, .179, brass, 16, .154);
    tube(pin + X * .231, pin + X * .26, .114, gold, 8);
}
void wheel(P hub, P f, P n, int k, float angle) {
    // The retaining ring, thin rim and five radial sockets turn with the
    // bearing. The band itself stays inside the original running diameter.
    P out = n * k;
    for (int i = 0; i < 10; i++) {
        float a = angle + i * tau / 10;
        P v = f * sinf(a) + Z * cosf(a), u = crossp(out, v);
        block(hub + out * .061 + v * .471, u * .084, v * .032, out * .013, scale(brass, .75));
    }
    tube(hub + out * .058, hub + out * .073, .456, bronze, 36, .434);
    tube(hub + out * .072, hub + out * .081, .398, gold, 36, .379);
    tube(hub + out * .079, hub + out * .092, .352, patina, 28, .329);
    for (int i = 0; i < 5; i++) {
        float a = angle + i * tau / 5;
        P v = f * sinf(a) + Z * cosf(a), u = crossp(out, v), c = hub + out * .094;
        block(c + v * .309, u * .069, v * .183, out * .029, brass);
        tube(c + v * .295, c + v * .295 + out * .031, .044, scale(gold, 1.39), 8, .034);
    }
    tube(hub + out * .092, hub + out * .117, .24, brass, 28, .227);
}
} // namespace foundry
