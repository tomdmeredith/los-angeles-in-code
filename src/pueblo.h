// Nuestro Pueblo, seen across the diagonal boundary. One unit of height is ten feet.
// NPS 77000297, pp. 3–7. The NPS boundary description and street-facing wall locate the site.
namespace Rodia {
const P west = {-1.728f, -1.247f, 0}, middle = {.996f, -1.781f, 0}, east = {3.009f, -2.357f, 0};
const Mat mortar = {{.324, .29, .226}, .022, .76, 0, 215}, chalk = {{.792, .727, .526}, .05, .55},
          bottle = {{.008, .278, .137}, .126, .14, 0, 214},
          blue = {{.006, .065, .355}, .149, .158, 0, 214}, brick = {{.541, .066, .018}, .15, .23},
          pitch = {{.039, .032, .024}, .158, .746};
Mat chip(int n) {
    int k = int(randf(n + 8615) * 17);
    return k < 4    ? bottle
           : k < 6  ? blue
           : k < 8  ? brick
           : k == 8 ? gold
           : k < 11 ? teal
           : k < 15 ? chalk
                    : milk;
}
// Each broken piece has a fired clay side and a nick along the face of the glaze.
void shard(P p, P x, P z, float depth, int seed, Mat glaze, bool exposed = false) {
    P n = unit(crossp(x, z));
    float cut = .18 + .79 * randf(seed + 403);
    if (seed % 2)
        x = -x;
    if (seed % 3)
        z = -z;
    P edge[] = {-x - z * .83,      x * (.47 + .44 * randf(seed + 27)) - z,
                x - z * .631,      x + z * (1 - cut),
                x * (1 - cut) + z, -x + z * (.39 + .6 * randf(seed + 8))};
    // Register the flux and craze to a single unbroken plane before firing.
    P a = unit(x), b = unit(z);
    Mat clay = {{.417, .136, .048}, .04, .718, 0, 215};
    Mat biscuit = {{.755, .506, .257}, .05, .567, 0, 215};
    bool ivory = glaze.c.x > .55 && glaze.c.y > .4;
    glaze.k = 213;
    glaze.metal = min(.152f, glaze.metal);
    glaze.rough = .158f + .105f * randf(seed + 204);
    if (ivory)
        glaze.c *= P{.9f, .985f, 1.083f};
    P skin = p + n * depth, rim = skin - n * min(.0024f, .231f * depth);
    P uv = {randf(seed) * 2, randf(seed + 93) * 2, 0};
    uint32_t first = vs.size();
    auto glazed = [&](P v, P normal) {
        vertex(skin + v, normal, glaze);
        vs.back().dist = {uv.x + simd_dot(v, a), uv.y + simd_dot(v, b), 0, -1};
    };
    glazed(P{0, 0, 0}, n);
    for (int i = 0; i < 6; i++)
        glazed(edge[i] * .851, unit(n + unit(edge[i]) * .069));
    for (int i = 0; i < 6; i++) {
        uint32_t j = first + i + 1, k = first + 1 + (i + 1) % 6;
        ids.insert(ids.end(), {first, j, k});
        P u = edge[i], v = edge[(i + 1) % 6];
        quad(p + u, p + v, rim + v * .94, rim + u * .94, clay);
        quad(rim + u * .94, rim + v * .94, skin + v * .851, skin + u * .851,
             i == 3 && seed % 3 ? biscuit : glaze);
    }
    if (exposed) {
        // The backs of loose pieces show briefly when seen edge-on.
        uint32_t base = vs.size();
        for (P v : edge)
            vertex(p + v, -n, clay);
        for (int k = 2; k < 6; k++)
            ids.insert(ids.end(), {base, base + k, base + k - 1});
    }
}
// Bottle punts. The underside lip, bottle wall and inner kick share the
// same radius profile. Highlights roll over both arcs at a shallow angle.
void punt(P o, Mat glass, Mat insert, float turn, int count, int flutes, P face = -Y, float size = 1) {
    struct Section {
        float r, d, g;
    };
    constexpr Section lip[] = {{.057, .016, .25},  {.059, .04, .38},  {.0575, .05, .76},
                               {.054, .056, 1.13}, {.050, .058, .89}, {.046, .056, .47},
                               {.044, .051, .58},  {.038, .047, 1.1}, {.034, .046, .98},
                               {.026, .048, .57},  {.020, .052, .84}, {.014, .053, 1.26}};
    P x = unit(crossp(Z, face)), z = crossp(face, x);
    auto radial = [&](float phi) { return x * cosf(phi) + z * sinf(phi); };
    const int n = sizeof(lip) / sizeof(lip[0]);
    uint32_t first = vs.size();
    for (int i = 0; i <= count; i++) {
        float phi = tau * (i % count) / count + turn;
        P v = radial(phi);
        for (int k = 0; k < n; k++) {
            Section s = lip[k], lo = lip[max(0, k - 1)], hi = lip[min(n - 1, k + 1)];
            P norm = unit(v * (hi.d - lo.d) - face * (hi.r - lo.r));
            vertex(o + (v * s.r + face * s.d) * size, norm, scale(glass, s.g));
            vs.back().dist = {s.r * cosf(phi - turn) * size, s.r * sinf(phi - turn) * size, s.d * size,
                              -1};
            if (i && k) {
                uint32_t j = first + i * n + k;
                ids.insert(ids.end(), {j - n - 1, j - 1, j, j, j - n, j - n - 1});
            }
        }
    }
    tube(o + face * (.031 * size), o + face * (.054 * size), .0152 * size, insert, min(count, 24),
         .0145 * size);
    for (int j = 0; j < flutes; j++) {
        P u = radial(tau * j / flutes + turn);
        tube(o + (u * .034 + face * .046) * size, o + (u * .042 + face * .049) * size, .00194 * size,
             scale(glass, 1.66), 6, .00156 * size);
    }
}
void inlay(P p, P q, P n, float r, int seed, int count, float age = -1) {
    P axis = q - p, v = unit(crossp(n, axis));
    n = unit(crossp(axis, v));
    for (int k = 0; k < count; k++) {
        int j = seed + k * 107;
        float twist = randf(j) * .46 - .23;
        P x = axis / count, z = v * r;
        if (age >= 0) {
            // A leading edge catches in the wet bed first. As each piece seats
            // the fired side disappears under its glaze. Preserve the color order.
            float free = 1 - contact(age - .055f * k - .062f * randf(j + 3), .29f, .041f);
            float tilt = free * (.29f + .17f * randf(j + 6)) * (j % 2 ? 1 : -1) + .18f * twist;
            P across = (v * cosf(tilt) + n * sinf(tilt)) * r * (.536 + .115 * randf(j + 9));
            P along = x * (.379 + .079 * randf(j + 7)) + z * twist * .48;
            P base = p + x * (k + .5f) + n * ((.659 + .164 * free) * r);
            shard(base, along, across, r * (.579 + .046 * randf(j + 91)), j, chip(j));
            continue;
        }
        block(p + axis * ((k + .5) / count) + n * (.981 * r), x * (.49 + .45 * randf(j + 7)) + z * twist,
              n * (.36 * r), z * (.85 + .45 * randf(j + 9)), chip(j));
    }
}
// A slip of colored glass follows the shutter; the wall stays solid under it.
void fence(float t) {
    // Keep the glazed faces, rosettes and their shafts present from the first
    // glimpse of the lot. The leftmost strokes are already under way at t=0.
    // The hero panels retain their actual shards and one clock, even out of focus.
    for (int i = -15; i <= 15; i++) {
        if (i == 11 || i == 12)
            continue;
        float x = .386 * i;
        P p = X * x - Y * 2.695, face = p - Y * .08;
        // Extrude a single arched panel. No radial pieces share the face.
        // Parameterize the whole casting in one plane, across the triangle fan.
        Mat backing = i % 4 ? mortar : scale(chalk, .66);
        backing.k = 215;
        P hub = p + Z * .491;
        auto outline = [](int j) {
            float angle = j * PI / 24;
            return P{.193f * cosf(angle), 0, .491f + .205f * sinf(angle)};
        };
        auto skin = [&](P u, P v, P w, float side) {
            uint32_t j = vs.size();
            for (P q : {u, v, w}) {
                vertex(p + q + Y * (side * .079f), Y * side, backing);
                vs.back().dist = {.193f + q.x, q.z, .193f - q.x, .696f - q.z};
            }
            ids.insert(ids.end(), {j, j + 1, j + 2});
        };
        for (int j = -2; j < 24; j++) {
            P b = {.193f, 0, 0}, l = {-.193f, 0, 0};
            P q = j == -2 ? l : j == -1 ? b : outline(j);
            P r = j == -2 ? b : j == -1 ? outline(0) : outline(j + 1);
            for (float side : {-1.f, 1.f})
                skin(Z * .491f, q, r, side);
            P depth = Y * .079;
            quad(p + q - depth, p + q + depth, p + r + depth, p + r - depth, backing);
        }
        P left = -X * .193f, depth = Y * .079f;
        for (float side : {-1.f, 1.f})
            skin(Z * .491f, outline(24), left, side);
        quad(p + outline(24) - depth, p + outline(24) + depth, p + left + depth, p + left - depth,
             backing);
        for (int k = 0; k < 9; k++) {
            float a = (k + .5) * PI / 9;
            P u = X * cosf(a) + Z * sinf(a);
            // Cut the end tiles back to the spring of this arch. The neighboring
            // panel has its own tile and the two faces must not overlap.
            bool end = k == 0 || k == 8;
            block(hub + u * (end ? .176 : .184) - Y * .088, u * (end ? .028 : .042), Y * .023,
                  crossp(Y, u) * .055, k % 2 ? blue : chalk);
        }
        // Centre the divider over the joint. Its proud nose must clear the
        // glazed fragments and the inside of each gate pier (.097).
        if (i != 10)
            box(p + X * .193 + Z * .324, .018, .215, .643, chalk);
        box(face + Z * .221, .334, .010, .039, scale(milk, .74));
        for (int k = 0; k < 5; k++)
            for (int l = 0; l < 7; l++) {
                if (l == 6 && abs(k - 2) <= 1)
                    continue;
                int seed = 2312 + 308 * i + k * 19 + l;
                float y = .062 + l * .071 + (l >= 3 ? .005 : 0);
                float off = .067f * (k - 2) + .003f * ((l % 2) * 2 - 1);
                float r = randf(seed + 123), z = .61 * (r - .5);
                float age = t - .18 - 1.24 * x - .121 * l - .093 * k;
                float lock = contact(age, .347, .083);
                P o = face + X * off + Z * (y + .008 * sinf(seed)) - Y * .007;
                Mat m = l == 2 ? chalk : l == 4 && i % 3 ? bottle : chip(seed + 177);
                if (abs(i) <= 4) {
                    // Brass pistons support the shards along their whole stroke.
                    float length = .119 * (1 - lock) - .010 * lock,
                          tilt = (1 - lock) * (.644 - .173 * k);
                    if (length > -.008)
                        tube(o + Y * .014, o - Y * (length + .002), .013, brass, 7);
                    P u = X * cosf(tilt) + Y * sinf(tilt), v = Z * cosf(z) + u * sinf(z);
                    // Reserve the grout channel on the two outside courses through
                    // the full stroke. The depth of the irregular glaze stays intact.
                    float fit = (k == 0 || k == 4) ? .91f : 1.f;
                    shard(o - Y * length, (u * cosf(z) - Z * sinf(z)) * ((.028 + .009 * r) * fit),
                          v * ((.029 + .008 * randf(seed + 34)) * fit), .013 + .009 * r, seed, m, true);
                } else
                    box(o, .062, .028, .06, m);
            }
        // Bottle glass held in a ceramic rosette. A moving collar spreads
        // the petals then lets the last one drop home under its own weight.
        float indexTime = t - .189f - 1.079f * x;
        float key = contact(indexTime - .403f, .519f, .048f);
        P socket = face + Z * .566;
        P rosette = socket - Y * (.044f * (1 - key));
        tube(socket + Y * .008, rosette - Y * .011, .032, brass, 16);
        tube(rosette, rosette - Y * .034, .069, scale(dark, .32), 16);
        bool close = abs(i) <= 4;
        punt(rosette, i % 3 ? bottle : blue, i % 3 ? blue : gold, key * .77f, close ? 48 : 20,
             close ? 23 : 0);
        if (close)
            sphere(rosette - Y * .054, .0098, scale(i % 3 ? blue : gold, 1.34), 16, P{1, .4, 1});
        for (int j = 0; j < 10; j++) {
            float a = tau * j / 10;
            P u = X * cosf(a) + Z * sinf(a);
            float leaf = contact(indexTime - .048f * j, .487f, .078f);
            P v = crossp(Y, u), n = unit(u * cosf(1.46 * (1 - leaf)) - Y * sinf(1.46 * (1 - leaf)));
            P pivot = rosette + u * .067 - Y * .033;
            tube(pivot - v * .017, pivot + v * .017, .008, brass, 7);
            Mat fired = j % 3 ? chalk : chip(j + i * 263);
            fired.k = 213;
            fired.rough = .18 + .103 * randf(j + i * 12);
            P front = crossp(v, n);
            if (close) {
                int seed = 731 * i + j * 67 + 5343;
                shard(pivot + n * .024 - front * .0085, v * .0196, n * .022, .017, seed, fired, true);
                block(pivot + n * .035 - front * .009, n * .01, front * .006, v * .026,
                      j % 2 ? bottle : blue);
            } else {
                block(pivot + n * .024, n * .044, front * .017, v * .038, fired);
                block(pivot + n * .039 - front * .009, n * .012, front * .006, v * .035,
                      j % 2 ? bottle : blue);
            }
        }
    }
}
// Unfold each length of wire from the preceding collar. A small stack of
// compressed collars rides the leading edge before its stays swing out.
P rib(float radius, int tag, int level, int levels, float angle) {
    float f = level / (float)levels;
    float taper = powf(max(.00001f, 1.f - f), .86f);
    float wave = .023f * sinf(level * .54f + tag) * sinf(PI * f);
    float r = radius * (.039f + taper * (.953f + .016f * sinf(level * 1.59f + tag)));
    return X * wave + polar(angle + .039f * sinf(level * .73f + tag)) * r;
}
#include "linkage.h"
void spire(P c, float height, float radius, int sides, int tag, float t) {
    const bool outer = tag == 0, inner = tag == 3;
    const int levels = tag == 2 ? 14 : 23;
    const float step = tag == 2 ? .254f : .213f;
    const float h = height - .163;
    const float clock = (t - .245f) / step;
    if (clock <= 0)
        return;
    float riseAt[24] = {}, lipAt[24] = {}, mate[24] = {};
    float liftTime = t + ((tag == 1 || tag == 3) ? .38f : 0.f);
    // Last lengths are stored at the mouth of the cage like a splayed
    // bundle of rebar. A binder draws the free ends into the final point.
    float crown = outer ? contact(liftTime - 7.836f, .416f, .028f) : 1.f;
    auto rack = [&](float *heights, int stage) {
        for (int k = 0; k < levels; k++) {
            float packed = .155f + .845f * upperStroke(stage, k, liftTime);
            heights[k + 1] = heights[k] + ramp(k, k + 3.42f, clock) * packed;
        }
    };
    rack(riseAt, tag);
    if (inner || tag == 1) {
        rack(mate, inner ? 1 : 3);
        centerSleeve(inner ? mate : riseAt, inner ? riseAt : mate, lipAt);
    }
    auto joint = [&](int j, float a, float lip = 0) {
        float spread = .423f * ramp(17, 23, j) * (1 - sat(crown));
        return c + Z * (.083f + (h - .083f) * riseAt[j] / levels) + rib(radius, tag, j, levels, a) +
               polar(a) * (lip + spread + (tag == 1 ? lipAt[j] : 0));
    };
    for (int j = 0; j < levels; j++) {
        float d = clock - j;
        if (d < .035)
            break;
        float f = (j + 1.f) / levels;
        float thick = (inner ? .021f : tag == 2 ? .033f : outer ? .042f : .039f) * (1 - .63 * f);
        float lift = ramp(0, 2.8, d);
        for (int k = 0; k < sides; k++) {
            float a = tau * k / sides + .21f * tag, b = a + tau / sides;
            P p = joint(j, a), q = joint(j + 1, a), v = joint(j + 1, b);
            tube(p, q, thick, mortar, 6, thick * .97, false);
            tube(q, v, thick * .84, j % 3 ? mortar : scale(chalk, .75), 6, -1, false);
            if (!inner && lift > .18) {
                if ((k + j) % 3 == 0)
                    tube(p, v, thick * .49, mortar, 5, -1, false);
                if (tag < 2 && (sin(a) > .04 || k % 2 == 0)) {
                    bool near = j < 11 && sinf(a) > -.04f;
                    inlay(p, q, polar(a), thick, 137 * j + 17 * k, 4,
                          near ? max(0.f, (d - 1.17f) * step) : -1);
                }
            }
            if (inner && k % 2 == 0 && j % 2 == 1) {
                float b = tau * roundf((a - .21f) * 12 / tau) / 12 + .21f;
                float lock = j >= 12 ? ramp(0, .13f, liftTime - (7.692f + .024f * (j - 12))) : 1.f;
                P anchor = c + Z * (.083f + (h - .083f) * mate[j + 1] / levels) +
                           rib(.631, 1, j + 1, levels, b) + polar(b) * lipAt[j + 1];
                if (lock > .005)
                    tube(q, mixp(q, anchor, lock), .014, brass, 5);
            }
            // The wire tie is drawn tight as its collar clears the pack.
            if (!inner && tag < 2 && j < 15 && j % 2 == 0 && k % 2 == 1 && d > 1.45f) {
                P axis = unit(q - p);
                binding(q - axis * (thick * 2.05), q - axis * thick, polar(a), thick * .966, 2,
                        ramp(1.45f, 2.33f, d), 139 * j + 37 * k);
            }
            // The ladder belongs to the north face of the East Tower alone.
            if (tag == 2 && k == 1) {
                P top = q + Y * .096, base = p + Y * .096;
                tube(p, base, .017, mortar, 5);
                tube(q, top, .017, mortar, 5);
                tube(base, top, .019, mortar, 5);
            }
        }
        if (!outer || j >= 21)
            continue;
        // Hinged ribs throw the large West Tower hoops outside the sixteen legs.
        float swing = contact((d - .92f) * step, .439, .079) * 1.61f;
        float arm = (.423f - .311f * f) * (.923f + .196f * sinf(2.61f * j)) * ramp(.731f, 1.957f, d);
        if (j >= 11) {
            float release = contact(liftTime - (7.529f + .053f * (j - 11)), .197, .174);
            swing = 1.312f + .298f * release;
            arm *= .05f + .95f * release;
        }
        auto rim = [&](float a) {
            return joint(j + 1, a, arm * sinf(swing)) +
                   Z * (arm * (cosf(swing) + .056f * sinf(3 * a + j)));
        };
        if (d < .81f)
            continue;
        P hoop[32];
        for (int k = 0; k < 32; k++)
            hoop[k] = rim(tau * k / 32);
        uint32_t start = vs.size();
        for (int k = 0; k < 32; k++) {
            P n = polar(tau * k / 32), tangent = unit(hoop[(k + 1) % 32] - hoop[(k + 31) % 32]);
            strand(hoop[k], tangent, n, thick * .804, mortar, 8, n * (1.13f - .037f * j));
        }
        for (int k = 0; k < 32; k++)
            bridgeSections(start + k * 8, start + ((k + 1) % 32) * 8, 8);
        auto socket = [&](int k) {
            return j >= 1 && j <= 9 && (k == 4 || k == 8 || k == 0) && ((j % 2) == 0 || k == 4);
        };
        float width = .87f * (.066f + .032f * (j % 3 == 1));
        for (int k = 0; k < 32; k++) {
            float a = tau * k / 32, b = a + tau / 32;
            P p = hoop[k], q = hoop[(k + 1) % 32];
            if (k % 4 == 0) {
                P pivot = joint(j + 1, a);
                tube(pivot, p, thick * .736, mortar, 6);
                for (int side : {-1, 1}) {
                    P root = joint(j + 1 + side, a),
                      elbow = mixp(root, p, .49) + polar(a) * (arm * .163);
                    tube(root, elbow, thick * .517, mortar, 6);
                    tube(elbow, p, thick * .52, side < 0 ? mortar : oxide, 6);
                }
                if (socket(k)) {
                    float hit = expf(-9 * abs((d - .92f) * step - .439f));
                    P n = polar(a);
                    float active = ramp(1.02f, 1.9f, d);
                    int seed = 103 * j + 17 * k;
                    float press = contact((d - 1.55f) * step, .304f, .06f);
                    if (active > .011)
                        bottleSeat(p, n, width * active, thick * .983f * active, seed, press, hit, true);
                    float wrap = ramp(1.31, 3.33, d);
                    binding(mixp(pivot, p, .118f), mixp(pivot, p, .61f), crossp(Z, n), thick * .758f, 4,
                            wrap, seed);
                } else if (j < 11 && k <= 12) {
                    // On alternate crosses the smaller piece is a pottery fragment.
                    float active = ramp(1.02f, 1.9f, d);
                    P n = polar(a);
                    sphere(p, thick * 1.17, mortar, 8);
                    if (active > .02f) {
                        int seed = k * 792 + j * 103;
                        shard(p + n * thick * .78, crossp(Z, n) * thick * .796, Z * thick * .764,
                              thick * .64 * active, seed, chip(seed));
                    }
                } else {
                    sphere(p, thick * 1.17, k % 8 ? teal : amberGlass, 6);
                    if (d > 1.13f && f < .80) {
                        P normal = polar(a);
                        P bead = p + normal * thick * .82;
                        tube(bead, bead + normal * thick * .61, thick * .78, chip(k * 792 + j * 103), 9,
                             thick * .61);
                    }
                }
            }
            if ((sin(a) > -.12 || k % 2 == 1) && f < .84) {
                // Leave the full heel of the bottle clear on both adjoining lengths.
                bool left = socket(k), right = socket((k + 1) % 32);
                auto margin = [&](int i, bool bottle) {
                    return bottle ? width * .928f
                                  : (j < 11 && i <= 12 && i % 4 == 0 ? thick * .83f : 0.f);
                };
                P axis = unit(q - p);
                float limit = simd_length(q - p) * .69f;
                bool near = j < 11 && sinf(a) > -.24f;
                inlay(p + axis * min(limit, margin(k, left)),
                      q - axis * min(limit, margin((k + 1) % 32, right)), polar((a + b) * .5),
                      thick * .81, 197 * j + 41 * k, left || right ? 2 : 3,
                      near ? max(0.f, (d - 1.04f) * step) : -1);
            }
        }
    }
    if (clock > levels - .5f && !inner) {
        P p = joint(levels, 0);
        float rise = contact((clock - levels + .5) * step, .47);
        if (tag != 2)
            rise *= contact(liftTime - (outer ? 8.211f : 7.879f), .117f, .053f);
        tube(p, p + Z * (.011 + rise * .152), .032, brass, 8, .008);
    }
}
void shelter(P c, float radius, float h, float t) {
    float lift = contact(t, 1.327, .026);
    if (lift < .01)
        return;
    P pin = c + Z * (h * lift);
    tube(c, pin, .081, mortar, 9, .046);
    for (int i = 0; i < 12; i++) {
        P u = polar(i * tau / 12), foot = c + u * radius;
        P shoulder = foot + Z * (h * lift * .332);
        tube(foot, shoulder, .034, mortar, 6);
        tube(shoulder, c + polar((i + 1) * tau / 12) * radius + Z * (h * lift * .332), .029, mortar, 6);
        P prev = shoulder;
        for (int k = 1; k <= 5; k++) {
            float a = PI * .1f * k;
            P top = c + u * (radius * cosf(a)) + Z * (h * lift * (.332 + .179 * sinf(a)));
            tube(prev, top, .033, k == 3 ? bottle : mortar, 6);
            prev = top;
        }
    }
    for (int i = 0; i < 4; i++) {
        P p = c + Z * (h * lift * (.505 + .111 * i));
        float r = (.193f - .026f * i) * lift;
        ring(p + Z * r, r, .052, .041, i % 2 ? mortar : teal, 13, X, Z);
        ring(p + Z * r, r, .038, .041, mortar, 13, Y, Z);
    }
}
// The wedge between E 107th Street and the old right of way. Roads are
// opened up around the sculpture, then returned to the street grid at the
// edges. Coordinates are in Rodia's model space, with the viewer to the north.
namespace streets {
const Mat lane = {{.041, .064, .078}, .129, .551}, walk = {{.394, .294, .19}, .07, .51},
          root = {{.157, .064, .026}, .098, .43}, lawn = {{.047, .141, .082}, .092, .57},
          bronze = {{.393, .169, .051}, .696, .291}, sage = {{.082, .21, .177}, .14, .47};
P pt(float x, float y) {
    return P{x, y, 0};
}
void paving(P a, P b, P c, P d, Mat m, float z) {
    P q = Z * z;
    quad(a + q, b + q, c + q, d + q, m);
}
void shadeTree(P foot, float h, int id) {
    P tr = foot + Z * .69 * h;
    tube(foot - Z * .146, tr, .052 * h, root, 6, .029 * h);
    for (int j = 0; j < 4; j++) {
        P u = polar(2.4 * j + id);
        float s = (.156 + .102 * randf(id + j + 18)) * h;
        P p = tr + u * .181 * h + Z * .061 * h * j;
        tube(tr - Z * .217 * h, p, .021 * h, root, 5, .009 * h);
        Mat m = scale(j == 3 ? sage : lawn, .519 + randf(id + j * 61) * .39);
        sphere(p, s, m, 8, P{.91f, .86f, .78f});
        // Folded sprays of oxidized metal break the edges of the shaded
        // canopy. Each fork branches from the shaded core.
        for (int k = 0; k < 7; k++) {
            int seed = id * 541 + j * 23 + k;
            float phi = 2.4f * k + .7f * j + .52f * randf(seed);
            P dir = polar(phi), lateral = crossp(Z, dir);
            P twig = dir * (.637f + .072f * randf(seed + 61)) + Z * (.167f + .429f * sinf(k * 2.17));
            float width = s * (.373f + .263f * randf(43 * id + 9 * j + k));
            P branch = p + twig * s;
            sphere(branch, width, scale(m, .624f + .463f * randf(9 * k + id)), 6, P{1, .83f, .69f});
            // Sink the leaf stem into the lobe. Finely cut outer leaves
            // disappearing into defocus used to leave detached flecks.
            P end = branch + width * (dir * .589 + Z * (.165f + .197f * randf(seed + 97)));
            tube(branch, end, s * .068, root, 5, s * .042, false);
            for (int l = -1; l <= 1; l++) {
                P along =
                    unit(dir * .52 + lateral * (.73 * l) + Z * (.94f * randf(seed + 13 * l) - .21f));
                P side = unit(crossp(Z, along)), fold = crossp(along, side);
                float span = width * (.416f + .302f * randf(seed + 88 + l));
                P base = end, tip = base + along * span;
                P rib = base + along * (span * .46) + fold * (span * .14);
                Mat leaf = scale(m, .815f + .397f * randf(seed + 127 + l));
                for (int sign : {-1, 1}) {
                    P edge = base + along * (span * .41) + side * (sign * span * .32);
                    quad(edge, tip, rib, base, leaf);
                }
            }
        }
    }
}
// Let the curbs rise on arrival. On departure keep the homes and
// streets seated until the whole neighborhood has gone out of frame.
float mapBlend() {
    return 1 - ramp(32.07, 33.011, T);
}
float falloff(P pos) {
    return 7.4f *
           ramp(9.76, 29.4,
                hypotf(pos.x * .863f, pos.y * .922f) + 2.03f * sinf(pos.x * .284f) +
                    1.17f * sinf(pos.y * .311f)) *
           mapBlend();
}
void street(P a, P b, float w, bool dotted) {
    if (simd_length(b - a) > 5.51) {
        P mid = mixp(a, b, .5);
        street(a, mid, w, dotted);
        street(mid, b, w, dotted);
        return;
    }
    float down = falloff((a + b) * .5f);
    if (down > .61)
        return;
    a -= Z * down;
    b -= Z * down;
    P d = b - a, u = unit(d), v = crossp(Z, u);
    float len = simd_length(d);
    P c = (a + b) * .5;
    block(c - Z * .069, u * (len + .031), v * w, Z * .069, lane);
    for (int side : {-1, 1}) {
        P e = c + v * (side * (w * .50 + .085));
        block(e - Z * .056, u * len, v * .24, Z * .148, scale(walk, .76));
        block(e - v * side * .111 + Z * .022, u * len, v * .031, Z * .022, bronze);
    }
    if (!dotted)
        return;
    int count = max(1, int(len * .831));
    for (int j = 0; j < count; j++)
        block(a + d * ((j + .5) / count) - Z * .019, u * .494, v * .035, Z * .045, brass);
    for (int side : {-1, 1})
        block(c + v * side * (w * .36) - Z * .024, u * len, v * .027, Z * .064, scale(chalk, .52));
}
void car(P p, P along, int seed) {
    P n = crossp(Z, along);
    Mat color = seed % 3 == 0 ? scale(brick, .671) : seed % 3 == 1 ? scale(chalk, .477) : sage;
    block(p + Z * .136, along * .836, n * .367, Z * .133, color);
    block(p - along * .035 + Z * .23, along * .488, n * .339, Z * .105, glass);
    block(p - along * .062 + Z * .282, along * .396, n * .339, Z * .039, color);
    for (int j : {-1, 1}) {
        block(p + along * .411 + n * .118 * j + Z * .153, along * .033, n * .062, Z * .037, lit(.61));
        for (int k : {-1, 1}) {
            P q = p + along * k * .247 + n * .139 * j + Z * .064;
            tube(q, q + n * .056 * j, .074, dark, 6);
        }
    }
}
void path(P a, P b, float w, float z, Mat m) {
    P d = unit(b - a);
    block((a + b) * .5 + Z * (z - .026), b - a, crossp(Z, d) * w, Z * .052, m);
}
#include "south.h"
void neighborhood(float t) {
    south();
    // The Art Center park opens directly onto the wall's western end. Santa
    // Ana runs diagonally behind the amphitheater. The south curb is E 107th.
    Mat gravel = scale(walk, .63);
    auto north = [](float x) { return 5.78f - .519f * x; };

    // The camera sees the outermost blocks for the first time as
    // it leaves. Close the four edges and let the pavement narrow to
    // brass fillets where it meets the streets engraved in the map.
    float join = ramp(42.12f, 43.07f, T);
    auto tie = [&](P a, P b, float w) {
        if (join <= 0)
            return;
        P dir = unit(b - a), normal = crossp(Z, dir);
        constexpr int n = 12;
        for (int i = 0; i < n; i++) {
            auto end = [&](int k, int side) {
                float g = float(k) / n;
                float half = .5f * lerp1(w, .83f, ramp(0, .78, g));
                return mixp(a, b, g) + normal * (side * half) +
                       Z * (-.036 - .074 * ramp(0, .89, g) - .33 * (1 - join));
            };
            float h = ramp(.0, .67, (i + .5f) / n);
            Mat m = {mixp(lane.c, P{.74, .446, .193}, h), .13f + .67f * h, .52f - .16f * h};
            m.glow = .21f * h;
            quad(end(i, -1), end(i + 1, -1), end(i + 1, 1), end(i, 1), m);
            for (int side : {-1, 1})
                beam(end(i, side), end(i + 1, side), .086, .046, bronze);
        }
    };
    for (int j = -3; j <= 3; j++) {
        float b = j * 9.4f - 5.034f;
        if (j != 0) {
            // On the far side of the homes the transverse streets end at
            // a T. Seat their eastern ends before the lens clears the spires.
            float east = j < 0 ? ramp(39.1f, 40.4f, T) : join;
            float L = lerp1(-37, -17.06f, join), R = lerp1(37, 19.091f, east);
            street(pt(j == 1 ? 3.54f : L, b), pt(R, b), 1.63, false);
            if (j < 0 || j == 3)
                tie(pt(-17.06, b),
                    pt(-48.63f, j == 3 ? 30.51f : (j == -1 ? -10.17f : (j == -2 ? -22.116f : -33.517f))),
                    1.63f);
            if (j == 1 || j == 3)
                tie(pt(19.091, b), pt(40.08f, j == 1 ? .95f : 20.72f), 1.63f);
        }
    }
    for (float x : {-17.06f, 19.091f})
        street(pt(x, -31 - 2.234f * join), pt(x, 24 - .834f * join), 1.926, true);
    tie(pt(19.091, -33.234), pt(19.091, -41.76), 1.926f);
    tie(pt(19.091, 23.166), pt(19.091, 34.95), 1.926f);
    tie(pt(-17.06, 23.166), pt(-14.61, 31.8), 1.926f);
    tie(pt(19.08, north(19.08)), pt(39.64, -14.94), 2.35f);
    tie(pt(-21.12, -26), pt(-26.92, -40.76), 1.18f);
    tie(pt(-21.12, 24), pt(-23.45, 36.65), 1.18f);
    // Suited to the taper of the site. The apron and fan of seating are
    // separate pieces of paving, never a common plinth with a turned edge.
    paving(pt(-16, -3.21), pt(6.8, -3.21), pt(-7.55, 3.47), pt(-16, 4.12), lawn, -.096);
    paving(pt(-7.56, 3.47), pt(6.8, -3.21), pt(7.53, .397), pt(-3.17, 5.923), gravel, -.087);
    paving(pt(-7.07, -3.49), pt(7.12, -3.49), pt(-6.976, 3.5), pt(-7.07, 3.5), gravel, -.002);
    path(pt(-7.1, -3.43), pt(7.1, -3.43), .279, .012, walk);
    path(pt(-7, -3.47), pt(-7, 3.47), .269, .015, walk);
    path(pt(-7.03, 3.43), pt(7.02, -3.42), .236, .011, walk);
    // Scored concrete forecourt. Each strip butts into the next sidewalk panel.
    for (int j = -19; j < 15; j++) {
        P q = pt(j * .5, -3.721);
        box(q - Z * .048, .492, .369, .077, scale(walk, .729 + .16 * randf(j + 67)));
    }
    street(pt(-16.18, -5.034), pt(7.69, -5.034), 2.021, false);
    street(pt(-16.18, north(-16.18)), pt(19.08, north(19.08)), 2.35, true);
    P d = unit(pt(1, -.519)), r = crossp(Z, d);
    // Curved seating faces the rear wall, with an aisle
    // between the two banks and the planted greenway tapering to the east.
    paving(pt(6.61, -3.283), pt(11.51, -3.29), pt(12.37, -2.598), pt(7.36, .382), lawn, -.076);
    paving(pt(7.55, -3.29), pt(12.46, -6.243), pt(14.16, -3.277), pt(11.11, -1.963), lawn, -.061);
    path(pt(6.87, -2.87), pt(12.99, -4.96), .294, -.016, walk);
    for (int i = 0; i < 5; i++)
        shadeTree(pt(7.239 + 1.094 * i, -.682 - .503 * i), .93 + randf(i + 927), 1481 + i);
    P axis = pt(1.67, .16);
    for (int k = 0; k < 4; k++) {
        float outer = 2.52f - .293f * k, h = .21f - .043f * k;
        for (int j = 0; j < 18; j++) {
            float t = j * .131f + .409f;
            auto arc = [&](float angle) {
                return axis + outer * (d * 1.369f * cosf(angle) + r * sinf(angle));
            };
            P p = arc(t), q = arc(t + .128f);
            path(p, q, .308, h - .061, gravel);
            if (j == 8 || j == 9)
                continue;
            path(p, q, .193, h, scale(chalk, .72));
            path(p, q, .092, h + .008, bronze);
        }
    }
    // Fine row of trees along the greenway and a sliver of track in the
    // transport corridor to the west, well away from the artwork.
    for (int j = 0; j < 7; j++)
        shadeTree(pt(-8.12 - j * 1.32, 2.021 + 1.254 * j), 1.171 + randf(j + 476) * 1.81, 533 + j);
    shadeTree(pt(-7.95, -.479), 2.23, 1514);
    // The two tracks stay seated beside the homes on departure.
    // On the way in, keep their original reveal at the edge of frame.
    float track = mapBlend();
    for (int j : {-1, 1}) {
        float x = -21.12 + .351 * j;
        path(pt(x, -26), pt(x, 24), .633, .003 - 1.31 * track, root);
        for (int k : {-1, 1})
            path(pt(x + k * .129, -26), pt(x + k * .129, 24), .039, .056 - 1.31 * track, brass);
    }
    for (int j = -4; j <= 4; j++) {
        if (j == -1 || j == 2)
            continue;
        car(pt(-2.71f + j * 1.377f, -4.403f), X, 361 + j);
    }
    for (int j = 0; j < 5; j++) {
        float x = -11.9 + 6.61 * j - .972 * t;
        if (x > -15.05 && x < 18)
            car(pt(x, north(x) + .49) - Z * falloff(pt(x, north(x))), -d, 151 + j);
    }
    for (int j : {-1, 1}) {
        P p = pt(j * 6.8, -6.178);
        tube(p, p + Z * 1.049, .034, bronze, 8, .022);
        tube(p + Z * 1.039, p + Z * 1.099 + Y * .36, .021, bronze, 8);
        sphere(p + Z * 1.087 + Y * .36, .058, lit(1.637), 8);
    }
    // Isolated fan palms mark the right of way.
    for (int j = 0; j < 5; j++) {
        float x = -13.4 + 6.11 * j;
        if (abs(x) < 3.88)
            continue;
        palm(pt(x, 5.41 + randf(j + 987) * 2.08), 2.14 + 1.684 * randf(j + 333), 138 + j);
    }
}
} // namespace streets
// Look down across the plain exterior of the diagonal rear wall and into
// the ornament on the INSIDE of the long wall on E 107th. The lens travels
// down the empty channel between west and center before the hoops open.
P rotateFace(P q) {
    return P{-q.x, -q.y, q.z};
}
P mosaicPoint(P q) {
    return P{-q.x * (14.f / (31 * .386f)), -3.40f - (q.y + 2.695f), q.z};
}
void garden() {
    P rear = {-7, 3.4, 0}, tip = {7, -3.4, 0};
    P spine = tip - rear, along = unit(spine), outside = crossp(Z, along);
    for (int i = 0; i < 51; i++) {
        P p = rear + spine * ((i + .5) / 51);
        float z = .626f + .014f * sinf(i * 1.917);
        Mat cement = scale(mortar, .821 + .181 * randf(789 + i));
        block(p + Z * (z * .5), spine / 51, outside * .135, Z * z, cement);
        block(p + Z * (z - .021), spine / 51.8, outside * .148, Z * .051, scale(chalk, .77));
        // A cement lip and slightly recessed ribs take the long raking shadows
        // without inventing a second decorated side on the diagonal.
        block(p + outside * .066 + Z * .099, spine / 51, outside * .034, Z * .14, scale(cement, .76));
        if (i % 3 == 2)
            block(p + outside * .073 + Z * .29, along * .071, outside * .091, Z * .591,
                  scale(cement, .83));
        block(p + Z * .311 + along * .142, along * .022, outside * .158, Z * .623, cement);
        for (int l = 0; l < 4; l++)
            for (int j = -1; j <= 1; j++) {
                Mat m = chip(i * 582 + j * 131 + l);
                if (i > 39)
                    m = (j + l + i) % 2 ? Mat{{.93, .25, .014}, .24, .188, .37}
                                        : Mat{{.948, .572, .03}, .28, .124, .46};
                block(p + Z * (.146 + .112 * l) + along * j * .087 - outside * .07, along * .08,
                      outside * .024, Z * .094, m);
            }
    }
    box(P{-7, 0, .325}, .141, 6.8, .65, mortar);
    size_t f0 = vs.size();
    fence(T - 34);
    for (size_t i = f0; i < vs.size(); i++) {
        V &w = vs[i];
        w.n = unit(rotateFace(w.n) * P{.85471f, 1, 1});
        w.p = mosaicPoint(w.p);
    }
    for (int l = -15; l <= 15; l++) {
        if (l == -11 || l == -12)
            continue;
        P p = X * (14.f * l / 31) - Y * 3.4;
        for (int j = -2; j <= 2; j++)
            box(p + Z * .37 + X * (j * .081) - Y * .081, .074, .031, .103, chip(842 + l * 13 + j));
    }
    // Rodia's house is gone. Its chimney, entrance and line of posts remain.
    P gate = {-5.19355f, -3.40, 0};
    for (int k : {-1, 1}) {
        P cheek = gate + X * .474 * k;
        box(cheek + Z * .476, .169, .194, .952, mortar);
        box(cheek + Z * .487 - Y * .102, .151, .033, .099, brass);
        box(cheek + Z * .498 - Y * .122, .118, .016, .026, pitch);
        for (int j = 0; j < 3; j++)
            box(cheek + Z * (.609 + .106 * j) - Y * .102, .134, .032, .09, chip(j + 125 * k));
    }
    box(gate + Z * .954, 1.123, .211, .146, chalk);
    for (int j = 0; j < 7; j++)
        box(gate + Z * .951 + X * (.124 * (j - 3)) - Y * .106, .102, .028, .116, chip(352 + j));
    box(P{-6.301, .767, .619}, .608, .498, 1.238, scale(mortar, .81));
    box(P{-6.301, .767, 1.432}, .391, .362, .657, mortar);
    box(P{-6.301, .767, 1.78}, .436, .401, .083, brick);
    for (int k = 0; k < 5; k++) {
        P post = {-5.084f, -2.38f + .611f * k, 0};
        box(post + Z * .49, .114, .124, .98, scale(chalk, .73));
        for (int l = 0; l < 5; l++)
            box(post + Z * (.201 + l * .16), .135, .14, .062, chip(l + 11 * k));
    }
    for (int k : {-1, 1})
        box(P{-5.83f + .43f * k, -2.424, .45}, .734, .174, .9, mortar);
}
void ship(float t) {
    // Ship of Marco Polo at the narrow end of the lot.
    P mast = {4.581, -2.832, 0}, prow = {6.28, -3.215, 0};
    float lift = contact(t - 4.76, 1.386, .037);
    if (lift > .005) {
        tube(mast, mast + Z * (2.683 * lift), .052, mortar, 9, .018);
        for (int i = 0; i < 5; i++) {
            P a = mast + polar(tau * i / 5) * .307;
            tube(a, mast + Z * (2.683 * lift), .033, mortar, 6, .012);
            ring(mast + Z * (lift * (.93 + .298 * i)), (.23 - .043 * i) * lift, .034, .039,
                 chip(304 + i), 12);
        }
        tube(prow, prow + Z * (lift * 1.311), .044, brass, 7);
        tube(P{3.689, -2.594, 0}, P{3.689, -2.594, 1.302f * lift}, .035, mortar, 7);
        float stay = ramp(5.46, 6.561, t);
        // The spire takes tension before the stays pull the prow upright.
        for (int l : {-1, 1}) {
            P prev = mast + Z * (2.534f * lift);
            P end = l > 0 ? prow + Z * 1.197 * lift : P{3.689, -2.594, 1.23f * lift};
            for (int j = 1; j <= 18; j++) {
                float f = j / 18.f;
                P q = mixp(mast + Z * (2.534f * lift), end, f) -
                      Z * lift * ((1 - stay) * 1.014f + .085f) * 4 * f * (1 - f);
                tube(prev, q, .018f * (.31f + .69f * lift), j % 4 ? nickel : amberGlass, 6);
                prev = q;
            }
        }
        for (int j = 0; j < 3; j++) {
            float h = (.34 + .287 * j) * lift;
            P start = P{3.689, -2.594, 0} + Z * h;
            tube(start, mast + Z * (h * .89), .044, mortar, 7);
            tube(mast + Z * (h * .89), prow + Z * (h * 1.27), .04, mortar, 7);
        }
    }
}
void place(float t) {
    streets::neighborhood(t);
    garden();
    // Concentric seats rotate in opposite directions as their wire cages extend.
    for (int i = 0; i < 3; i++) {
        P c = i == 0 ? west : i == 1 ? middle : east;
        float rad = i == 0 ? 1.125 : i == 1 ? .886 : .447;
        tube(c, c + Z * .036, rad, pitch, 48);
        ring(c + Z * .045, rad, .054, .067, brass, 48);
        for (int k = 0; k < 48; k++) {
            float phase = tau * k / 48 + (i % 2 ? -1 : 1) * ramp(.17, 5.082, t) * 1.22;
            P u = polar(phase), v = crossp(Z, u);
            block(c + u * (rad * .854) + Z * .065, u * (rad * .207), v * rad * .076, Z * .042,
                  k % 4 ? chip(k + 791 * i) : milk);
            if (k % 2 == 0)
                block(c + u * (rad * .481) + Z * .042, u * (rad * .535), v * .028, Z * .019,
                      k % 8 ? brass : gold);
        }
    }
    // The lead collar lingers in the near view. The faster final extension
    // happens along the sightline of the overhead camera.
    float winding = passage(t);
    spire(west, 9.95, .784, 16, 0, winding);
    spire(middle, 9.78333, .631, 12, 1, winding - .38);
    spire(middle, 9.78333, .344, 8, 3, winding - .38);
    spire(east, 5.5, .29, 7, 2, t - .74);
    web(t);
    shelter(P{-3.807, .238, 0}, 1.016, 4, t - .81);
    shelter(P{-4.266, -1.521, 0}, .583, 2.78, t - 1.14);
    shelter(P{-3.142, -2.432, 0}, .477, 2.11, t - 1.44);
    ship(t);
}
} // namespace Rodia
