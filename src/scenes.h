Mat limestone = {{.71, .52, .31}, .085, .57}, glass = {{.019, .077, .096}, .84, .163},
    tower = {{.043, .115, .121}, .61, .26, 0, 4};
P mixp(P l, P r, float t) {
    return l + (r - l) * t;
}
void outdoors(float m = 1) {
    a.light = {0, .54, .315, .195};
    a.atmo = {3.3, .66, .048, 5};
    a.misc.y = m;
    sun(P{-.97, .38, .36}, O, 16);
    sphere(O, 320, {{1, 1, 1}, 0, 1, 0, 6}, 42);
}
void palm(P p, float h, int seed) {
    P tip = p + Z * h + X * (h * .074f * sinf(seed));
    if (displayGate >= 815 && displayGate < 1128 && seed >= 138 && seed < 143) {
        // Fan palm. The petiole ends in a pleated fan. Its outer incisions
        // are longer than those near the centre, leaving the root continuous.
        Mat bark = {{.233, .109, .047}, .391, .47}, leaf = {{.064, .173, .123}, .26, .538};
        P axis = tip - p;
        tube(p, tip, h * .023, bark, 12, h * .012);
        for (int j = 0; j < 32; j++) {
            float u = (j + .5f) / 32, r = h * (.024f - .011f * u);
            P m = p + axis * u;
            tube(m - Z * (h * .004), m + Z * (h * .006), r * 1.04, scale(bark, 1.29), 12, r * .94,
                 false);
        }
        for (int i = 0; i < 23; i++) {
            float u = (i + .45f) / 23, turn = seed + i * 2.39996f;
            P normal = polar(turn), lat = crossp(Z, normal);
            float bend = 1.25f - 2.296f * u + .143f * randf(713 * seed + i);
            P up = normal * cosf(bend) + Z * sinf(bend), fall = crossp(up, lat);
            P knee = tip + normal * h * .053f + Z * ((.039f - .063f * u) * h);
            P joint = knee + up * (h * .072);
            tube(tip, knee, h * .0049, bark, 6, h * .0035);
            tube(knee, joint, h * .0035, scale(leaf, 1.32), 6, h * .0022);
            float reach = (.092f + .039f * randf(seed * 31 + i)) * h;
            Mat foliage = scale(u > .82f ? bark : leaf, .571f + .527f * randf(seed * 23 + i));
            auto sector = [&](float w, float run, float ridge) {
                float angle = w * .992f;
                return joint + reach * ((up * cosf(angle) + lat * (.763f * sinf(angle))) * run +
                                        fall * ridge - Z * ((.097f + .246f * u) * run * run));
            };
            for (int j = 0; j < 13; j++) {
                float a = j / 6.5f - 1, b = (j + 1) / 6.5f - 1, m = (a + b) * .5f;
                float reach = .964f + .127f * randf(i * 431 + seed + j);
                P l = sector(a, .59f - .27f * abs(a), 0), r = sector(b, .59f - .27f * abs(b), 0);
                P mid = sector(m, .551f, .036f), tail = sector(m, reach, .014f);
                quad(joint, l, tail, mid, foliage);
                quad(joint, mid, tail, r, scale(foliage, 1.4));
            }
        }
        return;
    }
    tube(p, tip, h * .027, brass, 9, h * .016);
    for (int i = 0; i < 19; i++) {
        float u = randf(seed * 19 + i);
        P n = polar(i * 2.4f + seed), l = crossp(Z, n);
        P prev = tip;
        for (int j = 1; j <= 6; j++) {
            float s = j / 6.f;
            P b = tip + h * (n * (.23f * s) + Z * (s * (.49f * u - .028f) - s * s * .255f));
            P side = l * (.033f * h * sinf(PI * (s - .077f)));
            Mat leaf = i % 4 ? scale(green, .31 + u * .9) : brass;
            quad(prev - side, prev + Z * h * .013, b + Z * h * .009, b - side, leaf);
            quad(prev + side, prev + Z * h * .013, b + Z * h * .009, b + side, scale(leaf, .73));
            prev = b;
        }
    }
}
#include "relief.h"
void land(int stride) {
    uint32_t start = vs.size(), W = 1600 / stride + 1;
    Mat map = {{.1, .17, .21}, .36, .52, 0, 1};
    float d = stride * .04096;
    for (int j = 0; j <= 1600; j += stride)
        for (int i = 0; i <= 1600; i += stride) {
            float x = (i - 800) * .04096, y = (j - 800) * .04096 - 16;
            P n = unit(P{elev(x - d, y) - elev(x + d, y), elev(x, y - d) - elev(x, y + d), 2 * d});
            uint32_t k = vs.size();
            vertex(P{x, y, elev(x, y)}, n, map);
            if (i && j)
                ids.insert(ids.end(), {k, k - 1, k - W, k - W, k - 1, k - W - 1});
        }
}
float grade = .335;
P track(float y, int side) {
    return P{side * (.491f + .549f * (1 - ramp(3, 8, abs(y)))), y, y * grade};
}
void coach(float y, int side) {
    P p = track(y, side);
    P run = Y + Z * grade;
    float b = (track(y + 1, side).x - track(y - 1, side).x) * .5;
    run += X * b;
    P right = unit(X - Y * b);
    Mat ochre = {{.94, .282, .032}, .27, .37}, burgundy = {{.177, .025, .012}, .35, .32};
    auto slab = [&](float i, float j, float k, float dx, float dy, float dz, Mat m) {
        block(p + right * i + run * j + Z * k, right * dx, run * dy, Z * dz, m);
    };
    slab(0, 0, .265, 1.51, 4.04, .186, black);
    slab(0, 0, .39, 1.54, 4.11, .133, burgundy);
    for (int s : {-1, 1}) {
        for (float v : {-1.33f, 1.33f}) {
            P hub = p + run * v + right * s * .49 + Z * .165;
            tube(hub - right * .074, hub + right * .074, .162, black, 28);
            tube(hub + right * s * .066, hub + right * s * .087, .119, brass, 20);
            for (int k = 0; k < 5; k++) {
                P r = hub + right * s * .091 +
                      .077 * (Y * cosf(y / .162 + k * 1.257) + Z * sinf(y / .162 + k * 1.257));
                tube(r, r + right * s * .008, .017, dark, 6);
            }
        }
        slab(.73 * s, 0, .794, .061, 4.02, .711, ochre);
        slab(.766 * s, 0, .76, .016, 4, .043, burgundy);
        for (int i = 0; i < 6; i++) {
            float u = (i - 2.5) * .635;
            slab(.737 * s, u, 1.58, .05, .61, .912, glass);
            slab(.772 * s, u, 1.58, .021, .49, .78, lit(.425 + .35 * randf(i)));
            slab(.786 * s, u, 1.68, .031, .43, .56, scale(glass, 2.3));
            slab(.797 * s, u, 1.68, .021, .016, .626, gold);
            for (float z : {1.143f, 2.018f})
                slab(.786 * s, u, z, .04, .642, .066, burgundy);
            slab(.78 * s, u - .309, 1.26, .064, .071, 1.647, burgundy);
            slab(.82 * s, u - .304, 1.586, .023, .025, .84, gold);
            slab(.783 * s, u, .946, .03, .565, .186, red);
            for (float z : {.523f, 1.164f})
                sphere(p + right * s * .813 + run * u + Z * z, .018, gold, 8);
        }
        slab(.763 * s, 0, .45, .095, 4.14, .093, black);
        slab(0, s * 1.986, .871, 1.51, .083, .955, ochre);
        slab(0, s * 2.04, .47, 1.69, .116, .111, dark);
        for (int j = -1; j <= 1; j++) {
            slab(j * .463, s * 1.969, 1.62, .455, .061, .844, burgundy);
            slab(j * .463, s * 2.01, 1.616, .375, .053, .711, lit(.61));
            slab(j * .463, s * 2.037, 1.697, .328, .028, .436, glass);
            slab(j * .463, s * 2.053, 1.698, .018, .018, .48, gold);
        }
        slab(0, s * 2.051, 1.094, 1.52, .043, .06, burgundy);
        P head = p + run * s * 2.074 + Z * .805;
        tube(head, head + Y * s * .082, .17, dark, 24);
        tube(head + Y * s * .081, head + Y * s * .101, .133, gold, 24);
        sphere(head + Y * s * .11, .098, white);
        for (int j : {-1, 1}) {
            P k = p + right * j * .57 + run * s * 2.057 + Z * .79;
            tube(k, k + Y * s * .031, .058, burgundy);
            sphere(k + Y * s * .035, .036, red);
        }
    }
    slab(0, 0, 2.102, 1.75, 4.32, .145, black);
    slab(0, 0, 2.153, 1.76, 4.33, .034, gold);
    slab(0, 0, 2.22, 1.66, 4.24, .096, scale(green, .43));
    for (int j = -5; j <= 5; j++)
        slab(.14 * j, 0, 2.279, .022, 4.19, .033, green);
    slab(0, 0, 2.32, .69, 2.18, .11, burgundy);
    slab(0, 0, 2.393, .78, 2.25, .066, brass);
    // Folded copper roof, captive turn-buttons, standing seams, ventilator vanes.
    Mat verdigris = {{.042, .191, .17}, .64, .302};
    for (int sign : {-1, 1}) {
        slab(sign * .803, 0, 2.276, .054, 4.215, .025, verdigris);
        slab(sign * .785, 0, 2.294, .018, 4.189, .013, brass);
        for (int row = -3; row <= 3; row++) {
            P b = p + right * (sign * .802) + run * (row * .623) + Z * 2.288;
            tube(b, b + Z * .018, .019, brass, 10, .015);
        }
        slab(0, sign * 2.104, 2.281, 1.585, .039, .028, verdigris);
        slab(0, sign * 1.576, 2.284, .862, .626, .033, brass);
        slab(0, sign * 1.576, 2.304, .805, .557, .022, burgundy);
        for (int vane = -3; vane <= 3; vane++)
            slab(0, sign * 1.576 + .074 * vane, 2.324, .714, .038, .031, verdigris);
        for (int col : {-1, 1}) {
            slab(col * .406, sign * 1.576, 2.321, .027, .572, .018, gold);
            slab(col * .739, sign * 1.904, 2.058, .034, .194, .139, brass);
        }
        // Edge of the inspection panel with a lever and stepped rivets.
        slab(sign * .712, 0, 1.169, .092, 3.987, .058, brass);
        for (int k = -4; k <= 4; k++) {
            P b = p + right * (sign * .765) + run * (k * .456) + Z * .994;
            tube(b, b + right * (sign * .029), .026, brass, 9, .018);
        }
    }
    for (int j = 0; j < (side == 1 ? 2 : 1); j++)
        slab(0, j * .16, 2.434, .496, .059, .033, milk);
}
Mat ash = {{.135, .121, .109}, .12, .74}, cement = {{.49, .42, .33}, .03, .74};
#include "travel.h"
#include "coast.h"
#include "skyline.h"
#include "civic.h"
#include "metropolis.h"
#include "pueblo.h"
#include "harbor.h"
#include "journey.h"
