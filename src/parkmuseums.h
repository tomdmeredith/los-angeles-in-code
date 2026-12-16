// Exposition Park. Local X runs north, so west is +Y here.
// A short round south gallery and a long north gallery meet at an open eye.
namespace Galleries {
const Mat pearl = {{.89, .866, .809}, .253, .338, .086}, pale = {{.711, .782, .847}, .412, .253, .109},
          ink = {{.019, .043, .086}, .512, .259}, panel = {{.024, .063, .138}, .685, .218, .07},
          garden = {{.073, .221, .106}, .186, .534}, lip = {{.875, .836, .733}, .674, .191, .237};
void narrative(float t) {
    t = 1.91f + (t - 4.483f) * 1.629f;
    if (t < 1.21f)
        return;
    size_t begin = vs.size();
    P hub = {10.34, 45.45, -.14};
    // Twin planted banks unfurl in opposite directions. Their outside
    // contour continues into the flared feet on the underside of the roof.
    for (int j = 0; j < 52; j++) {
        float u = (j + .5f) / 52;
        float x = 26.81f * u;
        float grow = contact(t - 1.25f - abs(u - .388f) * 1.678, .96, .014);
        if (grow < .004f)
            continue;
        float span = grow * sqrtf(1 - powf(2 * u - 1, 2)) *
                     (6.516f - 2.591f * expf(-powf((x - 10.25) / 2.97, 2)));
        P p = {x, 45.45, -.195};
        box(p, .538, 2 * span, .182, garden);
        for (int sign : {-1, 1}) {
            box(p + Y * sign * span, .523, .167, .223, lip);
            for (int k = 1; k <= 3; k++) {
                P m = p + Y * sign * span * (1 - .065 * k);
                sphere(m, grow * (.127 + .173 * randf(j * 7 + k)),
                       scale(garden, .713 + randf(j + k * 84)), 6);
            }
        }
    }
    if (t < 1.91f)
        return;
    begin = vs.size();
    float glow = ramp(3.917, 4.548, t);
    // Flared feet. The gap between them runs east to west under the oculus.
    for (int k : {-1, 1}) {
        float rise = contact(t - 1.91f, 1.483, .021);
        float rx = k > 0 ? 5.42f : 2.724f, ry = k > 0 ? 2.36f : 2.203f;
        P p = hub + X * (k > 0 ? 7.482f : -4.617f);
        for (int i = 0; i < 60; i++) {
            auto foot = [&](int j, float h) {
                float a = j * tau / 60;
                P v = X * (rx * cosf(a)) + Y * (ry * sinf(a));
                return p + v * (.84 + .27 * h * h * h) +
                       Z * (-.066 + h * (.064f + max(0.f, 2.884f * rise - .463f) +
                                         .247f * ramp(.86, 1.0, rise)));
            };
            float phi = (i + .5) * tau / 60;
            float side = sinf(phi), end = cosf(phi) * k;
            for (int j = 0; j < 6; j++) {
                float h = j / 6.f, g = (j + 1) / 6.f;
                bool window = abs(side) > .871 + .114 * g * g || end > .59 + .37 * g * g;
                Mat m = window ? lit(.184 + .813 * glow + randf(i + 67) * .303) : pearl;
                quad(foot(i, h), foot(i + 1, h), foot(i + 1, g), foot(i, g), m);
                if (window) {
                    tube(foot(i, h), foot(i, g), .022, ink, 5, -1, false);
                    if (j % 3 == 2)
                        tube(foot(i, g), foot(i + 1, g), .021, bronze, 5, -1, false);
                }
            }
        }
    }
    // Two rolled returns around a single annular gallery.
    // Smooth normals along the shell preserve a broad moving reflection.
    constexpr int n = 108;
    auto point = [&](float a, float u, float z) {
        float x = cosf(a), y = sinf(a);
        float Xr = 13.422f + 11.942f * x;
        float Yw = 4.323f * (1 - .455f * expf(-powf((Xr - 10.304f) / 2.119f, 2)));
        float Yr = y * Yw / sqrtf(1 - .738f * x * x) + .311f * x;
        P axis = X * (1.401 * x) + Y * (1.336 * y);
        float lag = .459f * abs(x + .23f) + .117f * (1 + y);
        float join = contact(t - 2.032f - lag, 1.471, .023);
        P rim = X * (Xr - hub.x) + Y * Yr;
        float seat = contact(t - 1.91f, 1.483, .021);
        float level = (z - 2.376f) * (.156f + .844f * join) + 2.884f * seat - .508f;
        return hub + mixp(axis, rim, u) + Z * (level + join * (.166f * x + .128f * sinf(a * 3)));
    };
    auto roof = [&](float a, float u) {
        float h = sin(PI * u);
        float v = contact(t - 3.143 - .214 * cosf(a), 1.074, .017);
        return point(a, u, 3.56f + .41f * u + h * (.079f + v * (.406f + .772f * abs(cosf(a)))));
    };
    float close = contact(t - 3.041, 1.496, .017);
    // Nine pairs of folded shell sections carried by the frame from the
    // two feet. The clamshells close from the waist toward the two ends.
    size_t hinge = 0;
    for (int i = 0; i < n; i++) {
        if (i % 6 == 0)
            hinge = vs.size();
        float l = tau * i / n, r = tau * (i + 1) / n, a = (l + r) * .5;
        auto metal = [&](float b, float f) {
            return point(b, .866f + .134f * sinf(PI * f), 3.208f - .831f * cosf(PI * f));
        };
        auto normal = [&](float b, float f) {
            return unit(crossp(metal(b + .003, f) - metal(b - .003, f),
                               metal(b, f + .003) - metal(b, f - .003)));
        };
        for (int j = 0; j < 12; j++) {
            float u = j / 12.f, v = (j + 1) / 12.f;
            P p = metal(l, u), q = metal(r, u), s = metal(r, v), d = metal(l, v);
            bool slot = j == 5 && (abs(cosf(a)) > .874f || sinf(a) < -.81f);
            Mat m = slot ? lit(.081f + 2.21f * glow)
                         : scale(j < 3 ? pale : pearl, .974 + .045 * randf(i * 18 + j / 3));
            uint32_t idx = vs.size();
            vertex(p, normal(l, u), m);
            vertex(q, normal(r, u), m);
            vertex(s, normal(r, v), m);
            vertex(d, normal(l, v), m);
            ids.insert(ids.end(), {idx, idx + 1, idx + 2, idx, idx + 2, idx + 3});
            if (slot)
                tube(p, d, .026, bronze, 6, -1, false);
            if (j == 3 || j == 8)
                tube(p, q, .018, j == 3 ? bronze : lip, 6, -1, false);
        }
        auto ceiling = [&](float b) { return point(b, 0, 2.376); };
        quad(metal(l, 0), ceiling(l), ceiling(r), metal(r, 0), pale);
        quad(ceiling(l), ceiling(r), roof(r, 0), roof(l, 0), lip);
        tube(ceiling(l), ceiling(r), .066, lit(1.7 * glow + .18), 7, -1, false);
        tube(roof(l, 0), roof(r, 0), .071, lip, 7, -1, false);
        quad(metal(l, 1), metal(r, 1), roof(r, .863), roof(l, .863), pearl);
        tube(roof(l, .863), roof(r, .863), .049, lip, 6, -1, false);
        for (int j = 0; j < 13; j++) {
            float u = .866f * j / 13.f, v = .866f * (j + 1) / 13.f;
            float split = .071f + .357f * sinf(a * 3 + .56f) + .15f * cosf(PI * u);
            bool planted = sinf(a) < split;
            Mat m = (j == 0 || j == 12) ? pearl
                    : planted           ? scale(garden, .524 + .741 * randf(i * 17 + j))
                                        : scale(panel, .64 + .86 * randf(45 * i + j));
            P p = roof(l, u), q = roof(r, u), s = roof(r, v), d = roof(l, v);
            quad(p, q, s, d, m);
            if (j == 2 || j == 7 || j == 11)
                tube(p, q, .018, planted ? lip : ink, 5, -1, false);
            if (!planted && i % 7 == 0)
                tube(p, d, .026, ink, 5, -1, false);
            if (planted && j > 1 && j < 11 && (i + j) % 2 == 0 && close > .017f) {
                float scaleZ = close * (.072 + .104 * randf(j + 31 * i));
                sphere((p + q + s + d) * .25, scaleZ, scale(garden, .62 + randf(i * 57 + j)), 8,
                       P{1.38, 1.06, .794});
            }
        }
        if (i % 6 == 5) {
            float mid = (i - 2.5f) * tau / n;
            float side = sinf(mid) > 0 ? 1.f : -1.f;
            float lag = .431f * abs(cosf(mid) + .25f);
            float opening = contact(t - 2.667 - lag, .93, .024);
            P center = roof(mid, 0);
            // Rigid shells rotate about the long gallery. Each remains attached
            // to the spine, which rises underneath it.
            civicworks::pivot(hinge, center, X, side * (1 - opening) * 1.102f);
            float below = 1 - ramp(2.03, 2.95, t - lag);
            for (size_t h = hinge; h < vs.size(); h++)
                vs[h].p.z -= 6.01 * below;
        }
    }
}
// The 1913 Beaux Arts entrance faces east, toward the Rose Garden.
// Riveted copper ribs cup the skylight over the round hall.
void natural(float t) {
    t = 2.896f + (t - 4.821f) * 1.731f;
    if (t < 2.896f)
        return;
    const Mat brick = {{.482, .124, .049}, .165, .514}, marble = {{.926, .797, .587}, .207, .412},
              weathered = {{.079, .358, .316}, .481, .349}, tile = {{.761, .201, .063}, .263, .387};
    P root = {31.19, 18.58, -.14};
    float height = contact(t - 2.896, 1.613, .018);
    auto wing = [&](P p, P u, float length, float width, float start, int count) {
        P v = crossp(Z, u);
        for (int i = 0; i < count; i++) {
            float step = length / count;
            float h = .181 + 2.203 * contact(t - start - .624 - .048 * i, 1.062, .022);
            float rib = contact(t - start - .036 * i, .564, .018);
            // Vertebrae rise along a central spine. The split arch folds
            // up from both feet, the terracotta panels arrive a beat later.
            if (rib > .006) {
                P at = p + u * (step * (i + .5f));
                P peak = at + Z * (2.875f * rib);
                block(peak, u * (step * 1.01), v * .142, Z * .126, marble);
                for (int k : {-1, 1}) {
                    P last = at + v * (width * .465f * k);
                    for (int j = 1; j <= 6; j++) {
                        float a = j * PI / 12;
                        P next = at + v * (cosf(a) * width * .465f * k) + Z * (2.875f * rib * sinf(a));
                        beam(last, next, .172, .156, marble, u);
                        if (j == 3)
                            sphere(next, .144, brass, 8);
                        last = next;
                    }
                }
            }
            P q = p + u * (step * (i + .5f)) -
                  Z * (.534f * (1 - ramp(start + .238f + .048f * i, start + .544f + .048f * i, t)));
            block(q + Z * (.487 * h), u * step, v * width, Z * h, brick);
            block(q + Z * (.084 * h), u * step, v * (width + .16), Z * (h * .18), marble);
            block(q + Z * h, u * step, v * (width + .237), Z * .114, marble);
            for (int k : {-1, 1}) {
                P s = q + v * (width * .502f * k);
                block(s + Z * (h * .63), u * (step * .662), v * .077, Z * (h * .476), ink);
                block(s + Z * (h * .61) + v * (k * .047), u * (step * .473), v * .052, Z * (h * .356),
                      i % 4 ? ink : lit(.873));
                block(s + Z * (h * .55) + u * step * .468, u * .104, v * .196, Z * (h * .824), marble);
                P a = q + Z * (h + .08), b = a + v * (k * (width * .5f + .113f)),
                  c = a + Z * (.075 + .22 * h);
                float close = contact(t - start - 1.391f - .038 * i, .479, .016);
                size_t leaf = vs.size();
                quad(c - u * step * .5, b - u * step * .5, b + u * step * .5, c + u * step * .5,
                     i % 3 ? tile : scale(tile, .841));
                tube(b, c, .025, brick, 6, -1, false);
                civicworks::pivot(leaf, b, u, -k * (1.231f * (1 - close)));
                float conceal = 4.46 * (1 - ramp(start + .86 + .038 * i, start + 1.48 + .038 * i, t));
                for (; leaf < vs.size(); leaf++)
                    vs[leaf].p.z -= conceal;
            }
        }
    };
    wing(root - X * 1.67 + Y * 1.23, Y, 15.664, 3.311, 3.096, 13);
    wing(root + Y * .638, X, 3.422, 2.489, 3.071, 4);
    wing(root + Y * .648, -X, 3.69, 2.35, 3.124, 5);
    size_t entry = vs.size();
    tube(root - Z * .083, root + Z * .168, 2.175, marble, 16);
    P drum = root + Z * (.227 + height * 2.272);
    tube(root + Z * .112, drum, 1.85, brick, 16);
    for (int j = 0; j < 16; j++) {
        P u = polar((j + .5) * PI / 8);
        P p = root + u * 1.819;
        tube(p + Z * .17, drum + u * 1.819, .116, marble, 9, .093);
        tube(drum + u * 1.819 - Z * .061, drum + u * 1.819 + Z * .104, .17, marble, 8);
    }
    for (int i = 0; i < 4; i++)
        box(root - Y * (1.938 + .195 * i) + Z * (.19 - .043 * i), 2.34 + .1 * i, .54, .158, marble);
    box(root - Y * 1.902 + Z * (.135 + height * .96), 1.749, .21, .21 + height * 1.927, ink);
    for (float i : {-1.02f, -.666f, .666f, 1.02f}) {
        P a = root + X * i - Y * 2.063;
        tube(a + Z * .227, a + Z * (.265 + 2.0 * height), .109, marble, 10);
        tube(a + Z * (.256 + 1.996 * height), a + Z * (.353 + 1.992 * height), .157, marble, 9);
    }
    box(drum - Y * 1.95 - Z * .194, 2.569, .758, .35, marble);
    tube(drum, drum + Z * .231, 2.039, marble, 24);
    P base = drum + Z * .237;
    float drumH = .071 + .634 * contact(t - 3.921, 1.043, .032);
    tube(base, base + Z * drumH, 1.766, ink, 32);
    for (int j = 0; j < 24; j++) {
        P d = polar(j * tau / 24);
        tube(base + d * 1.777, base + d * 1.777 + Z * drumH, .064, marble, 6);
    }
    base += Z * drumH;
    tube(base, base + Z * .111, 1.917, marble, 32);
    base += Z * .116;
    for (int j = 0; j < 20; j++) {
        float open = contact(t - 4.114f - .013f * j, .958, .021);
        auto dome = [&](int i, int k) {
            float arc = (.026 + 1.389 * open) * k / 8;
            return base + polar(i * tau / 20) * (1.801 * cosf(arc)) + Z * (1.588 * sinf(arc));
        };
        for (int k = 0; k < 8; k++) {
            P p = dome(j, k), q = dome(j, k + 1);
            quad(p, q, dome(j + 1, k + 1), dome(j + 1, k), scale(weathered, .69 + .352 * randf(j * 53)));
            tube(p, q, .039, brass, 6, -1, false);
        }
    }
    float tip = contact(t - 4.461, .904, .011);
    P cap = base + Z * (.088 + 1.453 * tip);
    tube(cap, cap + Z * .137, .366, brass, 18, .274);
    tube(cap + Z * .137, cap + Z * .423, .241, weathered, 14, .081);
    sphere(cap + Z * .441, .076, lit(.26 + 1.276 * tip), 10);
    float recess = 1.348f * (1 - ramp(2.896f, 3.469f, t));
    if (recess > 0)
        for (size_t i = entry; i < vs.size(); i++)
            vs[i].p.z -= recess;
}
} // namespace Galleries
void museums(float t) {
    Galleries::narrative(t);
    Galleries::natural(t);
}
