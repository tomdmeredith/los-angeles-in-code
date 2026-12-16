// 404 S Figueroa. The wide end of Portman's podium faces NE along
// Figueroa. The outer drums occupy the four corners of that square.
// LARIAC 2127218. Lot and heights enlarged for the moving illustration.
void bonaventure(float T) {
    if (T <= 22.26f)
        return;
    const Lot site = {{13.28563, -5.26406, .33013}, .910, .05, {1.125, 1.125, 1.242}};
    const Mat stone = {{.701, .609, .444}, .15, .42, .048}, nickel = {{.604, .623, .569}, .76, .239},
              ink = {{.013, .024, .038}, .49, .26}, cool = {{.065, .219, .29}, .715, .203, .089},
              sky = {{.381, .572, .596}, .761, .169, .123},
              amber = {{.356, .155, .067}, .737, .223, .107};
    const size_t first = vs.size();
    const float age = T - 22.26f;
    const P core = X * .481f - Y * .361f;
    auto drum = [](P p, float bottom, float top, float rad, Mat finish, int facets = 32) {
        if (top > bottom + .0001f)
            tube(p + Z * bottom, p + Z * top, rad, finish, facets);
    };
    // Six courses of concrete lift out of the block. The southwest terrace
    // is narrower, with cross-street walks pulling out of the return walls.
    float mount = contact(age, .423, .019);
    float deck = 1.07f * mount;
    box(Z * (deck * .5 - .223), 4.53, 3.55, deck + .438, citySeal::walnut);
    for (int j = 0; j < 6; j++) {
        float h = .184f * j;
        float cap = min(deck, h + .158f);
        if (cap <= h)
            continue;
        float width = j > 2 ? 3.942 : 3.83;
        P step = Z * ((h + cap) * .5);
        box(step, 4.594, width - .194, cap - h, stone);
        box(Z * cap, 4.656, width, .041, j == 5 ? nickel : citySeal::obsidianTrim);
        for (int side : {-1, 1})
            for (int bay = 0; bay < 9; bay++) {
                P p = step + Y * (side * (width * .5 - .093)) + X * ((bay - 4) * .48f);
                box(p, .34, .024, (cap - h) * .43, bay % 4 ? ink : amber);
            }
    }
    box(Z * deck + X * .524, 3.616, 3.942, .067, stone);
    box(Z * deck - X * 1.795, 1.055, 3.651, .061, stone);
    box(Z * (deck + .052) - X * 1.807, .628, 1.27, .053, cool);
    for (int s : {-1, 1}) {
        box(Z * (deck + .084) - X * 1.807 + Y * s * .672, .689, .047, .041, nickel);
        box(Z * (deck + .084) - X * (1.807 + s * .345), .047, 1.35, .041, nickel);
        for (int n = 0; n < 5; n++)
            box(Z * (deck + .071) - X * 2.238 + Y * s * (.246 + .306 * n), .093, .201, .071, amber);
    }
    for (int j = 0; j < 3; j++) {
        P u = j == 2 ? X : j == 0 ? Y : -Y, v = crossp(Z, u);
        P joint = (j == 2 ? X * 2.27 : -X * 1.82 + u * 1.782) + Z * deck * (j == 1 ? .51 : .812);
        float reach = contact(age - .28f - j * .113f, .657, .03);
        if (reach < .018)
            continue;
        P span = u * (reach * (j == 2 ? .789 : 1.076));
        P mid = joint + span * .5;
        block(mid, span, v * .333, Z * .097, stone);
        for (int s : {-1, 1})
            block(mid + Z * .076 + v * s * .142, span, v * .041, Z * .104, brass);
        block(joint + span, u * .17, v * .398, Z * .117, nickel);
        P seat = joint + span * .874;
        drum(seat - Z * seat.z, -.13, seat.z - .019, .068, stone, 10);
    }
    // The glass hangs from the roof. Each new course is exposed through
    // the podium as the leading ring pulls up. Keep the vertical bands of
    // reflected sky continuous across the seams between floors.
    auto cylinder = [&](P p, float radius, float lift, int count, int index) {
        float h = deck + .052, top = h + lift;
        if (lift < .002)
            return;
        int faces = index == 4 ? 40 : 32;
        float spin = (index % 2 ? -1 : 1) * 1.807 * (1 - ramp(.1, 5.31, lift));
        drum(p, h, top, radius - .004, ink, faces);
        float pitch = .224;
        for (int k = 0; k < faces; k++) {
            float a = spin + tau * k / faces, b = spin + tau * (k + 1) / faces;
            P l = p + polar(a) * radius, r = p + polar(b) * radius;
            float gleam = .5 + .5 * cosf(3 * a - 1.18f);
            Mat tone = cool;
            tone.c =
                mixp(mixp(amber.c, cool.c, ramp(.012, .139, gleam)), sky.c, ramp(.728, .946, gleam));
            if (k == 15 || k == 23 || k == 6)
                tone = Mat{{.552, .673, .69}, .691, .248, .177};
            tone = scale(tone, (k % 7 == 2 ? .417f : .94f) + .218f * randf(109 * index + k));
            for (int j = 0; j < count; j++) {
                float above = top - j * pitch, z = max(h, above - pitch + .018f);
                if (above <= z)
                    break;
                int hash = 5320 + index * 997 + k * 71 + j;
                Mat pane = scale(tone, .818 + .302 * randf(hash));
                if (randf(hash + 43) > .972)
                    pane = lit(.322 + .38 * randf(hash + 226));
                quad(l + Z * z, r + Z * z, r + Z * above, l + Z * above, pane);
            }
        }
        drum(p, top, top + .049, radius + .018, nickel);
        drum(p, top + .049, top + .069, radius * .866, scale(nickel, .49));
        drum(p, top + .069, top + .092, radius * .588, stone);
        if (index < 4) {
            P u = polar(PI * .25 + PI * .5 * index), v = crossp(Z, u);
            for (int s : {-1, 1})
                drum(p - u * (radius * .664) + v * s * .093, top + .046, top + .182, .081, stone, 12);
            block(p - u * (radius * .618) + Z * (top + .109), u * .162, v * .292, Z * .103, stone);
        }
        P arm = polar(spin + tau * .25 * index) * radius;
        beam(p + Z * (top + .109), p + arm * .975 + Z * (top + .109), .066, .055, brass);
    };
    // Two diagonally opposite drums answer the other two. The lift
    // equipment is between them on the four faces of the central tower.
    float main = contact(age - .092, 1.379, .016);
    float peak = deck + .052 + main * 5.995f;
    cylinder(core, .642, main * 5.995f, 27, 4);
    for (int j = 0; j < 4; j++) {
        float phase = j * PI * .5;
        P u = polar(phase), v = crossp(Z, u);
        float turn = age - .36f - .623f * (j % 2) - .097f * (j / 2);
        float lift = contact(turn, 1.163, .018);
        P p = core + (u + v) * .909;
        cylinder(p, .532, 5.371f * lift, 24, j);
        // Glazed passages join each guest wing to the elevator core.
        float link = min(main * 5.995f, lift * 5.371f);
        if (link > .021) {
            P d = unit(u + v), side = crossp(Z, d);
            P neck = core + d * .698 + Z * (deck + .052);
            block(neck + Z * (link * .5), d * .278, side * .317, Z * link, ink);
            block(neck + Z * link, d * .269, side * .323, Z * .049, stone);
            for (int n = 1; n * .42f < link; n++)
                block(neck + Z * (link - n * .42), d * .239, side * .335, Z * .03,
                      n % 3 ? nickel : brass);
        }
        if (main < .004)
            continue;
        float high = peak + .472f * main;
        P shaft = core + u * .714;
        for (int s : {-1, 1}) {
            P q = shaft + v * (s * .099);
            drum(q, deck, high, .064, stone, 10);
            drum(q, high, high + .148f * main, .098, stone, 12);
        }
        float run = high - deck;
        block(shaft + Z * (deck + run * .5), v * .124, u * .068, Z * run, ink);
        float ride =
            ramp(.88 + j * .114, 2.69 + j * .318, age) - ramp(4.67 + j * .458, 6.87 + j * .182, age);
        P cab = shaft + u * .102 + Z * (deck + run * (.026f + .907f * ride));
        float h = min(.268f, run * .75f);
        drum(cab, -h * .5, h * .5, .104, cool, 12);
        for (int s : {-1, 1})
            drum(cab, s * h * .49 - .022, s * h * .49 + .022, .117, gold, 12);
        block(cab + u * .102, v * .171, u * .048, Z * (h * .619), lit(2.741));
    }
    // The revolving lounge on 35 turns inside its stationary outer ring.
    float rise = contact(age - 1.687f, .58, .027);
    if (rise > .002) {
        float start = peak + .078f, roof = start + .398f * rise;
        float spin = ramp(1.76, 2.67, age) * .311 + max(0.f, age - 2.3f) * .49;
        drum(core, start, roof, .634, ink);
        for (int k = 0; k < 24; k++) {
            P u = polar(spin + tau * k / 24), v = crossp(Z, u);
            block(core + u * .641 + Z * ((roof + start) * .5), u * .023, v * .14,
                  Z * ((roof - start) * .697), k % 5 < 2 ? lit(1.001) : amber);
        }
        drum(core, roof, roof + .093, .668, nickel);
        drum(core, roof + .093, roof + .146, .53, stone);
        drum(core, roof + .146, roof + .159, .395, citySeal::oxidized);
    }
    site.fix(first, O, -.256f * (1 - mount));
}
