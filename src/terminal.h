// California Plaza has a dispatch room and a flat awning. Only the
// Hill Street entrance should read as a freestanding triumphal arch.
void dispatch(float t) {
    using namespace civicworks;
    auto trim = scale(orange, .78);
    P datum = {0, .654f, 3.867f};
    for (int j : {-1, 1}) {
        for (float v : {-.52f, .51f}) {
            P p = datum + X * j * 1.216 + Y * v;
            box(p + Z * .608, .142, .143, 1.216, trim);
            box(p + Z * .097, .18, .172, .201, soot);
            box(p + Z * 1.105, .168, .169, .212, orange);
            box(p + Z * 1.176, .193, .198, .034, brass);
        }
        P q = datum + X * j * .757 + Y * .43;
        box(q + Z * .545, .754, .34, 1.09, trim);
        box(q + Z * .622 - Y * .179, .496, .051, .618, soot);
        for (int k = -1; k <= 1; k++)
            box(q + X * k * .144 - Y * .211 + Z * .633, .013, .025, .571, brass);
        box(q + Z * .579 - Y * .213, .508, .023, .019, brass);
        box(q + Z * .325 - Y * .212, .628, .134, .047, orange);
    }
    for (int j = 0; j < 4; j++)
        box(datum + Z * (1.102 + .059 * j), 2.754 - .058 * j, 1.431 - .045 * j, .061,
            j == 1 ? soot : trim);
    for (int k = 0; k < 9; k++)
        box(datum + Z * 1.318 + X * (k - 4) * .284, .268, 1.207, .025, scale(jade, .759));
    // Two monitors and a small finial lift the parapet over the booth.
    box(datum + Z * 1.424 + X * .435, 1.41, .852, .217, trim);
    box(datum + Z * 1.55 + X * .435, 1.469, .941, .041, soot);
    for (int j = -1; j <= 1; j++) {
        P p = datum + X * (.435 + j * .613) + Z * 1.591 - Y * .326;
        box(p, .124, .144, .158, trim);
        sphere(p + Z * .094, .084, brass, 10);
        flyPennant(p + Z * .17, .38, t + .8 * j);
    }
}
