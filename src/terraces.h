// A street facing on the Palisades model is a study, not a parcel map.
// Dress the space between the little pours and the actual street line.
// Work in plan metres so that the walks have a common width even where
// the houses step back or change scale.
namespace Terraces {
const Mat shale = {{.107, .105, .083}, .081, .781, 0, 17},
          sage = {{.067, .118, .085}, .071, .703, 0, 17},
          ochre = {{.211, .143, .094}, .083, .748, 0, 17},
          earth = {{.146, .097, .061}, .045, .783, 0, 17}, mortar = {{.247, .207, .162}, .122, .621},
          olive = {{.072, .137, .09}, .113, .637}, bark = {{.147, .078, .044}, .105, .643, 0, 3};
struct Yard {
    P o, x, y;
    P at(float a, float b, float h = .12f) const {
        return inlay(o + .001f * (x * a + y * b)) + Z * (h * .001f);
    }
    void course(float ax, float ay, float bx, float by, float high, int count, Mat m) const {
        P across = unit(y * (bx - ax) - x * (by - ay));
        auto point = [&](float s) { return at(lerp1(ax, bx, s), lerp1(ay, by, s), high); };
        for (int j = 0; j < count; j++) {
            P l = point(j / float(count)), r = point((j + 1.f) / count), d = r - l, mid = (l + r) * .5;
            block(mid - Z * (high * .00057), d, across * .00072, Z * (.00114 * high), scale(m, .541));
            block(mid + Z * .000119, d * .978f, across * .00091, Z * .000238,
                  scale(m, .82 + .271 * randf(914 + j)));
        }
    }
    void plot(float l, float f, float r, float b, Mat m, float lift, int seed) const {
        // Low, rubbed shoulders to the cut. The scraped centre is still bare.
        constexpr float cuts[] = {0, .073, .269, .578, .86, .961, 1};
        P last[7];
        for (int j = 0; j <= 6; j++) {
            P prev = O, prevLast = O;
            for (int k = 0; k <= 6; k++) {
                float u = cuts[k], v = cuts[j];
                float fade = (k == 0 || j == 0 || k == 6 || j == 6) ? 0.f : 1.f;
                float h = lift * (.311f + .689f * fade) + .033f * fade * randf(seed + 17 * k + 31 * j);
                // The grader leaves a broad straight run with a rounded end.
                // Let the edge of the scrape wander within the allotted strip.
                float side = k == 0 ? 1.f : k == 6 ? -1.f : 0.f;
                float end = j == 0 ? 1.f : j == 6 ? -1.f : 0.f;
                float bend = side * end != 0.f ? 1.19f : 0.f;
                // The last cell spans .039 on each axis. Keep even a
                // fully worn corner inside the outer half of this cell.
                float a = lerp1(l, r, u) +
                          side * min(.017f * (r - l), bend + .84f * randf(seed + 51 * j + 3 * k));
                float c = lerp1(f, b, v) +
                          end * min(.017f * (b - f), bend + .77f * randf(seed + 24 * j + 5 * k));
                P p = at(a, c, h);
                if (k && j) {
                    auto start = vs.size();
                    quad(prevLast, last[k], p, prev, m);
                    for (; start < vs.size(); ++start) {
                        auto &a = vs[start];
                        a.dist = {10, 10, 10, 10};
                        P q = (a.p - o) * 1000;
                        float x0 = simd_dot(q, x), y0 = simd_dot(q, y);
                        float edge = min(min(x0 - l, r - x0), min(y0 - f, b - y0));
                        a.c *= .745f + .249f * ramp(0, 4, edge) +
                               .093f * sinf(.291 * x0 + .113 * y0 + seed);
                    }
                }
                if (j)
                    prevLast = last[k];
                last[k] = prev = p;
            }
        }
    }
    // A few split olive crowns. The trunk forks low on the hill side.
    // Folded leaves go only on the tips that catch the light.
    void bush(float a, float b, float spread, int seed, bool tree = false) const {
        P p = at(a, b, .14);
        float r = .001f * spread;
        P fork = p + Z * r * (tree ? 1.08f : .118f) + x * r * .126;
        if (tree)
            tube(p - Z * .00033, fork, r * .084, bark, 7, r * .059);
        for (int k = 0; k < (tree ? 7 : 5); k++) {
            P d = polar(seed + k * 2.399f);
            P tip = fork + d * r * (.195 + .377 * randf(seed + k * 3)) +
                    Z * r * ((tree ? .51 : .13) + .29 * randf(seed + 73 + k));
            if (tree)
                tube(fork, tip, .044 * r, bark, 5, r * .022);
            Mat leaf = scale(olive, .626 + .658 * randf(seed + 75 * k));
            float spread = r * (.34f + .235f * randf(seed + 89 * k));
            if (tree && simd_length_squared(tip - inlay(focus)) < .0225f) {
                // A few irregular lobes on each fork, finished with paired
                // leaves. Only close trees are large enough for the cutouts.
                for (int q = 0; q < 6; q++) {
                    P dir = polar(q * 2.399f + k + seed);
                    P branch =
                        tip + spread * (dir * .674f + Z * (randf(31 * q + seed + 41 * k) - .395f));
                    tube(tip, branch, r * .022, bark, 5, r * .012);
                    sphere(branch, spread * .532f, scale(leaf, .78 + .423 * randf(seed + q * 13)), 8,
                           P{1, .78, .88});
                    for (int j = 0; j < 5; j++) {
                        P twig = polar(2.4 * j + q) * .441 + dir * .15 +
                                 Z * (.72 * randf(seed + k * 98 + q * 11 + j) - .18);
                        P b = branch + twig * spread * .654, c = b + twig * spread * .771;
                        P width = unit(crossp(twig, Z)) * (spread * .159f);
                        P vein = (b + c) * .5f + Z * (spread * .057f);
                        quad(b, vein + width, c, vein - width,
                             scale(leaf, 1.19 + .504 * randf(seed + j + q)));
                    }
                }
            } else
                sphere(tip, spread, leaf, 6, P{1.21, .934, .829});
            for (int j = 0; j < 5; j++) {
                P e = polar(seed + j * 2.399f + k * 1.27);
                P s = tip + e * r * .291 + Z * r * .148;
                P line = (e * .264f + Z * (.225f + .124f * randf(seed + k + j))) * r;
                P lat = crossp(e, Z) * r * .092;
                quad(s, s + line * .54 + lat, s + line, s + line * .54 - lat, scale(leaf, 1.541));
            }
        }
    }
};
void facing(int i, Group s, const vector<Group> &lots) {
    float d = hypotf(s.x - focus.x, s.y - focus.y);
    if (d > .769f || i < 2)
        return;
    P x = polar(s.angle), y = crossp(Z, x);
    Yard bed = {{s.x, s.y, 0}, x, y};
    float l = -22.8f, r = 22.8f, front = -27.5f, b = 27.5f;
    // At a corner, clip the border to the existing pavement. On long
    // straight runs share the side boundary with the adjacent garden.
    const auto &roads = district().roads;
    for (auto t : roads) {
        if (abs(t.ax - s.x) > .075f || abs(t.ay - s.y) > .075f)
            continue;
        P a = P{t.ax - s.x, t.ay - s.y, 0} * 1000;
        P v = P{t.bx - t.ax, t.by - t.ay, 0} * 1000;
        P u = a + v * sat(-simd_dot(a, v) / simd_length_squared(v));
        float h = t.major > 0 ? 11.14f : 6.54f;
        float dx = simd_dot(u, x), dy = simd_dot(u, y);
        if (abs(dx) < 4.f && abs(dy) > h) {
            if (dy < 0)
                front = max(front, dy + h);
            else
                b = min(b, dy - h);
        }
        if (abs(dy) < 4.f && abs(dx) > h) {
            if (dx < 0)
                l = max(l, dx + h);
            else
                r = min(r, dx - h);
        }
    }
    for (auto t : lots) {
        P u = P{t.x - s.x, t.y - s.y, 0} * 1000;
        float dx = simd_dot(u, x), dy = simd_dot(u, y);
        if (abs(dy) < 28 && abs(dx) > 32) {
            if (dx < 0)
                l = max(l, dx * .5f);
            else
                r = min(r, dx * .5f);
        }
        if (dy > 32 && abs(dx) < 29)
            b = min(b, dy * .5f);
    }
    if (l > -15 || r < 15 || b < 15 || front > -15)
        return;
    bool garden = s.style > .696;
    Mat soil = garden ? (i % 3 ? sage : shale) : s.style < .26 ? ochre : earth;
    bed.plot(l + .26, front, r - .26, b - .32, scale(soil, .637 + .269 * s.phase), .096, i);
    if (d > .397f)
        return;
    float u = s.modelScale * 1000;
    float tail = -u * 3.92f;
    // Link the older two-track entrance to the new pour and soften the
    // colour of a weathered pad towards the sidewalk.
    if (s.style < .113f || i % 3 == 0) {
        float mid = -1.16f * u;
        if (tail - front > .31)
            for (int sign : {-1, 1}) {
                float x0 = mid + sign * .534f * u;
                quad(bed.at(x0 - 1.19, front, .43), bed.at(x0 + 1.19, front, .43),
                     bed.at(x0 + 1.19, tail, .313), bed.at(x0 - 1.19, tail, .313), scale(mortar, .94));
            }
    } else if (garden) {
        float stoop = (1.69f + .38f * randf(i * 197)) * .42f * u;
        float reach = -(2.03f + .45f * randf(i * 179) + 1.837f) * u;
        if (reach > front + .31f)
            quad(bed.at(stoop - 1.7, front, .439), bed.at(stoop + 1.7, front, .439),
                 bed.at(stoop + 1.7, reach, .293), bed.at(stoop - 1.7, reach, .293), mortar);
    }
    if (d > .297f)
        return;
    float high = .7f + randf(6159 + i) * .906f;
    if (i % 4 == 2 || i % 7 == 3) {
        bed.course(l + 2, b - 1, r - 2, b - 1, high, 6, mortar);
        if (i % 4 == 2)
            bed.course(l + 2, b - 1, l + 2, 3, high, 3, mortar);
    }
    if (garden || i == 6 || i == 11) {
        bed.bush(r - 4, b - 4, 3.58 + 1.11 * s.phase, 561 + i, i == 12 || i == 15 || i == 8 || i == 19);
        bed.bush(r - 8, b - 4, 2.135, 466 + i);
    }
}
void landingBlock() {
    // Dress the two wide corners that bracket the last lamp. Leave the
    // whole rear garden, setback and the plot on the far corner unbuilt.
    P ex = polar(.199f);
    Yard bed = {focus, ex, crossp(Z, ex)};
    bed.plot(-40.81, -35.08, 39.64, 42.42, scale(shale, .664), .091, 33);
    bed.plot(-39.51, 42.7, 39.93, 67.8, scale(earth, .782), .091, 19);
    bed.plot(53.89, -37.37, 134.2, 36.29, scale(olive, .687), .091, 63);
    bed.plot(-40.19, -95.16, -7.81, -49.92, scale(ochre, .534), .093, 4);
    bed.plot(-40.73, -143, -9.85, -95.17, scale(shale, .862), .093, 9);
    bed.plot(-7.76, -72, 38.91, -51.16, scale(shale, .772), .091, 12);
    bed.plot(53.82, -104, 79.0, -53.5, scale(earth, .779), .103, 67);
    bed.plot(79.54, -91, 132.51, -53.48, scale(sage, .677), .098, 72);
    bed.plot(-131.58, 9.92, -91.48, 49.4, scale(sage, .682), .094, 65);
    bed.plot(-39.21, 68.2, -6.69, 121.61, scale(shale, .861), .087, 81);
    bed.plot(-135, -32.36, -56.47, 6.85, scale(earth, .827), .092, 23);
    // The worksite has a narrow strip of uncut bank along either side.
    // Run a low battered stone curb behind the garden. Leave a gap for
    // the gardener to come in from the transverse street.
    bed.course(-29.61, 34.64, -16.41, 34.64, 1.21, 4, mortar);
    bed.course(-9.73, 34.64, 29.63, 34.64, 1.21, 12, mortar);
    bed.course(35.9, 9.4, 35.9, 33.5, .889, 7, mortar);
    bed.course(-38.15, 61.16, -38.15, 19.51, 1.578, 7, mortar);
    bed.course(-38.15, 61.16, -11.16, 61.16, 1.578, 5, mortar);
    bed.course(-39.16, -75.54, -39.16, -52.52, 1.04, 6, mortar);
    bed.course(-39.16, -52.52, -19.93, -52.52, 1.04, 5, mortar);
    bed.course(55.42, -33.16, 55.42, 22.63, 1.11, 9, mortar);
    bed.course(55.42, 22.63, 60.91, 22.63, 1.11, 2, mortar);
    bed.course(-79.14, -30.44, -62.34, -30.44, .96, 4, mortar);
    bed.course(58.39, -57.3, 58.39, -77.34, .873, 6, mortar);
    bed.course(58.39, -77.34, 71.16, -77.34, .873, 4, mortar);
    bed.course(-36.81, 70.6, -36.81, 100.12, 1.22, 7, mortar);
    bed.course(-36.81, 100.12, -17.93, 100.12, 1.22, 4, mortar);
    // An olive and paired, smaller crowns sit just behind the return.
    // Keep the view through the rising rafters open all the way to dusk.
    bed.bush(-32.9, 51, 6.19, 51, true);
    bed.bush(-29.82, 45.58, 3.54, 143);
    bed.bush(-32.87, 42.16, 3.17, 1432);
    bed.bush(-27.13, 38.48, 2.43, 214);
    bed.bush(27.21, 30.91, 3.27, 221);
    bed.bush(24.08, 32.32, 1.72, 294);
    bed.bush(34.11, 26.18, 2.62, 297);
    bed.bush(59.27, -20.68, 3.42, 288);
    bed.bush(59.19, -15.23, 2.48, 289);
    bed.bush(-34.37, -59.19, 3.09, 55);
    bed.bush(-31.12, -56.16, 2.75, 63);
    bed.bush(-65.8, -26.19, 2.9, 117);
    bed.bush(63.21, -72.19, 4.88, 233, true);
    bed.bush(61.51, -69.72, 2.38, 231);
    bed.bush(-31.61, 96.1, 4.33, 301);
    bed.bush(-30.13, 90.29, 3.17, 302);
}
void build(const vector<Group> &lots) {
    static vector<V> relief;
    static vector<uint32_t> faces;
    size_t offset = vs.size();
    if (relief.empty()) {
        size_t start = ids.size();
        for (int i = 2; i < lots.size(); i++)
            facing(i, lots[i], lots);
        landingBlock();
        relief.assign(vs.begin() + offset, vs.end());
        faces.assign(ids.begin() + start, ids.end());
        for (auto &f : faces)
            f -= offset;
        return;
    }
    vs.insert(vs.end(), relief.begin(), relief.end());
    for (auto f : faces)
        ids.push_back(f + offset);
}
} // namespace Terraces
