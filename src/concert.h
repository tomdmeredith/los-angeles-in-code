// Grand and Second. LARIAC 6 roof 2072600. Local +X runs up Grand.
const Lot musicRoom = {{13.8444, -4.9478, .410}, .921, .001, {1.247, 1.247, 1.345}};
void concert(float T) {
    if (T < 22.25f)
        return;
    size_t mark = vs.size();
    const Mat stone = {{.825, .741, .583}, .09, .53}, ink = {{.009, .039, .081}, .72, .192},
              pewter = {{.056, .104, .153}, .69, .287},
              satin = {{.368, .44, .536}, .806, .271, .021, 26},
              edge = {{.748, .854, .943}, .78, .198, .12};
    float base = contact(T - 22.25, .797, .015);
    float rise = contact(T - 22.57, 1.817, .017);
    float light = ramp(24.615, 25.243, T);
    // Dark granite retaining courses on Grand, scored brass curb and paved plaza.
    box(P{0, -2, -10}, 202, 136, 32, scale(pewter, .61));
    for (int j = 0; j < 3; j++) {
        box(P{0, -2, 5 + j * 1.41f}, 202.5f + j * .53f, 136 + j * .62f, 1.48f,
            j == 1 ? brass : scale(stone, .43 + j * .065));
    }
    for (int i = -8; i <= 8; i++)
        for (int j = -6; j < 6; j++)
            box(P{12.f * i, 3.73f + 11.4f * j, 8.65}, 11.911, 11.31, .7,
                scale(stone, .524 + .141 * randf(i + 23 * j)));
    for (int i = -8; i <= 8; i++) {
        P p = P{12.f * i, -71.15f, 0};
        box(p - Z * 6.7, 11.68, 3, 25.4, scale(stone, .56));
        box(p + Z * 6, 11.88, 3.15, .67, pewter);
        box(p + Z * 6.61, 11.87, 3.23, .64, scale(stone, .77));
        if (i % 3 == 0 && abs(i) > 2)
            box(p - Y * 1.51 - Z * 1.4, 5.6, .21, 1.34, lit(.112 + .32 * light));
    }
    // Drainage channel, inset lights and bronze coping along the plaza.
    for (int j : {-1, 1}) {
        P lip = X * (j * 101.1) - Y * 2 + Z * 8.86;
        box(lip, 1.33, 136, .74, pewter);
        box(lip + Z * .47, .94, 136, .29, brass);
    }
    for (int k = -8; k <= 8; k++) {
        P p = X * 12 * k - Y * 68 + Z * 9.054;
        box(p, 11.84, 1.69, .13, pewter);
        for (int s : {-1, 1})
            box(p + Y * s * .53 + Z * .094, 11.66, .19, .12, brass);
        if ((k >= -2 && k <= 6) || k % 3 == 0)
            continue;
        P lamp = p - Y * 4.92 - Z * 8.75;
        box(lamp, 8.51, .45, 2.72, pewter);
        box(lamp - Y * .29, 7.61, .24, 1.979, scale(ink, .63));
        for (int j = -2; j <= 2; j++)
            box(lamp + X * 1.41 * j - Y * .46, .47, .29, 1.92, brass);
    }
    for (int i = 0; i < 9; i++) {
        P step = P{45.f, -73.5f - 1.96f * i, 7.61f - i * 1.69f};
        box(step - Z * 12, 45.f + 1.19f * i, 2.04, 24, scale(stone, .63));
        box(step, 45.f + 1.23f * i, 2.08, .19, scale(pewter, 1.74));
    }
    for (int x : {-1, 1}) {
        P top = P{45.f + 20 * x, -73.46f, 7.61f};
        for (int i = 0; i <= 8; i += 2) {
            P p = top + P{0, -1.96f * i, -1.69f * i};
            tube(p, p + Z * 4.12, .28, brass, 8);
        }
        tube(top + Z * 4.12, top + Z * 4.12 - P{0, 15.68, 13.52}, .366, edge, 8);
    }
    // A tree well in the eastern end of the plaza, outside the lobby entrance.
    for (int i = 0; i < 3; i++) {
        P p = P{-90.f + i * 11.8f, -61.f, 9.05};
        box(p, 11.33, 10.1, .41, pewter);
        for (int j = -4; j <= 4; j++)
            box(p + X * (j * 1.2) + Z * .26, .83, 9.6, .13, brass);
        // Each umbrella of hammered bronze foliage springs from a bent fork.
        float h = 11 + randf(i * 30) * 6;
        P elbow = p + Z * (h * .48) + polar(2.21 * i) * .61;
        tube(p, elbow, .71, scale(brass, .59), 9, .48);
        tube(p + Z * .33, p + Z * 1.62, 1.12, pewter, 10, .84);
        for (int a = 0; a < 9; a++) {
            int seed = 19 * i + a;
            P dir = polar(a * 2.4f + i * .41f);
            float span = 6.4f - .42f * a;
            P node = elbow + dir * span * .451 + Z * (h * .36 + .331 * a);
            P tip = p + Z * (h + 1.36 * a) + dir * (span + randf(seed) * 1.8f);
            tube(elbow, node, .39, scale(brass, .72), 7, .26);
            tube(node, tip, .26, brass, 6, .131);
            for (int k = 0; k < 5; k++) {
                P axis = polar(k * 2.4 + seed);
                P twig = tip + axis * (.64 + 1.45 * randf(171 * seed + k)) + Z * (.77 * k - .93);
                tube(tip, twig, .123, brass, 5, .066);
                for (int j = 0; j < 6; j++) {
                    int m = j + 6 * (k + 5 * seed);
                    P r = polar(j * 2.4 + seed + k), tan = crossp(Z, r);
                    P end = twig + r * (1.31 + 1.65 * randf(m)) + Z * (2.61 * randf(m + 314) - .95);
                    P mid = mixp(twig, end, .52), peak = mid + Z * .61;
                    Mat enamel = {{.061f, .187f, .111f}, .43, .37};
                    Mat leaf = scale((j + k) % 4 ? enamel : green, .59 + .834 * randf(m + 789));
                    for (int s : {-1, 1})
                        quad(twig, mid + tan * (s * 1.04), end, peak, s > 0 ? leaf : scale(leaf, 1.21));
                }
            }
        }
    }

    // From here on, X follows the broad stair at the corner of the lot.
    size_t diagonal = vs.size();
    for (int i = 0; i < 10; i++) {
        float h = 1.38f * (i + 1);
        box(P{9, -58.85f + i * 1.6f, 8.9f + h * .5f}, 54 - i * .67, 1.62, h, stone);
    }
    for (float x : {-11.f, 9.f, 29.f}) {
        P step = {x, -58.85f, 10.16}, run = {0, 14.4, 12.42};
        for (float f : {0.f, .44444f, 1.f})
            tube(step + run * f - Z * .2, step + run * f + Z * 4, .36, brass, 8);
        tube(step + Z * 4, step + run + Z * 4, .47, brass, 9);
    }
    box(P{9, -39, 15.8}, 49, 12.2, 13.6, stone);
    // The auditorium rises behind a slot of glass. The two curtains of
    // steel stop either side of it so light can run up through the split.
    float roof = 22 + 88 * rise;
    box(P{-5, 6, (roof + 9) * .5f}, 98, 37, roof - 9, pewter);
    box(P{-5, 6, roof}, 99, 39, 2.6, satin);
    for (int i = -5; i <= 5; i++)
        box(P{-5 + i * 8.8f, 6, roof + 1.64f}, .88, 38, .81, edge);
    // Exposed pipe ranks in the inner hall echo its organ. Their crowns
    // travel with the roof as the curved exterior starts to cover them.
    for (int j = -14; j <= 14; j++) {
        float h = (roof - 10) * (.89f + .069f * sinf(j * .54) + .028f * cosf(j * 2.36));
        P foot = X * (-5 + 3.22 * j) - Y * 13.54 + Z * 9, head = foot + Z * h;
        tube(foot, head, 1.42, j % 3 ? scale(pewter, 1.76) : scale(brass, .742), 9, 1.19);
        tube(head, head + Z * .54, 1.33, edge, 9);
        tube(head + Z * .54, head + Z * .62, .955, ink, 9);
    }
    for (int i = 0; i < 3; i++)
        box(P{-5, -15, 9 + (roof - 9) * (.211f + .233f * i)}, 98, .93, 1.06, pewter);
    for (int i = -4; i <= 4; i++) {
        P p = X * (-5 + 10 * i) + Y * 6 + Z * (roof + 1.49);
        box(p, 7.82, 31, .5, pewter);
        for (int k = -2; k <= 2; k++)
            box(p + Y * 6 * k + Z * .34, 6.94, 5.57, .29, scale(ink, 1.476 + .288 * randf(k + i * 9)));
    }
    auto glass = [&](P a, P b, int n, float height, int rows, float from) {
        P dx = (b - a) / n, front = unit(crossp(dx, Z));
        float open = contact(T - from, height > 90 ? 1.78 : 1.12, .009);
        float h = 4 + (height - 13) * open;
        for (int i = 0; i < n; i++) {
            P p = a + dx * (i + .5) + Z * (9 + .5 * h);
            block(p, dx, front * 2, Z * h, ink);
            float cue = 24.62f + .16f * i / n;
            float lamp = ramp(cue, cue + .60, T);
            for (int j = 0; j < rows; j++) {
                float f = randf(i + 71 * j + n);
                P q = p + Z * (h * ((j + .5) / rows - .5)) + front * 1.075;
                Mat pane = scale(ink, 1.14 + 1.6 * f);
                if (f > .27f) {
                    pane.c = mixp(pane.c, P{.89, .38, .095}, lamp * (.09 + .22 * f));
                    pane.glow = lamp * (.09 + .427 * f);
                }
                float cell = h / rows;
                Mat shade = scale(pane, .344);
                shade.glow *= .44;
                pane.k = 219;
                block(q, dx * .911, front * .27, Z * (cell * .944), pane);
                block(q + front * .16 + Z * (cell * .399), dx * .911, front * .12, Z * (cell * .132),
                      shade);
                block(q + front * .33 - Z * (cell * .477), dx, front * .93, Z * (cell * .069), pewter);
                block(q + front * .815 - Z * (cell * .451), dx * .97, front * .11, Z * (cell * .026),
                      edge);
                if (j == 0 || j == rows - 1)
                    block(q + front * .26, dx * .031, front * .48, Z * (cell * .962), pewter);
            }
            block(p + dx * .486 + front * 1.48, dx * .091, front * 1.371, Z * h, pewter);
            block(p + dx * .486 + front * 2.23, dx * .062, front * .17, Z * h, edge);
            block(p + front * 1.12 + Z * (h * .5), dx, front * 2.38, Z * .519, pewter);
            block(p + front * 2.35 + Z * (h * .5), dx, front * .19, Z * .228, brass);
        }
    };
    glass(P{-93, 17, 0}, P{-88, -34, 0}, 7, 33, 2, 22.48);
    glass(P{-88, -34, 0}, P{-14, -42, 0}, 11, 35, 2, 22.48);
    glass(P{-14, -42, 0}, P{35, -42, 0}, 8, 76, 7, 22.83);
    glass(P{35, -42, 0}, P{87, -14, 0}, 9, 32, 2, 22.48);
    glass(P{87, -14, 0}, P{83, 31, 0}, 7, 32, 2, 22.48);
    glass(P{-19, -19, 0}, P{18, -19, 0}, 6, 115, 9, 22.84);
    // Double doors, lit soffit, handrail returns and the inset ticket office.
    float lobby = contact(T - 22.83, .93, .012);
    for (int bay = -2; bay <= 2; bay++) {
        // Stand the door leaves beyond the projecting curtain-wall rails.
        P p = P{9.5f + bay * 7.8f, -44.53f, 22.67f};
        float gap = 9.74f * lobby + .04f;
        for (int sign : {-1, 1}) {
            P q = p + X * sign * 1.94f + Z * (.5 * gap);
            box(q, 3.88, 1.05, gap, pewter);
            box(q - Y * .56, 3.39, .14, gap * .91, scale(ink, 1.72));
            box(q - Y * .68 - X * sign * 1.22, .19, .2, gap * .31, brass);
            box(q - Y * .682 - Z * (gap * .347), 3.39, .14, gap * .103, scale(pewter, 1.71));
        }
        box(p + Z * (gap + .27), 7.8, 4, .64, pewter);
        box(p + Z * gap - Y * 1.94, 7.46, .25, .17, lit(.22 + light * 1.1));
        box(p + Z * (gap + .136) - Y * 2.18, 7.8, .7, .44, edge);
        for (int s : {-1, 1}) {
            P q = p + X * s * 3.48;
            tube(q + Z * (gap + .51) - Y * 2.16, q + Z * (gap + 1.04), .167, brass, 6);
        }
    }
    P sill = {-38, -43.61f, 15.02f};
    box(sill, 40.2, 2.34, 5.65, pewter);
    for (int i = -3; i <= 3; i++)
        box(sill + X * i * 5.61 - Y * 1.25, 5.21, .26, 4.81, scale(ink, .58));
    for (int i = 0; i < 10; i++) {
        float h = 1.38f * (i + 1);
        box(P{9, -59.68f + i * 1.6f, 8.85f + h}, 54 - i * .67, .17, .17, scale(pewter, .92));
    }
    // A folded strip is fed from a curved shoe. Its rolled leading edge
    // follows the two end guides. Each course stays seated as the next
    // comes out. The last few degrees of spring relax against the stops.
    int sheetNumber = 0;
    auto leaf = [&](float start, float duration, P a, P b, P c, P d, P e, P f, P belly, float tone,
                    int rows, int feed = 0) {
        constexpr int M = 24;
        int sheet = sheetNumber++;
        float age = (T - start) / duration;
        if (age <= 0)
            return;
        float r = contact(age, feed ? .48 : .927, 0);
        // The awnings rise at the shoulders, then run inward on their
        // curved rails. The two leading edges close over the lobby.
        float reach = feed ? .012f + .988f * contact(age - .235, .743, 0) : 1;
        if (fabsf(reach * M - roundf(reach * M)) < .001f)
            reach = roundf(reach * M) / M;
        if (feed) {
            P shoe = feed > 0 ? a : c;
            tube(shoe, shoe + Y * 6, .87, pewter, 9);
        }
        float bow = 1 - contact(T - start - duration * .58, duration * .42, .026);
        auto arc = [](P a, P b, P c, float x) {
            float s = 1 - x;
            return a * (s * s) + b * (2 * s * x) + c * (x * x);
        };
        auto at = [&](float x, float y) {
            P foot = arc(a, b, c, x), top = arc(d, e, f, x);
            P p = mixp(foot, top, y) + belly * (4 * y * (1 - y));
            p.y -= bow * y * (top.z - foot.z) * .119f;
            return p;
        };
        // Approximate each moving return by an oriented rectangle for rough,
        // single-bounce reflection and sky occlusion. These slots are unused by
        // curb lights on this stage. The camera is cleared at each exposure.
        if (T < 30.f) {
            float l = feed < 0 ? 1 - reach : 0, h = feed > 0 ? reach : 1;
            auto point = [&](float x, float y) {
                P p = at(x, y), sx = polar(-.539);
                return musicRoom.at((sx * p.x + crossp(Z, sx) * p.y + Z * (p.z - 29 * (1 - base))) *
                                    musicRoom.exaggeration);
            };
            P mid = point((l + h) * .5f, .5f * r), u = point(h, .5f * r) - point(l, .5f * r);
            P v = point((l + h) * .5f, r) - point((l + h) * .5f, 0);
            if (simd_length(u) > .00005f && simd_length(v) > .00005f) {
                ::a.boulevard[3 * sheet] = {mid.x, mid.y, mid.z, tone};
                ::a.boulevard[3 * sheet + 1] = {u.x, u.y, u.z, simd_length(u)};
                ::a.boulevard[3 * sheet + 2] = {v.x, v.y, v.z, simd_length(v)};
            }
        }
        // A brake-formed cap wraps over a recessed channel. Evaluate the
        // section at each endpoint from the sheet tangents, so every strip
        // shares its corner with the next as the leading edge travels.
        auto hem = [&](P p, P q, P n, P m, P outP, P outQ, float w, bool bright) {
            auto band = [&](float x, float z, float u, float v, Mat finish) {
                quad(p + w * (outP * x + n * z), q + w * (outQ * x + m * z), q + w * (outQ * u + m * v),
                     p + w * (outP * u + n * v), finish);
            };
            Mat silver = scale(edge, bright ? 1.14 : .76);
            band(-1.14, .1, -.64, .1, pewter);
            band(-.64, .1, -.51, .32, silver);
            band(-.51, .32, .19, .32, scale(edge, .72));
            band(.19, .32, .48, -.043, silver);
            band(.48, -.043, .48, -1.68, scale(pewter, 2.44));
            band(.48, -1.68, .19, -2.13, edge);
            band(.19, -2.13, -1.94, -2.13, pewter);
            band(-1.94, -2.13, -1.94, -1.79, ink);
            band(-1.94, -1.79, -.68, -1.79, scale(edge, .581));
            band(-.68, -1.79, -.68, 0, pewter);
        };
        auto transverse = [&](float x, float y, P n) {
            return unit(crossp(n, at(x + .01, y) - at(x - .01, y)));
        };
        auto lateral = [&](float x, float y, P n) {
            return unit(crossp(at(x, y + .01) - at(x, y - .01), n));
        };
        // Mark every course on the full, unbent sheet before it leaves the die.
        const float sheetWidth = simd_length(c - a) * musicRoom.k * musicRoom.exaggeration.x;
        const float sheetHeight = simd_length(d - a) * musicRoom.k * musicRoom.exaggeration.z;
        // A narrow sail takes three full plates per course, a broad one four.
        const int pitch = sheetWidth * rows > 7.7f * sheetHeight ? 6 : 8;
        P last[M + 1] = {}, norm[M + 1] = {};
        int first = feed < 0 ? M - int(ceilf(reach * M)) : 0;
        int end = feed > 0 ? int(ceilf(reach * M)) : M;
        for (int j = 0; j <= rows; j++) {
            float y = min(j / float(rows), r);
            if (j > 0 && y - (j - 1) / float(rows) < .0001f)
                break;
            P prev = O, pn = O, lower = O, ln = O;
            for (int i = first; i <= end; i++) {
                float x = i / float(M);
                if (feed < 0 && i == first)
                    x = 1 - reach;
                if (feed > 0 && i == end)
                    x = reach;
                P here = at(x, y);
                P normal =
                    unit(crossp(at(x + .01, y) - at(x - .01, y), at(x, y + .01) - at(x, y - .01)));
                if (i > first && j > 0) {
                    int stagger = (j % 2) * pitch / 2, column = (i - 1 + stagger) / pitch;
                    // Rolling pressure varies between coils. A fractional change of
                    // slope and tooth breaks a travelling highlight at a lap joint.
                    // Seed from the die, including the clipped ends of the moving brows.
                    int plate = 103 * sheet + 5 * j + column;
                    float roll = randf(plate + 1153) - .5f, grain = randf(plate + 2453) - .5f;
                    Mat m = scale(satin, tone * (1 + .154f * grain + .071f * roll));
                    m.rough += .102f * roll;
                    m.metal += .112f * grain;
                    P pull = unit(here - prev) * (.017f * roll) + unit(prev - lower) * (.023f * grain);
                    auto pressed = [&](P n) { return unit(n + pull); };
                    float rim = ramp(.47, .941, y) * (.5 + .5 * light);
                    m.c = mixp(m.c, P{.926, .774, .562}, .38f * rim);
                    m.glow = (.021f + .045f * rim) * tone;
                    uint32_t v = vs.size();
                    vertex(lower, pressed(ln), m);
                    vertex(last[i], pressed(norm[i]), m);
                    vertex(here, pressed(normal), m);
                    vertex(prev, pressed(pn), m);
                    float left = feed < 0 && i == first + 1 ? 1 - reach : (i - 1) / float(M);
                    float bottom = (j - 1) / float(rows);
                    vs[v].dist = {left * sheetWidth, bottom * sheetHeight, 0, -2.f - sheet};
                    vs[v + 1].dist = {x * sheetWidth, bottom * sheetHeight, 0, -2.f - sheet};
                    vs[v + 2].dist = {x * sheetWidth, y * sheetHeight, 0, -2.f - sheet};
                    vs[v + 3].dist = {left * sheetWidth, y * sheetHeight, 0, -2.f - sheet};
                    ids.insert(ids.end(), {v, v + 1, v + 2, v, v + 2, v + 3});
                    // A standing lock throws a narrow shadow on the sheet below it.
                    // Butt joints remain flush, offset by half a plate on alternate rows.
                    if (j < rows && y >= j / float(rows)) {
                        P lo = mixp(lower, prev, .958f), hi = mixp(last[i], here, .958f);
                        P ridgeA = mixp(lower, prev, .982f) + pn * .062,
                          ridgeB = mixp(last[i], here, .982f) + normal * .062;
                        quad(lo + pn * .017, hi + normal * .017, ridgeB, ridgeA, scale(m, .674));
                        quad(ridgeA, ridgeB, here + normal * .026, prev + pn * .026, scale(m, 1.122));
                    }
                    if (i < end && (i + stagger) % pitch == 0) {
                        quad(mixp(lower, last[i], .942) + norm[i] * .05, last[i] + norm[i] * .05,
                             here + normal * .05, mixp(prev, here, .942) + normal * .05, scale(m, .686));
                    }
                }
                if ((i == first || i == end) && j > 0) {
                    bool nose = (feed > 0 && i == end) || (feed < 0 && i == first);
                    float side = i == first ? -1.f : 1.f;
                    P outP = lateral(x, (j - 1) / float(rows), norm[i]) * side,
                      outQ = lateral(x, y, normal) * side;
                    hem(last[i], here, norm[i], normal, outP, outQ, nose ? 1.042f : .754f, nose);
                }
                if (i > first && (j == 0 || y >= r)) {
                    float left = feed < 0 && i == first + 1 ? 1 - reach : (i - 1) / float(M);
                    float side = j == 0 ? -1.f : 1.f;
                    P outP = transverse(left, y, pn) * side, outQ = transverse(x, y, normal) * side;
                    hem(prev, here, pn, normal, outP, outQ, j == 0 ? .887f : 1.087f, j > 0);
                    // Wrapped keepers travel with the crown and never with the
                    // shortened chord at the free end of a side-fed canopy.
                    if (i % pitch == 0 && i < M && j > 0 && !(feed > 0 && i == end)) {
                        float seat = feed ? ramp(0, .037f, reach - (feed > 0 ? x : 1 - x)) : 1.f;
                        if (seat > .001f) {
                            P axis = unit(crossp(outQ, normal)) * seat;
                            block(here - normal * .926 + outQ * .522, axis * .79, outQ * .166,
                                  normal * 2.32, pewter);
                            block(here + normal * .365 - outQ * .134, axis * .788, outQ * 1.483,
                                  normal * .127, edge);
                            tube(here + normal * .402, here + normal * .541, .196 * seat, brass, 8);
                        }
                    }
                }
                lower = last[i];
                ln = norm[i];
                last[i] = prev = here;
                norm[i] = pn = normal;
            }
        }
    };
    // Tall unequal crowns. Each folded return is cut from the same
    // profile as its face and travels on the same clock.
    leaf(22.73, 1.891, P{-66, -12, 9}, P{-41, -25, 9}, P{-9, -24, 9}, P{-80, -18, 151}, P{-51, -37, 132},
         P{-3, -29, 129}, P{2, 6, 0}, 1.11, 16);
    leaf(22.73, 1.891, P{-52, 35, 9}, P{-60, 15, 9}, P{-66, -12, 9}, P{-46, 43, 123}, P{-77, 31, 148},
         P{-80, -18, 151}, P{2, 6, 0}, .74, 16);
    leaf(22.896, 1.87, P{11, -24, 9}, P{36, -24, 9}, P{58, -11, 9}, P{7, -28, 134}, P{34, -34, 121},
         P{58, -18, 119}, P{-1, 5, 0}, 1.22, 15);
    leaf(22.896, 1.87, P{58, -11, 9}, P{61, 22, 9}, P{37, 44, 9}, P{58, -18, 119}, P{77, 16, 131},
         P{45, 48, 111}, P{-1, 5, 0}, .89, 15);
    leaf(22.81, 1.68, P{37, 44, 9}, P{-11, 35, 9}, P{-52, 35, 9}, P{45, 48, 111}, P{-8, 37, 107},
         P{-46, 43, 123}, P{0, 3, 0}, .73, 13);

    // The shoulders wrap around Grand and Second, leaving a crescent
    // of recessed glass under the skirt on each side.
    leaf(23.04, 1.57, P{-92, 21, 9}, P{-97, -12, 15}, P{-77, -32, 24}, P{-64, 38, 104}, P{-105, 1, 107},
         P{-87, -38, 123}, P{4, 2, 0}, 1.14, 12);
    leaf(23.04, 1.57, P{-77, -32, 24}, P{-64, -38, 27}, P{-46, -38, 16}, P{-87, -38, 123},
         P{-71, -23, 103}, P{-48, -33, 97}, P{4, 2, 0}, .79, 12);
    leaf(23.096, 1.68, P{36, -39, 9}, P{68, -36, 9}, P{93, -17, 9}, P{39, -42, 76}, P{65, -48, 113},
         P{94, -17, 74}, P{-4, 5, 2}, 1.17, 10);
    leaf(23.096, 1.68, P{93, -17, 9}, P{95, 9, 9}, P{76, 32, 9}, P{94, -17, 74}, P{97, 7, 64},
         P{76, 36, 88}, P{-4, 5, 2}, .82, 10);

    // Two curled brows rise to a knife-edge, with a clear triangle of
    // lobby between them. The small flared foot carries the left brow.
    leaf(23.376, 1.584, P{-52, -48, 9}, P{-35, -55, 9}, P{-21, -60, 9}, P{-58, -41, 59}, P{-19, -44, 32},
         P{-2, -56, 88}, P{1, 5, 0}, .94, 7);
    leaf(23.535, 1.536, P{-71, -40, 31}, P{-22, -40, 18}, P{-2, -56, 74}, P{-65, -48, 86},
         P{-24, -35, 58}, P{-2, -56, 92}, P{0, -7, -2}, 1.16, 7, 1);
    leaf(23.62, 1.645, P{0, -56, 64}, P{17, -51, 35}, P{37, -43, 29}, P{0, -56, 92}, P{17, -48, 74},
         P{38, -44, 74}, P{2, -3, 0}, .82, 6, -1);
    leaf(23.73, 1.61, P{-93, -17, 9}, P{-91, -40, 26}, P{-58, -48, 28}, P{-95, -17, 52}, P{-87, -51, 46},
         P{-60, -53, 76}, P{-1, -4, 0}, 1.26, 7);
    leaf(23.78, 1.55, P{36, -44, 9}, P{63, -40, 9}, P{91, -22, 9}, P{38, -49, 43}, P{65, -41, 56},
         P{94, -20, 69}, P{2, 2, 0}, 1.22, 6);
    civicworks::pivot(diagonal, O, Z, -.539);
    musicRoom.fix(mark, O, -29 * (1 - base));
}
