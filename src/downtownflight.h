// Positions in km, local miniature time. Use a lateral dolly through the
// civic buildings. One continuous incline from street level to the relief.
void downtownFlight(float t) {
    using namespace street;
    const float h = t + 2;
    auto view = memorial::openingPose(min(t, 7.35f));
    P home = fieldPoint(view.aim), start = fieldPoint(view.eye) - home;
    float q = ramp(5.572, 9.721, t), rush = ramp(9.55, 13.106, t);
    float zoom = ramp(10.08, 14.822, t), tilt = ramp(11.30, 14.64, t);
    float gate = ramp(15.93, 17.739, h), track = ramp(17.372, 19.578, h);
    float run = ramp(18.793, 21.202, h);
    float lifting = ramp(21.043, 22.778, h), seat = ramp(19.76, 24.897, h);
    float reveal = ramp(23.673, 27.263, h), wide = ramp(23.649, 27.51, h);
    float up = ramp(27.49, 33.5, h);
    float departure = ramp(27.49, 32.84, h);
    P gateMark = hill.at(P{.006f, .042f + 3.691f * track, .851f + .866f * gate + 1.255f * track});
    P civicMark = hall.at(
        P{-.476f + .506f * seat, 0, 2.487f + 3.613f * lifting - 1.14f * (1 - ramp(20.075, 21.211, h))});
    P skyline = {13.214, -5.571, .643};
    P c = mixp(mixp(home, fieldOrigin() + Z * .041, q), mixp(gateMark, civicMark, run), rush);
    c = mixp(c, skyline, reveal);
    float base = expMix(simd_length(start), 15.667, q);
    float size = expMix(base, (5.51f + 1.318f * gate + 8.77f * track) * hill.k, zoom);
    size = expMix(size, (12.12f + 7.85f * ramp(20.903, 23.05, h)) * hall.k, run);
    // Lift away from the passing loop, clear the stepped roofs on Hill,
    // and travel towards Spring. Keep the two anchor points on their lots.
    size += .156f * powf(sinf(PI * ramp(18.16, 21.241, h)), 2.f);
    size = expMix(size, 2.391, wide);
    size = expMix(size, 4.82f, up);
    float pitch = lerp1(lerp1(asinf(start.z / simd_length(start)) * 180 / PI, 84.51, q),
                        7.33 + 29.2 * track - 18.9 * run - 8.17 * lifting + 4.2 * wide, tilt);
    float az = lerp1(atan2f(start.x, -start.y), .016, q);
    az = lerp1(az, .668 + .281 * gate - .574 * track + .432 * seat - .519 * wide, tilt);
    float bank = up + .47f * up * (1 - up) * (1 - 2 * up);
    float roll = lerp1(view.roll + .061 * sinf(PI * q), -.015 + .022 * track - .013 * lifting, tilt);
    roll = lerp1(roll, -.019, up) - .033 * sinf(PI * bank);
    if (h > 27.49f) {
        // Drive the eye itself along a bend, independent of the point of interest.
        // Keep the skyline at screen right, then let the stadium cross the nose.
        float drift = ramp(27.49, 32.13, h);
        float south = max(0.f, (h - 31.30f) / 2.20f);
        float yaw = lerp1(.288f, 3.11f, bank);
        auto approachMark = [](float when) {
            float q = ramp(28.941, 32.449, when);
            P p = mixp(dt, wat, q);
            p.x -= .73f * sinf(PI * q);
            return groundAlong(p);
        };
        P end = approachMark(31.5f) + Z * .116f +
                (polar(3.11 - PI * .5) * cosf(37.65f * PI / 180) + Z * sinf(37.65f * PI / 180)) * 4.82f;
        P eye = skyline +
                (polar(.288 - PI * .5) * cosf(pitch * PI / 180) + Z * sinf(pitch * PI / 180)) * 2.391f;
        const P entry = eye;
        eye.x += -1.837f * drift + (end.x - eye.x + 1.837f) * powf(south, 2.384f);
        eye.y += .802f * ramp(27.49f, 31.079f, h) + (end.y - eye.y - .802f) * south * south;
        eye.z = lerp1(eye.z, end.z, ramp(27.82f, 33.5f, h));
        // End the turn at the speed of the descent into Watts. The Hermite
        // correction vanishes at both ends and starts with zero slope.
        if (h > 32.70f) {
            P arrive = (approachMark(31.502f) - approachMark(31.498f)) / .004f;
            P leave = {(end.x - entry.x + 1.837f) * 2.384f / 2.20f,
                       (end.y - entry.y - .802f) * 2.f / 2.20f, 0.f};
            float u = (h - 32.70f) / .80f;
            eye += (arrive - leave) * (.80f * u * u * (u - 1.f));
        }
        pitch = lerp1(pitch, 37.65f, up);
        az = yaw;
        c = eye - (polar(az - PI * .5) * cosf(pitch * PI / 180) + Z * sinf(pitch * PI / 180)) * size;
    }
    float lens = lerp1(view.lens - .073 * q, 1.51 - .12 * track + .061 * lifting - .038 * wide, tilt);
    lens = lerp1(lens, 1.142, up);
    float iris =
        lerp1(view.aperture + .017 * q, .015 - .004 * track + .003 * lifting - .006 * wide, tilt);
    float g = ramp(11.72, 14.57, t);
    flight(t, c, size, pitch, az, roll, lens,
           lerp1(iris, .021, up) * (1 - .835f * ramp(26.94, 28.21, h) * (1 - ramp(30.89, 32.45, h))));
    P key = mixp(gateMark + hill.orient(P{.617, -.921, .284}) * hill.k,
                 civicMark + hall.orient(P{-.92, -2.676, .141}) * hall.k, run);
    a.lamp = mixp(a.lamp, mixp(key, skyline + P{.03, -.6, .17}, wide), g);
    a.light.x = lerp1(.061 * (1 - q), (.054 + .039 * lifting + .117 * wide) * (1 - departure), g);
    a.atmo += (Q{2.56, .434, .471, size * 1.25f} - a.atmo) * (g * (1 - wide));
    a.misc.y = .93 - .145 * g * (1 - wide);
    sun(P{-.889, -.311, .293}, c, lerp1(max(1.24f, size * 1.254f), size * 1.289f, g * (1 - wide)));
    a.par.x = lerp1(a.par.x, .00061, g * (1 - wide));
    // A brief glimpse in the middle distance. Nothing on the rig
    // follows the aircraft. It leaves frame as the city slips to the right.
    if (screenSeconds >= 788.f / 24 && screenSeconds < 879.f / 24) {
        float d = screenSeconds - 34.35f;
        P at = {12.78f + .421f * d, -6.07f + .074f * d, 1.033f + .018f * d};
        size_t first = vs.size();
        DTLA::astar(t, (at - town.p) / town.k, .878f, -.087f, -.036f);
        Lot{at, 0, town.k * 1.08f}.fix(first, (at - town.p) / town.k);
    }
}
