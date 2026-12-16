#pragma once
namespace PacificPass {
// x is the display shutter in frames. Keep contact with the trailer on
// the recorded bass hit. Save time in the aisle and the crossing so
// the rising axle and spokes can open into the original twilight.
float time(float x) {
    return x + 12.f * ramp(1647, 1704, x) + 16.f * ramp(1674, 1804, x) - 28.f * ramp(1898, 2038, x);
}

// Eye and focus are in berth units. Azimuth and dip are degrees
// from the quay axis and the horizontal, respectively.
struct Mark {
    float f, x, y, z, az, down, depth;
};
void lens(float gate) {
    // Allow clearance for the hanging cars while the rim closes.
    if (gate > 1949 && gate < 2048) {
        float cover = 1 - .056f * ramp(1949, 1991, gate) * (1 - ramp(2009, 2048, gate));
        a.r *= cover;
        a.u *= cover;
    }
    if (gate <= 1628 || gate >= 1808)
        return;
    // Swing past the cab, skim the container and follow the open aisle
    // beneath the crane. Start the climb as the last legs leave the frame.
    // The last mark supplies the exit tangent into the South Bay flight.
    static constexpr Mark keys[] = {{1616, -1.942, -1.946, .458, 59.4, -11.2, 1.10},
                                    {1628, -1.970, -2.105, .579, 51.2, -4.6, 1.10},
                                    {1638, -1.994, -2.477, .783, 41.6, 3.6, 1.23},
                                    {1648, -2.149, -2.999, .929, 35.3, 13.18, 1.268},
                                    {1658, -2.453, -3.333, 1.013, 26.3, 18.91, 1.012},
                                    {1667, -2.682, -3.406, 1.076, 15.7, 20.64, .816},
                                    {1674, -2.785, -3.343, 1.124, 7.5, 18.44, .773},
                                    {1683, -2.826, -3.003, 1.218, 1.7, 11.66, .897},
                                    {1691, -2.818, -2.218, 1.331, .31, 7.46, 1.69},
                                    {1703, -2.812, .281, 1.572, 1.3, 6.88, 3.55},
                                    {1714, -2.989, 3.733, 2.278, 6.6, 9.78, 5.7},
                                    {1724, -3.771, 7.436, 3.754, 14.1, 14.62, 9.934},
                                    {1735, -5.538, 10.759, 6.352, 22.3, 19.13, 16.01},
                                    {1748, -8.621, 14.735, 10.82, 29.6, 19.85, 30.85},
                                    {1760, -13.404, 21.607, 19.39, 33.5, 18.72, 63.28},
                                    {1772, -22.695, 33.712, 34.45, 34.11, 17.28, 115.65},
                                    {1784, -35.627, 51.571, 48.13, 32.43, 15.31, 176.7},
                                    {1796, -57.249, 97.17, 50.76, 26.42, 13.98, 203.81},
                                    {1808, -91.48, 202.37, 40.51, 18.0, 13.28, 165.3},
                                    {1820, -135.5, 388.65, 24.80, 9.10, 12.82, 79.5}};
    constexpr int n = sizeof(keys) / sizeof(Mark);
    int i = 1;
    while (i < n - 3 && gate > keys[i + 1].f)
        ++i;
    auto coord = [&](float Mark::*property) {
        float d = keys[i + 1].f - keys[i].f, u = (gate - keys[i].f) / d;
        auto v = [&](int j) { return keys[j].*property; };
        auto a1 = [&](int j) { return (v(j + 1) - v(j - 1)) / (keys[j + 1].f - keys[j - 1].f); };
        return lerp1(v(i), v(i + 1), ease(u)) + u * (1 - u) * d * ((1 - u) * a1(i) - u * a1(i + 1));
    };
    float t = ramp(1628, 1645, gate) * (1 - ramp(1800, 1808, gate));
    P p = intoPort(P{coord(&Mark::x), coord(&Mark::y), coord(&Mark::z)});
    float az = coord(&Mark::az) * PI / 180 + .325f, pitch = coord(&Mark::down) * PI / 180;
    P ahead = polar(PI * .5f + az) * cosf(pitch) - Z * sinf(pitch);
    float dep = coord(&Mark::depth);
    // One pose for both scales through the relief transition.
    bool basin = a.misc.w == 4;
    if (basin) {
        p = portDatum + kh * p;
        dep *= kh;
    }
    P eye = mixp(a.eye, p, t);
    float nearClip = a.par.x;
    cam(eye, eye + unit(mixp(a.f, ahead, t)), simd_length(a.r), expMix(a.par.y, dep, t), a.par.z,
        atan2f(a.r.z * 16 / 9, a.u.z) / .58f);
    a.par.x = nearClip;
}
} // namespace PacificPass
