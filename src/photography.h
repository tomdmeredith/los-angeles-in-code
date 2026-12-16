// Camera and shutter are evaluated together. Keep the original last shot,
// including its streetlamp and handoff to the title die.
void sunprintLens(float gate) {
    if (gate < 51) {
        const float T = setTime(exposureTime); // Keep the lens on its own clock.
        // Start on the fan over the arch. Let the inscription clear the aperture
        // with the fan still visible, and meet the original head at the torch.
        float k = 1 - ramp(1.f, 34.5f, gate);
        float lift = contact(.603f + .888f * T, 1.382, .008);
        P pin = {0, -.806f, 3.488f - (1 - lift) * 5.417f};
        P target = mixp(a.eye + a.f * a.par.y, pin, k);
        float radius = expf(lerp1(logf(a.par.y), logf(1.052f), k));
        P carriage = target + radius * unit(mixp(-a.f, P{-.344f, -.91f, .061f}, k));
        cam(carriage, target, lerp1(simd_length(a.r), 1.956f, k), 0, lerp1(a.par.z, .031f, k),
            lerp1(atan2f(a.r.z * 16 / 9, a.u.z) / .58f, -.053f, k));
    }
    // Breathe past the planted return and reveal the civic steps.
    if (gate >= 450.f && gate < 549.f) {
        float out = ramp(452, 535, gate);
        float gain = 1 - .073f * out;
        a.r *= gain;
        a.u *= gain;
    }
    if (gate >= 395.f && gate < 450.f) {
        // Descend with the higher car so we see the front windows as the
        // counterweight passes it. Pivot about the running surface.
        P centre = a.eye + a.f * a.par.y;
        P arm = -a.f;
        float lower = .202f * (.83f + .17f * ramp(395.f, 445.f, gate));
        float pitch = asinf(arm.z) - lower;
        P right = unit(P{arm.x, arm.y, 0});
        P eye = centre + (right * cosf(pitch) + Z * sinf(pitch)) * a.par.y;
        cam(eye, centre, simd_length(a.r) * .967f, 0, a.par.z, atan2f(a.r.z * 16 / 9, a.u.z) / .58f);
        a.par.x = .001f;
    }
    if (gate >= 1450.f && gate < 1592.f) {
        // Crane and operator share the descent. Move the dolly back as the
        // box comes over the chassis, keeping a normal perspective on the legs.
        float in = ramp(1450, 1515, gate), drop = ramp(1535, 1599, gate);
        float fov = lerp1(simd_length(a.r), 1.389f, in);
        P b = Breakwater::load(T - 49.25f);
        P d = mixp(P{1.931f, -.288f, .173f}, P{1.674f, -.245f, .071f}, drop);
        P point = b + Z * (.013f - .116f * drop) - Y * drop * .033f;
        P target = mixp(a.eye + a.f * a.par.y, intoPort(point), in);
        P carriage = mixp(a.eye, intoPort(point + d), in);
        cam(carriage, target, fov, 0, lerp1(a.par.z, .015f, in), atan2f(a.r.z * 16 / 9, a.u.z) / .58f);
    }
    if (gate >= 1592.f && gate < 1629.f) {
        float amount = 1 - ramp(1592, 1629, gate);
        P b = Breakwater::load(T - 49.25f);
        P target = mixp(a.eye + a.f * a.par.y,
                        intoPort(P{-2.863f, -1.333f, .698f + .946f * (b.z - .7f)}), amount);
        P carriage = mixp(a.eye, intoPort(P{-1.881f, -1.844f, .521f + .73f * (b.z - .7f)}), amount);
        cam(carriage, target, lerp1(simd_length(a.r), 1.144f, amount), 0, a.par.z,
            atan2f(a.r.z * 16 / 9, a.u.z) / .58f);
    }
}
void crossingChannel(float gate, const Cam &world) {
    using namespace Breakwater;
    auto s = SpanLens::at(gate);
    P ctr = SpanLens::mid;
    outdoors(1.58);
    a.atmo = {4.72f, 1.068f, .021f, 18.f};
    a.light = {0, .254, .157, .102};
    peninsula();
    box(-Z * .158, 465, 465, .293, {{.011, .116, .143}, .49, .167, 0, 2});
    backlot(weave(gate));
    harborEmblem(max(0.f, T - 49.25f));
    if (gate < 1209.f) {
        a.eye = (world.eye - portDatum) / kh;
        a.r = world.r;
        a.u = world.u;
        a.f = world.f;
        a.par.x = .019f;
        a.par.y = world.par.y / kh;
        a.par.z = world.par.z;
    } else
        cam(s.p - SpanLens::dir(s) * s.range, s.p, s.lens, 0, s.stop);
    sun(a.sun, ctr + Z * 1.6f, 15.5f);
    a.lamp = ctr + Z * 4.f - Y * 3.5;
    a.light.x = 3.5;
}
