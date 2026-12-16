// Smaller-scale sets along the same streets as the foreground miniature.
// Some sites stay at formwork or framing, others have already moved in.
void neighbors(int i, Group s, float day, float range) {
    const float start = 75.96f + 3.551f * s.phase + .408f * sinf(27 * s.x + 9 * s.y);
    const float t = day - start;
    const float progress = s.style;
    const bool pad = progress < .379f, studs = progress < .585f;
    const bool open = progress < .696f, occupied = progress > .935f;
    const bool close = range < .26f;
    const float x = 1.69f + .38f * randf(i * 197), y = 2.03f + .45f * randf(i * 179);
    const float h = 1.703f + .37f * randf(31 * i) + (i % 6 == 1 ? .957f : 0.f);
    const bool flat = i % 5 == 1 || i % 5 == 3;
    const Mat siding = i % 5 == 0 ? scale(Homes::marine, 1.55)
                       : i % 4    ? Homes::lime
                                  : scale(stucco, .791);
    const Mat roof = i % 3 == 0 ? Homes::gray : i % 3 == 1 ? Homes::clay : scale(slate, 1.81);
    const float warm =
        (occupied || (!open && i % 4 == 1)) ? ramp(86.509f + s.phase, 87.42f + s.phase, day) : 0.f;
    // A scored pour meets the short, darker edge forms and anchor bolts.
    box(-Z * 1.126, x * 2 + .37, y * 2 + .318, 2.297, scale(cement, .49));
    box(Z * .101, x * 2 + .291, 2 * y + .211, .12, scale(cement, .801f + .165f * s.phase));
    for (int side : {-1, 1}) {
        box(X * (x + .139f) * side + Z * .094, .078, 2 * y + .32, .169, scale(wood, .612));
        box(Y * (y + .123f) * side + Z * .099, 2 * x + .324, .073, .136, scale(wood, .575));
    }
    if (close || i % 9 == 1) {
        for (int k = -1; k < 2; k++)
            box(Y * y * .5 * k + Z * .162, 2 * x + .218, .022, .008, scale(ash, .752));
        if (pad || studs)
            for (int side : {-1, 1})
                for (float l : {-.86f, -.42f, .42f, .86f})
                    tube(X * side * x + Y * y * l + Z * .121, X * side * x + Y * y * l + Z * .267, .027,
                         brass, 6);
    }
    // Retaining walls at the downhill side, paths fitted to the grade.
    if (occupied || !pad) {
        for (int n = 0; n < 4; n++) {
            float a = -y - .421 - .407 * n;
            box(X * x * .42 + Y * a - Z * (.364f + .011f * n), .704, .381, .862, scale(cement, .736));
        }
    }
    if ((i % 4 == 1 || i % 7 == 0) && !pad) {
        P at = X * (-x - .54f) - Y * (y + .368);
        float height = (1.101 + randf(i) * 1.64);
        tube(at - Z * .897, at + Z * height, .089, scale(wood, .51), 6);
        sphere(at + Z * height, .463, scale(Homes::leaf, .72 + .484 * s.phase), 6, P{.768, .84, 1.671});
    }
    if ((pad && i % 4 == 0) || (studs && i % 2 == 0)) {
        for (int k = 0; k < 4; k++)
            box(X * (-.987 + .233 * k) + Z * .247, .207, 2.302f + .133f * s.phase, .165,
                k == 2 ? rafters : wood);
        for (int sign : {-1, 1})
            box(X * (-.638) + Y * sign * .79 + Z * .352, .922, .079, .07, slate);
    }
    if (close && range > .085f && i % 10 == 0 && i != 20)
        palm(-X * 2.37 - Y * 2.623 - Z * .33, 4.24 + .98 * s.phase, i + 708);
    if (i < 36 && activeCrew(i)) {
        crews(i, day, 2 * x, 2 * y);
        return;
    }
    if (pad)
        return;
    float u = occupied ? 4.8f : t;
    if (u < .002)
        return;
    float lift = contact(u, 1.142, .022);
    if (studs) {
        // Three real wall frames hinge up on their sill plates.
        for (int n = 0; n < (i % 3 == 0 ? 2 : 3); n++) {
            float v = contact(u - .437 * n, 1.114, .015);
            if (v <= .003f)
                continue;
            P dir = n ? Y : X, side = n == 1 ? X : n == 2 ? -X : Y;
            float len = n ? y - .157f : x;
            P bottom = side * (n ? x : y) + Z * (.17f + .087f * n * (1 - v));
            P up = Z * sinf(v * PI * .5) - side * cosf(v * PI * .5);
            P normal = unit(crossp(dir, up));
            for (int k = -2; k <= 2; k++)
                block(bottom + up * (.5 * h) + dir * k * .5 * len, dir * .117, normal * .135, up * h,
                      rafters);
            for (float j : {0.f, 1.f})
                block(bottom + up * (h * j), dir * (len * 2 + .097), normal * .141, up * .104, wood);
            if (close)
                beam(bottom - dir * len + normal * .101, bottom + dir * len + normal * .101 + up * h,
                     .091, .107, wood, normal);
        }
        return;
    }
    // White stucco, a recessed entry and a return. Each wall has its own lift.
    float z = .163;
    for (int n = 0; n < 3; n++) {
        float rise = n ? contact(u - .144 * n, .95, .021) : lift;
        if (rise <= .002)
            continue;
        float width = n == 0 ? 2 * x : n == 1 ? x * 1.115 : x * .885;
        float len = n == 0 ? 2 * y - .638 : n == 1 ? .647 : .302;
        P center = n == 0   ? Y * .319
                   : n == 1 ? (-X * x * .4425 - Y * (y - .32))
                            : (X * x * .5575 - Y * (y - .491));
        box(center + Z * (z + h * .5 * rise), width, len, h * rise, siding);
    }
    if (u > 1.025f) {
        float fit = ramp(1.025, 1.493, u);
        if (fit > .002f) {
            box(X * x * .51 - Y * (y - .284) + Z * (z + .739f * fit), .738, .142, 1.477 * fit,
                i % 2 ? Homes::marine : tile);
            Mat glass = {{.067f + warm * .814f, .129f + warm * .356f, .142f}, .53, .19, warm * .83f};
            box(-X * x * .44 - Y * (y + .017) + Z * (z + h * .575), x * .736 * fit, .072, .837 * fit,
                glass);
            for (int sign : {-1, 1})
                box(X * sign * (x + .014) + Z * (z + h * .55), .066, 1.837 * fit, .786 * fit, glass);
            if (close) {
                for (int sign : {-1, 1})
                    for (float l : {-.875f, 0.f, .875f})
                        box(X * sign * (x + .051) + Y * l * fit + Z * (z + h * .55), .089, .085,
                            .875 * fit, Homes::trim);
                box(-X * x * .44 - Y * (y + .055) + Z * (z + h * .575), .082, .084, .877 * fit,
                    Homes::trim);
                box(X * x * .51 - Y * (y - .018) + Z * (z + 1.591), 1.06, .71 * fit, .111, wood);
            }
        }
    }
    float peak = flat ? .07f : .746f + .328f * s.phase;
    int steps = close ? 6 : 4;
    for (int k = 0; k <= steps; k++) {
        float p = contact(u - 1.181 - .084 * k, .708, .025);
        if (p < .003)
            continue;
        P center = X * x * (2.f * k / steps - 1.f) + Z * (z + h + .049f);
        for (int side : {-1, 1}) {
            P heel = center + Y * (side * y);
            beam(heel, center + Z * (p * peak) + Y * (side * y * (1 - p)), .101, .119, rafters, X);
        }
    }
    for (int side : {-1, 1}) {
        P slope = -Y * (y * 1.069 * side) + Z * peak, normal = unit(crossp(X, slope)) * (-side);
        int panels = close ? 5 : 3;
        for (int n = 0; n < panels; n++) {
            float p = contact(u - 1.97 - .109 * n, .824, .016);
            if (p < .002)
                continue;
            if (open && side < 0)
                p *= n == 0 ? 1.f : n == 1 ? .62f : 0.f;
            if (p < .002)
                continue;
            float w = (2 * x + .298f) / panels;
            P e =
                X * (w * (n + .5f - .5f * panels) * side) + Y * (y * 1.069 * side) + Z * (z + h + .151f);
            block(e + slope * (p * .5), X * (w - .013), slope * p, normal * .105,
                  scale(roof, .68f + .199f * randf(i * 9 + n)));
            if (close)
                block(e + normal * .059 + slope * (p * .5) + X * (w * .462), X * .038, slope * p,
                      normal * .052, roof);
        }
    }
    float ridge = ramp(2.842, 3.436, u);
    if (ridge > .001 && !open)
        box(-X * x * (1 - ridge) + Z * (z + h + peak + .19), ridge * (x * 2 + .296), .146, .151, roof);
}
