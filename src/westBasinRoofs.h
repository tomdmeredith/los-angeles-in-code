// West of the working berth. Keep the same rooflines as the lens leaves
// the gantries for the relief, with footings sunk through both meshes.
namespace westLots {
struct Lot {
    P eave;
    float w, d;
    int seed;
};
vector<Lot> survey() {
    // An 8 m cell of clearance around each eave on the street and water die.
    constexpr int W = 300, H = 420, U = 4096 + 1100, V = 2096 + 4640;
    vector<unsigned char> mask(W * H);
    for (int j = 0; j < H; ++j)
        for (int i = 0; i < W; ++i)
            mask[j * W + i] = relief::mask(U + i, V + j, 2);
    vector<Lot> lots;
    auto fit = [&](int l, int b, int w, int h, int k, float height) {
        for (int v = b - 1; v <= b + h; v++)
            for (int u = l - 1; u <= l + w; u++)
                if (mask[v * W + u])
                    return;
        float x = 8.8f + (l + w * .5f) * .008f, y = -37.12f - (b + h * .5f) * .008f;
        float lo = 10, hi = 0;
        for (int u : {-1, 0, 1})
            for (int v : {-1, 0, 1}) {
                float z = .394f * elev(x + .004f * w * u, y + .004f * h * v);
                lo = min(lo, z);
                hi = max(hi, z);
            }
        if (hi - lo > .012f || (max(w, h) > 14 && hi > .078f))
            return;
        for (int v = b; v < b + h; v++)
            fill_n(&mask[v * W + l], w, 3);
        P top = {x, y, .016f + hi + height * (.77f + .42f * randf(k + 4))};
        lots.push_back({(top - portDatum) / kh, w * .00774f / kh, h * .00774f / kh, k});
    };
    // On the quay side of the rail lead the room between tracks and
    // ramps is tight. Lay out these small sheds by hand in die cells.
    fit(177, 159, 17, 8, 233, .016f);
    fit(187, 178, 17, 8, 267, .018f);
    fit(207, 178, 7, 14, 293, .015f);
    fit(219, 174, 17, 8, 424, .016f);
    fit(205, 216, 17, 8, 298, .018f);
    fit(225, 220, 12, 6, 147, .014f);
    fit(247, 208, 12, 6, 809, .016f);
    fit(248, 262, 10, 5, 721, .014f);
    fit(196, 242, 8, 5, 477, .013f);
    // Set the coarser shop roofs first. On the steeper streets above
    // the freeway, leave the larger parcels open and use shorter runs.
    for (int pass = 0; pass < 3; pass++) {
        int step = pass == 0 ? 6 : pass == 1 ? 4 : 3;
        for (int j = 12; j < H - 12; j += step)
            for (int i = 12; i < W - 12; i += step) {
                int k = 41 * (i + W * (j + pass * H));
                int w = pass == 0 ? 19 : pass == 1 ? 12 : 7, h = pass == 0 ? 9 : pass == 1 ? 6 : 4;
                if (randf(k + 1) < .35f)
                    swap(w, h);
                int l = i - w / 2, b = j - h / 2;
                float x = 8.8f + (l + w * .5f) * .008f, y = -37.12f - (b + h * .5f) * .008f;
                // Reserve the western lead, Front Street and its elevated slip.
                float east = x + w * .004f, north = y + h * .004f;
                if (east > (north < -39.14f ? 10.77f : north < -38.62f ? 10.42f : 10.06f))
                    continue;
                float r = hypotf(x - wharf.x, y - wharf.y);
                float edge =
                    ramp(2.73f, 1.94f, r) * ramp(-37.24f, -37.85f, y) * ramp(-40.37f, -39.93f, y);
                int patch = int(x * 3.81f) + 91 * int(-y * 3.04f);
                if (randf(k) > edge * (.31f + .92f * randf(patch)) *
                                   (pass == 0   ? .64f
                                    : pass == 1 ? .34f
                                                : .14f))
                    continue;
                bool road = false;
                for (int v = j - 12; v <= j + 12 && !road; v++)
                    for (int u = i - 12; u <= i + 12; u++)
                        if (mask[v * W + u] == 1) {
                            road = true;
                            break;
                        }
                if (road)
                    fit(l, b, w, h, k, pass == 0 ? .025f : pass == 1 ? .019f : .014f);
            }
    }
    return lots;
}
void draw() {
    static const vector<Lot> lots = survey();
    size_t first = vs.size();
    const Mat zinc = {{.223, .233, .219}, .31, .53}, oxide = {{.268, .11, .051}, .17, .62},
              slate = {{.066, .122, .137}, .23, .51}, tar = {{.083, .069, .061}, .12, .69};
    for (auto &lot : lots) {
        int k = lot.seed;
        P p = lot.eave;
        P u = lot.w >= lot.d ? X * lot.w : Y * lot.d, v = lot.w >= lot.d ? Y * lot.d : -X * lot.w;
        P start = p - (u + v) * .5f, foot = Z * 1.39f;
        float pick = randf(k + 5);
        Mat roof = scale(pick < .2f    ? oxide
                         : pick < .43f ? slate
                         : pick < .84f ? zinc
                                       : tar,
                         .57f + .48f * randf(k + 6));
        Mat wall = scale(pick < .39f ? tar : slate, .78f + .37f * randf(k + 7));
        for (int j : {0, 1}) {
            P a = start + u * j, b = start + v * j;
            quad(a - foot, a + v - foot, a + v, a, wall);
            quad(b - foot, b + u - foot, b + u, b, wall);
        }
        bool shop = simd_length(u) > 1.34f;
        if (shop && randf(k + 8) < .44f) {
            quad(start, start + u, start + u + v, start + v, roof);
            // One low duct and its wider fan housing on the flat shops.
            block(p + Z * .027f, u * .59f, v * .123f, Z * .056f, scale(zinc, .74));
            block(p + u * .224f + Z * .053f, u * .185f, v * .341f, Z * .11f, slate);
        } else {
            int bays = shop ? (simd_length(u) > 2.f ? 3 : 2) : 1;
            P run = u / bays;
            for (int j = 0; j < bays; j++) {
                P a = start + run * j, b = a + run;
                P ridge = a + run * (shop ? .79f : .51f) + Z * (shop ? .135f : .096f);
                quad(a, ridge, ridge + v, a + v, roof);
                quad(ridge, b, b + v, ridge + v, shop ? slate : scale(roof, .77));
                for (int side : {0, 1}) {
                    uint32_t base = vs.size();
                    for (P q : {a, b, ridge})
                        vertex(q + v * side, unit(v) * (2 * side - 1), wall);
                    ids.insert(ids.end(), {base, base + 1, base + 2});
                }
            }
        }
        // A shaded strip of late light high on an occasional loading door.
        if (shop && randf(k + 10) < .23f) {
            P jamb = p + u * .501f - Z * .103f;
            quad(jamb - v * .241f, jamb + v * .241f, jamb + v * .241f + Z * .053f,
                 jamb - v * .241f + Z * .053f, lit(.49));
        }
    }
    // Give the painted sheds one exposure on both the port and county scales.
    for (; first < vs.size(); ++first)
        vs[first].m.w = 223;
}
} // namespace westLots
