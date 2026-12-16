// A two-plane pantograph. Consecutive bars sharing an eye already land
// on opposite sides of the bushing. Machine the pin just once per joint.
void pantograph(float h, float top) {
    const Mat bronze = {{.47, .176, .043}, .69, .35}, steel = {{.25, .22, .18}, .78, .294};
    float spread = sqrtf(1.67f * 1.67f - h * h);
    float theta = atan2f(h, spread);
    auto pin = [&](P p, float angle, bool bridge) {
        if (bridge)
            tube(p - Y * .522, p + Y * .522, .036, steel, 10);
        for (int side : {-1, 1}) {
            P out = Y * side, eye = p + out * .522;
            tube(eye - out * .107, eye + out * .105, .086, bronze, 16);
            P face = eye + out * .104;
            tube(face, face + out * .016, .103, jade, 28, .09);
            tube(face + out * .016, face + out * .024, .067, gold, 20, .058);
            tube(face + out * .024, face + out * .036, .049, soot, 16);
            tube(face + out * .036, face + out * .048, .038, steel, 6, .033);
            P slot = X * cosf(angle) + Z * sinf(angle);
            block(face + out * .049, slot * .059, out * .008, crossp(slot, Y) * .011, soot);
        }
    };
    // The underside of the car carries two bronze guideways with opposing
    // sliding shoes. Both upper axles travel the same distance as the feet.
    P car = Z * top;
    box(car - Z * .092, 1.921, 1.915, .025, granite);
    box(car - Z * .11, 1.68, 1.662, .029, soot);
    for (int k : {-1, 1}) {
        P rail = car + Y * k * .522;
        box(rail - Z * .135, 1.934, .264, .036, bronze);
        for (int s : {-1, 1}) {
            box(rail + Y * s * .116 - Z * .156, 1.935, .029, .037, gold);
            P shoe = rail + X * s * spread * .5f;
            box(shoe - Z * .167, .197, .187, .037, jade);
            for (int j : {-1, 1})
                box(shoe + Y * j * .106 - Z * .212, .093, .016, .092, steel);
        }
        box(car + Y * k * .839 - Z * .118, 1.813, .047, .047, brass);
        box(car + X * k * .89 - Z * .118, .047, 1.635, .047, brass);
    }
    for (int k = -2; k <= 2; k++)
        box(car + X * k * .324 - Z * .13, .053, .791, .037, bronze);
    for (int n = 0; n <= 4; n++) {
        P c = Z * (1.723f - .254f + n * h);
        for (int s : {-1, 1})
            pin(c + X * s * spread * .5f, s * theta, n == 4 || n == 0);
        if (n == 4)
            break;
        pin(c + Z * .5 * h, -theta, true);
        for (int side : {-1, 1})
            for (int d : {-1, 1}) {
                P u = c + Y * (.522 * side + d * .059) - X * d * spread * .5,
                  v = u + X * d * spread + Z * h;
                P run = unit(v - u), cross = crossp(run, Y);
                Mat metal = d > 0 ? bronze : gold;
                // Paired flanges frame a milled slot between each pair of eyes.
                for (int k = 0; k < 2; k++) {
                    P mid = mixp(u, v, .25f + .5f * k);
                    // A recessed web reads in silhouette. Keep the lip high enough
                    // to throw its shadow across the web at the end of the stroke.
                    Mat web = scale(metal, d > 0 ? 1.09f : .87f);
                    block(mid, run * .665, cross * .082, Y * .052, web);
                    for (int s : {-1, 1}) {
                        block(mid + cross * (s * .061), run * .76, cross * .052, Y * .082, metal);
                        block(mid + cross * (s * .079), run * .761, cross * .016, Y * .094,
                              d > 0 ? brass : parchment);
                        P shoulder = mid + run * (s * .298);
                        block(shoulder, run * .154, cross * .148, Y * .084, metal);
                        tube(shoulder + Y * side * .041, shoulder + Y * side * .052, .022, steel, 8);
                    }
                }
            }
    }
}
