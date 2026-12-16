// A second scale of relief west of the surveyed Downtown core. Use the
// current map as a cutting die. These are impressions of groups of roofs,
// never additional claims about an actual building, its shape or height.
namespace midcity {
struct Print {
    P seat;
    float w, d, rise, birth;
    Mat wall, roof;
    bool high;
};
vector<Print> engrave(const Layout &la) {
    constexpr int W = 2250, H = 1800, U = 4096, V = 2096 - 438;
    vector<unsigned char> used(W * H);
    for (int j = 0; j < H; ++j)
        for (int i = 0; i < W; ++i)
            used[j * W + i] = relief::mask(U + i, V + j, 1);
    // Reserve the envelopes of the city models.
    int corner = 0;
    for (auto &lot : la.buildings) {
        int l = W, r = 0, b = H, t = 0;
        for (int j = 0; j < int(lot.points); j++) {
            auto q = la.wall[corner++];
            int x = int(q.x * 125), y = int((3.504f - q.y) * 125);
            l = min(l, x);
            r = max(r, x);
            b = min(b, y);
            t = max(t, y);
        }
        l = clamp(l - 2, 0, W);
        r = clamp(r + 3, 0, W);
        if (l < r)
            for (int j = max(0, b - 2); j < min(H, t + 3); j++)
                fill_n(&used[j * W + l], r - l, 1);
    }
    vector<Print> tiles;
    for (int pass : {0, 1})
        for (int y = 20; y < H - 20; y += pass ? 6 : 9)
            for (int x = 20; x < W - 20; x += pass ? 6 : 9) {
                int k = x + y * W + pass * W * H;
                if (used[y * W + x])
                    continue;
                float east = x * .008f, north = 3.504f - y * .008f;
                float dist = hypotf(east - 13.68f, north + 5.39f);
                // Beyond the LARIAC plate, preserving Elysian Park, Exposition Park,
                // the river channel and the steep northern ridges.
                if (dist < 1.953f || hypotf(east - 10.34f, north + 9.54f) < 1.21f ||
                    hypotf(east - 14.61f, north + 2.94f) < 1.057f || east > 15.09f)
                    continue;
                int area = (x / 47) + (y / 37) * 123;
                float fill = ramp(13.852f, 8.21f, dist) * ramp(2.66f, -.74f, north) *
                             ramp(-10.817f, -9.78f, north);
                if (randf(k + 54) > fill * (.414f + .58f * randf(area + 105)) * (pass ? .631f : 1.f))
                    continue;
                int w = pass ? 5 : 9 + int(5 * randf(k + 93)), d = pass ? 4 : 6 + int(3 * randf(k + 27));
                if (randf(k + 84) > .49f)
                    swap(w, d);
                int a = x - w / 2, b = y - d / 2;
                bool free = true;
                for (int j = b - 1; free && j <= b + d; j++)
                    for (int i = a - 1; i <= a + w; i++)
                        if (used[j * W + i]) {
                            free = false;
                            break;
                        }
                if (!free)
                    continue;
                P p = {(a + w * .5f) * .008f, 3.504f - (b + d * .5f) * .008f, 0};
                float lo = groundAlong(p).z, hi = lo;
                for (float dx : {-1.f, 1.f})
                    for (float dy : {-1.f, 1.f}) {
                        float z = groundAlong(p + X * (w * .004f * dx) + Y * (d * .004f * dy)).z;
                        lo = min(lo, z);
                        hi = max(hi, z);
                    }
                if (hi - lo > .014f || hi > .612f)
                    continue;
                // Two reduced TIGER segments between the Miracle Mile and Westlake.
                // Use the strip only to select taller runs of roofs on the same die.
                float boulevard = east < 7.58f ? lerp1(-4.17f, -4.251f, (east - 3.958f) / 3.622f)
                                               : lerp1(-4.251f, -4.237f, (east - 7.58f) / 3.09f);
                bool high = east > 3.96f && east < 10.67f && abs(north - boulevard) < .154f &&
                            randf(k + 81) < .663f;
                for (int j = b; j < b + d; j++)
                    fill_n(&used[j * W + a], w, 1);
                float mark = randf(area + 69) * .553f + .447f * randf(k + 34);
                const Mat sage = {{.136, .224, .217}, .356, .51},
                          umber = {{.293, .172, .107}, .214, .551};
                const Mat zinc = {{.372, .357, .307}, .31, .517}, clay = {{.363, .142, .051}, .22, .563};
                Mat color = mark < .29    ? sage
                            : mark < .419 ? clay
                            : mark < .719 ? zinc
                                          : citySeal::ceramic;
                Mat roof = scale(color, .295f + .391f * randf(k + 32));
                Mat wall = scale(mark > .689   ? zinc
                                 : mark < .289 ? sage
                                               : umber,
                                 .468 + .39 * randf(k + 237));
                if (high)
                    wall = scale(randf(k + 53) > .43f ? sage : zinc, .64f + .31f * randf(k + 247));
                p.z = hi;
                float rise = (.013f + .045f * randf(k + 11)) * (high ? 2.245f : pass ? .497f : .749f);
                tiles.push_back({p, w * .00766f, d * .00766f, rise,
                                 11.92f + dist * .234f + randf(k + 617) * .53f, wall, roof, high});
            }
    return tiles;
}
void draw(float t, const Layout &la) {
    if (t < 11.92f || t >= 32.84f)
        return;
    static const vector<Print> tiles = engrave(la);
    for (auto &s : tiles) {
        float lift = ramp(s.birth, s.birth + 1.17f, t) * ramp(32.84, 31.38, t);
        if (!lift)
            continue;
        P x = X * (s.w * .5f), y = Y * (s.d * .5f);
        P p = s.seat + Z * (s.rise - (1 - lift) * (s.rise + .042f));
        P depth = Z * (s.rise + .025f);
        quad(p - x - y, p + x - y, p + x + y, p - x + y, s.roof);
        for (int j : {-1, 1}) {
            P a = p + x * j - y, b = p + x * j + y;
            quad(a - depth, b - depth, b, a, s.wall);
            a = p + y * j - x;
            b = p + y * j + x;
            quad(a - depth, b - depth, b, a, s.wall);
        }
        if (s.high)
            block(p + Z * .007f, x * 1.39f, y * 1.31f, Z * .014f, s.roof);
    }
}
} // namespace midcity
