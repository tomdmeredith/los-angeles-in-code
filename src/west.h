// x along the deck to Terminal Island, y toward the approaching camera.
// Use the same yaw, pitch, iris and object-space dolly on the relief.
namespace SpanLens {
const P mid = {3.87, -11.89, 0};
P point(float x, float y, float z) {
    return mid + polar(-.164f) * x + polar(PI * .5f - .164f) * y + Z * z;
}
struct Shot {
    P p;
    float range, az, pitch, lens, stop;
};
Shot at(float g) {
    float u = sat((g - 1209.f) / 81.f);
    float pull = .54f * u + .46f * ramp(1212.f, 1291.f, g);
    float climb = ramp(1214, 1287, g);
    float time = Breakwater::weave(g);
    float deck = Breakwater::channel::carrier(time);
    float peak = deck + .466f + contact(time + .183f, 1.99f, .01f) * 2.449f;
    P midDeck = point(.021, .44, (deck + .811f) * .717f);
    P pin = point(-3.934, .463, (peak - .267f) * .717f);
    P target = mixp(midDeck, pin, climb);
    float yaw = lerp1(2.315, 2.111, ramp(1231, 1299, g));
    float pitch = lerp1(.339, .104, ramp(1211, 1288, g));
    float lens = lerp1(1.763, 1.924, pull);
    float dist = expf(lerp1(logf(12.445f), logf(1.58f), pull));
    return {target, dist, yaw, pitch, lens, lerp1(.013, .021, pull)};
}
Shot survey(float g, P target, float distance, float yaw, float pitch, float lens, float iris) {
    float settle = ramp(1173, 1197, g);
    Shot s = at(g);
    float k = sat((g - 1167.f) / 42.f);
    float end = kh * s.range;
    // Match the logarithmic dolly velocity of the close lens at 1209.
    float h = expf(lerp1(logf(distance), logf(end), ease(k)) +
                   logf(12.445f / 1.58f) * (.54f * 42.f / 81.f) * k * k * (1 - k));
    float finish = ramp(1167, 1209, g);
    return {mixp(target, portDatum + kh * s.p, settle),
            h,
            lerp1(yaw, s.az, finish),
            lerp1(pitch, s.pitch, finish),
            lerp1(lens, s.lens, finish),
            lerp1(iris, s.stop, finish)};
}
P dir(Shot s) {
    return polar(s.az + PI * .5f) * cosf(s.pitch) - Z * sinf(s.pitch);
}
} // namespace SpanLens
