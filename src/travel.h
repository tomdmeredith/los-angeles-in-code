// A nodal point and a displacement. Interpolate distance in octaves and
// direction on the sphere, independently of framing and follow focus.
struct View {
    P p, d;
    float lens, iris, roll;
    float focus = 0;
    void expose() const { cam(p + d, p, lens, focus, iris, roll); }
};
float lerp1(float x, float y, float t) {
    return x + (y - x) * t;
}
float expMix(float x, float y, float t) {
    return x * expf(logf(y / x) * t);
}
View swing(View x, View y, float k, float lead = -1, float climb = 0) {
    if (k == 0)
        return x;
    if (k == 1)
        return y;
    float l = simd_length(x.d), r = simd_length(y.d);
    float az = atan2f(x.d.x, -x.d.y);
    az += k * remainderf(atan2f(y.d.x, -y.d.y) - az, tau);
    float tilt = lerp1(asinf(x.d.z / l), asinf(y.d.z / r), k);
    float dist = expMix(l, r, k);
    P d =
        polar(az - PI * .5) * (dist * cosf(tilt)) + Z * (dist * sinf(tilt) + climb * (4 * k * (1 - k)));
    return {mixp(x.p, y.p, lead < 0 ? k : lead),
            d,
            lerp1(x.lens, y.lens, k),
            lerp1(x.iris, y.iris, k),
            lerp1(x.roll, y.roll, k),
            simd_length(d) * lerp1(x.focus > 0 ? x.focus / l : 1, y.focus > 0 ? y.focus / r : 1, k)};
}
