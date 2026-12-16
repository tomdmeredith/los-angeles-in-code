// The view from the water. +Y follows the coast north. The boardwalk and
// county passes use this same insert. The hotel lots are compressed toward
// Colorado, keeping the profiles, order and different heights of the two shores.
void promenade(float b) {
    const Mat sand = {{.74, .48, .229}, .12, .75, 0, 12.f};
    auto grade = [](float x, float y) {
        return -1.385f + (x - 22) * 1.94f / 36 -
               (.19f * ramp(20, 43, abs(y)) + 1.87f * ramp(39, 83, abs(y)));
    };
    for (int j = -83; j < 83; j++) {
        auto at = [&](float x, float y) { return P{x, y, grade(x, y)}; };
        if (j < 24) {
            quad(at(4, j), at(40, j), at(40, j + 1), at(4, j + 1), sand);
            continue;
        }
        // The north end of the working beach narrows into the same
        // blue-grey shingle as the relief. Stagger that join along the
        // strand, with a lower edge where the tide has cut into the bank.
        auto shore = [&](int k, int row) {
            float v = row, x = 4.f + k * 1.5f;
            float lip = ramp(24, 34, v) * (1 - ramp(26, 32, x));
            float reach = ramp(29, 44, v + 1.31f * (23 - x) + 1.54f * sinf(x * .98f));
            P p = at(x, v);
            p.z += lip * (.055f * sinf(.82f * x + .49f * v) + .028f * cosf(1.47f * v) - .221f * reach);
            return p;
        };
        for (int k = 0; k < 24; k++) {
            auto first = vs.size();
            quad(shore(k, j), shore(k + 1, j), shore(k + 1, j + 1), shore(k, j + 1), sand);
            for (; first < vs.size(); first++) {
                auto &v = vs[first];
                float reach = ramp(25, 37, v.p.y + 1.04f * (22 - v.p.x) + 1.28f * sinf(v.p.x * .98f));
                v.c = mixp(sand.c, P{.257, .289, .321}, reach * ramp(24, 30, v.p.y));
                v.dist = {10, 10, 10, 10};
            }
        }
    }
    const Mat bone = {{.86, .76, .59}, .11, .54}, slate = {{.083, .139, .184}, .56, .31};
    const Mat brick = {{.516, .156, .063}, .131, .62}, tile = {{.684, .212, .078}, .231, .49};
    const Mat paint = {{.117, .439, .567}, .17, .394};
    const Mat hedge = {{.064, .146, .103}, .16, .69}, pavement = {{.142, .15, .144}, .28, .56};
    const float dusk = ramp(7.71, 10.52, b);
    auto window = [&](int seed) {
        return randf(seed) > .86f ? lit(.075 + .83 * dusk) : scale(glass, .54 + .78 * randf(seed + 1));
    };
    auto mass = [](float x, float y, float top, float dx, float dy, Mat m) {
        box(P{x, y, (top - 2.18f) * .5f}, dx, dy, top + 2.18f, m);
    };
    // Folded hip roofs, including the bead of the ridge and soldered eaves.
    auto hip = [&](P center, float dx, float dy, float lift, Mat m) {
        P r = X * (dx * .5f), s = Y * (dy * .5f), ridge = center + Z * lift;
        float l = max(.054f, (dy - dx * .75f) * .5f);
        box(center, dx, dy, .082, scale(m, .694));
        for (float k : {-1.f, 1.f}) {
            quad(center + r * k - s, center + r * k + s, ridge + Y * l, ridge - Y * l, m);
            quad(center + s * k - r, center + s * k + r, ridge + Y * (l * k) + X * .023,
                 ridge + Y * (l * k) - X * .023, scale(m, .88));
        }
        tube(ridge - Y * l, ridge + Y * l, .043, scale(m, 1.26), 6);
    };
    auto opening = [&](P p, float w, float h, int seed) {
        Mat pane = window(seed);
        box(p, .045, w, h, pane);
        if (w > .21f)
            box(p - X * .025, .019, .023, h, scale(bone, .9));
    };
    // South of Pico. Red tile, recessed ocean terrace, arched lantern storey.
    const float casa = -12.55f;
    for (int n : {-1, 0, 1}) {
        float y = casa + n * 1.6f, x = n ? 21.96f : 22.56f, w = n ? 1.23f : 1.97f,
              z = n ? 1.07f : 1.612f;
        mass(x + 1.42f, y, z, 2.84f, w, brick);
        box(P{x + .335f, y, -.78f}, .72f, w + .025f, 1.22f, limestone);
        box(P{x + .316f, y, -.161f}, .83f, w + .09f, .128f, bone);
        if (!n) {
            box(P{x - .207f, y, -.151f}, 1.05f, w, .114f, bone);
            box(P{x - .691f, y, -.041f}, .068f, w, .169f, limestone);
        }
        P ridge = {x + 1.42f, y, z};
        // The longer dimension of the wings runs inland.
        for (int j : {-1, 1}) {
            P side = ridge + Y * (j * (w * .25f + .02f)) + Z * .183f;
            block(side, X * 3.038f, Y * (w * .5f + .04f) - Z * (j * .366f), Z * .075f, tile);
        }
        box(ridge + Z * .38f, 3.08, .084, .074, scale(brick, 1.36));
        box(ridge, 2.993, w + .139, .099, bone);
        box(P{x + 1.31f, y + .23f, z + .43f}, .195, .167, .419, limestone);
        box(P{x + 1.31f, y + .23f, z + .651f}, .243, .223, .073, brick);
        int bays = n ? 3 : 5;
        for (int k = 0; k < bays; k++) {
            float py = y + w * ((k + .5f) / bays - .5f);
            for (int j = 0; j < (n ? 4 : 5); j++) {
                float h = j == 0 ? -1.105f : j == 1 ? -.526f : j == 4 ? 1.28f : .173f + (j - 2) * .521f;
                P p = {x - (j <= 1 ? .044f : .018f), py, h};
                opening(p, j < 2 ? .25f : .211f, j < 2 ? .398f : .292f, k * 71 + j + 7 * (n + 1));
                if (j == 0 || j == (n ? 3 : 4))
                    tube(p - X * .019 + Z * .138, p + Z * .138, .109, glass, 10);
            }
        }
    }
    for (int k = 0; k < 6; k++)
        for (int j = 0; j < 4; j++) {
            P p = {22.20f + k * .442f, casa - 2.226f, -.63f + j * .453f};
            box(p, .226, .043, .278, window(k * 5 + j));
        }
    // White timber and grey shingles at Shutters. The sun deck sits one
    // floor below the guestrooms. Paired rails cast real shadows on the bays.
    const float shutters = -7.75f;
    for (int n : {-1, 0, 1}) {
        float y = shutters + n * 1.427f, x = n < 0 ? 22.17f : n > 0 ? 21.913f : 22.688f;
        float h = n > 0 ? .926f : n < 0 ? .272f : .488f, w = 1.374f;
        mass(x + 1.36f, y, h, 2.72, w, scale(bone, n ? .846 : 1.0));
        hip(P{x + .481f, y, h}, 1.146f, w + .055f, .303f, slate);
        box(P{x + 1.847f, y, h}, 1.744, w, .123, slate);
        P chim = {x + .47f, y - .356f, h + .302f};
        box(chim, .119, .153, .69, bone);
        box(chim + Z * .343, .177, .189, .075, slate);
        for (int j = 0; j < (n > 0 ? 4 : 3); j++) {
            P p = {x - .038f, y, h - .279f - .495f * j};
            for (int k : {-1, 0, 1})
                opening(p + Y * (.45f * k), .342, .364, 100 + j * 11 + n * 7 + k);
            box(p - X * .104 - Z * .185, .37, w, .05, bone);
            box(p - X * .281 - Z * .038, .037, w, .033, bone);
            for (int k = -4; k <= 4; k++)
                box(p - X * .28 + Y * (.161 * k) - Z * .105, .031, .024, .142, bone);
        }
        for (float s : {-1.f, 1.f})
            box(P{x - .284f, y + s * .66f, (h - 1.481f) * .5f}, .072, .064, h + 1.481f, bone);
    }
    // Lower south-beach frontage. A pitched roof alternates with a
    // parapet, deep stoops and the larger stepped masonry of Ocean Avenue.
    auto lot = [&](float x, float y, float z, float dx, float dy, int seed, bool shingle) {
        float atten = (1 - .41f * ramp(26, 42, x)) * (1 - .32f * ramp(11, 42, y));
        Mat wall = scale(seed % 4 == 1   ? brick
                         : seed % 4 == 2 ? bone
                                         : limestone,
                         atten * (.507f + .503f * randf(seed)));
        wall.c = mixp(wall.c, P{.136, .185, .211}, (1 - atten) * .45);
        mass(x, y, z, dx, dy, wall);
        if (shingle)
            hip(P{x, y, z}, dx + .075f, dy + .078f, .13f + .079f * dy, seed % 2 ? tile : slate);
        else {
            box(P{x, y, z}, dx + .117f, dy + .106f, .089f, scale(wall, 1.14f));
            box(P{x + .148f, y + .061f, z + .113f}, dx * .51f, dy * .474f, .178f,
                seed % 3 ? slate : wall);
        }
        int floors = (x > 31 ? 3 : 1) + seed % 3;
        for (int j = 0; j < floors; j++) {
            P p = {x - dx * .5f - .007f, y, z - .263f - .412f * j};
            box(p, .037f, dy * .831, .222f, window(742 + seed * 4 + j));
            box(p - X * .013 - Z * .156, .117f, dy * .931, .054f, wall);
            for (int side : {-1, 1})
                box(p + Y * (side * dy * .171f) - X * .027, .044, .083, .258, wall);
            box(P{x, y - .5f * dy, p.z}, dx * .82f, .039, .23, scale(glass, 1.21));
            for (float side : {-1.f, 1.f})
                box(P{x + dx * .189f * side, y - .5f * dy - .014f, p.z}, .092, .067, .262, wall);
            if (j == 0 || seed % 2 == 1)
                box(P{x, y - .5f * dy - .063f, p.z - .157f}, dx * .901, .161, .053, wall);
        }
    };
    for (int j = 0; j < 9; j++) {
        float y = -16.53f - 2.322f * j;
        lot(23.81f + .28f * randf(218 + j), y, -.194f + .602f * randf(j + 234), 2.51f, 1.916f, 521 + j,
            j % 3 != 0);
    }
    lot(23.62, -3.81, .314, 2.64, 2.16, 65, true);
    lot(23.97, -.946, .487, 2.81, 2.27, 136, false);
    for (int j = 0; j < 13; j++)
        lot(27.731f, -.701f - j * 2.693f, .46f + 1.337f * randf(220 + j), 2.415f, 2.356f, 516 + j,
            j % 4 == 0);

    // Pacific Coast Highway slips below the park. The crest follows
    // the measured grade of the bluff, cut into facets of warm sandstone.
    auto crest = [](float y) {
        return .644f + .053f * max(0.f, y) + .11f * ramp(6, 21, y) - 1.49f * ramp(36, 61, y);
    };
    auto toe = [](float y) {
        return 24.19f + .019f * y + .63f * ramp(16, 34, y) + 3.85f * ramp(33, 61, y);
    };
    auto park = [&](float y) {
        return P{27.51f + .021f * y + 3.04f * ramp(33, 61, y) + .33f * sinf(.46f * y), y, crest(y)};
    };
    auto edge = [&](float y) { return P{toe(y), y, -1.164f + .001f * y - .706f * ramp(38, 53, y)}; };
    auto escarp = [&](int j, float f) {
        float y = 4.37f + j * .648f;
        P q = mixp(edge(y), park(y), f);
        float cut =
            (.35f * randf(782 + j) + .58f * sinf(.87f * y) + .161f * cosf(1.97f * y)) * sinf(PI * f);
        return q + X * cut + Z * (.149f * sinf(f * PI * 2) + .182f * cut);
    };
    for (int j = 0; j < 88; j++) {
        P l = escarp(j, 0), r = escarp(j + 1, 0), p = escarp(j, 1), q = escarp(j + 1, 1);
        for (int k = 0; k < 3; k++) {
            float lo = k / 3.f, hi = (k + 1) / 3.f;
            quad(escarp(j, lo), escarp(j + 1, lo), escarp(j + 1, hi), escarp(j, hi),
                 scale(k == 1 ? limestone : cement, .219 + .267 * randf(j / 2 + 132) + .098 * k));
        }
        quad(p, q, q + X * 3.82, p + X * 3.82, scale(hedge, .837f + .23f * randf(j / 5)));
        quad(p + X * 1.97 + Z * .01, q + X * 1.97 + Z * .01, q + X * 4.17 + Z * .01,
             p + X * 4.17 + Z * .01, pavement);
        beam(p + Z * .056, q + Z * .056, .131, .137, scale(limestone, 1 - .624 * ramp(33, 52, p.y)));
        // The PCH shoulder bends under the real relief instead of
        // ending abruptly in the sand. Triangles at the inland side tuck
        // into the bluff, and the underside is closed at the ocean shoulder.
        {
            quad(l, r, r - X * 1.95, l - X * 1.95, pavement);
            quad(l - X * 1.95 - Z * .713, l - X * 1.95, r - X * 1.95, r - X * 1.95 - Z * .713,
                 scale(pavement, .681));
            beam(l - X * 1.935, r - X * 1.935, .107, .151,
                 scale(limestone, .827 - .58 * ramp(25, 45, l.y)));
            if (j % 2 == 0)
                beam(l - X * .964 + Z * .016, r - X * .964 + Z * .016, .046, .021, scale(milk, .742));
        }
        if (j < 74 && j % 2 == 0) {
            float h = 2.06f + randf(447 + j) * 2.75f;
            P pos = p + X * (.77f + .41f * randf(88 + j));
            if (j % 8 == 0 || j % 9 == 1) {
                tube(pos - Z * .29, pos + Z * .53, .065, brass, 6);
                sphere(pos + Z * 1.09, .288, scale(hedge, .64), 8, P{1, 1, 3.46});
            } else
                palm(pos - Z * .122, h, 108 + j);
        }
        if (j < 73 && j % 7 == 3) {
            P base = p + X * .42;
            tube(base, base + Z * 1.52, .118, scale(brass, .433), 6, .062);
            for (int n = 0; n < 4; n++)
                sphere(base + polar(n * 2.39f) * .358f + Z * (1.427f + .236f * sinf(j + n)), .629f,
                       scale(hedge, .58 + .19 * n), 8, P{1, 1.41, .82});
        }
        // Small, dark, clinging crowns break up the bluff in groups,
        // leaving long, clean wedges of sandstone to catch the sidelight.
        for (int n = 0; n <= 2; n++) {
            int seed = j * 41 + n * 17 + 313;
            if ((j > 15 && j < 25) || sinf(j * .537f + n * .691f) + .48f * sinf(j * .203f) < -.395f)
                continue;
            float f = .17f + .31f * n + .19f * randf(seed);
            P pos = escarp(j, f);
            float rad = .174f + .304f * randf(seed + 211);
            sphere(pos, rad, scale(hedge, .497 + .531 * randf(seed + 413)), 8, P{1.14f, 1.34f, .818f});
        }
    }
    // A narrow pedestrian span at the lip of the park, lifted clear
    // of both carriageways. Stairs descend parallel to the strand.
    {
        P start = park(16.6) - X * .036 + Z * .153, landing = {21.782f, 16.6f, .582f};
        beam(start, landing, .537, .152, scale(wood, .43));
        for (float k : {-1.f, 1.f}) {
            P d = Y * (k * .231f);
            beam(start + d + Z * .237, landing + d + Z * .237, .048, .061, bone);
            for (int j = 0; j <= 11; j++) {
                P base = mixp(start, landing, j / 11.f) + d;
                tube(base, base + Z * .235, .029, scale(brass, .7), 6);
            }
        }
        for (float y : {16.6f, 14.91f}) {
            float z = y > 16.f ? .59f : -.37f;
            box(P{21.782f, y, z}, .573, .474, .119, slate);
            box(P{21.782f, y, (z - 1.886f) * .5f}, .211, .217, z + 1.886f, limestone);
        }
        for (int j = 0; j < 20; j++) {
            float u = (j + .5f) / 20.f;
            P step = landing - Y * (u * 3.372f) - Z * (u * 1.929f);
            box(step, .541, .18, .116, scale(bone, .65));
            if (j % 3 == 0)
                box(step - X * .243 + Z * .115, .051, .059, .264, brass);
        }
        beam(landing - X * .243 + Z * .228, landing - X * .243 - Y * 3.372 - Z * 1.701, .044, .057,
             bone);
    }
    // The approach remains open. An inclined, supported carriageway
    // meets the outer edge of the municipal pier between its rails.
    P foot = {20.328f, 3.079f, -.077f}, head = {30.67f, 3.079f, crest(3.079f) - .07f};
    P run = head - foot;
    // Colorado turns onto the avenue at the landward abutment.
    mass(32.361f, 3.06f, head.z + .073f, 3.382f, 3.294f, pavement);
    for (float side : {-1.f, 1.f}) {
        box(P{32.37f, 3.06f + side * 1.337f, head.z + .101f}, 3.414, .591, .148, cement);
        for (int j = 0; j < 4; j++)
            box(P{31.29f + j * .294f, 3.06f + side * .54f, head.z + .087f}, .172, .835, .017,
                scale(milk, .59));
    }
    // Preserve a quiet shadow where the park turns inland.
    mass(29.51f, 5.34f, .769f, 2.76f, 1.914f, scale(hedge, .681));
    block((head + foot) * .5f, run, Y * 1.753, Z * .153, pavement);
    for (int k = 0; k < 5; k++) {
        P p = foot + run * ((k + .65f) / 5);
        for (float s : {-1.f, 1.f})
            tube(p + Y * (s * .61f) - Z * 2.43, p + Y * (s * .61f) - Z * .069, .109, limestone, 8);
    }
    for (float s : {-1.f, 1.f}) {
        P p = foot + Y * (s * .831f);
        block(p + run * .5 + Z * .138, run, Y * .135, Z * .186, bone);
        for (int k = 0; k < 4; k++) {
            P stem = p + run * ((k + .449f) / 4);
            tube(stem + Z * .222, stem + Z * .815, .031, green, 7);
            sphere(stem + Z * .827, .068, lit(.225 + 2.85 * dusk), 8);
        }
    }
    // The Georgian, from Ocean Avenue. Blue-green enamel and flat gold
    // cornices on the tall, narrow north block, striped canopy at the curb.
    const float gy = 10.17f, gx = 33.92f, gz = crest(gy);
    Mat enamel = {{.035, .429, .526}, .226, .33};
    mass(gx + 1.27f, gy, gz + 3.81f, 2.54f, 2.84f, enamel);
    for (int n = 0; n < 7; n++) {
        for (int j = -3; j <= 3; j++) {
            P p = {gx - .017f, gy + j * .361f, gz + .714f + n * .433f};
            opening(p, j % 3 ? .183f : .234f, .273f, n * 19 + j + 132);
            box(p - Z * .153, .089, .249, .042, bone);
        }
        for (int j = 0; j < 4; j++)
            box(P{gx + .418f + j * .51f, gy - 1.419f, gz + .714f + n * .433f}, .204, .062, .267,
                window(n * 51 + j));
    }
    box(P{gx + 1.27f, gy, gz + 3.84f}, 2.66, 2.95, .141, gold);
    box(P{gx + 1.28f, gy, gz + 4.173f}, 1.02, 1.27, .623, enamel);
    box(P{gx + 1.28f, gy, gz + 4.51f}, 1.119, 1.37, .083, gold);
    for (int j = -6; j <= 6; j++)
        block(P{gx - .206f, gy + .213f * j, gz + .491f}, X * .48 + Z * .17, Y * .213, Z * .05,
              j % 2 ? slate : bone);
    // Diminishing masses along Ocean and a fabric of smaller stepped
    // blocks inland, leaving real gaps between streets and roof lines.
    for (int j = -10; j <= 18; j++) {
        float y = gy + j * 3.09f;
        if (j == 0 || j == -2)
            continue;
        float top = crest(y) + .772f + 1.919f * randf(776 + j);
        if (j == 3)
            top += 1.87f;
        lot(35.495f + .356f * randf(199 + j), y, top, 2.73f, 2.47f, 211 + j, j % 5 == 0);
    }
    for (int j = -10; j <= 18; j++)
        for (int k = 0; k < 4; k++) {
            int seed = 1462 + j * 61 + k * 17;
            if (randf(seed) < .173f)
                continue;
            float y = j * 3.56f + 1.031f;
            float x = 39.63f + k * 4.15f;
            lot(x, y, crest(y) + 1.21f + 2.126f * randf(seed + 19), 2.379f + randf(seed + 7),
                2.427f + randf(seed + 3) * .661f, seed, seed % 5 == 0);
        }
    // Thin walk, lifeguard huts with folded blue canopies and railings,
    // volley nets and a line of palms broken for the pier.
    for (int j = -32; j < 32; j++) {
        auto path = [](float y) {
            return 20.939f + .21f * sinf(y * .23f) + .053f * max(abs(y) - 20.f, 0.f);
        };
        auto at = [&](float y, float dx) {
            float x = path(y) + dx;
            return P{x, y, grade(x, y) + .021f};
        };
        quad(at(j, -.302), at(j, .302), at(j + 1, .302), at(j + 1, -.302), scale(cement, .713));
        if (j % 2 == 0)
            beam(at(j, 0) + Z * .009, at(j + 1, 0) + Z * .009, .033, .015, milk);
    }
    for (int j = -11; j <= 11; j++) {
        float y = j * 2.255f + .38f * randf(53 + j);
        if (abs(y) < 6.151f)
            continue;
        float x = 19.71f + .183f * sinf(y * .53f);
        if (y < 0 || j % 2 != 0)
            palm(P{x, y, grade(x, y) - .08f}, 2.453f + 1.241f * randf(j + 31), 87 + j);
    }
    for (float y : {-18.49f, -6.981f, 11.89f, 23.155f}) {
        float x = 17.634f + (abs(y) > 20.f ? .53f : 0.f);
        P p = {x, y, grade(x, y) + .419f};
        for (float s : {-1.f, 1.f})
            for (float d : {-1.f, 1.f}) {
                P q = p + X * (s * .223f) + Y * (d * .322f);
                tube(q - Z * .516, q, .041, scale(paint, .741), 6);
            }
        box(p, .99, .946, .091, paint);
        box(p + X * .091 + Z * .22, .612, .698, .376, scale(paint, 1.24));
        box(p + X * .081 + Z * .474, .63, .724, .21, slate);
        block(p + X * .043 + Z * .618, X * .865 + Z * .056, Y * .835, Z * .088, paint);
        box(p - X * .434 + Z * .22, .046, .931, .061, paint);
        for (float d : {-1.f, 1.f})
            box(p - X * .434 + Y * (d * .404f) + Z * .108, .047, .047, .223, paint);
        tube(p + Y * .334 + Z * .53, p + Y * .334 + Z * .99, .017, bone, 6);
        box(p + Y * .228 + Z * .888, .022, .213, .12, red);
        block(p + Y * 1.12 - Z * .208, Y * 1.297 - Z * .414, X * .41, Z * .057, scale(paint, .86));
    }
    for (float y : {8.69f, 17.82f, 28.61f}) {
        float x = 18.885f + (y > 20.f ? .95f : 0.f);
        P p = {x, y, grade(x, y)};
        for (float side : {-1.f, 1.f})
            box(p + Y * (side * 1.136f) + Z * .187, .036, .036, .551, scale(milk, .8));
        box(p + Z * .432, .027, 2.29, .043, bone);
        box(p + Z * .322, .016, 2.26, .159, scale(green, .854));
    }
}
