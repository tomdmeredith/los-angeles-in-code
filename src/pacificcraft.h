// The models use planed fir. Run the grain along the cut even as a
// telescoping member changes length. The arrises are eased, the ends square.
namespace finish {
const Mat iron = {{.103, .144, .147}, .538, .415}, washer = {{.385, .244, .115}, .741, .286, 0, 211};
void scantling(P p, P run, P across, P deep, Mat m) {
    if (simd_length_squared(run) < .0000001f)
        return;
    P a = across * .5, b = deep * .5, end = run * .5;
    P section[] = {a + b * .81,  a * .81 + b,  -a * .81 + b, -a + b * .81,
                   -a - b * .81, -a * .81 - b, a * .81 - b,  a - b * .81};
    for (int k = 0; k < 8; k++) {
        P left = p + section[k], right = p + section[(k + 1) % 8];
        quad(left - end, right - end, right + end, left + end, k % 2 ? m : scale(m, 1.074f));
    }
    for (int s : {-1, 1}) {
        P next = p + end * s;
        uint32_t first = vs.size();
        for (auto q : section) {
            vertex(next + q, unit(run) * s, scale(m, .72f));
            vs.back().dist = {simd_dot(unit(across), q), simd_dot(unit(deep), q), 0, -1};
        }
        for (int k = 1; k < 7; k++)
            ids.insert(ids.end(), {first, first + k, first + k + 1});
    }
}
void timber(P p, P tip, float wide, float deep, Mat m, P axis) {
    if (simd_length_squared(tip - p) < .0000001f)
        return;
    P side = unit(crossp(tip - p, axis));
    scantling((tip + p) * .5, tip - p, side * wide, axis * deep, m);
}
// Square-shouldered mortises are locked with darker hardwood pins.
// The exterior lip of each peg catches a little of the raking light.
void peg(P center, P face, float size = .023f) {
    const Mat oak = {{.381, .161, .054}, .123, .477, 0, 3};
    tube(center - face * .005, center + face * .002, size * 1.15, scale(oak, .42), 12);
    tube(center + face * .002, center + face * .009, size, oak, 12, size * .846);
}
// Two cheeks hold a cross pin just above the header. A short plate
// folds over its front edge. The nut is always on the accessible side.
void saddle(P p, P axis, P out, float span) {
    const Mat boot = scale(iron, 1.38);
    for (int k : {-1, 1}) {
        P cheek = p + axis * (span * k);
        block(cheek - Z * .066, axis * .019, out * .121, Z * .153, boot);
        tube(cheek - axis * .01, cheek + axis * .01, .061, boot, 14);
        P pivot = cheek + axis * (k * .011);
        tube(pivot, pivot + axis * (k * .012), .043, washer, 12);
        tube(pivot + axis * (k * .012), pivot + axis * (k * .022), .029, iron, 6, .024);
    }
    P lip = p + out * .069 - Z * .099;
    block(lip, axis * (2 * span + .021), out * .022, Z * .097, iron);
    tube(lip + out * .011, lip + out * .021, .022, washer, 8, .018);
    tube(p - axis * span, p + axis * span, .038, washer, 12);
}
} // namespace finish
