// U.S. Bank Tower. The two perimeter directions alternate round the core.
// Each pair of opposite shoulders releases at the same height.
namespace DTLA {
constexpr float beat = 25.5f / 24;
Mat nickel = {{.52, .49, .378}, .87, .27}, porcelain = {{.68, .61, .47}, .19, .39},
    blue = {{.037, .153, .212}, .72, .2}, copper = {{.73, .296, .115}, .84, .255},
    blueblack = {{.013, .028, .044}, .51, .31}, jade = {{.057, .247, .25}, .63, .28};
float seat(float n) {
    float s = sat(n), r = max(n - 1, 0.f);
    return ease(s) + .021f * sinf(r * 19) * expf(-r * 9);
}
void crown(float t) {
    constexpr float pitch = .104f, core = .551f;
    const Mat granite = {{.803, .795, .717}, .156, .40, .064, 218},
              returnStone = {{.497, .486, .411}, .18, .43, .022, 218},
              aqua = {{.009, .059, .055}, .55, .274}, reveal = {{.008, .014, .02}, .38, .33};
    float tick = t / beat;
    // The drum clears the street first. Two opposing bows at a time run
    // up its guides as the granite sleeve turns into its final register.
    float phase = -1.045f - 1.26f * (1 - contact(tick - .12f, 3.24f, .006f));
    constexpr int stops[] = {47, 56, 62, 68}, order[] = {0, 2, 1, 3};
    float heights[4];
    for (int k = 0; k < 4; k++)
        heights[k] =
            (k ? heights[k - 1] : 40 * pitch) + pitch * (stops[k] - (k ? stops[k - 1] : 40)) *
                                                    contact(tick - .14f - .797f * k, 1.543f, .018f);
    // Release the lantern twelve screen frames earlier. Bring the collar
    // up with it so the outward sweep clears the folded skylights. Leave
    // the shaft, its turn and all four setbacks on their original marks.
    float lantern = tick + .504f;
    float top = heights[3] + pitch * 4 * contact(lantern - 3.329, 1.422, .019);
    // Each pair starts nested below the next. The extra travel is taken
    // out before the lantern opens, keeping the four actual roof levels.
    for (int k = 0; k < 4; k++)
        heights[k] -= pitch * (34 - 8 * k) * (1 - contact(tick - .25f - .49f * (3 - k), 2.27f, .005f));
    // The pale, full-height piers stand proud of the recessed green glass.
    auto facade = [&](P a, P b, float roof, float base, int seed, bool cheek) {
        if (roof <= base + .001)
            return;
        P u = unit(b - a), n = crossp(u, Z);
        float w = simd_length(a - b), height = roof - base;
        Mat stone = scale(cheek ? returnStone : granite, .844 + .137 * randf(seed));
        quad(a + Z * base, b + Z * base, b + Z * roof, a + Z * roof, stone);
        block(a + n * .004 + Z * ((roof + base) * .5), u * (w * .214), n * .032, Z * height, stone);
        P center = (a + b) * .5 + Z * roof;
        block(center - Z * .011, u * (w + .004), n * .031, Z * .022, nickel);
        if (height > .115) {
            block(center - Z * .104, u * w, n * .022, Z * .018, reveal);
            block(center - Z * .092, u * w, n * .024, Z * .006, copper);
        }
        for (int j = 0; j * pitch + .088f <= height; j++) {
            int id = seed * 8731 + j;
            bool ribbon = j == 0;
            P q = center - Z * (.088 + j * pitch) + n * .002;
            P h = Z * (ribbon ? .073 : .065), edge = u * w * (cheek ? .321 : .388);
            Mat m = scale(aqua, .584 + .803 * randf(id));
            if (randf(id + 4184) > .956 && !ribbon)
                m = lit(.085 + .217 * randf(id + 818));
            if (ribbon)
                m = Mat{{.011, .096, .124}, .61, .177, .055};
            if (m.metal > .49)
                m.k = 219;
            quad(q - edge, q + edge, q + edge + h, q - edge + h, m);
            if (!cheek && j < 9) {
                // Recessed reveals with a thin metal sill and a dark gasket at
                // each jamb. Keep the section under the advancing stone cornice.
                quad(q - edge, q + edge, q + edge + n * .008 - Z * .003, q - edge + n * .008 - Z * .003,
                     nickel);
                for (float side : {-1.f, 1.f}) {
                    P l = q + edge * side;
                    quad(l, l + n * .009, l + n * .009 + h, l + h, side > 0 ? returnStone : reveal);
                }
            }
            quad(q - edge + h, q + edge + h, q + edge + h + n * .014, q - edge + h + n * .014, reveal);
            if (!cheek && w > .14) {
                for (int k : {-1, 1}) {
                    P seam = q + n * .002 + u * (w * .157 * k);
                    quad(seam, seam + u * .004, seam + u * .004 + h, seam + h, returnStone);
                }
            }
        }
    };
    tube(O, Z * top, core - .009, returnStone, 48);
    for (int j = 0; j < 24; j++) {
        P a = polar(phase + tau * j / 24) * core, b = polar(phase + tau * (j + 1) / 24) * core;
        facade(a, b, top, heights[0] - .042, 230 + j, false);
    }
    for (int i = 0; i < 8; i++) {
        float center = phase + PI * .25f * i;
        float half = i % 2 ? .451f : PI * .25f - .451f;
        int count = i % 2 ? 5 : 4, key = 11 * i;
        float roof = heights[order[i % 4]];
        // Four broad bows and four clipped corners share one continuous outline.
        // The two-dimensional boundary is also the template for each roof leaf.
        auto boundary = [&](float f) {
            return polar(center + f * half) * (.822f + (i % 2 ? .102f : .026f) * (1 - f * f));
        };
        for (int j = 0; j < count; j++) {
            P a = boundary(2.f * j / count - 1), b = boundary(2.f * (j + 1) / count - 1);
            facade(a, b, roof, 0, key + j, false);
            P innerA = unit(a) * (core - .011), innerB = unit(b) * (core - .011);
            P z = Z * roof;
            quad(a + z, b + z, innerB + z, innerA + z, nickel);
            // Glazed folds on the landing behind the cornice.
            P c = mixp(a, innerA, .19) + z, d = mixp(b, innerB, .19) + z;
            P ridge = (c + d) * .5 - unit(a + b) * .061 + Z * .091;
            quad(c, d, ridge, ridge, granite);
            quad(c, ridge, innerA + z, innerA + z, returnStone);
            quad(d, innerB + z, ridge, ridge, aqua);
            quad(innerA + z, ridge, innerB + z, innerB + z, nickel);
            // Flashing on the inclined skylights and a gutter behind the parapet.
            tube(c, ridge, .0056, nickel, 6);
            tube(d, ridge, .0056, porcelain, 6);
            tube(ridge, innerB + z, .0047, returnStone, 6);
            tube(c, d, .0061, blueblack, 6);
            tube(a + z, b + z, .0068, returnStone, 6);
            tube(mixp(a, b, .12) + z + Z * .006, mixp(a, b, .88) + z + Z * .006, .0032, nickel, 6);
            for (int k = 1; k < 4; k++) {
                float t = k * .224;
                tube(mixp(d, innerB + z, t), mixp(d, ridge, t), .0029, nickel, 5);
            }
        }
        for (int s : {-1, 1}) {
            float sill = heights[order[(i + s + 4) % 4]];
            if (sill >= roof)
                continue;
            P end = boundary(s), back = unit(end) * (core - .011);
            for (int j = 0; j < 2; j++) {
                P a = mixp(end, back, .5 * j), b = mixp(end, back, .5 * (j + 1));
                if (s < 0)
                    swap(a, b);
                facade(a, b, roof, sill, key + 5 + (s + 1) * 2 + j, true);
            }
        }
    }
    // Corrugated glass and granite lantern. Hinges meet at the points of a
    // star, leaving a clear circle for the rooftop landing pad.
    float fire = ramp(4.04, 5.12, lantern);
    float lift = contact(lantern - 3.713, 1.128, .016);
    P base = Z * top;
    tube(base, base + Z * .028, core, granite, 64);
    tube(base + Z * .028, base + Z * .042, core - .005, nickel, 64);
    // A recessed annulus with bronze keepers in line with each valley.
    P track = base + Z * .042;
    ring(track, .471, .169, .006, blueblack, 84);
    ring(track + Z * .003, .396, .019, .006, copper, 84);
    ring(track + Z * .003, .53, .012, .007, nickel, 84);
    float h = .008 + .321 * lift;
    tube(base + Z * .042, base + Z * (.042 + h), .379, lit(.091 + .811 * fire), 48);
    auto foldAt = [&](int rib) {
        return 1.29f * (1 - contact(lantern - 3.63f - .031f * rib, .896f, .010f));
    };
    auto fanAt = [&](int rib) {
        return .02f + .377f * contact(lantern - 3.36f - rib * .023f, .814f, .009f);
    };
    for (int j = 0; j < 12; j++) {
        float a = phase + j * tau / 12;
        P foot = base + polar(a) * .548 + Z * .043;
        // The folded glass petals close inward around the rising light.
        float fold = foldAt(j), fan = fanAt(j);
        P hood = (Z * cosf(fold) + polar(a) * sinf(fold)) * fan;
        // Twelve nickel hinge knuckles on the round granite lip. The machined
        // caps flank the radial ribs and turn with them as the fan settles.
        P axle = crossp(Z, polar(a));
        P radial = polar(a), valleyDir = polar(a + PI / 12);
        P keeper = track + valleyDir * .509 - Z * .004;
        block(keeper, valleyDir * .094, crossp(Z, valleyDir) * .044, Z * .014, nickel);
        tube(keeper + Z * .007, keeper + Z * .015, .014, blueblack, 10);
        tube(keeper + Z * .015, keeper + Z * .019, .009, copper, 6);
        for (int k = -1; k <= 1; k++) {
            P trim = polar(a + k * .065);
            P p = track + trim * (k ? .454 : .434);
            block(p, trim * (k ? .085 : .045), crossp(Z, trim) * .013, Z * .014, k ? jade : copper);
        }
        block(foot - radial * .018 - Z * .008, axle * .127, radial * .057, Z * .022, nickel);
        tube(foot - axle * .058, foot + axle * .058, .017, blueblack, 12);
        P arm = unit(hood);
        tube(foot, foot + arm * min(.062f, fan), .018, copper, 10, .011);
        tube(foot - axle * .018, foot + axle * .018, .021, nickel, 14);
        for (int s : {-1, 1}) {
            P key = foot + axle * .045 * s + radial * .023;
            tube(key - radial * .009, key + radial * .006, .01, blueblack, 8);
        }
        for (int side : {-1, 1}) {
            P cap = foot + axle * side * .043;
            tube(cap - axle * .012, cap + axle * .012, .021, brass, 14);
            tube(cap + axle * side * .013, cap + axle * side * .017, .013, nickel, 6);
        }
        for (int sign : {-1, 1}) {
            P q = base + polar(a + sign * PI / 12) * .419 + Z * .043;
            // The lantern receives the shoulders in order. A lap of light
            // catches the last open leaf before all twelve settle to blue.
            float elapsed = lantern - 3.83f - j * .089f;
            float caught = ramp(.031, .284, elapsed) * (1 - ramp(.318, .832, elapsed));
            Mat glass = {{.058f + .23f * caught, .356f + .221f * caught, .412f},
                         .46,
                         .212,
                         fire * .712f + caught * 1.97f,
                         217};
            // The two leaves share a valley hinge. Sample the adjacent rib,
            // including the wraparound, so their seams stay shut during the turn.
            int other = (j + sign + 12) % 12;
            float seamFold = .5f * (fold + foldAt(other));
            float seamSpan = .5f * (fan + fanAt(other));
            P valley =
                (Z * cosf(seamFold) + polar(a + sign * PI / 12) * sinf(seamFold)) * (seamSpan * .867f);
            // A folded leaf is ruled, not planar. Split its mesh exactly at
            // the rails so no transom can disappear behind a twisting pane.
            for (int k = 0; k < 5; k++) {
                float lo = k * .2f, hi = (k + 1) * .2f;
                P u = foot + hood * lo, v = q + valley * lo, w = foot + hood * hi, x = q + valley * hi;
                Mat face = sign < 0 ? granite : scale(glass, .786f + .192f * randf(5 * j + k));
                if (sign > 0)
                    face.glow *= .79f + .045f * k;
                quad(u, v, x, w, face);
                if (sign > 0) {
                    // Return the mullion flange back to the glass on both edges.
                    // Evaluate the moving end points with the same two ruled edges.
                    for (float f : {.04f, .959f}) {
                        P lower = mixp(u, v, f), upper = mixp(w, x, f);
                        float half = .0022f;
                        P out = unit(crossp(upper - lower, v - u));
                        if (simd_dot(out, radial) < 0)
                            out = -out;
                        P side = unit(v - u);
                        quad(lower, upper, upper + out * .0034, lower + out * .0034, blueblack);
                        quad(lower + out * .0034, upper + out * .0034, upper + out * .0034 + side * half,
                             lower + out * .0034 + side * half, nickel);
                    }
                }
                if (k == 0 || k == 4 || sign > 0)
                    tube(w, x, k == 4 ? .007f : .004f, k == 4 ? granite : nickel, 6);
                if (sign < 0) {
                    P s = mixp(u, v, .227), r = mixp(w, x, .227);
                    tube(s, r, .0058, returnStone, 6);
                    tube(mixp(u, v, .307), mixp(w, x, .307), .0037, nickel, 6);
                }
            }
            if (sign > 0)
                tube(q, q + valley, .0061, blueblack, 7);
        }
        tube(foot, foot + hood, .011, granite, 6);
    }
    P pad = base + Z * (.042 + h);
    tube(pad, pad + Z * .025, .372, blueblack, 64);
    ring(pad + Z * .027, .355, .018, .012, gold, 64);
    ring(pad + Z * .027, .288, .014, .009, porcelain, 64);
    box(pad + Z * .029, .173, .034, .01, milk);
    for (int s : {-1, 1})
        box(pad + X * s * .078 + Z * .029, .036, .257, .011, milk);
    for (int j = 0; j < 8; j++) {
        P lens = pad + polar(j * tau / 8) * .36;
        tube(lens + Z * .029, lens + Z * .041, .022, nickel, 12, .018);
        sphere(lens + Z * .046, .015, {{1, .046, .004}, .16, .265, 2.7f * fire}, 10);
        for (int k = 1; k <= 3; k++) {
            P r = polar((4 * j + k) * tau / 32);
            block(pad + r * .323 + Z * .027, r * (k == 2 ? .026 : .011), crossp(Z, r) * .008, Z * .008,
                  nickel);
        }
    }
}
void grand(float t) {
    float tick = t / beat;
    // Seven glass bays travel on vertical guides from the dark reveal to
    // the mast. Delay the next bay until its neighbour has some height.
    auto lift = [&](int bay) { return seat((tick - 3.045f - .104f * bay) / .761f); };
    float h = 1.41 + 4.981 * lift(6);
    P p = {-5.22, -3.8, 0};

    P x = polar(-.176), y = crossp(Z, x);
    Mat midnight = {{.02, .069, .091}, .786, .195, .052}, steel = {{.319, .395, .401}, .82, .196},
        edge = {{.697, .601, .46}, .69, .267, .27}, sailglass = {{.02, .239, .25}, .689, .168, .19};
    // A single bent sheet with a recessed dark spine down the west cheek.
    auto wall = [&](float u, float v, float height) {
        float w = .968 - .151 * v * v;
        return p + x * (w * u + .067 * v) - y * (.658 - .312 * u * u) + Z * (v * height);
    };
    for (int i = 0; i < 28; i++) {
        float u = i / 14.f - 1, v = u + 1 / 14.f;
        float h = 1.41 + 4.981 * lift(i / 4);
        P a = wall(u, 0, h), b = wall(v, 0, h), c = wall(v, 1, h), d = wall(u, 1, h);
        P n = unit(crossp(b - a, d - a));
        float streak = .03 + .625 * expf(-powf((u + .519) * 4.42, 2));
        Mat pane = scale(i == 2 || i == 3 ? midnight : blue, .78 + .25 * randf(i + 426));
        if (i > 4)
            pane.c = mixp(pane.c, P{.707, .442, .189}, streak);
        pane.glow = (i > 4 ? .179 : .021);
        quad(a, b, c, d, pane);
        if (i == 0 || i == 4 || i == 27)
            tube(a + n * .01, d + n * .01, .016, edge, 8);
        else if (!(i % 3))
            tube(a + n * .003, d + n * .003, .006, steel, 6);
        for (int j = 1; j < h * 10.1f; j++) {
            float f = 1 - j * .099f / h;
            P left = mixp(a, d, f) + n * .004, right = mixp(b, c, f) + n * .004;
            quad(left, right, right + Z * .007, left + Z * .007, j % 9 ? midnight : steel);
            if (randf(1771 * i + 31 * j) > .981)
                quad(left + Z * .012, right + Z * .012, right + Z * .053, left + Z * .053, lit(.162));
            if (j == 38 && i % 2 == 0) {
                P q = mixp(wall(v + 1 / 14.f, 0, h), wall(v + 1 / 14.f, 1, h), f);
                beam(left + n * .011 + Z * (i % 4 ? .295 : 0.), q + n * .011 + Z * (i % 4 ? 0. : .295),
                     .022, .018, steel, y);
            }
        }
        beam(d, c, .036, .024, edge);
        if (tick < 5.11f) {
            // Return cheeks travel with each bay. Both sides meet a straight
            // rear plane so no daylight shows through the stepped roof.
            auto back = [&](float t, float z) {
                return mixp(wall(-1, z, h), wall(1, z, h), .5f * (t + 1)) + y * .876;
            };
            float close = ramp(4.42f, 4.78f, tick);
            quad(d, c, mixp(back(v, 1), c + y * .876, close), mixp(back(u, 1), d + y * .876, close),
                 midnight);
            quad(back(u, 0), back(v, 0), back(v, 1), back(u, 1), midnight);
            if (i % 4 == 3 && i < 27) {
                float next = 1.41 + 4.981 * lift(i / 4 + 1);
                if (fabsf(next - h) > .0001f) {
                    P q = wall(v, 1, next), r = back(v, 1) + Z * (next - h);
                    quad(c, q, r, back(v, 1), steel);
                    // The tapered sides have different slopes during deployment.
                    quad(b, q, c, c, steel);
                    quad(back(v, 0), back(v, 1), r, r, midnight);
                    beam(c, back(v, 1), .029, .027, edge);
                }
            }
        } else
            quad(d, c, c + y * .876, d + y * .876, midnight);
    }
    for (int s : {-1, 1}) {
        float h = 1.41 + 4.981 * lift(s < 0 ? 0 : 6);
        P a = wall(s, 0, h), d = wall(s, 1, h), b = a + y * .877, c = d + y * .877;
        quad(a, b, c, d, midnight);
        for (int j = 0; j < 5; j++)
            tube(a + y * (j * .173 + .088), d + y * (j * .173 + .088), .011, steel, 6);
        for (int k = 1; k < h * 9; k++) {
            P q = mixp(a, d, 1 - k * .108f / h) + x * s * .006;
            quad(q, q + y * .877, q + y * .877 + Z * .012, q + Z * .012, steel);
        }
    }
    if (tick >= 5.11f)
        quad(wall(-1, 0, h) + y * .876, wall(1, 0, h) + y * .876, wall(1, 1, h) + y * .876,
             wall(-1, 1, h) + y * .876, midnight);
    // The crown's bottom chord is flat. The rising arc terminates at the
    // mast, with the horizontal louvres clipped against the bow of the sail.
    float f = seat((tick - 4.37) / .52);
    auto ridge = [&](float u) {
        return p + x * (-.784f + 1.613f * u) - y * (.342 + .083 * sinf(PI * u)) + Z * h;
    };
    auto arch = [&](float u) { return .033f + f * (.817f - .594f * (1 - u) * (1 - u)); };
    for (int j = 0; j < 32; j++) {
        float u = j / 32.f, v = (j + 1) / 32.f;
        P a = ridge(u), b = ridge(v), c = b + Z * arch(v), d = a + Z * arch(u);
        quad(a, b, c, d, scale(sailglass, .884 + randf(j + 31) * .221));
        quad(a + y * .284, b + y * .284, c + y * .284, d + y * .284, midnight);
        quad(d, c, c + y * .284, d + y * .284, nickel);
        if (j == 0)
            quad(a, d, d + y * .284, a + y * .284, edge);
        if (j == 31)
            quad(b, c, c + y * .284, b + y * .284, edge);
        beam(d, c, .029, .029, lit(.793));
        if (j % 4 == 0)
            tube(a, d, .006, steel, 6);
        for (int k = 1; k * .075 < arch(u); k++) {
            P z = Z * (k * .075) - y * .003;
            quad(a + z, b + z, b + z + Z * .009, a + z + Z * .009, steel);
        }
    }
    P foot = ridge(1) + Z * .018;
    P mast = foot + Z * arch(1);
    tube(foot, mast, .031, edge, 12, .023);
    // A hinged mast rides flat behind the sail. It pivots upright
    // before the last telescoping section runs out.
    float swing = 1.496f * (1 - ramp(4.423f, 4.913f, tick));
    P axis = Z * cosf(swing) - x * sinf(swing);
    float antenna = .061 + 1.08 * seat((tick - 4.36) / .308) + .561 * seat((tick - 4.741) / .303);
    tube(mast, mast + axis * antenna, .03, Mat{{.93, .362, .131}, .72, .232, .79}, 14, .014);
    for (float u : {.331f, .667f, .953f}) {
        P q = mast + axis * (antenna * u);
        tube(q - axis * .032, q + axis * .01, .029, red, 10);
    }
    sphere(mast + axis * (antenna + .019), .047, {{1, .013, .003}, .15, .166, 6.8}, 12);
}
void astar(float t, P at, float yaw, float bank, float pitch) {
    size_t start = vs.size();
    Mat enamel = {{.856, .742, .504}, .146, .412, 0, 3}, ink = {{.006, .008, .012}, .25, .31},
        obsidian = {{.034, .027, .021}, .31, .389}, acrylic = {{.018, .091, .099}, .636, .287},
        redlamp = {{1, .014, .002}, .1, .19, 1 + 3 * powf(max(0.f, cosf(t * tau * 1.51)), 17)};
    // Loft paired, rolled shoulders along the actual descending lower chine.
    struct Section {
        float x, w, top, floor;
    };
    auto loft = [&](initializer_list<Section> shape, Mat m, float power) {
        vector<Section> shapev(shape);
        auto pt = [&](int i, int k) {
            Section s = shapev[i];
            float theta = k * tau / 48;
            auto curve = [&](float x) { return copysignf(powf(abs(x), power), x); };
            return P{s.x, s.w * curve(sinf(theta)),
                     (s.top + s.floor + (s.top - s.floor) * curve(cosf(theta))) * .5f};
        };
        auto index = vs.size();
        for (int i = 0; i < shapev.size(); i++)
            for (int k = 0; k <= 48; k++) {
                P p = pt(i, k),
                  n = unit(crossp(pt(min(i + 1, (int)shapev.size() - 1), k) - pt(max(0, i - 1), k),
                                  pt(i, k + 1) - pt(i, k - 1)));
                vertex(p, n, m);
                vs.back().dist = {p.x, p.y, p.z, -1};
                if (i && k) {
                    uint32_t j = index + i * 49 + k;
                    ids.insert(ids.end(), {j, j - 1, j - 49, j - 49, j - 1, j - 50});
                }
            }
    };
    loft({{-1.76, .262, .457, -.216},
          {-1.54, .442, .57, -.355},
          {-1.18, .612, .611, -.52},
          {-.55, .785, .72, -.662},
          {.23, .878, .756, -.757},
          {1.04, .886, .767, -.794},
          {1.47, .854, .731, -.798},
          {1.67, .802, .71, -.785},
          {1.89, .733, .658, -.76},
          {2.13, .693, .53, -.721},
          {2.48, .60, .24, -.666},
          {2.86, .45, -.019, -.55},
          {3.036, .289, -.166, -.477},
          {3.11, .05, -.281, -.377},
          {3.117, .001, -.325, -.333}},
         obsidian, .75);
    loft({{-1.48, .337, .134, -.263},
          {-1.39, .541, .549, -.432},
          {-1.22, .723, .769, -.52},
          {-.76, .852, .824, -.643},
          {-.35, .893, .84, -.725},
          {.4, .918, .806, -.785},
          {.994, .918, .803, -.799},
          {1.16, .90, .76, -.807},
          {1.32, .728, .715, -.732}},
         enamel, .54);
    loft({{-1.62, .138, .776, .474},
          {-1.4, .46, 1.00, .404},
          {-1.228, .582, 1.207, .43},
          {-.961, .65, 1.242, .535},
          {.43, .643, 1.218, .56},
          {.683, .574, 1.171, .54},
          {.947, .446, 1.04, .55},
          {1.08, .21, .784, .59}},
         enamel, .57);
    tube(P{-1.32, 0, .71}, P{-1.897, 0, .908}, .202, nickel, 24, .159);
    tube(P{-1.885, 0, .906}, P{-1.91, 0, .917}, .136, ink, 24);
    // Taper, tailplane, swept fin with lower ventral skate.
    tube(P{-1.319, 0, .11}, P{-6.39, 0, .424}, .407, obsidian, 32, .137);
    auto fin = [&](P a, P b, P c, P d, float width, Mat m) {
        P s = Y * width;
        quad(a + s, b + s, c + s, d + s, m);
        quad(a - s, b - s, c - s, d - s, m);
        quad(a - s, a + s, b + s, b - s, m);
        quad(b - s, b + s, c + s, c - s, m);
        quad(c - s, c + s, d + s, d - s, m);
        quad(d - s, d + s, a + s, a - s, m);
    };
    fin(P{-5.88, 0, .377}, P{-6.334, 0, .39}, P{-7.176, 0, 1.78}, P{-6.912, 0, 1.78}, .069, obsidian);
    fin(P{-6.015, 0, .38}, P{-6.42, 0, .38}, P{-6.499, 0, -.42}, P{-6.15, 0, -.51}, .054, obsidian);
    fin(P{-7.006, 0, 1.48}, P{-7.038, 0, 1.559}, P{-6.739, 0, 1.559}, P{-6.69, 0, 1.48}, .071, nickel);
    sphere(P{-7.038, 0, 1.80}, .049, redlamp, 12);
    for (int i = 0; i < 14; i++) {
        float a = i / 14.f;
        auto cable = [](float u) { return P{-6.39f + 1.45f * u, 0, -.416f + .69f * u * u - .453f * u}; };
        tube(cable(a), cable(a + 1 / 14.f), .009, nickel, 6);
    }
    tube(P{-5.04, 0, .24}, P{-4.913, 0, -.235}, .048, ink, 8);
    for (float s : {-1.f, 1.f}) {
        P h = {-4.883f, s * 1.033f, .304f};
        beam(P{-4.83, 0, .32}, h, .47, .068, obsidian);
        block(h, X * .48, Y * .031, Z * .254, obsidian);
        sphere(h + Y * s * .041, .054, s < 0 ? Mat{{.012, .88, .167}, .1, .17, 5.2} : redlamp, 14);
        // Cowl service louvres and stamped edges.
        for (int i = 0; i < 8; i++) {
            float x = -.142 + i * .045;
            block(P{x, s * .924f, .052}, X * .029, Y * .012, Z * .162, ink);
        }
        for (int i = 0; i < 3; i++)
            box(P{-.59f + i * .397f, s * .893f, .27f}, .163, .026, .067, ink);
        tube(P{-.633f, s * .88f, .194f}, P{.481f, s * .92f, .194f}, .012, nickel, 8);
        for (int i = 0; i < 10; i++) {
            P k = {-.526f + i * .112f, s * .916f, -.472f};
            sphere(k, .014, nickel, 8);
        }
        // Embossed service plate and door reveal.
        P crest = {-.036f, s * .927f, -.221f};
        tube(crest, crest + Y * s * .011, .109, nickel, 24);
        tube(crest + Y * s * .011, crest + Y * s * .017, .088, ink, 24);
        tube(crest + Y * s * .017, crest + Y * s * .021, .075, nickel, 24);
        for (int k = 0; k < 8; k++) {
            float angle = k * tau / 8;
            sphere(crest + Y * s * .022 + (X * cosf(angle) + Z * sinf(angle)) * .052, .013, ink, 8);
        }
        for (int k = 0; k < 4; k++)
            box(crest + Z * (.021 * k - .031) + Y * s * .022, .043, .011, .012, brass);
        tube(P{-.713f, s * .881f, -.446f}, P{-.713f, s * .885f, .221f}, .009, nickel, 8);
        tube(P{-.713f, s * .881f, -.446f}, P{.522f, s * .925f, -.446f}, .009, nickel, 8);
        for (float z : {-.433f, .217f})
            box(P{.329f, s * .932f, z}, .148, .026, .031, ink);
        // Small aft window and framed cockpit, with the raked front pillar.
        auto pane = [&](P a, P b, P c, P d) {
            a.y *= s;
            b.y *= s;
            c.y *= s;
            d.y *= s;
            quad(a, b, c, d, acrylic);
            tube(a, b, .028, ink, 9);
            tube(b, c, .029, ink, 9);
            tube(c, d, .027, ink, 9);
            tube(d, a, .028, ink, 9);
        };
        pane(P{.6, .934, .52}, P{.898, .919, .52}, P{1.017, .926, .042}, P{.68, .934, .042});
        pane(P{1.066, .914, .554}, P{1.336, .855, .56}, P{1.485, .882, -.334}, P{1.221, .918, -.335});
        pane(P{1.393, .891, .557}, P{1.94, .791, .588}, P{2.49, .658, -.22}, P{1.553, .911, -.329});
        pane(P{1.514, .76, -.426}, P{2.395, .593, -.311}, P{2.243, .542, -.515}, P{1.61, .667, -.568});
        tube(P{1.509f, s * .883f, -.333f}, P{1.37f, s * .844f, .562f}, .029, nickel);
        tube(P{1.552f, s * .941f, -.113f}, P{2.388f, s * .734f, -.11f}, .016, ink, 8);
        tube(P{1.183f, s * .919f, -.401f}, P{1.05f, s * .908f, .595f}, .023, ink, 8);
        tube(P{.431f, s * .93f, .53f}, P{.56f, s * .929f, -.497f}, .012, nickel, 8);
        // Pilot footrest and two tubular steel skid bows.
        P foot = {0, s * 1.038f, -1.418f};
        for (float x : {-.684f, .723f}) {
            P a = P{x, s * .53f, -.596f}, b = P{x, s * .958f, -.843f};
            tube(a, b, .042, obsidian);
            tube(b, foot + X * x, .042, obsidian);
            tube(mixp(a, b, .72), b, .049, nickel);
            box(foot + X * x, .161, .104, .097, ink);
        }
        tube(foot - X * .851, foot + X * 1.48, .041, obsidian);
        tube(foot + X * 1.48, foot + X * 1.58 + Z * .021, .042, brass);
        tube(foot + X * 1.58 + Z * .021, foot + X * 2.112 + Z * .279, .041, obsidian, 12, .032);
        tube(foot + X * .68 + Z * .321, foot + X * 2.184 + Z * .321, .031, ink);
        for (float x : {1.024f, 1.79f})
            tube(foot + X * x + Z * .325, P{x, s * .686f, -.564f}, .022, nickel);
    }
    // Windshield swept around the nose, two panes either side of the spine.
    for (int i = -10; i < 10; i++) {
        auto glassPt = [](int j, int k) {
            float u = j * .1f, v = k * .2f;
            return P{1.939f + .981f * v - .477f * v * u * u + .083f * sinf(PI * v),
                     u * (.746f - .091f * v),
                     .689f - .888f * v - .103f * u * u * (1 - v) + .044f * sinf(v * PI)};
        };
        for (int k = 0; k < 5; k++) {
            P q = glassPt(i, k), r = glassPt(i + 1, k), b = glassPt(i, k + 1);
            quad(q, r, glassPt(i + 1, k + 1), b, acrylic);
            if (i % 10 == 0)
                tube(q, b, .027, brass, 8);
        }
        tube(glassPt(i, 0), glassPt(i + 1, 0), .036, ink, 8);
        tube(glassPt(i, 5), glassPt(i + 1, 5), .043, brass, 8);
    }
    P flashlight = {1.903, 0, -.988};
    tube(P{1.92, 0, -.62}, flashlight, .104, ink);
    sphere(flashlight, .142, nickel, 20);
    sphere(flashlight + X * .106 - Z * .039, .081, white, 14);
    tube(P{-1.284, 0, -.376}, P{-1.411, 0, -.836}, .046, obsidian);
    sphere(P{-1.41, 0, -.884}, .183, obsidian, 20, P{1, 1, .824});
    // LAPD on the flat cheek of the engine shroud.
    auto stripe = [&](float x, float z, float u, float v) {
        P p = {x - .944f, -.672f, z + .798f}, q = {u - .944f, -.672f, v + .798f};
        beam(p, q, .056, .014, ink, Y);
        sphere(p, .028, ink, 10);
        sphere(q, .028, ink, 10);
    };
    stripe(0, .303, 0, 0);
    stripe(0, 0, .172, 0);
    stripe(.234, 0, .34, .307);
    stripe(.34, .307, .448, 0);
    stripe(.27, .113, .404, .113);
    stripe(.54, 0, .54, .31);
    stripe(.54, .31, .686, .31);
    stripe(.686, .31, .737, .264);
    stripe(.737, .264, .737, .186);
    stripe(.737, .186, .679, .15);
    stripe(.679, .15, .54, .15);
    stripe(.84, 0, .84, .31);
    stripe(.84, .31, .966, .31);
    stripe(.966, .31, 1.048, .247);
    stripe(1.048, .247, 1.048, .062);
    stripe(1.048, .062, .966, 0);
    stripe(.966, 0, .84, 0);
    // Starflex head with three pitch links. The main rotor turns clockwise from above.
    tube(Z * 1.21, Z * 1.743, .063, nickel, 16);
    tube(Z * 1.218, Z * 1.441, .156, ink, 20, .087);
    tube(Z * 1.508, Z * 1.54, .204, gold, 24);
    tube(Z * 1.654, Z * 1.753, .113, obsidian, 20);
    for (int j = 0; j < 3; j++) {
        P u = polar(-t * (394 * tau / 60) + j * tau / 3), v = crossp(Z, u);
        P a = Z * 1.682 + u * .283, b = Z * 1.714 + u * .812, c = Z * 1.824 + u * 5.08;
        tube(Z * 1.698, a, .077, nickel, 10);
        tube(a, b, .049, ink, 10);
        tube(Z * 1.51 + u * .147, a + v * .081, .021, brass, 8);
        beam(b, c, .259, .022, obsidian);
        beam(c, c + u * .173, .252, .021, nickel);
    }
    P root = {-6.293, .179, .41};
    tube(root - Y * .319, root, .128, nickel, 12);
    for (int i = 0; i < 2; i++) {
        float b = t * 217 + i * PI;
        P u = X * cosf(b) + Z * sinf(b);
        beam(root + u * .079, root + u * .82, .152, .026, ink, Y);
        beam(root + u * .542, root + u * .651, .153, .029, nickel, Y);
        beam(root + u * .82, root + u * .935, .153, .023, red, Y);
    }
    P f = polar(yaw) * cosf(pitch) + Z * sinf(pitch), s = unit(crossp(Z, f));
    s = s * cosf(bank) + crossp(f, s) * sinf(bank);
    P up = crossp(f, s);
    auto rot = [&](P p) { return f * p.x + s * p.y + up * p.z; };
    for (size_t i = start; i < vs.size(); i++) {
        vs[i].p = at + rot(vs[i].p) * .166;
        vs[i].n = rot(vs[i].n);
    }
}

} // namespace DTLA
