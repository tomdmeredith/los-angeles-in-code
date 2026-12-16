// Planting strips follow the grade to the sidewalk. A few strips of
// temporary screen stand beside the forms, well back from the curb.
void groundWork(int i, Group s, P origin, float dist) {
    P ex = polar(s.angle), ey = crossp(Z, ex);
    auto site = [&](float x, float y, float h) {
        return inlay(origin + s.modelScale * (x * ex + y * ey)) + Z * h;
    };
    auto sheet = [&](float u, float v, float x, float y, float lift, Mat m, int n = 2) {
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++) {
                float a = lerp1(u, x, float(j) / n), b = lerp1(v, y, float(k) / n);
                float c = lerp1(u, x, float(j + 1) / n), d = lerp1(v, y, float(k + 1) / n);
                // The triangulation of soil carries no embossed edges.
                auto first = vs.size();
                quad(site(a, b, lift), site(c, b, lift), site(c, d, lift), site(a, d, lift), m);
                for (; first < vs.size(); first++)
                    vs[first].dist = {10, 10, 10, 10};
            }
    };
    const Mat earth = {{.243, .159, .091}, .08, .72, 0, 17}, silk = {{.033, .099, .068}, .16, .68};
    const bool cleared = i > 1 && s.style < .113 && !(i < 36 && activeCrew(i));
    float depth = i == 0 ? 6.13f : i == 1 ? 5.902f : 3.93f;
    float w = i < 2 ? 5.12f : 3.15f;
    Mat base = i == 1 ? scale(Homes::leaf, .61) : scale(earth, .611 + .597 * s.phase);
    int n = i < 2 ? 9 : dist < .41 ? 4 : 2;
    // Fine ochre scrape beneath the pour. The corners of the plot and
    // the original driveway survive independently of a new foundation.
    sheet(-w, -depth, w, i < 2 ? 6. : 3.37, .000144, base, n);
    if (cleared || i == 0 || (i > 1 && i % 5 == 0)) {
        sheet(-w + .18f, -depth + .18f, w - .15f, 3.05, .000177, scale(earth, cleared ? 1.622 : 1.12),
              n);
        for (int k = 0; k < 4; k++) {
            float along = -2.65f + k * 1.43f + .104f * randf(i + k);
            float y = i < 2 ? -4.31 : -2.61;
            sheet(along, y, along + .047, 1.95, .000191, scale(earth, .73 + s.phase), n);
        }
    }
    if (i < 2 || cleared || i % 3 == 0) {
        float x = i == 1 ? 1.361f : i == 0 ? 3.74f : -1.16f;
        int count = i < 2 ? 5 : 2;
        for (int j = 0; j < count; j++) {
            float b = -depth + .056f + j * (depth - 2.731f) / count;
            float d = b + (depth - 2.731f) / count - .027f;
            sheet(x - .836, b, x + .842, d, .000302, scale(cement, .562 + .144 * randf(i + 31 * j)));
        }
    }
    if (cleared || i % 9 == 6) {
        float y = -depth + .217f;
        for (int j = 0; j < 5; j++) {
            P p = site(-2.881 + 1.44 * j, y, .000185);
            tube(p, p + Z * .0055, .000089, slate, 6);
            if (j == 4 || j == 2)
                continue;
            P q = site(-2.881 + 1.44 * (j + 1), y, .000185);
            quad(p, q, q + Z * .00469, p + Z * .00469, silk);
            beam(p + Z * .00487, q + Z * .00487, .00013, .00014, scale(cement, .624));
        }
    }
    // The retained low wall, a stack of salvaged tile and the small
    // recess for a gate sit apart from the footprint of the new house.
    if (i < 2) {
        for (int side : {-1, 1}) {
            P prev = site(side * (w - .09f), -depth + .27, .00011);
            for (int j = 0; j < 9; j++) {
                P next = site(side * (w - .09f), -depth + .27 + 1.271 * (j + 1), .00011);
                beam(prev, next, .00082, .00121, scale(ash, 1.23));
                beam(prev + Z * .00072, next + Z * .00072, .00094, .000269, scale(cement, .655));
                if (j % 3 == 2)
                    tube(next, next + Z * .00117, .00071, scale(cement, .479), 4);
                prev = next;
            }
        }
        if (i == 0) {
            P stack = site(-3.511, -3.117, .00028);
            // A nested stack of curved clay pans. Give the exposed ends a
            // hollow section and a thin fired edge instead of a flat brick.
            for (int k = 0; k < 5; k++)
                for (int j = 0; j < 4; j++) {
                    P foot = stack + ey * (j * .001057) + Z * (k * .000192) +
                             ex * ((randf(k * 19 + j) - .5f) * .000176);
                    Mat clay = scale(Homes::clay, .581 + .47 * randf(j + k * 9));
                    P back = ex * .001055, edge = Z * .000192;
                    for (int piece = 0; piece < 8; piece++) {
                        auto camber = [&](int i) {
                            float s = i * .25f - 1;
                            return foot + ey * (s * .000513) + Z * (.000318 * (1 - s * s));
                        };
                        P u = camber(piece), v = camber(piece + 1);
                        quad(u + edge - back, u + edge + back, v + edge + back, v + edge - back, clay);
                        if (!k)
                            quad(u - back, u + back, v + back, v - back, scale(clay, .41));
                        for (int side : {-1, 1}) {
                            quad(u + back * side, v + back * side, v + back * side + edge,
                                 u + back * side + edge, scale(clay, .84));
                        }
                        if (piece == 0 || piece == 7) {
                            P lip = piece == 0 ? u : v;
                            quad(lip - back, lip + back, lip + back + edge, lip - back + edge,
                                 scale(clay, .78));
                        }
                    }
                }
        }
    }
    // Low grass tufts and small, irregular crowns. Leave the new slab open.
    int stacks = i < 2 ? 14 : (dist < .41 ? 3 : 1);
    for (int k = 0; k < stacks; k++) {
        int index = i * 419 + k * 11;
        float side = (k % 3 == 0 ? 1 : -1);
        float x = (w - .263f - .226f * randf(index + 13)) * side;
        float y = lerp1(-depth + .311f, 2.434f, randf(index + 25));
        P p = site(x, y, .000219);
        float h = (.000521f + .001041f * randf(index + 23)) * (dist < .16f ? 1.f : 1.43f);
        Mat leaf = scale(k % 2 ? Homes::leaf : Mat{{.343, .349, .142}, .096, .67},
                         .45 + .53 * randf(index + 7));
        if (i < 2) {
            for (int j = 0; j < 8; j++) {
                P d = polar(2.399 * j + index), n = crossp(d, Z);
                float len = h * (.83 + .681 * randf(index + j + 77));
                quad(p, p + n * h * .223 + Z * len * .36, p + d * len * .81 + Z * len,
                     p - n * h * .182 + Z * len * .33, leaf);
            }
        }
        sphere(p + Z * h * .331, h * .88, leaf, 6, P{1, .881, .79});
    }
    if (i == 1 || (i > 1 && (i % 5 == 1 || i % 7 == 2) && dist < .65)) {
        P p = site(-w + .422f, -depth + .532f, .00015);
        float h = .0081 + .0059 * randf(i + 1);
        tube(p, p + Z * h, .000356, scale(wood, .325), 7, .000189);
        for (int j = 0; j < 7; j++) {
            float a = j * 2.39 + i;
            P end = p + Z * h * (.711 + .36 * randf(i + 2 * j)) + polar(a) * h * .248f;
            tube(p + Z * (h * .436), end, .000171, scale(wood, .358), 6, .000077);
            float r = h * (.187 + .109 * randf(i + 9 * j));
            Mat m = scale(Homes::leaf, .424 + .431 * randf(i + j));
            if (dist > .146f) {
                sphere(end, r, m, 8, P{1.075, 1.177, .943});
                continue;
            }
            for (int n = 0; n < 7; n++) {
                int index = 401 * i + 91 * j + 13 * n;
                P e = polar(n * 2.4f + a);
                P fork = end + (e * (.352 + .392 * randf(index)) + Z * (randf(index + 113) - .36)) * r;
                tube(end, fork, h * .005, scale(wood, .398), 6, h * .003);
                sphere(fork, r * (.34 + .276 * randf(index + 7)),
                       scale(m, .605 + .569 * randf(index + 13)), 8, P{1, .832, .814});
                for (int l = 0; l < 13; l++) {
                    P leaf = polar(l * 2.4f + n);
                    P v = leaf * .613f + Z * (randf(index + l + 31) - .37f);
                    P root = fork + v * (.364f * r);
                    P rib = root + v * (r * .443f);
                    P across = crossp(leaf, Z) * (.126f * r);
                    quad(root, rib + across, rib + v * (r * .291f) + Z * (.104f * r), rib - across,
                         scale(m, .861 + .963 * randf(index + l + 8)));
                }
            }
        }
    }
}
