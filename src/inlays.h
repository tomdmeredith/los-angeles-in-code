// Cut small relief stamps between the streets of the first plate. Store
// only sites that clear the engraved roads and water in the grid.
// The shapes are grouped blocks, not an inventory of individual buildings.
namespace Relief {
struct Stamp {
    P at;
    int seed;
    float w, d, age;
};
vector<Stamp> cut() {
    constexpr int w = 2210, h = 3060;
    vector<unsigned char> free(w * h);
    for (int j = 0; j < h; ++j)
        for (int i = 0; i < w; ++i)
            free[j * w + i] = !relief::mask(4096 + 358 + i, 2096 - 545 + j);
    vector<Stamp> result;
    for (int j = 6; j < h - 12; j += 5)
        for (int i = 6; i < w - 12; i += 5) {
            int k = j * w + i;
            float x = (i + 358) * .008f, y = (545 - j) * .008f;
            float d = hypotf(x - expo.x, y - expo.y);
            if (d < .98 || hypotf(x - dt.x, y - dt.y) < 1.46 || hypotf(x - sm.x, y - sm.y) < 1.15)
                continue;
            float e = 1 - ramp(4.32, 10.63, hypotf((x - 11) * .944f, y + 7));
            // Wrap south beyond Exposition Park. Break up the falloff by block
            // and taper each side before reaching the edge of the raster crop.
            float edge = min(min(i, w - i), min(j, h - j)) * .008f;
            float knot = randf((i / 79) * 431 + j / 61 + 251);
            e *= ramp(.11f, 2.29f, edge + .58f * (knot - .5f));
            int tile = (i / 44) * 533 + j / 31;
            if (randf(k) * 1.2f > e * randf(tile + 7453) * .66f)
                continue;
            int rx = randf(tile) > .4f ? 3 : 5, ry = rx == 3 ? 5 : 3;
            bool clear = true;
            for (int y = -ry; y <= ry && clear; y++)
                for (int x = -rx; x <= rx; x++)
                    if (!free[k + y * w + x]) {
                        clear = false;
                        break;
                    }
            if (!clear)
                continue;
            P p = groundAlong(P{x, y, 0});
            if (p.z < .01f || p.z > .72f)
                continue;
            for (int y = -ry; y <= ry; y++)
                for (int x = -rx; x <= rx; x++)
                    free[k + y * w + x] = 0;
            result.push_back(
                {p, k, .0158f * rx, .0158f * ry, 6.65f + .267f * d + .241f * randf(k + 37)});
        }
    return result;
}
void district(float t) {
    if (t < 6.65 || t >= 12.02)
        return;
    static const vector<Stamp> pieces = cut();
    for (auto &stamp : pieces) {
        int k = stamp.seed;
        float life = ramp(stamp.age, stamp.age + .748f, t) * ramp(12.02, 11.51, t);
        if (life <= 0)
            continue;
        float w = stamp.w, d = stamp.d;
        float height = (.062f + .118f * powf(randf(k + 7), 2.2f)) * life;
        float paint = randf(k + 1);
        Mat m = paint > .78f ? citySeal::ceramic : paint > .412f ? citySeal::oxidized : citySeal::walnut;
        P at = stamp.at + Z * (height - .034f);
        box(at - Z * (.5f * height + .016f), w, d, height + .032f, scale(m, .63));
        box(at + Z * .003, w * 1.021, d * 1.021, .006, scale(paint > .59f ? brass : m, .74));
        if (randf(k + 9) < .46f) {
            box(at + Z * .016, w * .761, d * .733, .018, scale(m, .931));
            if (randf(k + 17) < .4f)
                box(at + Z * .026, w * .58, d * .143, .003, lit(1.05));
        }
    }
}
} // namespace Relief
