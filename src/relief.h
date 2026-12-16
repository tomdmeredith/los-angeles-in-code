// Small, repeatable scenery in place of the production surveys. The land,
// parcel masks and GPU textures use the same local coordinates (kilometres).
namespace relief {
constexpr int side = 1024;

float seaDistance(float x, float y) {
    float shore = -9.2f - (y + 10.f) * .72f;
    shore += 1.6f * sinf((y + 10.f) * .31f);
    if (y > -10.f)
        shore = -9.2f - (y + 10.f) * 1.07f;
    float basin = min(min(x - 10.8f, 13.7f - x), -37.16f - y);
    return max(shore - x, max(basin, -39.6f - y));
}

bool street(int x, int y) {
    return x % 35 == 0 || y % 23 == 0;
}

unsigned char mask(int x, int y, int sea = 2) {
    return seaDistance((x - 4096) * .008f, (2096 - y) * .008f) > 0 ? sea : street(x, y);
}

using Pixel = simd_uchar4;
void engrave(vector<Pixel> &land, vector<Pixel> &lanes) {
    for (int j = 0; j < side; ++j)
        for (int i = 0; i < side; ++i) {
            int u = i * 8 + 4, v = j * 8 + 4;
            float x = (u - 4096) * .008f, y = (2096 - v) * .008f;
            float water = seaDistance(x, y);
            int k = i + j * side;
            float ink = max(abs(remainderf(float(u), 35.f)) < 3 ? .41f : 0.f,
                            abs(remainderf(float(v), 23.f)) < 3 ? .29f : 0.f);
            land[k] = {uint8_t(ink * 255), 255, uint8_t(255 * sat(16 * water + .5f)),
                       uint8_t(255 * sat(water * .49f))};
            float arc = y * 1.4f;
            float paint = sat(1.45f - abs(x - 13.4f - 1.8f * sinf(.19f * y)) * 10);
            lanes[k] = {uint8_t(255 * paint), uint8_t(188 * paint),
                        uint8_t(128 + 127 * paint * cosf(arc)), uint8_t(128 + 127 * paint * sinf(arc))};
        }
}
} // namespace relief

// The camera is recorded in world space. The local stages therefore need
// their own floor heights even when the intervening ground is simplified.
float elev(float x, float y) {
    float h = .16f + .08f * sinf(.19f * x + .27f * y);
    h += ramp(-6.f, 5.f, y) * (.64f + .29f * sinf(x * .72f) + .097f * cosf(y * 2.18f));
    auto pad = [&](float a, float b, float z, float r) {
        h = lerp(h, z, 1 - ramp(r * .62f, r, hypotf(x - a, y - b)));
    };
    pad(13.68f, -5.39f, .305f, 2.71f);
    pad(10.3435f, -9.54f, .18917638f, 1.25f);
    pad(14.665f, -17.895f, .11145547f, 1.4f);
    pad(-11.1936f, -6.0098f, .34845f, 1.72f);
    pad(11.54f, -38.49f, .015f, 6.f);
    return h * (1 - ramp(-1.7f, 0.f, relief::seaDistance(x, y)));
}
