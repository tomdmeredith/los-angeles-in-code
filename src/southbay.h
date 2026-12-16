// South Bay in the travelling relief. This is a second, deliberately coarser
// scale than the pier. West is open water. X east, Y north, in map kilometres.
namespace SouthBay {
const Mat bone = {{.75, .596, .398}, .12, .52}, porcelain = {{.69, .658, .502}, .23, .46};
const Mat clay = {{.57, .147, .048}, .16, .57}, spruce = {{.051, .166, .15}, .31, .49};
const Mat slateBlue = {{.159, .238, .259}, .27, .47}, cedar = {{.304, .168, .082}, .09, .57};
struct Shore {
    P left, right;
    int section;
};
vector<Shore> strand;
struct Roof {
    P p;
    float w, h, height;
    int k;
    bool tank;
};
vector<Roof> lots() {
    // Each blank is a cluster of adjoining roofs.
    constexpr int W = 2250, H = 3875, U = 4096 - 9 * 125, V = 2096 + 10 * 125;
    vector<unsigned char> mask(W * H);
    for (int j = 0; j < H; ++j)
        for (int i = 0; i < W; ++i)
            mask[j * W + i] = relief::mask(U + i, V + j, 3);
    // Trace only the dry part of the tide line. Gaps leave King Harbor and
    // the Ballona Creek mouth open to sea. Exclude the inlay from all lots.
    strand.clear();
    for (int j = 196; j < 2883; j += 3) {
        float y = -10.f - .008f * (j + .5f);
        if ((y < -14.86f && y > -15.62f) || (y < -27.53f && y > -29.2f))
            continue;
        int i = 0, n = 0;
        for (; i < W; i++) {
            if (mask[j * W + i] == 3)
                n = 0;
            else if (++n == 35)
                break;
        }
        if (i == W)
            continue;
        int l = i - 34;
        int r = l;
        while (r < i - 5 && mask[j * W + r] == 0)
            r++;
        int width = min(r - l - 1, 23);
        if (width < 4)
            continue;
        for (int row = j - 1; row <= j + 2; row++)
            for (int k = max(0, l - 1); k <= r && k < l + width + 4; k++)
                if (!mask[row * W + k])
                    mask[row * W + k] = 4;
        float fade = ramp(-11.556f, -11.802f, y) * ramp(-33.03f, -32.78f, y);
        float x = -9.f + .008f * (l + .51f);
        strand.push_back({P{x, y, 0}, P{x + .008f * width * max(.03f, fade), y, 0}, j});
    }
    vector<Roof> out;
    for (int pass = 0; pass < 4; pass++) {
        int step = pass == 0 ? 8 : pass == 1 ? 5 : pass == 2 ? 3 : 2;
        for (int j = 18; j < H - 20; j += step)
            for (int i = 17; i < W - 18; i += step) {
                if (mask[j * W + i])
                    continue;
                float x = -9 + i * .008f, y = -10 - j * .008f;
                int k = 17 * (j * W + i + pass * H * W);
                float edge = (y > -15   ? -7.52f - .724f * (y + 12)
                              : y > -28 ? -5.43f - .431f * (y + 15)
                                        : .8f);
                float distance = x - edge;
                if (hypotf(x - sm.x, y - sm.y) < 1.71f ||
                    hypotf(x - portDatum.x, y - portDatum.y) < 4.38f)
                    continue;
                // Airport, wetlands, the three pier landings and the harbor jetties.
                if ((y < -16.25f && y > -18.68f && x < 2.28f) ||
                    (y < -13.86f && y > -15.69f && x > -4.32f && x < -2.05f) ||
                    (y < -14.89f && y > -15.61f && x < -5.02f) ||
                    (x < -.919f && abs(y + 23.94f) < .168f) || (x < .043f && abs(y + 26.365f) < .132f) ||
                    (x < -5.997f && abs(y + 13.465f) < .19f))
                    continue;
                bool hill = y < -33.f && x < 7.f;
                bool tank = x > -2.53f && x < -.28f && y < -20.53f && y > -21.965f && pass == 0;
                bool beach = !hill && distance < .93f;
                // The narrow lots along the Strand fall between closely spaced walk
                // streets. Fit their smaller caps after reserving the wide footprints.
                if (pass == 3 &&
                    (!beach || distance > .68f || y < -27.64f || (y < -15.f && y > -21.73f)))
                    continue;
                bool marina = x > -5.77f && x < -3.78f && y < -12.58f && y > -14.99f;
                int patch = (int)((x + 10) * 1.793f) + 157 * int(-y * 2.21f);
                float field = hill ? .499f : beach ? 1.6f : .922f - .452f * ramp(1.28, 4.3, distance);
                field *= ramp(8.971f, 7.2f, x) * ramp(-10.26f, -11.37f, y) * ramp(-40.43f, -38.28f, y);
                if (!tank && randf(k) > field * (.227f + 1.3f * randf(7 * patch)) *
                                            (pass == 0   ? .87f
                                             : pass == 1 ? .417f
                                             : beach     ? .342f
                                                         : .09f))
                    continue;
                int w = tank        ? 16
                        : pass == 0 ? 19
                        : pass == 1 ? 10
                                    : 5,
                    h = tank        ? 16
                        : pass == 0 ? 10
                        : pass == 1 ? 5
                        : pass == 2 ? 3
                                    : 2;
                if (pass == 3) {
                    w = 3;
                    h = 2;
                }
                if (randf(k + 1) < .478f)
                    swap(w, h);
                int l = i - w / 2, r = l + w, d = j - h / 2, u = d + h;
                bool free = true, street = false;
                int extra = pass == 3 ? 0 : 1;
                for (int b = d - extra; b < u + extra && free; b++)
                    for (int a = l - extra; a < r + extra; a++)
                        if (mask[b * W + a]) {
                            free = false;
                            break;
                        }
                if (!free)
                    continue;
                // Empty pieces of the beach and park remain unbuilt.
                for (int b = j - 21; b <= j + 21 && !street; b++) {
                    if (b < 0 || b >= H)
                        continue;
                    for (int a = max(0, i - 22); a <= min(W - 1, i + 22); a++)
                        if (mask[b * W + a] == 1) {
                            street = true;
                            break;
                        }
                }
                if (!street && !tank)
                    continue;
                P p = {-9.f + (l + w * .5f) * .008f, -10.f - (d + h * .5f) * .008f, 0};
                float high = 0, low = 10;
                for (int dx : {-1, 0, 1})
                    for (int dy : {-1, 0, 1}) {
                        float z = groundAlong(p + P{dx * w * .004f, dy * h * .004f, 0}).z;
                        high = max(high, z);
                        low = min(low, z);
                    }
                if (high - low > (hill ? .028f : .019f))
                    continue;
                for (int b = d; b < u; b++)
                    fill_n(&mask[b * W + l], w, 2);
                float rise = marina && pass < 2 ? .129f
                             : tank             ? .074f
                                                : (pass == 0   ? .066f
                                                   : pass == 1 ? .045f
                                                               : .029f);
                if (beach && !tank)
                    rise *= pass == 3 ? 1.23f : 1.47f;
                if (pass == 0 && !hill && randf(k + 8) < .065f)
                    rise *= 1.626f;
                out.push_back(
                    {p, w * .00787f, h * .00787f, rise * (.65f + .69f * randf(k + 17)), k, tank});
            }
    }
    return out;
}
void sand(size_t origin) {
    auto at = [&](P p) {
        p.z = Basin::datum(origin, p) + .0074f;
        return p;
    };
    for (size_t i = 1; i < strand.size(); i++) {
        auto &a = strand[i - 1], &b = strand[i];
        if (b.section - a.section > 9 || abs(b.left.x - a.left.x) > .064)
            continue;
        // Rosy sandstone edge and dark foam line.
        P a0 = at(a.left), b0 = at(b.left), a1 = at(a.right), b1 = at(b.right);
        P a2 = at(mixp(a.left, a.right, .17f)), b2 = at(mixp(b.left, b.right, .17f));
        quad(a0, b0, b2, a2, {{.92, .739, .51}, .08, .62, .196});
        quad(a2, b2, b1, a1, {{.779, .462, .259}, .115, .612, .153});
        quad(a1, b1, b1 - Z * .012f, a1 - Z * .012f, cedar);
    }
}
void neighborhoods(size_t origin) {
    static const vector<Roof> groups = lots();
    sand(origin);
    for (const Roof &g : groups) {
        // Sample the triangles actually in this exposure. They have the graded
        // harbor abutments rather than exactly the input DEM heights.
        P p = g.p + Z * (Basin::datum(origin, g.p) + g.height);
        float tone = randf(g.k + 4);
        Mat face = scale(bone, .701f + .378f * randf(g.k + 16));
        Mat crown = scale(tone < .39f   ? clay
                          : tone < .64f ? slateBlue
                          : tone < .94f ? bone
                                        : spruce,
                          .75f + .34f * randf(g.k + 26));
        face.glow = .19f + .082f * randf(g.k + 18);
        crown.glow = .097f;
        P depth = Z * (g.height + .048f);
        if (g.tank) {
            tube(p - depth, p, .057, scale(porcelain, .717), 12, .057, false);
            tube(p, p + Z * .007f, .0595, brass, 12, .0595, false);
            tube(p + Z * .007f, p + Z * .022f, .0595, porcelain, 12, .022);
            continue;
        }
        P w = g.w * X * .5f, d = g.h * Y * .5f;
        P b[4] = {p - w - d, p + w - d, p + w + d, p - w + d};
        for (int j = 0; j < 4; j++) {
            P v = b[j], u = b[(j + 1) % 4];
            quad(v - depth, u - depth, u, v, face);
        }
        // Quietly varying roof pitches catch the late light even at a few pixels.
        if (tone > .64f || g.w + g.h < .086f) {
            quad(b[0], b[1], b[2], b[3], crown);
            if (g.height > .067f) {
                for (int t = 0; t < 2; t++) {
                    P lip = p - w - Z * (.021f + .028f * t);
                    block(lip, X * .0027f, d * 1.735f, Z * .015f,
                          t == 1 ? scale(spruce, .49f) : lit(.557));
                }
            }
            if (g.w + g.h > .162f)
                block(p + Z * .007, w * 1.27, d * 1.45, Z * .014, scale(crown, .78));
        } else {
            if (g.w < g.h) {
                P tr = w;
                w = d;
                d = -tr;
            }
            P top = p + Z * (.006f + .008f * tone);
            for (int sign : {1, -1}) {
                P e = p + d * sign;
                if (sign > 0)
                    quad(e - w, top - w, top + w, e + w, crown);
                else
                    quad(e - w, e + w, top + w, top - w, scale(crown, .89f));
                uint32_t n = vs.size();
                for (P v : {p - d, p + d, top})
                    vertex(v + w * sign, unit(w) * sign, face);
                ids.insert(ids.end(), {n, n + 1, n + 2});
            }
        }
    }
}
// All three approaches follow the local shore normal. Width, over-water
// reach and piling height exaggerated to read as fittings at this distance.
void pier(size_t origin, P root, P end, int style) {
    P run = unit(end - root), side = crossp(Z, run);
    float length = simd_length(end - root);
    int n = style == 2 ? 13 : 10;
    const float top = style == 2 ? .087f : .082f;
    Mat sunBleached = porcelain;
    sunBleached.glow = .33f;
    root.z = end.z = top;
    float s = max(.003f, top - Basin::datum(origin, root));
    block(root - Z * (.5f * s + .004f), run * .034, side * .063, Z * (s + .008f), scale(cedar, .817f));
    // Slope down to the actual landing, independent of the differing grades.
    P step = root - run * .057f;
    step.z = Basin::datum(origin, step) + .004f;
    beam(step, root, .049, .009, sunBleached, Z);

    for (int j = 0; j < n; j++) {
        P p = mixp(root, end, float(j) / n);
        P q = p + run * (length * .5f / n);
        block(q - Z * .008f, run * (length / n), side * .053, Z * .016, sunBleached);
        for (int k : {-1, 1}) {
            P pin = p + side * (k * .018f);
            tube(pin - Z * .131f, pin - Z * .016f, .0062f, cedar, 6, -1, false);
            block(q + side * k * .024f + Z * .004f, run * (length / n), side * .004, Z * .008, brass);
        }
        if (j % 2 == 1) {
            P e = p + side * .022f;
            tube(e, e + Z * .037f, .0027, spruce, 6);
            tube(e + Z * .037f, e + Z * .045f, .0066, lit(2.33), 6, .002f);
        }
    }
    // Manhattan Beach has an octagonal tile-roofed aquarium.
    // Hermosa ends in a small rectangular table. Venice ends in a round one.
    if (style == 1)
        block(end - Z * .006, run * .077, side * .104, Z * .018, sunBleached);
    else
        tube(end - Z * .019, end + Z * .003, .073f, sunBleached, style == 2 ? 24 : 8);
    for (int j = 0; j < 8; j++) {
        P p = end + polar(j * PI * .25) * (style == 1 ? .03f : .055f);
        tube(p - Z * .134, p - Z * .016, .006f, cedar, 6, -1, false);
    }
    if (style == 0) {
        tube(end, end + Z * .057, .045, porcelain, 8);
        tube(end + Z * .057, end + Z * .067, .056, brass, 8);
        tube(end + Z * .067, end + Z * .094, .056, clay, 8, .009);
        tube(end + Z * .094, end + Z * .112, .007, spruce, 8);
    } else if (style == 2) {
        ring(end + Z * .007, .071, .0045, .009, spruce, 24, run, side, -2.72f, 2.72f);
    }
}
void slips(size_t origin) {
    // Four west slips, just inside the Marina del Rey main channel.
    for (int j = 0; j < 4; j++) {
        float y = -12.998f - .289f * j;
        for (int k = 0; k < 5; k++) {
            P c = {-5.064f + .105f * k, y, 0};
            if (j == 3 && k == 0)
                continue;
            c.z = Basin::datum(origin, c) + .004f;
            block(c - Z * .005, X * .011, Y * .132, Z * .012, cedar);
            for (int end : {-1, 1})
                tube(c + Y * end * .058f - Z * .037, c + Y * end * .058f + Z * .007, .0046f, spruce, 6);
            for (int l : {-1, 1}) {
                if (randf(j * 30 + k * 3 + l + 2) > .768f)
                    continue;
                P q = c + X * (l * .021f);
                tube(q - Z * .005f, q + Z * .011f, .011f, bone, 6, .017);
                block(q + Z * .012, X * .022, Y * .071, Z * .016, porcelain);
                tube(q + Z * .019, q + Z * (.079f + randf(j * 30 + k * 3 + l + 4) * .062f), .0029, brass,
                     5);
            }
        }
    }
    // Tiny cap lights on the two arms at the entrance. Leave a black
    // interval between the two heads so the channel remains legible.
    for (int i : {0, 1}) {
        P nose = i ? P{-5.562f, -15.49f, 0} : P{-5.688f, -15.22f, 0};
        P elbow = i ? P{-5.064f, -15.215f, 0} : P{-5.294f, -14.973f, 0};
        for (int j = 0; j < 16; j++) {
            P p = mixp(nose, elbow, j / 16.f), q = mixp(nose, elbow, (j + 1) / 16.f);
            float z = .023 + .014 * randf(i * 53 + j);
            block((p + q) * .5 - Z * .017f, q - p, unit(crossp(Z, q - p)) * .041, Z * (2 * z + .034f),
                  scale(slateBlue, .578 + .57 * randf(j)));
        }
        tube(nose, nose + Z * .066f, .013f, porcelain, 8, .009f);
        tube(nose + Z * .066f, nose + Z * .081f, .011f, lit(1.65), 8);
    }
}
void field(size_t origin) {
    // KLAX 6L, 6R, 7L, 7R. Endpoints projected from OurAirports runway data.
    // Pair the tracks with an inset and a row of short pale approach marks.
    P ends[][2] = {{{-2.87762, -16.74779, 0}, {-.18030, -16.41557, 0}},
                   {{-3.20112, -17.00298, 0}, {.08646, -16.59783, 0}},
                   {{-2.03815, -18.25328, 0}, {1.86441, -17.77321, 0}},
                   {{-1.75996, -18.46385, 0}, {1.59627, -18.05182, 0}}};
    for (auto &run : ends) {
        P side = unit(crossp(Z, run[1] - run[0]));
        for (int k = 0; k < 38; k++) {
            P l = mixp(run[0], run[1], k / 38.f), r = mixp(run[0], run[1], (k + 1) / 38.f);
            l.z = Basin::datum(origin, l) + .015f;
            r.z = Basin::datum(origin, r) + .015f;
            block((l + r) * .5 - Z * .018f, r - l, side * .094f, Z * .036f, scale(slateBlue, .43f));
            for (int j : {-1, 1})
                block((l + r) * .5 + side * j * .045 + Z * .002, r - l, side * .005f, Z * .004,
                      lit(.476));
            if (k % 2 == 0)
                block((l + r) * .5 + Z * .002, (r - l) * .62f, side * .009, Z * .004, lit(.742));
            if (k == 1 || k == 36)
                for (int j : {-1, 1})
                    block((l + r) * .5 + side * j * .023f + Z * .002, (r - l) * .58f, side * .023f,
                          Z * .004, lit(1.456));
        }
    }
}
void draw(float t) {
    if (t < 65 || t >= 69)
        return;
    // The sky sphere precedes land in this pass. Align with exactly the
    // first vertex of the relief, even after more scenery has been submitted.
    size_t origin = 0;
    while (origin < vs.size() && vs[origin].m.w != 1)
        origin++;
    if (origin + 401 * 401 > vs.size())
        exit(7);
    neighborhoods(origin);
    field(origin);
    slips(origin);
    pier(origin, P{-.129f, -26.353f, 0}, P{-.729f, -26.514f, 0}, 1);
    pier(origin, P{-1.079f, -23.93f, 0}, P{-1.593f, -24.144f, 0}, 0);
    pier(origin, P{-6.175f, -13.437f, 0}, P{-6.776f, -13.861f, 0}, 2);
}
} // namespace SouthBay
