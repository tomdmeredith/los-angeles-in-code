// The low city behind Ocean Avenue as the boardwalk enters. Each piece
// represents a group of roofs. Use the street grid as a cutting die,
// with no repeat of the shoreline lots, mountains or village insert.
namespace breeze {
struct Blank {
    P p;
    float w, d, h;
    int seed;
};
vector<Blank> cut() {
    constexpr int W = 1125, H = 750, U = 4096 - 11 * 125, V = 2096 + 4 * 125;
    vector<unsigned char> plate(W * H);
    for (int j = 0; j < H; ++j)
        for (int i = 0; i < W; ++i)
            plate[j * W + i] = relief::mask(U + i, V + j, 2);
    vector<Blank> lots;
    for (int pass : {0, 1, 2}) {
        int step = pass == 0 ? 9 : pass == 1 ? 6 : 4;
        for (int j = 16; j < H - 16; j += step)
            for (int i = 16; i < W - 16; i += step) {
                int k = 31 * (1 + i + W * (j + H * pass));
                if (plate[j * W + i])
                    continue;
                int w = pass == 0 ? 16 : pass == 1 ? 9 : 6, h = pass == 0 ? 9 : pass == 1 ? 6 : 3;
                if (randf(k + 49) < .53f)
                    swap(w, h);
                int l = i - w / 2, b = j - h / 2;
                P seat = {-11.f + .008f * (l + w * .5f), -4.f - .008f * (b + h * .5f), 0};
                float inland = simd_dot(seat - sm, beachAxis);
                if (inland < 1.11f || simd_length(seat - bluff) < 1.68f)
                    continue;
                float band = ramp(-4.49f, -6.5f, seat.y) * ramp(-2.1f, -5.5f, seat.x);
                int patch = i / 37 + j / 43 * 527;
                if (randf(k + 9) > (.65f + .68f * randf(patch)) * band *
                                       (pass == 0   ? .98f
                                        : pass == 1 ? .72f
                                                    : .347f))
                    continue;
                bool dry = true, street = false;
                for (int y = b - 1; y <= b + h && dry; y++)
                    for (int x = l - 1; x <= l + w; x++)
                        if (plate[y * W + x]) {
                            dry = false;
                            break;
                        }
                if (!dry)
                    continue;
                for (int y = j - 15; y <= j + 15 && !street; y++)
                    for (int x = i - 15; x <= i + 15; x++)
                        if (plate[y * W + x] == 1) {
                            street = true;
                            break;
                        }
                if (!street)
                    continue;
                float lo = 10, hi = -10;
                for (int y : {-1, 0, 1})
                    for (int x : {-1, 0, 1}) {
                        float z = groundAlong(seat + P{.004f * w * x, .004f * h * y, 0}).z;
                        hi = max(z, hi);
                        lo = min(z, lo);
                    }
                if (hi > .356f || hi - lo > .013f)
                    continue;
                for (int y = b; y < b + h; y++)
                    fill_n(&plate[y * W + l], w, 3);
                float rise = (pass == 0   ? .044f
                              : pass == 1 ? .032f
                                          : .021f) *
                             (.71f + .59f * randf(k + 77));
                lots.push_back({seat, w * .00778f, h * .00778f, rise, k});
            }
    }
    return lots;
}
void draw(size_t base) {
    static const vector<Blank> lots = cut();
    // A continuous bed, including both triangles of the current terrain
    // cell. Carve the eaves as a parapet, hip, or stepped white roof.
    const Mat warm = {{.456, .273, .165}, .08, .6, 0, 224},
              stone = {{.397, .368, .329}, .13, .53, 0, 224},
              slate = {{.143, .176, .185}, .19, .56, 0, 224},
              plaster = {{.535, .426, .307}, .05, .67, 0, 224};
    for (auto &lot : lots) {
        int k = lot.seed;
        P a = X * lot.w, b = Y * lot.d;
        if (lot.w < lot.d) {
            P u = a;
            a = b;
            b = -u;
        }
        P top = lot.p + Z * (Basin::datum(base, lot.p) + lot.h), start = top - .5f * (a + b);
        P low = Z * (lot.h + .024f);
        Mat face = scale(randf(k + 8) < .39f ? stone : warm, .62f + .43f * randf(k + 28));
        float style = randf(k + 4);
        Mat roof = scale(style < .317f   ? warm
                         : style < .629f ? slate
                                         : plaster,
                         .59f + .52f * randf(k + 6));
        for (int j : {0, 1}) {
            P left = start + a * j, right = start + b * j;
            quad(left - low, left + b - low, left + b, left, face);
            quad(right - low, right + a - low, right + a, right, face);
        }
        if (style < .317f) {
            P crown = top + Z * (lot.h * .293f), x = crown - a * .27f, y = crown + a * .27f;
            quad(start, start + a, y, x, roof);
            quad(start + a + b, start + b, x, y, scale(roof, .73));
            for (int j : {0, 1}) {
                P e = start + a * j, f = j ? y : x;
                uint32_t s = vs.size();
                for (P q : {e, e + b, f})
                    vertex(q, unit(crossp(b, f - e)) * (1 - 2 * j), roof);
                ids.insert(ids.end(), {s, s + 1, s + 2});
            }
        } else {
            quad(start, start + a, start + a + b, start + b, roof);
            if (style > .77f)
                block(top + Z * .004f + a * .121f, a * .543f, b * .738f, Z * .009f, scale(roof, .64f));
        }
    }
}
} // namespace breeze
