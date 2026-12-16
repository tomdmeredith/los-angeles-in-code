// Terminal transfer, in the quay's local coordinates. Ground .344,
// first support .544, rest .533. Both the castings and the box use this.
float trailerDeck(float t) {
    float u = max(0.f, t - 11.810f);
    // Let the bolster take the impact before the loaded spring settles.
    float ring = expf(-7.7f * u);
    return .533f + .011f * ring * cosf(23.f * u) - .026f * ring * sinf(21.f * u);
}
namespace pierTractor {
const Mat rubber = {{.011, .013, .016}, .034, .59}, enamel = {{.94, .748, .456}, .142, .436, 0, 3},
          glass = {{.018, .091, .099}, .631, .289}, rail = {{.049, .126, .131}, .591, .357},
          rim = {{.752, .388, .113}, .745, .295};
void axle(float y, bool steer, float distance) {
    const float R = .074f;
    P center = Y * y + Z * R;
    tube(center - X * .158, center + X * .158, .016, steel, 10);
    size_t turning = vs.size();
    for (int k : {-1, 1}) {
        P out = X * k, h = center + out * .149;
        // Rounded shoulders and separate inboard duals.
        if (!steer) {
            tube(h - out * .068, h - out * .027, R, rubber, 20);
            tube(h - out * .07, h - out * .067, .063, rubber, 20, R);
        }
        tube(h - out * .024, h + out * .019, R, rubber, 26);
        tube(h + out * .019, h + out * .026, R, rubber, 26, .064);
        tube(h + out * .026, h + out * .027, .059, scale(rubber, 1.76), 26, .055);
        tube(h + out * .025, h + out * .029, .045, rim, 22, .042);
        tube(h + out * .029, h + out * .031, .037, enamel, 22);
        tube(h + out * .031, h + out * .036, .018, hull, 14, .015);
        tube(h + out * .036, h + out * .039, .011, brass, 12);
        for (int j = 0; j < 10; j++) {
            float a = tau * j * .1;
            P u = Y * cosf(a) + Z * sinf(a);
            P nut = h + out * .031 + u * .021;
            tube(nut, nut + out * .003, .003, chrome, 6);
            if (!(j % 2))
                tube(nut + u * .01, nut + u * .01 + out * .001, .005, rubber, 7);
        }
        P valve = h + out * .031 + Y * .034;
        tube(valve, valve + out * .006, .0027, brass, 6);
        for (int j = 0; j < 29; j++) {
            float a = tau * (j + .5) / 29;
            P u = Y * cosf(a) + Z * sinf(a);
            block(h + u * .0734, X * .041, u * .0021, crossp(u, X) * .009, scale(rubber, 1.6));
        }
    }
    // The carrier travels south (-Y). Positive rotation about +X gives
    // the contact patch equal and opposite velocity at the pavement.
    civicworks::pivot(turning, center, X, distance / R);
    // The rubber flattens where each lug rolls across the apron.
    for (size_t j = turning; j < vs.size(); j++)
        vs[j].p.z = max(0.f, vs[j].p.z);
}
void chassis(float d) {
    for (float x : {-.076f, .076f}) {
        P railhead = X * x + Z * (d - .021f);
        box(railhead, .017, .963, .036, rail);
        box(railhead + Z * .01, .033, .949, .008, steel);
        box(railhead - Z * .017, .037, .948, .008, rail);
        for (float y : {-.222f, .141f}) {
            P leg = railhead + Y * y;
            box(leg - Z * .043, .021, .024, .084, hull);
            box(leg - Z * .083, .039, .041, .009, brass);
        }
    }
    for (int i = -3; i <= 3; i++)
        box(Y * i * .114 + Z * (d - .024), .175, .019, .031, steel);
    for (int i : {-1, 1}) {
        P end = Y * i * .468 + Z * (d - .023);
        box(end, .386, .041, .033, rail);
        box(end + Y * i * .021, .381, .007, .013, enamel);
        for (int k : {-1, 1}) {
            P p = end + X * k * .174;
            box(p, .049, .046, .034, steel);
            box(p + Z * .019, .042, .044, .008, brass);
            box(p + Y * i * .026, .037, .006, .016, i > 0 ? wick : orange);
            box(p + X * k * .024, .008, .03, .017, lit(.81));
            if (i > 0) {
                box(p - X * k * .029 - Z * .061, .02, .018, .105, hull);
                box(p - X * k * .029 - Z * .112, .101, .009, .059, rubber);
            }
        }
    }
    box(Y * .467 + Z * (d - .131), .331, .021, .022, steel);
    for (int i = -2; i <= 2; i++)
        box(X * i * .067 + Y * .481 + Z * (d - .131), .061, .005, .011, i % 2 ? enamel : scarlet);
    // Relief at the fifth wheel is a sliding casting.
    P pin = -Y * .397;
    tube(pin + Z * .138, pin + Z * (d - .034), .047, hull, 20, .076);
    tube(pin + Z * (d - .035), pin + Z * (d - .022), .095, brass, 20);
    for (int k : {-1, 1}) {
        P p = X * k * .076 - Y * .649 + Z * .123;
        box(p, .029, .682, .058, hull);
        box(p + Z * .034, .042, .681, .011, steel);
        P support = X * k * .079 - Y * .492;
        tube(support - Y * .036 + Z * .092, support + Y * .054 + Z * (d - .041), .013, brass, 8);
    }
    box(-Y * .576 + Z * .144, .241, .151, .023, rail);
    for (int j = -2; j <= 2; j++)
        box(-Y * (.576 + j * .027) + Z * .158, .232, .012, .006, j % 2 ? brass : steel);
}
void cab(float t, float d) {
    const float driver = .061;
    P c = X * driver;
    // Boxed nose, split cooling grilles, powder coated curb bumper.
    box(-Y * .931 + Z * .167, .335, .149, .084, steel);
    box(-Y * .992 + Z * .107, .345, .081, .062, hull);
    box(-Y * 1.034 + Z * .113, .351, .009, .015, steel);
    for (int i = -3; i <= 3; i++) {
        box(-Y * 1.006 + X * i * .014 + Z * .173, .009, .009, .045, rubber);
        box(-Y * 1.039 + X * i * .014 + Z * .111, .009, .007, .028, rubber);
    }
    for (int k : {-1, 1}) {
        P lamp = -Y * 1.008 + X * k * .119 + Z * .167;
        box(lamp, .078, .013, .043, rubber);
        box(lamp - Y * .009, .039, .009, .029, rim);
        box(lamp - Y * .014, .029, .005, .022, white);
        box(lamp + X * k * .028 - Y * .009, .011, .006, .023, lit(1.362));
        box(X * k * .129 - Y * .833 + Z * .175, .083, .158, .018, rubber);
        P wheel = X * k * .149 - Y * .833 + Z * .074;
        ring(wheel, .086, .009, .063, hull, 13, Y, Z, .345, 2.797);
        for (int j : {-1, 1})
            box(wheel + Y * j * .085 + Z * .077, .061, .011, .057, steel);
    }
    box(c - Y * .841 + Z * .226, .204, .31, .119, enamel);
    box(c - Y * .757 + Z * .334, .205, .131, .226, enamel);
    // Raked windshield and the triangular quarter lights on each side.
    P base = c - Y * .993 + Z * .281, top = c - Y * .939 + Z * .427;
    P l = X * .102;
    quad(base - l, base + l, top + l, top - l, glass);
    quad(base - l, base - Y * .002 - l + Z * .008, top - Y * .002 - l + Z * .008, top - l, steel);
    box(c - Y * .813 + Z * .439, .221, .255, .031, enamel);
    box(c - Y * .817 + Z * .458, .205, .226, .019, brass);
    // Ribbed enamel sun shield with two folded returns. Recess the
    // vent on the front half of the roof ahead of the beacon.
    P vent = c - Y * .87 + Z * .469;
    box(vent, .132, .069, .006, hull);
    for (int i = -2; i < 3; i++) {
        P blade = vent + Y * i * .012;
        block(blade + Z * .004, X * .124, Y * .008 + Z * .003, Z * .002, steel);
    }
    for (int k : {-1, 1}) {
        box(c + X * k * .093 - Y * .817 + Z * .468, .01, .223, .006, enamel);
        P lower = base + X * k * .099;
        tube(lower - Y * .004, lower - Y * .007, .006, brass, 7);
    }
    box(c - Y * .946 + Z * .429, .215, .037, .018, rim);
    for (int k : {-1, 1}) {
        P a = base + l * k, b = top + l * k;
        P far = c + X * k * .102 - Y * .712;
        quad(a, far + Z * .281, far + Z * .427, b, glass);
        beam(a, b, .012, .011, hull, X);
        beam(a + Z * .004, b + Z * .004, .007, .005, enamel, X);
        for (float y : {-.912f, -.722f})
            box(c + X * k * .104 + Y * y + Z * .351, .013, .013, .156, enamel);
        box(c + X * k * .105 - Y * .819 + Z * .33, .009, .182, .105, glass);
        box(c + X * k * .108 - Y * .817 + Z * .388, .007, .183, .073, glass);
        box(c + X * k * .104 - Y * .814 + Z * .281, .011, .186, .013, rubber);
        box(c + X * k * .111 - Y * .817 + Z * .377, .005, .176, .007, steel);
        box(c + X * k * .112 - Y * .895 + Z * .354, .005, .006, .133, rail);
        box(c + X * k * .105 - Y * .837 + Z * .243, .008, .199, .015, orange);
        box(c + X * k * .108 - Y * .751 + Z * .269, .007, .025, .008, chrome);
        P mirror = X * k * .193 - Y * .905 + Z * .377;
        tube(mirror - Z * .094, mirror + Z * .045, .0045, hull, 8);
        tube(mirror - Z * .093, c + X * k * .094 - Y * .896 + Z * .282, .004, hull, 8);
        box(mirror, .029, .019, .071, hull);
        box(mirror + Y * .01, .026, .004, .059, rim);
        sphere(mirror - Z * .053, .016, chrome, 10);
    }
    // A folded curb apron and a yellow grab strip behind the lamp.
    box(-Y * .999 + Z * .188, .337, .014, .009, rim);
    box(-X * .171 - Y * .932 + Z * .163, .012, .042, .016, lit(.92));
    for (int k : {-1, 1}) {
        P bolt = -Y * 1.038 + X * k * .093 + Z * .105;
        tube(bolt, bolt - Y * .006, .005, chrome, 7);
    }
    // Wing above the right front wheel, alongside the single-seat cab.
    P bonnet = -X * .099;
    box(bonnet - Y * .828 + Z * .208, .13, .186, .079, enamel);
    quad(P{-.166, -.996, .195}, P{-.039, -.996, .195}, P{-.039, -.916, .269}, P{-.166, -.916, .269},
         enamel);
    box(bonnet - Y * .829 + Z * .26, .134, .178, .026, enamel);
    for (int k : {-1, 1}) {
        P edge = bonnet + X * k * .067;
        quad(edge - Y * .993 + Z * .182, edge - Y * .892 + Z * .182, edge - Y * .892 + Z * .267,
             edge - Y * .918 + Z * .267, enamel);
    }
    box(-X * .164 - Y * .822 + Z * .243, .009, .157, .037, rail);
    for (int i = 0; i < 6; i++)
        box(-X * .171 - Y * (.868 - i * .021) + Z * .245, .009, .009, .026, chrome);
    for (int i = 0; i < 3; i++)
        beam(c - X * (.067 - i * .019) - Y * .997 + Z * .215,
             c - X * (.054 - i * .019) - Y * .997 + Z * .253, .011, .005, hull, Y);
    // One rear slider faces the trailer. Above the grating a pair of
    // tightly curled air lines fall into the bulkhead between cab and box.
    P gate = c - Y * .689 + Z * .317;
    box(gate, .158, .012, .239, hull);
    box(gate + Y * .008, .146, .011, .227, enamel);
    box(gate + Y * .014 + Z * .038, .122, .006, .117, glass);
    box(gate + Y * .019 - Z * .074, .129, .006, .009, orange);
    box(gate + Y * .019 + X * .058 - Z * .034, .011, .008, .029, chrome);
    // The cab rides only a fraction of the loaded bolster's drop.
    // Mount the receiver on the front bridge of the frame, not the box.
    float cabDrop = .356f * (d - .2f);
    float socket = d + .022f - cabDrop;
    P plate = X * .087f - Y * .475f;
    box(plate + Z * ((socket + .160f - cabDrop) * .5f), .074, .019, socket - .160f + cabDrop, rail);
    box(plate + Z * socket, .079, .022, .022, steel);
    box(plate + Z * (.162f - cabDrop), .079, .048, .005, brass);
    box(gate + X * .026f - Z * .119f + Y * .006f, .074, .017, .031, rail);
    for (int k = 0; k < 2; k++) {
        P from = gate + X * (.009 + .036 * k) - Z * .125 + Y * .015;
        tube(from - Y * .004, from + Y * .011, .009, brass, 9);
        P prev = from;
        for (int j = 1; j <= 66; j++) {
            float u = j / 66.f;
            P end = from + Y * .174 * u +
                    Z * ((socket - from.z) * u + (.072f - .25f * cabDrop) * sinf(PI * u));
            end += Z * (.009 * sinf(10 * tau * u)) + X * (.009 * cosf(10 * tau * u) * sinf(PI * u));
            tube(prev, end, .0035, k ? scarlet : blue, 5, -1, false);
            prev = end;
        }
        tube(prev, prev + Y * .016, .007, brass, 8);
        tube(prev + Y * .012, prev + Y * .021, .010, k ? scarlet : blue, 10);
    }
    // A single dogleg wiper.
    tube(base - Y * .006 - X * .05, top - Y * .024 + X * .047 - Z * .056, .0034, rubber, 7);
    tube(base - Y * .009 + X * .013 + Z * .017, top - Y * .013 + X * .081 - Z * .016, .0037, rubber, 7);
    // Heat shield and curved exhaust, standing proud of the right running board.
    P stack = -X * .126 - Y * .738;
    box(stack + Z * .272, .084, .081, .248, steel);
    box(stack + Z * .379, .089, .086, .011, brass);
    box(stack - X * .043 + Z * .272, .006, .067, .207, hull);
    for (int j = 0; j < 10; j++)
        box(stack - X * .047 + Z * (.172 + j * .022), .006, .066, .006, steel);
    tube(stack + Z * .353, stack + Z * .462, .016, chrome, 14);
    tube(stack + Z * .46, stack + Z * .491 + Y * .014, .016, chrome, 14, .013);
    tube(stack + Z * .49 + Y * .014, stack + Z * .493 + Y * .016, .011, rubber, 12);
    // Steps, grab rails, tread plates and reservoir.
    for (int k : {-1, 1}) {
        P p = X * k * .119 - Y * .601;
        box(p + Z * .091, .076, .166, .094, rail);
        box(p + X * k * .041 + Z * .09, .008, .139, .07, rubber);
        for (int i = 0; i < 3; i++)
            box(p + X * k * .038 + Z * (.046 + i * .047), .051, .138, .012, i == 1 ? chrome : yellow);
        P railfoot = p + X * k * .038 - Y * .068 + Z * .15;
        tube(railfoot, railfoot + Z * .212, .005, yellow, 8);
        tube(railfoot + Z * .212, railfoot + Z * .212 - Y * .038, .005, yellow, 8);
    }
    P beacon = c - Y * .76 + Z * .467;
    tube(beacon, beacon + Z * .009, .025, hull, 14);
    float flash = powf(.5 + .5 * cosf((t - 11.761f) * 13), 6);
    tube(beacon + Z * .009, beacon + Z * .036, .016,
         Mat{{1, .186, .013}, .163, .237, .648f + 3.92f * flash}, 16, .014);
    tube(beacon + Z * .036, beacon + Z * .039, .0145, brass, 14);
    for (int i = -2; i <= 2; i++)
        box(c + X * i * .044 - Y * .967 + Z * .431, .014, .007, .008, lit(1.03));
}
} // namespace pierTractor
void tractor(float t, float distance = 0.f) {
    size_t first = vs.size();
    pierTractor::axle(-.894, true, distance);
    for (float y : {-.404f, .179f, .355f})
        pierTractor::axle(y, false, distance);
    float d = trailerDeck(t) - .344f;
    pierTractor::chassis(d);
    size_t body = vs.size();
    pierTractor::cab(t, d);
    for (size_t i = body; i < vs.size(); i++)
        vs[i].p += P{0, -.061f, .356f * (d - .2f)};
    P at = {-2.863, -1.157, .344};
    for (size_t i = first; i < vs.size(); i++)
        vs[i].p += at;
}
