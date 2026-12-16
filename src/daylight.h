// One equinoctial arc, defined in east, north, up. The clock compresses
// hours during travel, lingers over the port and runs again at sundown.
// Monotone cubic Hermite segments make shadow motion continuous.
float hourAngle(float seconds) {
    constexpr float time[] = {0, 8, 16, 25, 36, 45, 53, 65, 73, 77, 78.33, 81.8, 88, 98, 107};
    constexpr float hour[] = {-73, -69, -59, -46, 12, 44, 59, 69, 80, 86.35, 90, 99, 101.5, 105.5, 107};
    constexpr int n = sizeof(time) / sizeof(float);
    auto slope = [&](int k) { return (hour[k + 1] - hour[k]) / (time[k + 1] - time[k]); };
    auto tangent = [&](int k) {
        if (k == 0 || k == n - 1)
            return 0.f;
        float l = slope(k - 1), r = slope(k);
        return 2 * l * r / (l + r);
    };
    int j = 0;
    while (j < n - 2 && seconds > time[j + 1])
        j++;
    float d = time[j + 1] - time[j], u = sat((seconds - time[j]) / d);
    return (hour[j] + (hour[j + 1] - hour[j]) * ease(u) +
            d * u * (1 - u) * ((1 - u) * tangent(j) - u * tangent(j + 1))) *
           PI / 180;
}
void lightLosAngeles(float time) {
    float phi = 34.05f * PI / 180, ang = hourAngle(time);
    P axis = {-sinf(ang), -sinf(phi) * cosf(ang), cosf(phi) * cosf(ang)};
    // East is -Y on the Coliseum close model. Pier X points inland (NE).
    if (a.misc.w == 0 && time < 10)
        axis = {axis.y, -axis.x, axis.z};
    if (a.misc.w == 3)
        axis = {simd_dot(axis, beachAxis), simd_dot(axis, across), axis.z};
    a.day = {axis.x, axis.y, axis.z, time};
    // Near sunset the direct source falls away and the luminous western
    // sky becomes a broad, elevated key. Keep the disk on the true arc.
    if (axis.z < .046f) {
        // Feather the last direct rays into a low grazing source.
        // Only lift the fill after the geometric disk has set.
        float h = max(axis.z, 0.f), q = h / .046f;
        axis.z = .023f * (1 + q * q) + .261f * ramp(0.f, .103f, -axis.z);
    }
    sun(axis, a.center, a.par.w);
}
