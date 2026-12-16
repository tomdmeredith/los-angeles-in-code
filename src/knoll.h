// An earlier Hill Street. A folded paper tree and the view from the bench.
// Station coordinates in units of 10.52 m, +Y up the slope, +X northeast.
void jacaranda(P foot, float height, int seed) {
    using namespace citySeal;
    P fork = foot + Z * (height * .48) + X * (.029 * height);
    tube(foot, fork, .046 * height, walnut, 8, .034 * height);
    for (int i = 0; i < 8; i++) {
        float a = 2.39996 * i + seed;
        P arm = polar(a);
        P joint = fork + (arm * .12 + Z * .17) * height;
        P crown = fork + (arm * (i == 7 ? .057 : .311) +
                          Z * (.23 + randf(seed + i) * .22 + (i == 7 ? .13 : 0))) *
                             height;
        tube(fork, joint, .024 * height, walnut, 6, .018 * height);
        tube(joint, crown, .017 * height, brass, 6, .011 * height);
        // The curled edges of the leaves catch a narrow line of sun.
        for (int k = 0; k < 14; k++) {
            P d = polar(k * 2.4f + a), n = crossp(Z, d);
            float r = height * (.122 + .079 * randf(i * 23 + k + seed));
            P root = crown + Z * (k * .003f * height);
            P spine = root + d * r * .63 + Z * r * .32;
            P tip = root + d * r * 1.16 + Z * r * (.046 + randf(k + i * 51) * .64);
            Mat leaf = scale((i + k + seed) % 5 ? green : Mat{{.29, .134, .391}, .35, .4},
                             .56 + .52 * randf(k + seed));
            for (int sign : {-1, 1})
                quad(root, spine + n * float(sign) * r * .412 - Z * r * .148, tip, spine,
                     sign == 1 ? leaf : scale(leaf, .65));
        }
    }
}
void knoll() {
    using namespace citySeal;
    Mat lawn = {{.075, .195, .101}, .224, .714};
    for (int j = 0; j < 6; j++) {
        float y = .518f + 1.396f * j;
        float h = -.627f + j * .508f;
        P p = lower + P{-7.1f, y, h};
        // Sandstone courses follow the grade. The front is a long sitting ledge.
        box(p - Z * 1.924, 5.72, 1.397, 3.85, scale(walnut, .666));
        box(p - Z * .076, 5.72, 1.415, .139, scale(ceramic, .436));
        box(p, 5.72, 1.43, .044, scale(ceramic, .626));
        box(p + Y * .124 + Z * .031, 4.477, 1.138, .051, scale(lawn, .782 + .26 * randf(j)));
        for (int k = 0; k < 13; k++)
            box(p + P{(k - 6) * .44f, -.578f, .032f}, .43, .239, .026, scale(maple, .732));
        for (int k = 0; k < 5; k++) {
            P q = p + X * (j % 2 ? 2.54 : -2.54) + Y * (.276 * k - .554) + Z * .101 * k;
            box(q, .618, .285, .061 + 2 * .101 * k, scale(ceramic, .727));
            box(q + Z * (.04 + .101 * k), .639, .298, .039, brass);
        }
        if (j == 0) {
            for (int i = 0; i < 10; i++) {
                P foot = p + Y * (-.762f - .106f * i) - Z * (.081 * i + .013);
                box(foot - Z * 1.721, 5.71, .114, 3.45, scale(walnut, .516));
                box(foot, 5.731, .12, .042, scale(ceramic, .46));
            }
        }
        for (int i = 0; i < 11; i++) {
            P l = p - X * 2.055 + X * i * .411 + Y * .493 + Z * .106;
            sphere(l, .118 + randf(i + 31 * j) * .069, scale(oxidized, .61 + .48 * randf(i * 33 + j)), 6,
                   P{1.25, 1, .81});
        }
        if (j == 1 || j == 3 || j == 5) {
            jacaranda(p + P{j == 1   ? 1.26f
                            : j == 3 ? -1.02f
                                     : .306f,
                            .099f, .052f},
                      2.42f + .32f * (j == 1), j * 19);
        }
        if (j == 2 || j == 4) {
            P b = p + X * (j == 2 ? -1.27 : 1.18) - Y * .181 + Z * .245;
            for (int u : {-1, 1}) {
                P l = b + X * (.381 * u);
                for (int v : {-1, 1})
                    box(l + Y * (.116 * v) - Z * .088, .046, .047, .196, obsidianTrim);
                box(l + Y * .116 + Z * .129, .034, .032, .26, oxidized);
            }
            for (int k = 0; k < 4; k++) {
                box(b + Y * (.07 * k - .112), 1.067, .061, .032, maple);
                box(b + Y * .146 + Z * (.069 * k + .051), 1.067, .044, .059, maple);
            }
        }
    }
}
