// Small street models on the city plate. All post heads are dimensioned
// relative to the matching Lalux 11 and CD814 photographs in the BSL index.
struct Paving {
    float ax, ay, bx, by, cx, cy, band;
};
struct CurbLight {
    float x, y, yaw, arm, begin, composite;
};
#include "neighborhood.h"
void lanes() {
    // Shared vertices at local street corners and full-width T junctions.
    static vector<V> faces;
    if (faces.empty()) {
        // The old curb and the full width of the walk shared one white
        // highlight. Keep the reveal narrow. Sink the asphalt below the
        // pavement and turn the little curb casting down into the gutter.
        Mat surface[] = {{{.061, .072, .078}, .153, .654, 0, 15},
                         {{.113, .128, .126}, .197, .57, 0, 15},
                         {{.382, .307, .225}, .172, .532, 0, 16},
                         {{.254, .216, .172}, .105, .633, 0, 15}};
        size_t first = vs.size();
        for (auto r : district().pavement) {
            int i = int(r.band);
            if (i < 0 || i > 3)
                exit(29);
            P corners[] = {inlay(P{r.ax, r.ay, 0}), inlay(P{r.bx, r.by, 0}), inlay(P{r.cx, r.cy, 0})};
            P normal = crossp(corners[1] - corners[0], corners[2] - corners[0]);
            float winding = normal.z < 0 ? -1.f : 1.f;
            normal = abs(normal.z) < 1.e-11f ? Z : unit(normal) * (normal.z < 0 ? -1.f : 1.f);
            for (P p : corners) {
                // The same wash crosses adjacent triangles and the corner returns.
                float x = p.x - focus.x, y = p.y - focus.y;
                float mottling = .13f * sinf(x * 87 + y * 39) + .07f * sinf(y * 121 - x * 26);
                float height = i < 2 ? .000216f : i == 2 ? .00049f : .000457f;
                vertex(p + Z * height, normal, scale(surface[i], 1 + mottling));
            }
            if (i == 2 && hypotf(r.ax - focus.x, r.ay - focus.y) < .335f) {
                for (int k = 0; k < 3; k++) {
                    P p = corners[k], q = corners[(k + 1) % 3], d = q - p;
                    if (simd_length_squared(d) < 1.e-12)
                        continue;
                    P n = unit(crossp(d, Z)) * winding;
                    Mat lip = scale(surface[1], .732);
                    // Only the exposed sides show. The strip sits proud of both
                    // the walk and the gutter, including the curved returns.
                    P high = Z * .00049f, low = Z * .00008f;
                    for (P pt : {p + low, q + low, q + high, p + low, q + high, p + high})
                        vertex(pt, n, lip);
                }
            }
        }
        faces.assign(vs.begin() + first, vs.end());
        vs.resize(first);
    }
    size_t k = vs.size(), n = ids.size();
    vs.insert(vs.end(), faces.begin(), faces.end());
    ids.resize(n + faces.size());
    for (int i = 0; i < faces.size(); i++)
        ids[n + i] = uint32_t(k + i);
}
constexpr float houseScale = .00590f, lensScale = houseScale / .0108f;
const P lightPost = {-1.918, -6.198, 0};
P curbPoint(Group s) {
    return inlay(P{s.x, s.y, 0} +
                 (polar(s.angle) * lightPost.x + crossp(Z, polar(s.angle)) * lightPost.y) *
                     s.modelScale) +
           Z * .000457;
}
constexpr float pupil = 3.891;
P streetLamp() {
    return curbPoint({focus.x, focus.y, .199, 0, 0, houseScale}) + Z * (pupil * houseScale);
}
const Mat cast = {{.312, .293, .255}, .172, .592}, socket = {{.048, .128, .105}, .574, .301};
// A fluted shaft nests inside the cast plinth. The lip of the socket
// turns as the stepped opal diffuser rises. Last to seat is the tip.
void lalux(P foot, float age, float power, bool close) {
    int n = close ? 32 : 12;
    float base = ramp(0, .37, age), rise = contact(age - .233, .927, .013), fit = ramp(.909, 1.273, age);
    if (base <= .0001f)
        return;
    P heel = foot - Z * (.541f * (1 - base));
    tube(heel - Z * .076, heel + Z * .083, .305, cast, n, .287);
    tube(heel + Z * .08, heel + Z * .316, .269, scale(cast, .75), n, .256);
    tube(heel + Z * .303, heel + Z * .362, .278, cast, n, .231);
    tube(heel + Z * .348, heel + Z * .519, .231, cast, n, .119);
    if (close) {
        for (int j = 0; j < 16; j++) {
            P d = polar(tau * j / 16);
            tube(heel + d * .224 + Z * .355, heel + d * .137 + Z * .486, .031, cast, 7, .013);
            sphere(heel + d * .261 + Z * .191, .038, scale(cast, .81), 8, P{1, 1, 1.69});
        }
        for (float q : {.098f, .29f, .492f})
            tube(heel + Z * q, heel + Z * (q + .026), q < .4 ? .274 : .165, cast, n);
    }
    P low = heel + Z * .505, high = low + Z * (.023 + 2.857 * rise);
    tube(low, high, .141, cast, n, .099);
    if (close) {
        for (int k = 0; k < 16; k++) {
            P d = polar(k * tau / 16.);
            tube(low + d * .136, high + d * .096, .019, scale(cast, .733), 6, .012);
        }
    }
    tube(high - Z * .023, high + Z * .036, .109, cast, n, .136);
    tube(high + Z * .034, high + Z * .191, .117, scale(cast, .776), n, .157);
    tube(high + Z * .174, high + Z * .224, .161, cast, n, .133);
    tube(high + Z * .222, high + Z * .267, .134, socket, n, .122);
    if (close) {
        Mat rubbed = {{.427, .301, .164}, .608, .341, 0, 211};
        // Flutes die into a turned throat. Twelve cast ribs support the
        // retaining ring as the socket turns and the opal is lifted.
        for (int k = 0; k < 12; k++) {
            P d = polar(k * tau / 12), tangent = crossp(Z, d);
            P p = high + d * .116 + Z * .049;
            block(p + d * .018 + Z * .058, tangent * .021, d * .028 + Z * .116,
                  crossp(tangent, d * .028 + Z * .116) * .123, cast);
        }
        for (float z : {.047f, .162f, .205f}) {
            float r = z < .05 ? .128f : .161f;
            tube(high + Z * z, high + Z * (z + .012), r, rubbed, 32, r + .005);
            tube(high + Z * (z + .012), high + Z * (z + .018), r + .005, scale(cast, .529), 32, r);
        }
        for (int k = 0; k < 4; k++) {
            P d = polar(k * PI * .5 + .972 * fit);
            P seat = high + d * .136 + Z * .244;
            block(seat, crossp(Z, d) * .049, Z * .049, d * .034, socket);
            tube(seat + d * .015, seat + d * .026, .016, rubbed, 8, .014);
        }
    }
    if (fit <= .002f)
        return;
    P seat = high + Z * .257;
    if (close) {
        tube(seat - Z * .005, seat + Z * (fit * .017), .133, scale(socket, 1.34), 32, .145);
        tube(seat + Z * (fit * .017), seat + Z * (fit * .029), .145, scale(cast, .893), 32, .14);
    }
    Mat opal = {{.944, .705, .448}, .083, .287, .023f + power};
    if (close)
        opal.k = 221;
    // Pear profile, no hanging cage. The shallow courses at the crown
    // read through the dusk before the warm-white source takes over.
    const float z[] = {0, .048, .137, .279, .359, .416, .454, .482, .506, .529, .545};
    const float w[] = {.119, .143, .176, .207, .206, .177, .126, .094, .064, .041, .012};
    for (int j = 0; j < 10; j++) {
        size_t glass = vs.size();
        tube(seat + Z * (z[j] * fit), seat + Z * (z[j + 1] * fit), w[j], j == 9 ? socket : opal, n,
             w[j + 1], j == 9);
        if (close && j < 9) {
            // Share the meridian normals across the belly. The applied
            // moulding rings keep their own crisp arrises.
            for (int i = 0; i <= n; i++)
                for (int end = 0; end < 2; end++) {
                    auto &v = vs[glass + i * 2 + end];
                    int t = j + end, l = max(t - 1, 0), r = min(t + 1, 9);
                    P radial = unit(P{v.p.x - seat.x, v.p.y - seat.y, 0});
                    v.n = unit(radial * ((z[r] - z[l]) * fit) - Z * (w[r] - w[l]));
                }
        }
        if (close && j >= 5 && j < 9)
            tube(seat + Z * (z[j + 1] - .01) * fit, seat + Z * (z[j + 1] * fit), w[j + 1] + .016,
                 scale(opal, .796), n, w[j + 1] + .009, false);
    }
}
void localLights(float day) {
    // The optical axis has cleared all the neighboring curbs by the time
    // the last wall reaches its stop. Leave the miniature in isolation for the pullback.
    if (day < 73.68f || day > 85.07f)
        return;
    const auto &lamps = district().lamps;
    if (lamps.size() > 48)
        exit(32);
    int count = 0;
    for (auto r : lamps) {
        float age = day - r.begin;
        if (age <= 0)
            continue;
        P foot = inlay(P{r.x, r.y, 0}) + Z * .000457;
        float on = ramp(1.267, 1.51, age);
        P head = Z * pupil;
        size_t first = vs.size();
        if (r.arm < .5f)
            lalux(O, age, on * 8.5f, false);
        else {
            float up = contact(age, .96, .016), arc = ramp(.711, 1.221, age);
            P top = Z * (.11 + 5.48 * up);
            tube(-Z * .139, top, .122, cast, 8, .061);
            tube(-Z * .087, Z * (.924 * up + .01), .221, cast, 8, .114);
            P ex = polar(r.yaw), p = top;
            for (int k = 1; k <= 9; k++) {
                float u = arc * k / 9.f;
                P q = top + ex * (1.195 * u) + Z * (.774 * u - .468 * u * u);
                if (u > .001)
                    tube(p, q, .038, scale(cast, .89), 8);
                p = q;
            }
            float fit = ramp(.939, 1.262, age);
            head = p - Z * (.182 * fit);
            if (fit > .003) {
                tube(p - Z * (.137 * fit), p, .188 * fit, cast, 12, .066 * fit);
                sphere(head, .149 * fit, {{.946, .699, .441}, .12, .286, .03f + on * 7.3f}, 12,
                       P{1, 1, 1.15});
            }
        }
        float scale = .00636f;
        for (; first < vs.size(); first++)
            vs[first].p = foot + vs[first].p * scale;
        if (on > .001) {
            P l = foot + head * scale;
            a.boulevard[count++] = {l.x, l.y, l.z, on};
        }
    }
    a.points.x = count;
}
