// All the milled faces share the turning centre. Per-quad rolled
// edges would emboss the tessellation seams.
auto turningPlane(P center, P axis, P ex, P ey) {
    return [=](P a, P b, P c, P d, Mat m) {
        size_t first = vs.size();
        quad(a, b, c, d, m);
        for (size_t j = first; j < vs.size(); j++) {
            P off = vs[j].p - center;
            vs[j].dist = {simd_dot(off, ex), simd_dot(off, ey), simd_dot(off, axis), -1};
        }
    };
}
// A broached socket, from the round shoulder of the screw to the six
// flats of its well. The face and shoulder share a single turning axis.
void socketFace(P face, P axis, P ex, float size, Mat shaft, Mat soot, Mat rubber) {
    P ey = crossp(axis, ex);
    auto r = [&](float t) { return ex * cosf(t) + ey * sinf(t); };
    auto at = [&](P v, float d, float depth) { return face + (v * d - axis * depth) * size; };
    auto cut = turningPlane(face, axis, ex, ey);
    for (int k = 0; k < 6; k++) {
        float t = k * PI / 3;
        P one = r(t), two = r(t + PI / 3);
        P a = at(one, .019, 0), b = at(two, .019, 0), c = at(two, .016, .003), d = at(one, .016, .003);
        cut(a, b, c, d, shaft);
        cut(d, c, at(two, .016, .014), at(one, .016, .014), soot);
        for (int h = 0; h < 12; h++) {
            P l = at(r(t + h * PI / 36), .027, 0), n = at(r(t + (h + 1) * PI / 36), .027, 0);
            cut(l, n, mixp(a, b, (h + 1) / 12.f), mixp(a, b, h / 12.f), shaft);
        }
    }
    tube(face - axis * (.017f * size), face - axis * (.014f * size), .017f * size, rubber, 24);
}
// Stepped cast eye and removable split ring, carried by the moving ram.
void serviceEye(P center, P axis, P stem) {
    const P ex = unit(stem - axis * simd_dot(stem, axis)), ey = crossp(axis, ex);
    const Mat soot = {{.025, .018, .012}, .45, .56, 0, 212};
    const Mat rim = {{.49, .249, .074}, .86, .239, 0, 211};
    const Mat shaft = {{.18, .203, .216}, .81, .228, 0, 211};
    const Mat lap = {{.701, .55, .329}, .915, .193, 0, 211};
    const Mat coat = {{.63, .108, .021}, .178, .342, 0, 207};
    const Mat back = {{.103, .031, .009}, .42, .44, 0, 212};
    const Mat rubber = {{.009, .013, .021}, .1, .592, 0, 212};
    struct Node {
        float radius, z;
    };
    // U and V are in the original machining plane. Each chamfer has actual relief.
    auto facet = [&](Node a, Node b, Mat m, int count = 112, float start = 0, float extent = tau) {
        uint32_t prev = vs.size();
        for (int j = 0; j <= count; j++) {
            float t = start + extent * j / count;
            P radial = ex * cosf(t) + ey * sinf(t);
            P normal = unit(radial * (b.z - a.z) - axis * (b.radius - a.radius));
            for (Node n : {a, b}) {
                vertex(center + axis * n.z + radial * n.radius, normal, m);
                vs.back().dist = {n.radius * cosf(t), n.radius * sinf(t), n.z, -1};
            }
            if (j) {
                auto h = prev + 2 * j;
                ids.insert(ids.end(), {h - 2, h, h - 1, h, h + 1, h - 1});
            }
        }
    };
    auto cut = turningPlane(center, axis, ex, ey);
    auto bead = [&](float r, float z, float w, Mat m) {
        Node last{r + w, z};
        for (int k = 1; k <= 7; k++) {
            float ang = k * (PI / 7);
            Node next{r + w * cosf(ang), z + w * sinf(ang)};
            facet(last, next, m);
            last = next;
        }
    };
    facet({.083, -.064}, {.092, -.059}, back);
    facet({.092, -.059}, {.092, .055}, coat);
    facet({.092, .055}, {.091, .059}, coat);
    facet({.091, .059}, {.088, .062}, coat);
    facet({.088, .062}, {.086, .063}, rim);
    facet({.086, .063}, {.072, .063}, coat);
    facet({.072, .063}, {.069, .061}, back);
    facet({.069, .061}, {.068, .057}, soot);
    facet({.068, .057}, {.065, .057}, rubber);
    facet({.065, .057}, {.065, .076}, shaft);
    facet({.065, .076}, {.063, .079}, lap);
    facet({.063, .079}, {.061, .079}, shaft);
    facet({.061, .079}, {.060, .078}, lap);
    facet({.060, .078}, {.061, .078}, soot);
    facet({.061, .078}, {.061, .075}, soot);
    facet({.061, .075}, {.036, .075}, rim);
    // Internal circlip in the groove of the steel sleeve. Leave the
    // phosphor-bronze thrust washer visible in the split and both bores.
    const float gap = .053f, ear = .302f, clock = .87f;
    const float start = clock + ear, arc = tau - 2 * ear;
    facet({.0607, .0779}, {.056, .0779}, shaft, 112, start, arc);
    facet({.056, .0779}, {.0553, .0772}, lap, 112, start, arc);
    facet({.0553, .0772}, {.0553, .075}, soot, 112, start, arc);
    for (float sign : {-1.f, 1.f}) {
        auto radial = [&](float f) {
            float t = clock + sign * (gap + f * (ear - gap));
            return ex * cosf(t) + ey * sinf(t);
        };
        P bore = center + axis * .0779 + radial(.408f) * .05415;
        auto lip = [&](float u) {
            return .048f + .008f * ramp(.48f, 1.f, u) + .0009f * (1 - ramp(0, .22f, u));
        };
        auto at = [&](float u, float r) { return center + axis * .0779 + radial(u) * r; };
        // Project the edge of the lug onto the drilled circle. The same rays
        // describe its countersink and the dark cylindrical wall below.
        auto drill = [&](P p, P q) {
            P u = unit(p - bore), v = unit(q - bore);
            P a = bore + u * .00315, b = bore + v * .00315;
            P c = bore + v * .00255 - axis * .0006, d = bore + u * .00255 - axis * .0006;
            cut(p, q, b, a, shaft);
            cut(a, b, c, d, lap);
            cut(d, c, c - axis * .0023, d - axis * .0023, soot);
        };
        for (int k = 0; k < 12; k++) {
            float u = k / 12.f, v = (k + 1) / 12.f;
            P a = at(u, lip(u)), b = at(v, lip(v));
            P c = b - radial(v) * .0007 - axis * .0007, d = a - radial(u) * .0007 - axis * .0007;
            drill(a, b);
            drill(at(v, .0607), at(u, .0607));
            cut(a, b, c, d, lap);
            cut(d, c, c - axis * .0022, d - axis * .0022, soot);
        }
        for (float u : {0.f, 1.f}) {
            P a = at(u, lip(u)), b = at(u, .0607);
            for (int j = 0; j < 8; j++)
                drill(mixp(a, b, j / 8.f), mixp(a, b, (j + 1) / 8.f));
            if (u == 0) {
                P c = a - radial(0) * .0007 - axis * .0007;
                cut(a, b, b - axis * .0007, c, shaft);
                cut(c, b - axis * .0007, b - axis * .0029, c - axis * .0022, soot);
            }
        }
    }
    bead(.052, .075, .00064, lap);
    bead(.04, .075, .00065, soot);
    facet({.036, .075}, {.034, .073}, shaft);
    facet({.034, .073}, {.034, .07}, rubber);
    facet({.034, .07}, {.026, .07}, soot);
    facet({.026, .07}, {.026, .076}, shaft);
    facet({.026, .076}, {.030, .078}, rim);
    facet({.030, .078}, {.030, .085}, shaft);
    facet({.030, .085}, {.027, .088}, lap, 72);
    socketFace(center + axis * .088, axis, ex, 1, shaft, soot, rubber);
    for (int k = 0; k < 6; k++) {
        float t = k * PI / 3;
        auto r = [&](float t) { return ex * cosf(t) + ey * sinf(t); };
        P bolt = center + axis * .062 + r(t + .32f) * .079f;
        tube(bolt, bolt + axis * .002, .0049, soot, 24);
        tube(bolt + axis * .002, bolt + axis * .004, .0039, rim, 12, .0032);
        block(bolt + axis * .00402, r(t) * .00575, crossp(axis, r(t)) * .0008, axis * .00019, rubber);
    }
}
