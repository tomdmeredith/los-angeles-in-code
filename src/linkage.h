// Wire around steel and embedded bottle glass, profiled in the NPS
// Watts Towers survey. The sculpture has no mechanical fasteners.
const Mat sea = {{.019, .372, .205}, .28, .138, .157}, amberGlass = {{.97, .342, .047}, .38, .152, .09},
          oxide = {{.232, .079, .022}, .651, .341}, nickel = {{.699, .536, .261}, .727, .232},
          ink = {{.037, .075, .051}, .56, .393}, porcelain = {{.959, .84, .524}, .052, .283};
// Share the section at each bend. Separate lengths left black wedges in
// the hoop and disconnected the wire on the outside of a tight turn.
void strand(P p, P tangent, P out, float r, Mat m, int sides, P stock) {
    P y = unit(crossp(tangent, out)), x = crossp(y, tangent);
    for (int k = 0; k < sides; k++) {
        float a = tau * k / sides;
        P n = x * cosf(a) + y * sinf(a), q = stock + n * r;
        vertex(p + n * r, n, m);
        vs.back().dist = {q.x, q.y, q.z, -1};
    }
}
void bridgeSections(uint32_t a, uint32_t b, uint32_t sides) {
    for (uint32_t k = 0; k < sides; k++) {
        uint32_t l = (k + 1) % sides;
        ids.insert(ids.end(), {a + k, a + l, b + k, b + k, a + l, b + l});
    }
}
void binding(P a, P b, P n, float r, int turns, float wrap, int seed) {
    if (wrap < .001f || simd_length(b - a) < .0001f)
        return;
    P u = unit(b - a), v = unit(crossp(u, n)), w = crossp(v, u);
    float phase = tau * randf(seed), hand = (seed % 2 ? 1 : -1);
    int steps = turns * (turns == 4 ? 14 : 10);
    uint32_t sides = turns == 4 ? 6 : 5;
    // Anchor one end in the lap, take up the slack behind the travelling
    // tip, and tuck the last end into the bed. The pitch varies by hand.
    for (int i = 0; i <= steps; i++) {
        float f = min(wrap, float(i) / steps);
        float angle = phase + hand * tau * turns * f;
        P radial = w * cosf(angle) + v * sinf(angle);
        P tangent = unit(hand * crossp(u, radial) * (r * tau * turns) + b - a);
        float slack = .315f * (1 - ramp(0, .34, wrap - f)) * (1 - ramp(.78, 1, wrap));
        float tuck = .33f * (1 - ramp(0, .071, f) + ramp(.922, 1, f));
        float drift = .046f * sinf(2 * angle + phase);
        P p = mixp(a, b, f) +
              r * (radial * (1 + slack - tuck + drift) + u * (.057f * sinf(angle + f * PI)));
        uint32_t start = vs.size();
        strand(p, tangent, radial, r * .128, oxide, sides, p - a);
        if (i)
            bridgeSections(start - sides, start, sides);
        if (f >= wrap) {
            if (wrap < .985f)
                sphere(p, r * .128, oxide, 6);
            break;
        }
    }
}
// Press the same beverage glass as the wall into a hand-built mortar
// shoulder. The rolled lip stays proud while the foot rocks into place.
void bottleSeat(P p, P n, float r, float depth, int seed, float press, float hot, bool close) {
    P center = p + n * depth;
    P side = crossp(Z, n);
    float turn = randf(seed + 14) * tau;
    float lean = (1 - press) * .229f + .041f * sinf(turn);
    P axis = unit(n + Z * lean + side * (.052f * cosf(turn)));
    P base = center + axis * (r * (.146f * (1 - press) - .308f));
    Mat glass = seed % 5 == 0 ? scale(blue, 1.42) : scale(bottle, 1.24);
    glass.glow = .087f + .74f * hot;
    // The mouth of the bed is slightly eccentric, like squeezed mortar.
    P shoulder = center + axis * r * .176 + side * (.046 * r * sinf(turn));
    tube(shoulder - axis * (depth + r * .626), shoulder, r, mortar, 15, r * .887);
    punt(base, glass, scale(glass, .71), turn + .517f * press, close ? 32 : 16,
         close ? 13 + seed % 5 : 0, axis, r * 12.3f);
}
float passage(float t) {
    float s = t - .401f * clamp(t - 1.875f, 0.f, 2.333333f) + .9356665f * ramp(4.20833f, 5.927f, t);
    // Three loading strokes. The speed recovers over the lift, so we
    // arrive at the original tip reveal at exactly the original time.
    for (float time : {1.99f, 2.626f, 3.262f}) {
        float f = sat((t - time) / .557f);
        s -= .051f * sinf(PI * f) * sinf(PI * f);
    }
    return s;
}
// Bend both halves of the arch inward, then turn the glass heart.
void web(float t) {
    P center = mixp(middle, east, .567);
    auto seat = [](float z, int tag) {
        int n = tag == 1 ? 23 : 14;
        float r = tag == 1 ? .631f : .29f, angle = tag == 1 ? .21f : .42f + tau * 3 / 7;
        float v = n * (z - .083f) / ((tag == 1 ? 9.78333f : 5.5f) - .246f);
        int k = int(v);
        return mixp(rib(r, tag, k, n, angle), rib(r, tag, k + 1, n, angle), v - k);
    };
    constexpr float interval = .581f;
    for (int j = 0; j < 8; j++) {
        float age = t - (3.331f + j * .323f);
        if (age < 0)
            break;
        float u = ramp(0, .449, age), z = .474f + interval * j;
        P left = middle + seat(z, 1), right = east + seat(z, 2);
        P mid = center + Z * (z + .121);
        for (int side : {-1, 1}) {
            P p = (side < 0 ? left : right) + Z * z, last = p;
            for (int i = 1; i <= 14; i++) {
                float f = min(u, float(i) / 14);
                P q = mixp(p, mid, f) + Z * (.061 * sinf(PI * f));
                if (simd_length(q - last) > .00001) {
                    tube(last, q, .023, mortar, 7, -1, false);
                    if (i % 3 != 1)
                        inlay(last, q, Y, .024, 551 * i + 31 * j + side, 2);
                }
                last = q;
                if (f >= u)
                    break;
            }
            if (side < 0 || u < 1)
                sphere(last, .028, side > 0 ? sea : porcelain, 8);
        }
        if (age < .446)
            continue;
        float pulled = ramp(.446, .988, age);
        P bar = mid + Y * .057;
        tube(mid - Y * .026, bar + Y * .011, .034, mortar, 10);
        float f = contact(age - .519f, .569f, .063f);
        P shaft = bar + Z * (.034 + .545 * pulled);
        tube(bar, shaft, .009, oxide, 8);
        float hot = expf(-6.42f * abs(age - 1.044f));
        bottleSeat(bar, Y, .057, .019, 103 + j, f, hot, false);
        if (j == 7 || pulled < .001)
            continue;
        // Heart plan follows two hand-bent arcs. Start the rotation edge-on.
        // The upper lobe ends beneath the next crossbar and the foot is pinned.
        P normal = polar(.066f + 1.304f * f), across = unit(crossp(normal, Z));
        for (int side : {-1, 1}) {
            P last = bar + Z * .03;
            for (int k = 1; k <= 26; k++) {
                float a = PI * k / 26;
                float x = sinf(a);
                float dz =
                    (17.f - 13 * cosf(a) - 5 * cosf(2 * a) + 2 * cosf(3 * a) - cosf(4 * a)) * .0169f;
                P q = bar + Z * (.03f + dz) + across * (side * .267f * x * x * x);
                float f0 = (k - 1) / 26.f, f1 = k / 26.f;
                if (pulled <= f0)
                    break;
                P end = mixp(last, q, sat((pulled - f0) * 26));
                if (simd_length(end - last) > .00003f) {
                    tube(last, end, .027, k % 7 ? oxide : nickel, 9);
                    Mat glaze = (k % 8 == 1 || k % 8 == 2) ? porcelain : (j % 3 == 1 ? blue : sea);
                    glaze.glow += .71f * hot;
                    tube(last + normal * .018, end + normal * .018, .02, glaze, 8, -1, false);
                    if (k % 3 == 0)
                        sphere(end + normal * .024, .024, k % 6 == 0 ? nickel : glaze, 8);
                }
                if (pulled <= f1)
                    break;
                last = q;
            }
        }
        if (age > .918f) {
            P clasp = bar + Z * .402;
            float lock = .05 + .95 * ramp(.919, .991, age);
            tube(clasp - Y * .023, clasp + Y * .039, .038 * lock, mortar, 10);
            sphere(clasp + Y * .042, .032 * lock, sea, 10);
        }
    }
}

