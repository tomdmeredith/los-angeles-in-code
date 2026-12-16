// Only the smaller houses behind the last workbench. Keep a built edge
// to a few gardens where the camera sees across the back of the lots.
// All returns follow the actual grade. Avoid the drive and the sidewalk.
void gardenReturns(int i, Group s, P origin, float R) {
    if (R > .61f || i < 2 || i % 9 == 6)
        return;
    bool framed = i < 36 && activeCrew(i);
    if (!framed && s.style < .593f)
        return;
    bool close = R < .251f, planted = s.style > .796f || i == 2 || i == 7;
    P ex = polar(s.angle), ey = crossp(Z, ex);
    auto grade = [&](float x, float y) { return inlay(origin + (ex * x + ey * y) * s.modelScale); };
    float u = s.modelScale;
    Mat coping = scale(cement, .52f + .179f * randf(9421 + i));
    Mat earth = scale(ash, .689f + .234f * randf(6481 + i));
    auto wall = [&](float x, float y, float a, float b, float h) {
        P p = grade(x, y), q = grade(a, b), v = crossp(Z, unit(ex * (a - x) + ey * (b - y)));
        // Footings extend into the cut. Coping follows the crown of the wall.
        block((p + q) * .5 + Z * u * (.5 * h - .083), q - p, v * u * .129, Z * u * (h + .166), earth);
        block((p + q) * .5 + Z * u * (h + .032), q - p, v * u * .169, Z * u * .064, coping);
    };
    float h = .237f + .173f * randf(i + 581);
    int side = i % 3 == 1 ? 1 : -1;
    if (i == 7)
        side = -1;
    wall(side * 3.018f, -2.793f, side * 3.018f, .128f, h);
    wall(side * 3.018f, .128f, side * 3.018f, 3.136f, h);
    if (i % 4 != 0)
        wall(side * 3.018f, 3.136f, side * (-.748f), 3.136f, h);
    if (!planted || !close)
        return;
    // A pair of slender pencil cypresses or a low spreading olive in a
    // protected back corner. Leave a clear sightline to the working light.
    auto cypress = [&](float x, float y, float height) {
        P foot = grade(x, y);
        Mat crown = scale(Homes::leaf, .318 + .28 * randf(i + 743));
        tube(foot - Z * .11 * u, foot + Z * (height * .264 * u), u * .053, scale(wood, .281), 7,
             u * .038);
        P mid = foot + Z * (height * .413 * u);
        tube(foot + Z * (height * .219 * u), mid, u * .16, crown, 8, u * .304);
        tube(mid, foot + Z * (height * u), u * .304, crown, 8, u * .017);
        for (int j = 0; j < 9; j++) {
            P p = foot + Z * (height * u * (.297 + .065 * j)) +
                  polar(2.411 * j + i) * u * (.176 - .008 * j);
            sphere(p, (.129 - .007 * j) * u, scale(crown, .647 + .538 * randf(i * 37 + j)), 6,
                   P{1, 1, 3.18});
        }
    };
    if (i == 7 || i % 4 == 3) {
        cypress(-2.342, 2.818, 2.712);
        cypress(-1.632, 2.889, 1.867);
    } else {
        P foot = grade(-1.788, 2.829);
        float H = u * (1.313f + .522f * randf(i * 55));
        Mat bark = scale(wood, .351);
        tube(foot - Z * .111 * u, foot + Z * H * .731, u * .094, bark, 6, u * .069);
        for (int j = 0; j < 6; j++) {
            P twig = foot + Z * H * (.76 + .26 * randf(i * 36 + j)) + ex * u * .326 * cosf(j * 2.41) +
                     ey * u * .099 * sinf(j * 2.41);
            tube(foot + Z * (H * .484), twig, u * .052, bark, 5, u * .029);
            sphere(twig, u * .293, scale(Homes::leaf, .516 + .428 * randf(i * 12 + j)), 8,
                   P{1.147, .728, 1.084});
        }
    }
}
// The two homes beyond the workbench sit broadside to the lens. Finish
// the return of the portico and the shutters after their walls are up.
void cornerWork(int i, float day) {
    if (i != 2 && i != 7)
        return;
    // These two starts and wall dimensions mirror crews() in crews.h.
    float t = day - ((i == 2 ? 77.224f : 76.89f) + .141f * randf(8 * i + 4));
    if (t < 1.41f)
        return;
    float x = 1.69f + .38f * randf(i * 197) - .127f;
    float y = 2.03f + .45f * randf(i * 179) - .115f;
    if (i == 2) {
        P center = -X * x + Y * (y * .314) + Z * 1.222;
        for (int j : {-1, 1}) {
            float run = ramp(1.506 + j * .081, 1.997 + j * .081, t);
            if (run < .001f)
                continue;
            // The shutter unrolls from the jamb, leaving the entire window clear.
            P anchor = center + Y * j * .558 - X * .036;
            box(anchor + Y * j * .153 * run, .083, .306 * run, 1.119, scale(Homes::marine, .746));
            for (float h : {-.426f, .426f})
                box(anchor + Y * j * .153 * run - X * .049 + Z * h, .037, .302 * run, .088,
                    scale(Homes::marine, .454));
        }
        float lift = ramp(1.67, 2.413, t);
        if (lift > .001) {
            P corner = -X * (x + .032) - Y * (y - .206);
            box(corner + Z * (.112 + lift * .891), .083, .155, 1.782 * lift, scale(Homes::trim, .745));
        }
    } else {
        // A shaded, unlit pair of rear casements, inside the portico return.
        float run = ramp(1.514, 2.09, t);
        if (run > .002f)
            Homes::window(Y * y + X * .019 + Z * 1.147, -X, 1.772 * run, .748 * run, 3, 0, true);
    }
}
