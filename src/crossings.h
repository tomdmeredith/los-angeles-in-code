#pragma once
// Edit units are 24 fps. The source is a continuous shutter clock, not a
// second film. The bass, joint and instrument timings keep their own clocks.
namespace Relay {
struct Sample {
    float pose, progress;
    int south;
};
struct Segment {
    int first, last;
    float in, out;
    int south = 0;
};
constexpr Segment spine[] = {{0, 51, 0, 51},        {51, 96, 51, 102},       {96, 328, 102, 334},
                             {328, 395, 348, 421},  {395, 450, 422, 482},    {450, 549, 487, 593},
                             {549, 647, 595, 695},  {647, 741, 695, 788},    {741, 815, 788, 877},
                             {815, 904, 0, 0, 1},   {904, 956, 898, 956},    {956, 1128, 956, 1151},
                             {1128, 1209, 0, 0, 2}, {1209, 1260, 1201, 1259}};
Sample sample(float x) {
    auto read = [&](Segment part) {
        float u = (x - part.first) / (part.last - part.first);
        float j = part.in + (part.out - part.in) * u;
        // Begin and end at the recorded rate. Save six frames mostly
        // under the fan of seating. Ease out of the move into the gallery.
        if (part.first == 51)
            j = x + 6 * ramp(.028, .741, u);
        if (part.first == 96) {
            // The map rises faster in the middle. Catch the light as it leaves
            // the bowl, ease and carry it into the civic grid.
            j = x + 6 + 9 * ramp(120, 180, x) - 15 * ramp(180, 232, x) + 6 * ramp(239, 311, x);
        }
        return Sample{j, u, part.south};
    };
    for (auto part : spine)
        if (x < part.last)
            return read(part);
    return {x, 0, 0};
}
// Simplified LA rail corridors in the production tangent plane. The branch
// across Watts is a graphic handoff, not a through passenger service.
// TIGERweb Transportation 9, features 72798 59542 75731, then 75728
// 75730 58731. The last westward handoff lands at our folded working berth.
const P line1[] = {{13.61, -5.68, 0},  {13.38, -6.19, 0},    {12.89, -6.96, 0},  {12.42, -7.63, 0},
                   {14.46, -8.81, 0},  {14.48, -9.51, 0},    {14.46, -12.32, 0}, {14.45, -13.09, 0},
                   {14.47, -17.63, 0}, {14.665, -17.926f, 0}};
const P line2[] = {{14.7, -18.01, 0},  {15.95, -18.16, 0}, {17., -25.65, 0},   {16.85, -26.25, 0},
                   {16.77, -27.28, 0}, {14.91, -33.24, 0}, {14.33, -35.27, 0}, {13.58, -36.23, 0},
                   {11.43, -36.82, 0}, {10.96, -36.94, 0}, {10.81, -37.43, 0}, {10.94, -37.99, 0},
                   {11.41, -38.36, 0}};
struct Path {
    vector<P> v;
    vector<float> s;
    float length = 0;
    template <size_t N> Path(const P (&q)[N]) {
        for (auto p : q) {
            if (!v.empty())
                length += simd_length(p - v.back());
            v.push_back(p);
            s.push_back(length);
        }
    }
    P along(float t) const {
        t = sat(t) * length;
        int i = clamp(int(upper_bound(s.begin(), s.end(), t) - s.begin()), 1, int(v.size() - 1));
        return mixp(v[i - 1], v[i], (t - s[i - 1]) / (s[i] - s[i - 1]));
    }
};
float progress(float t) {
    return .30f * t + .70f * ease(t);
}
void crossing(Sample cut, float t) {
    static const Path aLine(line1), freight(line2);
    bool south = cut.south == 2;
    const auto &line = south ? freight : aLine;
    float u = cut.progress, k = progress(u);
    // The camera rides the long chord, the light takes surveyed bends.
    // Keep the dots on the near half of the road until they reach their mark.
    float head = .009f + .976f * u + (south ? .06f : .046f) * ramp(.47f, .86f, u);
    float lead = progress(min(head, 1.f));
    if (south)
        lead = lerp1(lead, 1.f, ramp(1167, 1194, displayGate));
    P dot = groundAlong(line.along(lead));
    float bow = sinf(u * PI);
    float settling = ramp(.604f, 1, u);
    P c = mixp(line.v.front(), line.v.back(), k);
    c.x += south ? 3.069f * sinf(k * PI) : -.492f * sinf(2 * k * PI);
    c.z = groundAlong(c).z + .067f;
    // Ease the camera toward the route before descending to the model.
    float track = south ? .64f * ramp(.42f, .74f, u) : .89f * ramp(.36f, .72f, u);
    auto sight = [&](float v) { return line.along(lead + v); };
    P axis = (sight(-.067f) + 2.f * sight(0) + sight(.067f)) * .25f;
    c = mixp(c, axis + Z * (dot.z + .055f), track);
    float height = south ? 4.244f + 6.986f * bow : 3.863f + 3.359f * bow;
    float pitch = (south ? .597f : .571f) + (south ? .372f : .305f) * bow;
    float az = PI + (south ? -.109f + .139f * bow - .621f * ramp(.46f, 1, u)
                           : .146f - .163f * bow + .117f * settling);
    float lens = 1.477f - .198f * bow;
    float stop = .022f;
    if (south) {
        dot = mixp(dot, portDatum + kh * SpanLens::at(displayGate).p, ramp(1181, 1198, displayGate));
        c = mixp(c, dot + Z * .028f, .36f * ramp(1176, 1191, displayGate));
        auto lensing = SpanLens::survey(displayGate, c, height, az, pitch, lens, stop);
        height = lensing.range;
        c = lensing.p;
        az = lensing.az;
        pitch = lensing.pitch;
        lens = lensing.lens;
        stop = lensing.stop;
    } else {
        c = mixp(c, floorAt(wat) + P{-.015f, .039f, .006f}, settling * settling);
        height = lerp1(height, .81f, settling);
        pitch = lerp1(pitch, .455f, settling);
    }
    P eye = c + (polar(az - PI * .5f) * cosf(pitch) + Z * sinf(pitch)) * height;
    float align = south ? ramp(.82f, 1.f, u) : 0;
    plate(t, c, height * 1.54f);
    cam(eye, c, lens, 0, stop,
        south ? (.003f + .012f * bow) * (1 - ramp(1170, 1209, displayGate)) : .009f + .055f * settling);
    a.atmo = Q{3.11f, .51f, .014f, 5.f} + align * Q{.18f, .07f, .007f, 0.f};
    a.par.x = lerp1(min(.011f, height * .008f), .019f, align);
    float live = (.15f + .85f * ramp(.0f, .118f, u)) *
                 (1 - (south ? 1.f : .141f) * ramp(south ? .853f : .924f, 1, u));
    if (south)
        live *= 1 - ramp(1187, 1198, displayGate);
    a.lamp = dot + Z * .321;
    a.light.x = .296f * live;
    a.points.y = dot.x;
    a.points.z = dot.y;
    a.boulevard[45] = {dot.x, dot.y, live,
                       south ? 1.31f - 1.235f * ramp(.605f, .878f, u) : 1.f - .844f * settling};
    // These small pieces sit flush behind the pulse. No strip of dark
    // metal or grey train arrives at the destination before the light.
    int count = south ? 159 : 107;
    for (int i = 0; i < count; i++) {
        float l = float(i) / count, h = float(i + 1) / count;
        float age = (lead - (l + h) * .5f) * count;
        if (age < -3.9f || age > 20.1f)
            continue;
        P p = groundAlong(line.along(l)), q = groundAlong(line.along(h));
        float span = simd_length(q - p);
        if (span < .001f)
            continue;
        P dir = (q - p) / span, side = unit(crossp(dir, Z)), up = unit(crossp(side, dir));
        float close = 1 - ramp(south ? .62f : .648f, south ? .725f : .9f, u);
        float size =
            (south ? .84f : .78f) * close * ramp(-3.9, -1.1, age) * (1 - ramp(1.9, 9.2, age)) * live;
        if (size < .0021f)
            continue;
        float tilt = .423f * (ramp(-3.8, -.33, age) - ramp(-.33, 2.54, age));
        P tangent = dir * cosf(tilt) + up * sinf(tilt), norm = up * cosf(tilt) - dir * sinf(tilt);
        P pin = p + dir * (.056f * span) + up * (.014f * size);
        P shoe = pin + tangent * (span * .432f);
        Mat amber = {{.932, .407, .069}, .68, .273, .59f + 3.33f * expf(-.182f * age * age)};
        block(shoe, tangent * (span * .86f), side * (.092f * size), norm * (.017f * size), amber);
    }
}
// Carry the map lens to the actual blue hub. Distances interpolate in
// stops, so each frame removes a similar fraction of the remaining ground.
float dolly(float x) {
    constexpr float f[] = {850, 860, 870, 880, 890, 900, 910, 920, 930};
    constexpr float d[] = {7.06, 6.36, 3.26, .992, .241, .054, .0167, .0103, .0092};
    int i = 0;
    while (i < 7 && x > f[i + 1])
        ++i;
    float u = sat((x - f[i]) * .1f);
    auto value = [&](int k) { return logf(d[clamp(k, 0, 8)]); };
    float b = value(i), c = value(i + 1);
    return expf(lerp1(b, c, ease(u)) +
                .5f * u * (1 - u) * ((c - value(i - 1)) * (1 - u) - (value(i + 2) - b) * u));
}
void enter(float x, float t, int pass) {
    P base = floorAt(wat) + Z * .0026f;
    P jewel = {0, -3.221f, .566f};
    P pin = base + kw * jewel;
    float u = sat((x - 815.f) / 77.f);

    // Brake the last bend while the camera is still high enough to see
    // the lot. The light stays on the rail, the dolly cuts its corner.
    auto arrival = [](float f) {
        float z = sat((f - 815.f) / 77.f);
        float mark = progress(sat(.009f + .976f * z + .046f * ramp(.47f, .86f, z)));
        return lerp1(mark, 1.f, ramp(863, 889, f));
    };
    float lead = arrival(x);
    static const Path road(line1);
    P dot = groundAlong(road.along(lead));
    float approaching = ramp(855, 876, x), land = ramp(881, 891, x);
    dot = mixp(dot, pin, land);
    float dist = dolly(x);
    float pitch = lerp1(.838f, .398f, ramp(851, 911, x)),
          az = lerp1(PI - .008f, 3.42f, ramp(852, 904, x));
    float fov = lerp1(1.28f, 1.60f, ramp(850, 914, x)), iris = lerp1(.022f, .048f, ramp(887, 914, x));
    float roll = lerp1(.005f, .046f, ramp(851, 904, x));
    P forward =
        (road.along(arrival(x - 2.4f)) + 2.f * road.along(lead) + road.along(arrival(x + 2.4f))) * .25f;
    forward.z = dot.z;
    P aim = mixp(forward, pin, land) + Z * (dist * .016f);
    aim = mixp(aim, pin, .471f * ramp(869, 885, x) * (1 - ramp(886, 898, x)));
    // Finish in the calibrated camera of the mechanical detail.
    float w = ramp(898, 922, x);
    Cam last = {};
    if (w > 0) {
        a.misc.w = 0;
        take((898 + (x - 904) * 58 / 52) / 24);
        last = a;
        a = {};
        a.misc = {t, 1, 100, 0};
        P target = base + kw * (last.eye + last.f * last.par.y);
        aim = mixp(aim, target, w);
        dist = expf(lerp1(logf(dist), logf(kw * last.par.y), w));
        pitch = lerp1(pitch, asinf(-last.f.z), w);
        az = lerp1(az, PI + atan2f(last.f.x, -last.f.y), w);
        roll = lerp1(roll, atan2f(last.r.z * 16 / 9, last.u.z), w);
        fov = lerp1(fov, simd_length(last.r), w);
        iris = lerp1(iris, last.par.z, w);
    }
    bool local = pass == 1 || x >= 899;
    float proximity = ramp(885, 899, x);
    if (!local) {
        crossing({0, u, 1}, t);
        if (x <= 855)
            return;
        aim = mixp(a.eye + a.f * a.par.y, aim, approaching);
        dist = lerp1(a.par.y, dist, approaching);
        pitch = lerp1(asinf(-a.f.z), pitch, approaching);
        az = lerp1(PI + atan2f(a.f.x, -a.f.y), az, approaching);
        roll = lerp1(atan2f(a.r.z * 16 / 9, a.u.z), roll, approaching);
        fov = lerp1(simd_length(a.r), fov, approaching);
        a.boulevard[45] = Q{dot.x, dot.y, 1 - .92f * proximity,
                            lerp1(a.boulevard[45].w, .144f * dist, ramp(861, 884, x))};
        a.points.y = dot.x;
        a.points.z = dot.y;
        a.light.x *= 1 - ramp(864, 884, x);
        a.lamp = dot + Z * .321;
        a.par.x = min(.011f, dist * .0071f);
    } else {
        a.misc.w = 0;
        WattsLens::local();
        aim = (aim - base) / kw;
        dist /= kw;
        a.lamp = aim + P{.36f, -.383f, .294f};
        a.light.x = .384f;
        a.points.z = x / 24;
        a.par.x = .019f;
    }
    P right = {cosf(az), sinf(az), 0};
    a.f = {-sinf(az) * cosf(pitch), cosf(az) * cosf(pitch), -sinf(pitch)};
    P up = crossp(right, a.f);
    a.eye = aim - a.f * dist;
    a.r = (right * cosf(roll) + up * sinf(roll)) * fov;
    a.u = (up * cosf(roll) - right * sinf(roll)) * (fov * 16 / 9);
    a.par.y = dist;
    a.par.z = iris;
}
} // namespace Relay
