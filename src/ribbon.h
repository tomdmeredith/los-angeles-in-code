// Map a shutter instant on this edit onto the prior negative. The editor
// owns the cut. A clock never crosses into another shot within a shutter.
namespace Ribbon {
float clock(float x) {
    if (x < 288)
        return x;
    if (x < 324)
        return x + 4 * ramp(288, 324, x);
    if (x < 387)
        return 328 + (x - 324) * (67.f / 63);
    if (x < 438)
        return 395 + (x - 387) * (55.f / 51);
    if (x < 549) {
        // Leave the masonry at speed. Ease only on the stepped cap. The
        // beacon finishes its swing as the camera comes almost to a rest.
        float u = sat((x - 510) / 39);
        return x + 12 - 12 * u * u;
    }
    if (x < 1275)
        return x;
    // Stay on the articulating knuckle long enough to return to the
    // downbeat on the truck suspension.
    if (x < 1362)
        return x + 15 * (1 - ramp(1275, 1362, x));
    if (x < 1592)
        return x;
    if (x < 2150)
        return PacificPass::time(x);
    return x;
}
// A single dolly from the west collar past the joined arches. Rise with
// the wire, open the composition during the last lift and ease away.
void rodia(float gate) {
    if (gate < 956 || gate >= 1128)
        return;
    float u = (gate - 956) / 172;
    float pan = ramp(.006, .61, u), full = ramp(.46, 1.035, u);
    float top = ramp(.355, .96, u);
    float x = -1.484f + 3.253f * pan - 1.979f * full;
    float y = -1.118f - .825f * pan + .642f * full;
    float z = 2.166f + .553f * u + 2.318f * top + .341f * ramp(.48, .78, u) * (1 - ramp(.8, 1, u));
    float pitch = (6.25f + 7.3f * ramp(.07, .531, u) - 6.42f * full) * PI / 180;
    float az = (151.44f + 23.13f * (.372f * u + .628f * ease(u))) * PI / 180;
    float range = expf(lerp1(logf(2.291f), logf(17.79f),
                             .307f * u + .257f * ramp(0, .662, u) + .436f * ramp(.398, 1.02, u)));
    P aim = {x, y, z};
    P arm = polar(az - PI * .5f) * cosf(pitch) + Z * sinf(pitch);
    float clip = a.par.x;
    if (a.misc.w == 4) {
        aim = floorAt(wat) + Z * .0026f + aim * kw;
        range *= kw;
    }
    cam(aim + arm * range, aim, 1.449f + .021f * pan - .139f * full, range,
        .016f + .003f * pan - .001f * full, -.012f + .012f * ease(u));
    // The aerial camera sets the near plane in kilometres before this pass.
    if (a.misc.w == 4)
        a.par.x = clip;
}
} // namespace Ribbon
namespace Ribbon {
void descent(float gate) {
    if (gate < 288 || gate >= 328)
        return;
    float u = ramp(288, 339, gate);
    P mark = a.eye + a.f * a.par.y;
    mark = mixp(mark, P{13.994f, -4.951f, .339f}, .98f * u);
    float az = atan2f(-a.f.x, a.f.y) + .462f * u;
    float tilt = asinf(-a.f.z) - .543f * u;
    // Bring the lit avenue under the sign while tipping to the same
    // bearing as Hill Street. Continue moving as we cross the cut.
    float range = a.par.y * expf(-.436f * u);
    cam(mark + range * (polar(az - PI * .5f) * cosf(tilt) + Z * sinf(tilt)), mark,
        simd_length(a.r) + .149f * u, range, a.par.z, atan2f(a.r.z * 16 / 9, a.u.z) / .58f);
    a.par.x = .019f;
}
} // namespace Ribbon
