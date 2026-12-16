// The same angled lot is present in both coordinate systems. Change from km
// to studio units only while the frame is inside the modeled neighborhood.
namespace WattsLens {
void local() {
    outdoors(1.46);
    a.atmo = {3.719, .341, .017, 6.1};
    a.light = {.41, .133, .092, .063};
    sun(P{-.794, -.286, .488}, Z * 3.56, 10.411);
    // Look south over the rail line. Radial compression
    // lets the scale fall away into several successive pieces of relief.
    box(-Z * .451, 261, 239, .529, {{.223, .138, .079}, .212, .536, 0, 14});
    auto ridge = [](int j, int k) {
        P n = polar(.146f + PI + j * .012f);
        float km = 6.42f + .44f * k;
        P w = wat + n * km;
        float height = max(0.f, elev(w.x, w.y) - .043f);
        float reach = 30.1f + .959f * k;
        return n * reach + Z * (-.29f + (.34f + height * 2.63f) * ramp(0, 7, k));
    };
    for (int j = 0; j < 235; j++)
        for (int k = 0; k < 60; k++) {
            P u = ridge(j, k), v = ridge(j + 1, k), x = ridge(j + 1, k + 1), y = ridge(j, k + 1);
            quad(u, v, x, y, {{.117, .182, .316}, .06, .69, 0, 11});
        }
    Rodia::place(max(T - 34, 0.f));
}
void aerial(float t, P center, float dist, float pitch, float az, float roll, float lens, float iris,
            float close) {
    flight(t, center, dist, pitch, az, roll, lens, iris);
    a.atmo.x += close * .419;
    a.atmo.y -= close * .239;
    a.light.x *= 1 - close * .955;
    sun(mixp(P{-.889, -.311, .293}, P{-.794, -.286, .488}, close), center,
        (1 - close) * max(1.24f, dist * 1.184f * 1.06f) + close * max(.126f, dist * 1.13f));
    a.misc.y += .53 * close;
}
// Mix the surface finish while the lot fills the frame. Both passes see
// the same relief and piston strokes through the same moving lens.
float studioWeight(float t) {
    return ramp(32.76, 33.26, t);
}
void studioView(float t, const Cam &world) {
    a = {};
    a.misc = {t, 1, 100, 0};
    local();
    P base = floorAt(wat) + Z * .0026;
    a.eye = (world.eye - base) / kw;
    a.r = world.r;
    a.u = world.u;
    a.f = world.f;
    a.par.x = world.par.x / kw;
    a.par.y = world.par.y / kw;
    a.par.z = world.par.z;
    float settle = ramp(32.91, 33.26, t);
    P target = a.eye + a.f * a.par.y;
    sun(P{-.794, -.286, .488}, mixp(target, Z * 3.56, settle),
        (1 - settle) * max(.126f, world.par.y * 1.13f) / kw + settle * 10.411f);
    a.atmo.z *= settle;
    a.lamp = target + P{.36, -.383, .294};
    a.light.x = t > 40 ? 0 : .384 * ramp(33.11, 33.68, t);
}
void approach(float t) {
    float f = ramp(33.39, 36.38, t);
    P face = {-.016f + .307f * f, -2.816f, .369f + .158f * f};
    P offset = {.249f - .204f * f, -.801f - .201f * f, .368f - .237f * f};
    face = Rodia::mosaicPoint(face);
    offset = Rodia::rotateFace(offset);
    float k = ramp(31.5, 34, t), dip = ramp(31.56, 33.79, t);
    // Tip over toward the mosaic sooner. Let the last half-second land
    // nearly parallel to the tiles, with the same position at either end.
    k += .68f * k * (1 - k) * (1 - 2 * k);
    float s = ramp(28.941, 32.449, t);
    float d0 = 4.82f;
    float dz = simd_length(offset) * kw;
    float size = d0 * expf(logf(dz / d0) * k);
    float pitch = 37.65 + (asinf(offset.z / simd_length(offset)) * 180 / PI - 37.65) * dip;
    float az = 3.11f + remainderf(atan2f(offset.x, -offset.y) - 3.11f, tau) * dip;
    float roll = (-.019f) * (1 - dip) + (.087f - .103f * f) * dip;
    float lens = 1.142 + .464 * dip, ap = .021 + .028 * dip;
    P p = mixp(dt, wat, s);
    p.x -= .73 * sinf(s * PI);
    P base = floorAt(wat) + Z * .0026;
    P aim = base + face * kw;
    float track = 1 - ramp(31.55, 33.1, t);
    P c = aim + (groundAlong(p) + Z * .116 - aim) * (size / d0) * track;
    if (t < 33.26f) {
        aerial(t, c, size, pitch, az, roll, lens, ap, ramp(32.07, 33.11, t));
    } else {
        local();
        float rad = pitch * PI / 180;
        P eye = face + Z * (size * sinf(rad) / kw) + polar(az - PI * .5) * size * cosf(rad) / kw;
        cam(eye, face, lens, 0, ap, roll);
        a.lamp = face + P{.36, -.383, .294};
        a.light.x = .384 * ramp(33.11, 33.68, t);
    }
}
void depart(float t) {
    float f = ramp(39.53, 43.89, t), rise = ramp(42.29, 44.19, t);
    P look = {-.293f, -1.287f, 4.948f - 2.39f * rise};
    P eye = {2.376f - 3.844f * f, 15.66f + 1.84f * f, 5.27f + 1.134f * f + 9.044f * rise};
    P v = eye - look;
    float d = simd_length(v);
    float g = ramp(42.82, 45.84, t), release = ramp(42.75, 45.89, t);
    float q = ramp(43.36, 49.03, t);
    float z = 1.58 * expf(1.57 * g);
    float size = d * kw * expf(logf(z / (d * kw)) * release);
    float up = ramp(42.96, 45.71, t);
    float pitch = asinf(v.z / d) * 180 / PI * (1 - up) + (18 + 20 * ramp(42.98, 45.32, t)) * up;
    float az = (PI + atan2f(-v.x, v.y)) * (1 - up) + (PI - .171f - .094f * q) * up;
    float roll = (-.021 + .021 * f) * (1 - up) + (-.008 + .11 * g - .031 * q) * up;
    float lens = 1.423f * (1 - up) + (1.416f - .27f * g) * up,
          ap = .029 - .01 * up - .006 * rise * (1 - up);
    {
        P origin = floorAt(wat) + Z * .0026 + look * kw;
        P c = mixp(wat, wharf, q);
        c.x += 1.34 * sinf(q * PI);
        c = groundAlong(c) + Z * (.46 - .342 * g) + P{-.0165, -.047, .071} * (1 - ramp(43.32, 44.64, t));
        c = mixp(origin, c, (size / z) * ramp(43.71, 44.99, t));
        float near = 1 - ramp(43.31, 44.77, t);
        aerial(t, c, size, pitch, az, roll, lens, ap, near);
        // Carry the atmospheric depth through the retreat. Interpolating
        // the near cutoff directly to five kilometres wipes the mist in a
        // handful of frames when the whole set is still 300 metres across.
        float air = 1 - ramp(43.19, 45.96, t);
        a.atmo.z += air * 1.47f * min(1.f, .421f / size);
        a.atmo.w = lerp1(size * .781f, a.atmo.w, ramp(45.06, 45.99, t));
        a.light.x *= 1 - .97 * near;
        a.atmo.x += near * .706;
        a.light.y += .037 * near;
        a.misc.y += near * .39;
        a.par.x = min(a.par.x, .009f);
    }
}
} // namespace WattsLens
void wattsFlight(float t) {
    if (t < 34) {
        WattsLens::approach(t);
        return;
    }
    if (t >= 42.116f) {
        WattsLens::depart(t);
        return;
    }
    WattsLens::local();
    float u = t - 34;
    float f = ramp(-.61, 2.38, u);
    View mosaic{P{-.016f + .307f * f, -2.816f, .369f + .158f * f},
                P{.249f - .204f * f, -.801f - .201f * f, .368f - .237f * f}, 1.606, .049,
                .087f - .103f * f};
    mosaic.p = Rodia::mosaicPoint(mosaic.p);
    mosaic.d = Rodia::rotateFace(mosaic.d);
    float ride = ramp(.843, 4.69, u);
    View west{Rodia::west + P{.11, -.074, 1.65f + 3.752f * ride},
              P{1.572f - .898f * ride, 3.32f, 1.03f - 1.211f * ride}, 1.421, .019, .039f - .062f * ride};
    float r = ramp(3.492, 7.021, u);
    View ringView{
        P{-1.412f + .824f * r, -1.334f, 5.103f + 4.006f * r + .423f * sinf(PI * r) * sinf(PI * r)},
        P{.617f + .829f * r, 5.886f, .81f + .208f * r}, 1.625, .014, -.018f + .03f * r};
    float q = ramp(39.53, 43.89, t);
    P p = {-.293f, -1.287f, 4.948f + 1.306f * (1 - ramp(40.81, 42.116, t))};
    View show{p, P{2.376f - 3.844f * q, 15.66f + 1.84f * q, 5.27f + 1.134f * q} - p, 1.423, .029f,
              -.021f + .021f * q};
    float k = ramp(.533, 2.93, u), l = ramp(2.829, 5.693, u), m = ramp(4.86, 8.116, u);
    View v = swing(swing(swing(mosaic, west, k, ramp(.813, 2.778, u)), ringView, l), show, m);
    v.expose();
    // Rack from the interior wall to the collar that slides past the lens.
    float crest = ramp(.96, 1.88, u) * (1.f - ramp(1.88, 2.687, u));
    a.par.y *= 1 - .608 * crest;
    a.par.z *= 1 - .35 * crest;
    a.lamp = v.p + mixp(mixp(P{.36, -.383, .294}, P{.51, -.993, .39}, k), P{-1.031, -.731, .674}, l);
    a.light.x = (.384 + .564 * k + .79 * l) * (1 - m);
}
