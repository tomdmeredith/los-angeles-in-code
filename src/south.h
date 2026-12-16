// South of East 107th. Recessed relief within the shaded half of
// each block. The skyline is tree crowns, crossarms and fan palms.
// A short ridge makes a hip, a long ridge makes a bungalow, and a
// quarter turn brings the full eave across the porch. Keep the verge
// on the long roof and roll the hip joints in the same dulled metal.
void roof107(P cap, float w, float r, float lift, int kind, Mat wall, Mat shingle) {
    const bool hip = kind == 1, across = kind == 2;
    P along = across ? X : Y, right = crossp(along, Z);
    float run = (across ? r : w) * .5f, length = (across ? w : r) * .5f;
    float end = hip ? length - .449f : length + .066f;
    P crown = cap + Z * lift;
    Mat seam = scale(shingle, 1.43);
    auto triangle = [&](P p, P q, P r, Mat m) {
        P n = unit(crossp(q - p, r - p));
        uint32_t j = vs.size();
        for (P v : {p, q, r})
            vertex(v, n, m);
        ids.insert(ids.end(), {j, j + 1, j + 2});
    };
    for (int k : {-1, 1}) {
        P e = right * k * (run + .052f), d = along * k * (length + .066f);
        P a = cap + e - d, b = cap + e + d, c = crown + along * k * end, f = crown - along * k * end;
        // A dark apron under the overhang, with just the thin edge showing.
        quad(a, b, c, f, shingle);
        quad(a - Z * .041, b - Z * .041, b, a, scale(shingle, .78));
        if (hip) {
            triangle(b, cap - e + d, c, scale(shingle, .879));
            quad(b - Z * .041, cap - e + d - Z * .041, cap - e + d, b, scale(shingle, .78));
            for (P p : {b, cap - e + d})
                tube(p, c, .018, seam, 5);
        } else {
            P middle = cap + along * k * length;
            triangle(middle + e, middle - e, middle + Z * lift, wall);
            for (P p : {b, cap - e + d})
                beam(p, c, .035, .045, scale(walk, 1.387));
        }
    }
    tube(crown - along * end, crown + along * end, .025, seam, 7);
}
void pencilTree(P p, float h, int seed) {
    Mat leaf = scale(lawn, .687 + .354 * randf(seed));
    P stem = p + Z * .213 * h, middle = p + Z * h * .49f;
    tube(p - Z * .092, stem, .026 * h, root, 7, .021 * h);
    tube(stem, middle, .082 * h, leaf, 8, .113 * h);
    tube(middle, p + Z * h, .113 * h, leaf, 8, .009 * h);
    for (int j = 0; j < 7; j++) {
        P u = polar(j * 2.4f + seed);
        P q = p + h * (Z * (.29f + j * .069f) + u * (.059f + .029f * randf(j + seed)));
        sphere(q, h * (.061 - .002 * j), scale(leaf, .748 + .62 * randf(3 * seed + j)), 6,
               P{1, .889, 2.77});
    }
}
void south() {
    float light = 1 - mapBlend();
    if (light < .001)
        return;
    for (int row = 0; row < 3; row++) {
        float y = -9.07f - 9.4f * row;
        for (int j = -8; j < 9; j++) {
            int id = 4511 + 31 * row + j;
            float x = .8f + j * 1.944f;
            if (x < -15.6 || x > 17.35)
                continue;
            float court = .267 * randf(id + 14);
            P p = pt(x, y + .621 * randf(id)) - Z * (.166f + 1.139f * (1 - light));
            const Mat render[] = {walk,
                                  {{.291, .311, .23}, .103, .552},
                                  {{.478, .31, .171}, .108, .459},
                                  {{.351, .396, .38}, .169, .573}};
            const Mat tile[] = {root,
                                {{.349, .121, .064}, .119, .56},
                                {{.098, .146, .184}, .152, .525},
                                {{.203, .164, .122}, .106, .63},
                                {{.246, .264, .221}, .083, .654}};
            Mat plaster = scale(render[int(4 * randf(id + 58))], .592f + .392f * randf(id + 18));
            Mat paint = scale(tile[int(5 * randf(id + 764))], .574 + .387 * randf(id + 38));
            float w = 1.09 + .41 * randf(id + 27), r = 1.94 + .721 * randf(id + 266),
                  h = .32 + .248 * randf(id + 42);
            int kind = int(5 * randf(id + 182));
            // Small differences in the depth and width of the front walks
            // join the porches to the existing curb instead of a common base.
            P yard = pt(x, y) + Z * p.z;
            Mat earth = scale(kind == 4               ? walk
                              : randf(id + 617) > .49 ? root
                                                      : lawn,
                              .454 + .343 * randf(id + 87));
            box(yard + Y * .548 - Z * .023, 1.921, 4.431, .159, earth);
            P front = p + Y * (r * .5 + .443), edge = yard + Y * (row ? 2.979 : 2.829);
            box((front + edge) * .5 + Z * .054, kind == 4 ? .659 : .298, edge.y - front.y, .045,
                scale(walk, .844));
            box(p, .04 + w, r + .57, .156, plaster);
            box(p + Z * (h * .5), w, r, h, plaster);
            P cap = p + Z * h;
            float lip = (kind == 2 ? .231f : kind == 1 ? .207f : .124f) + .124f * randf(id + 11);
            bool shop = kind == 4, wide = kind == 3 || kind == 1;
            float depth = r * .5f;
            P gable = cap + Y * depth;
            if (shop) {
                box(cap + Z * .046, w + .096, r + .069, .114, paint);
                box(gable + Z * .127, w, .064, .187, plaster);
                box(gable + Z * .203, w * .693, .086, .18, plaster);
                box(gable + Z * .275, w * .737, .099, .034, paint);
                box(gable + Z * .076, w * .99, .087, .052, bronze);
                box(cap - Y * .427 + Z * .18, .251, .37, .186, walk);
            } else
                roof107(cap, w, r, lip, kind, plaster, paint);
            for (int k : {-1, 1}) {
                for (int j = 0; j < 3; j++)
                    box(p + X * k * w * .501 + Z * h * .572 + Y * (j - 1) * .691, .022, .269, .195,
                        lane);
            }
            if (!shop && id % 3) {
                P stack = cap + X * w * .293 - Y * .507;
                box(stack + Z * .173, .141, .196, .389, plaster);
                box(stack + Z * .365, .182, .228, .035, paint);
            }
            box(p + Y * r * .499 + Z * h * .48, .247, .073, h * .96, root);
            for (int k : {-1, 1}) {
                P top = p + Y * (depth + .016) + X * (k * w * .299) + Z * h * .489;
                box(top, w * .195, .058, h * .537, scale(walk, 1.46));
                box(top + Y * .024, w * .166, .025, h * .465, scale(lane, .63));
                box(top + Y * .041, .014, .013, h * .491, walk);
            }
            float porch = shop ? w - .067f : wide ? w * .893f : .749f;
            box(p + Y * (depth + .211) + Z * .031, porch + .042, .53, .135, walk);
            if (wide)
                box(p + Y * (depth + .523) + Z * .062, .417, .098, .054, walk);
            P header = gable + Y * .154 - Z * .059;
            block(header, X * porch, Y * .357 - Z * (shop ? .113 : .056), Z * .053, paint);
            if (shop) {
                for (int k = -3; k < 4; k++)
                    block(header + X * (k * porch * .134) + Z * .029, X * porch * .068,
                          Y * .349 - Z * .111, Z * .011, scale(milk, .573));
            } else
                for (int k : {-1, 1}) {
                    P base = p + Y * (depth + .269) + X * k * (porch * .5 - .061);
                    float height = h - .072f;
                    box(base + Z * height * .5, .047, .047, height, scale(walk, 1.321));
                    if (wide)
                        box(base + Z * height * .224, .108, .107, height * .457, plaster);
                }
            // Keep foliage off the stoops and below the mosaic sightline. Let
            // the narrow crowns stand up behind the second row instead.
            P tr = pt(x + (j % 3 ? .841 : -.84), y + 2.247 + court) - Z * .166;
            float leaf = randf(id + 640);
            if (leaf > .314) {
                if (leaf > .834)
                    pencilTree(tr, light * (1.43 + randf(id + 8) * (row ? .98 : .373)), id * 2);
                else
                    shadeTree(tr, (.723 + randf(id + 8) * (row ? 1.141 : .811)) * light, id * 2);
            }
            if (randf(id + 87) > .838)
                palm(pt(x - .426, y - 1.763) - Z * .176, (2.74 + 1.913 * randf(id)) * light, id);
        }
    }
    // Small service courts and garages face the alleys. Stagger the
    // second row so no sight line falls through an empty gap on the pullout.
    for (int k = 0; k < 2; k++)
        for (int j = -7; j < 8; j++) {
            int id = j + 501 + k * 221;
            if (id % 5 == 0)
                continue;
            float w = .696 + .609 * randf(id), h = .448 + .208 * randf(id * 31);
            P p = pt(.829f + j * 1.944f, -12.39f - k * 9.4f) - Z * (.166f + 1.18f * (1 - light));
            box(p + Z * h * .5, w, .991, h, scale(walk, .57 + .33 * randf(id + 430)));
            box(p + Z * h, w + .122, 1.113, .065, scale(root, .48 + randf(id - 11)));
            box(p + Z * h * .432 + Y * .489, w * .713, .053, h * .786, lane);
            for (int l = 1; l < 4; l++)
                box(p + Z * h * (l * .182) + Y * .526, w * .672, .014, .022, bronze);
        }
    // Hand-cut crossarms and a restrained pair of sagging copper wires.
    auto head = [&](int k) { return pt(k * 5.231f, -11.65f) + Z * (2.863 * light - .184); };
    for (int i = -3; i <= 3; i++) {
        P a = head(i);
        tube(a - Z * (2.883 * light), a, .043, root, 7, .026);
        box(a - Z * .092, .062, .771, .053, bronze);
        for (int j : {-1, 1}) {
            P top = a + Y * j * .286;
            tube(top - Z * .114, top, .033, teal, 7);
            if (i == 3)
                continue;
            auto wire = [&](float u) {
                return mixp(top, head(i + 1) + Y * j * .286, u) - Z * (.79 * light * u * (1 - u));
            };
            for (int k = 0; k < 10; k++)
                tube(wire(k * .1f), wire((k + 1) * .1f), .012, root, 5);
        }
    }
}
