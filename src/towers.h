// The silhouette study. Coordinates are county roof centers in kilometres.
// The model exaggerates height differently from site to site to keep the
// civic center readable. Each stack has its own clock and structural action.
namespace Core {
const Mat smoke = {{.047, .069, .076}, .62, .28, .017, 7},
          lake = {{.049, .242, .287}, .63, .228, .047, 7},
          umber = {{.278, .107, .039}, .47, .312, .019, 7},
          agate = {{.707, .581, .398}, .31, .274, .022, 7}, silver = {{.614, .605, .524}, .73, .234},
          pearl = {{.882, .804, .585}, .186, .311}, seam = {{.018, .029, .033}, .568, .336},
          honey = {{.893, .399, .07}, .698, .253};
float lock(float age, float length) {
    return contact(age, length, .033);
}
void cap(P p, float r, float light) {
    tube(p, p + Z * .0026, r, scale(seam, 1.47), 24);
    ring(p + Z * .0028, r * .813, .00087, .00065, silver, 24);
    for (int j = 0; j < 4; j++)
        sphere(p + polar(j * PI * .5) * r * .964 + Z * .003, .00132, lit(.04 + 2 * light), 6);
}
void ribbed(P p, float w, float d, float h, Mat wall, Mat ribs, int count, float width = .0012f) {
    box(p + Z * (.5 * h), w, d, h, wall);
    for (int side : {-1, 1})
        for (int j = 0; j < count; j++) {
            float u = j / (count - 1.f) - .5f;
            box(p + P{u * w, .5f * d * side, .5f * h}, width, .0025, h, ribs);
            box(p + P{.5f * w * side, u * d, .5f * h}, .0025, width, h, ribs);
        }
}
void pin(P p, float h) {
    if (h <= .0001)
        return;
    tube(p, p + Z * h, .00093, brass, 6);
    sphere(p + Z * h, .00167, {{1, .036, .011}, .12, .22, 2.16}, 8);
}
void aon(float t) {
    // Three courses, deep black vertical fins and pale granite corner rails.
    size_t first = vs.size();
    float z = 0;
    for (int j = 0; j < 3; j++) {
        // Upper sections turn on the seam below. Land the granite corners
        // in succession, with a short dwell before the next section seats.
        size_t course = vs.size();
        float age = t - .543f * j;
        float h = .003 + .159 * lock(age, .818);
        P p = Z * z;
        ribbed(p, .094, .061, h, smoke, seam, 14, .0016);
        // Twenty office floors per drum. The dark fins pass continuously
        // over the strips of glass. Every seventh return is a deeper recess.
        for (int k = 0; k < 20; k++) {
            float top = h - k * .0081f - .0017f;
            if (top <= .00003f)
                break;
            P pane = Z * min(top, .0058f);
            for (int axis = 0; axis < 2; axis++)
                for (int sign : {-1, 1}) {
                    P n = (axis ? X : Y) * sign;
                    P origin = p + n * (axis ? .04724 : .03074) + Z * top;
                    P pitch = crossp(Z, n) * ((axis ? .061 : .094) / 13);
                    for (int bay = 1; bay < 12; bay++) {
                        P a = origin + pitch * (bay - 6.5), b = a + pitch;
                        float reflect = randf(bay * 711 + 23 * j + 13 * axis + k * 117);
                        Mat paneGlass = scale(smoke, .52 + .65 * reflect);
                        if (k % 7 == 0)
                            paneGlass = seam;
                        if (reflect > .975f)
                            paneGlass = lit(.131f);
                        quad(a, b, b - pane, a - pane, paneGlass);
                    }
                }
        }
        for (int a : {-1, 1})
            for (int b : {-1, 1}) {
                P q = p + X * (.045 * a) + Y * (.029 * b);
                box(q + Z * h * .5, .0083, .0092, h, pearl);
                box(q + Y * b * .005 + Z * h * .5, .0024, .0014, h, brass);
            }
        z += h;
        box(Z * z, .095, .064, .0078, seam);
        box(Z * (z + .003), .095, .064, .0012, silver);
        if (j)
            civicworks::pivot(course, p, Z,
                              (j == 1 ? .965 : -1.218) * (1 - contact(age - .148, .726, .016)));
    }
    cap(Z * (z + .005), .023, ramp(1.85, 2.06, t));
    pin(Z * z + X * .034, .022 * lock(t - 1.86, .488));
    Lot{{13.1955, -5.6352, .2967}, .91, 1, {1.46, 1.46, 1.244}}.fix(first);
}
void twins(float t) {
    // Twin dark slabs. A single pair of brass shoes runs up opposing faces
    // like the counterweights below. The roof lands behind each shoe.
    for (int j = 0; j < 2; j++) {
        size_t first = vs.size();
        // The second roof overtakes the first at the midway stop.
        auto stroke = [&](float age) {
            return .53f * lock(age, .748f) + .47f * lock(age - (j ? .46f : 1.067f), .824f);
        };
        float h = .008 + .331 * stroke(t - .353f * j);
        Mat basalt = smoke;
        basalt.c = P{.091, .098, .084};
        ribbed(O, .076, .047, h, basalt, scale(silver, .53), 10, .00075);
        for (int i = 0; i < 17; i++) {
            float z = .018 * (i + 1);
            if (z > h - .002)
                break;
            box(Z * z, .077, .048, .00162, scale(pearl, .49));
        }
        for (int k = 0; k < 2; k++) {
            float z = .008 + .331 * stroke(t - .353f * j - k * .265f);
            box(Z * z, .079, .05, .0033, k ? honey : pearl);
        }
        box(Z * (h + .004), .068, .04, .0062, seam);
        cap(Z * (h + .007), .017, ramp(1.91, 2.44, t));
        Lot{{j ? 13.1991f : 13.1354f, j ? -5.3784f : -5.4602f, j ? .3193f : .3141f},
            2.48,
            1,
            {1.21, 1.21, 1.244}}
            .fix(first);
    }
}
void gas(float t) {
    // The centre drum rises in the space between the two wings. Leave a
    // separate channel along each face for the last pair of bronze aprons.
    size_t first = vs.size();
    const Mat petrol = {{.015, .118, .135}, .67, .194, .023, 7},
              slate = {{.013, .039, .065}, .68, .242, .013, 7}, ash = {{.333, .301, .265}, .61, .261};
    float core = .01 + .428 * lock(t, 1.143);
    tube(-Z * .008, Z * core, .0289, petrol, 36);
    for (int i = 0; i < 18; i++) {
        P p = polar(tau * i / 18) * .0289;
        tube(p, p + Z * core, .00084, silver, 5);
        for (int j = 1; j < core / .0136f; j++) {
            P a = polar(tau * i / 18) * .02944 + Z * (core - j * .0136f),
              b = polar(tau * (i + 1) / 18) * .02944 + Z * a.z;
            quad(a, b, b + Z * .003, a + Z * .003, j % 6 ? slate : ash);
        }
    }
    for (int j : {-1, 1}) {
        float h = .007 + .408 * contact(t - .893 - .252 * j, 1.261, .014);
        P q = X * j * .043;
        ribbed(q, .023, .057, h, slate, silver, 4, .0012);
        for (int k = 1; k < 31; k++)
            if (k * .0135 < h) {
                box(q + Z * (h - k * .0135), .024, .059, k % 6 ? .00145 : .0031, k % 6 ? silver : pearl);
            }
        box(q + Z * h, .024, .059, .0046, silver);
    }
    float apron = .007 + .304 * lock(t - 1.287, .86);
    for (int j : {-1, 1}) {
        P front = Y * j * .0317;
        box(front + Z * (apron * .5), .108, .0024, apron, ash);
        // Sun and shade play differently in the blue glass and the gilt
        // cheek of each floor. Both move with the leading edge of the apron.
        for (int k = 0; k < 22; k++) {
            float z = apron - .003f - k * .0135f;
            if (z < .001)
                break;
            P p = front + Y * j * .00132f + Z * z;
            P down = Z * min(z, .0093f);
            for (int i = -4; i <= 4; i++) {
                P a = p + X * (i * .012 - .00516), b = a + X * .01032;
                Mat m = abs(i) > 2 ? slate : scale(petrol, .74 + .41 * randf(i * 39 + 19 * k));
                quad(a, b, b - down, a - down, m);
            }
        }
        box(front + Z * apron, .108, .0031, .0026, silver);
    }
    cap(Z * core, .027, ramp(1.8, 2.28, t));
    Lot{{13.5491, -5.5419, .3199}, 2.47, 1, {1.46, 1.46, 1.244}}.fix(first);
}
void calplaza(float t) {
    // The blades ride opposite sides of a thinner core. Each is a rigid
    // cassette on a sill hinge, with the turn kept clear of the central shaft.
    size_t first = vs.size();
    const Mat cobalt = {{.017, .068, .163}, .74, .221, .026, 7},
              tint = {{.036, .157, .225}, .57, .178, .043, 7};
    float h = .012 + .43 * lock(t, 1.319);
    ribbed(O, .091, .036, h, cobalt, silver, 4, .00124);
    for (int j : {-1, 1}) {
        size_t blade = vs.size();
        float age = t - .364f - .142f * j;
        float lift = lock(age, 1.259);
        float z = .011 + .394 * lift;
        P p = X * j * .016 + Y * j * .0315;
        box(p + Z * z * .5, .068, .021, z, cobalt);
        box(p + Z * z, .068, .022, .005, pearl);
        // Dark inset ribbon, full-height returns and reflected bands. The
        // alternating facets give each blade a different sky as it comes home.
        for (int i = 0; i < 30 && i * .0135f + .002 < z; i++) {
            P q = p + Y * j * .01071f + Z * (z - i * .0135f - .002f);
            P down = Z * min(q.z, .010f);
            for (int k = -2; k <= 2; k++) {
                P a = q + X * (.0126f * k - .006f), b = a + X * .012;
                Mat glass = k * j == -2 ? seam : (k * j == 1 ? tint : cobalt);
                quad(a, b, b - down, a - down, scale(glass, .72 + .56 * randf(i + 17 * k)));
            }
            if (i % 5 == 0)
                box(q - Y * j * .01071f, .069, .022, .00138, silver);
        }
        box(p + X * j * .033 + Z * (z * .5), .002, .022, z, pearl);
        box(p - X * j * .031 + Z * (z * .5), .002, .022, z, silver);
        P sill = p + X * j * .034;
        civicworks::pivot(blade, sill, Y, j * .198 * (1 - contact(age - .96, 1.081, .015)));
        tube(sill - Y * .011, sill + Y * .011, .0046, honey, 10);
    }
    box(Z * h, .094, .038, .01, silver);
    cap(Z * (h + .005), .018, ramp(1.797, 2.26, t));
    Lot{{13.7184, -5.3621, .3841}, .91, 1, {1.22, 1.22, 1.244}}.fix(first);
}
void avenue(float t) {
    // 777 Tower. Each porcelain rib rides a curved shoe up the glass veil.
    size_t first = vs.size();
    // The porcelain frame clears the roofline ahead of the glass.
    float h = .004 + .369 * lock(t - .785, 1.203);
    for (int j = 0; j < 40; j++) {
        auto point = [](int i) { return P{.053f * cosf(i * tau / 40), .034f * sinf(i * tau / 40), 0}; };
        P p = point(j), q = point(j + 1);
        quad(p, q, q + Z * h, p + Z * h, scale(smoke, .88 + .39 * randf(j + 471)));
        float top = .006 + .373 * lock(t - .412 - .393 * cosf(j * tau / 20), 1.082);
        tube(p - Z * .009, p + Z * top, .00183, pearl, 6);
        beam(p + Z * h, q + Z * h, .003, .0034, pearl);
        quad(p + Z * h, q + Z * h, Z * h, Z * h, pearl);
        for (int k = 1; k <= 8; k++)
            if (h > k * .041)
                beam(p + Z * (h - k * .041), q + Z * (h - k * .041), .0015, .0014, silver);
    }
    cap(Z * (h + .002), .023, ramp(1.64, 2.1, t));
    Lot{{12.7848, -5.6791, .2952}, .91, 1, {1.46, 1.46, 1.244}}.fix(first);
}
void ridge(float t) {
    // The pink granite shoulders of Figueroa at Wilshire.
    size_t first = vs.size();
    for (int j = 0; j < 4; j++) {
        float w = .051 - .006 * j, h = .006 + (.226 + .05 * j) * lock(t - j * .474, .876);
        for (int k = 0; k < 8; k++) {
            P n = polar(PI * .25 * k), p = n * w, left = p - crossp(Z, n) * w * .418,
              right = 2 * p - left;
            quad(left, right, right + Z * h, left + Z * h, k % 2 ? umber : agate);
            tube(left, left + Z * h, .0016, silver, 6);
            beam(left + Z * h, right + Z * h, .0026, .003, brass);
            quad(left + Z * h, right + Z * h, Z * h, Z * h, DTLA::nickel);
        }
    }
    cap(Z * (.008 + .376 * lock(t - 1.422, .876)), .024, ramp(2.1, 2.52, t));
    Lot{{12.9833, -5.4616, .3242}, .12, 1, {1.46, 1.46, 1.244}}.fix(first);
}
void north(float t) {
    size_t first = vs.size();
    // The two parts of Wells Fargo Center have opposing, clipped corners.
    for (int j = 0; j < 2; j++) {
        first = vs.size();
        float h = .006 + (.398 - .053 * j) * lock(t - .623 * j, 1.416 - .1 * j);
        P plan[] = {
            {-.043, -.031, 0}, {.047, -.031, 0}, {.047, .031, 0}, {-.019, .031, 0}, {-.043, .006, 0}};
        for (int k = 0; k < 5; k++) {
            P a = plan[k], b = plan[(k + 1) % 5], v = b - a;
            quad(a, b, b + Z * h, a + Z * h, k == 3 ? lake : umber);
            beam(a + Z * h, b + Z * h, .003, .006, seam);
            quad(a + Z * h, b + Z * h, Z * h, Z * h, silver);
            for (int l = 0; l < 8; l++)
                if (h > .018 * l) {
                    P q = a + v * (l * .125);
                    tube(q, q + Z * h, .00086, k == 3 ? pearl : honey, 5);
                }
        }
        cap(Z * (h + .003), .019, ramp(1.75, 2.07, t));
        Lot{{j ? 13.6224f : 13.6681f, j ? -5.0895f : -5.2241f, j ? .3832f : .3967f},
            .91f + PI * j,
            1,
            {1.30, 1.30, 1.244}}
            .fix(first);
    }
    first = vs.size();
    // A pale stone cage encloses the dark bronze glass of Bank of America Plaza.
    float h = .006 + .357 * lock(t - .119, 1.397);
    box(Z * h * .5, .066, .066, h, smoke);
    for (int k = 0; k < 4; k++)
        for (int i = 0; i < 9; i++) {
            P n = polar(k * PI * .5), p = n * .035f + crossp(Z, n) * ((i - 4) * .0085f);
            float y = .005 + .364 * lock(t - .49 - .225 * k - .051 * i, .823);
            box(p + Z * y * .5, .0027, .0027, y, pearl);
        }
    box(Z * (h + .005), .074, .074, .014, pearl);
    Lot{{13.5388, -5.1478, .3778}, .13, 1, {1.30, 1.30, 1.244}}.fix(first);
}
} // namespace Core
void district(float T) {
    Core::aon((T - 26.82f) * 1.431f);
    Core::twins((T - 26.66f) * 1.39f);
    Core::avenue(T - 22.834f);
    Core::gas(T - 22.991f);
    Core::calplaza(T - 22.712f);
    Core::ridge((T - 26.879f) * 1.37f);
    Core::north(T - 22.823f);
}