// The decorated West loops were moved here from the Center Tower by
// Rodia. The narrow center tower has a second cage inside the first.
// Pack the last lengths into their own nested hoops until we clear
// the hearts. The center's inner stage runs ahead of its casing.
// Then the West Tower takes three strokes before the loops strike home.
float upperStroke(int tag, int j, float t) {
    if (tag == 2 || j < (tag == 0 ? 11 : 12))
        return 1;
    if (tag == 0) {
        int n = j - 11;
        float t0 = 7.134f + .229f * (n / 4) + .014f * (n % 4);
        return contact(t - t0, .494f, .03f);
    }
    int n = j - 12;
    float t0 = (tag == 3 ? 6.913f : 7.119f) + .024f * n;
    return contact(t - t0, .573f, .012f);
}

// The faster inner mast runs through a flared sleeve. At each outer
// collar find the rod currently passing through it. Allow for the bends in
// the handmade rods, the wall of both tubes, and a ferrule at the tip.
void centerSleeve(const float *shell, const float *core, float *lip) {
    int k = 12;
    for (int j = 13; j <= 23; j++) {
        while (k < 22 && core[k + 1] < shell[j])
            ++k;
        float f = sat((shell[j] - core[k]) / max(.00001f, core[k + 1] - core[k]));
        auto clearance = [&](int i) {
            P right = rib(.344f, 3, i, 23, 0), left = rib(.344f, 3, i, 23, PI);
            return max(simd_length(right), simd_length(left));
        };
        float need = (1 - f) * clearance(k) + f * clearance(k + 1) + .043f + (j == 23 ? .018f : 0.f);
        float bore = min(simd_length(rib(.631f, 1, j, 23, 0)), simd_length(rib(.631f, 1, j, 23, PI)));
        lip[j] = max(0.f, need * 1.04f - bore);
    }
}
