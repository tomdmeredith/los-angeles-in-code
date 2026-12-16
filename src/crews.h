// Fictional work sites on the relief. Inventory is a composition choice,
// independent of the condition of any real home or building permit.
int crewStage(int i) {
    switch (i) {
    case 2:
    case 8:
    case 10:
    case 16:
    case 23:
    case 25:
    case 34:
    case 45:
    case 49:
    case 59:
    case 68:
    case 77:
    case 83:
    case 91:
    case 112:
    case 139:
        return 1;
    case 3:
    case 7:
    case 9:
    case 13:
    case 20:
    case 22:
    case 29:
    case 37:
    case 46:
    case 55:
    case 63:
    case 72:
    case 81:
    case 99:
    case 116:
    case 126:
        return 2;
    case 4:
    case 5:
    case 11:
    case 18:
    case 24:
    case 31:
    case 40:
    case 50:
    case 57:
    case 65:
    case 69:
    case 79:
    case 88:
    case 105:
    case 119:
    case 131:
        return 3;
    default:
        return 0;
    }
}
bool activeCrew(int i) {
    return crewStage(i) != 0;
}
void crews(int i, float day, float w, float len) {
    const int stage = crewStage(i);
    if (!stage)
        return;
    const bool near = i < 25;
    // Stagger by visibility on the crane move. Keep some work already in
    // progress while the first ridge clears the lower edge of the frame.
    // Our descent sees the near side of the block first. A hip roof
    // catches the light, a portico slides over, framing follows behind.
    const float nearStart = i == 2    ? 77.224f
                            : i == 3  ? 77.46f
                            : i == 4  ? 77.656f
                            : i == 5  ? 76.387f
                            : i == 7  ? 76.89f
                            : i == 8  ? 76.24f
                            : i == 9  ? 77.608f
                            : i == 10 ? 76.563f
                                      : 77.652f;
    const float begin =
        near ? nearStart + .141f * randf(8 * i + 4) : 74.982f + 3.294f * randf(19 * i + 34);
    const float t = day - begin;
    const float x = .5f * w - .127f, y = .5f * len - .115f, z = .112f;
    const float height = 1.89f + .288f * randf(i + 127);
    const Mat fir = scale(rafters, .88), ply = scale(wood, .79), paper = Homes::trim;
    const Mat cover = i % 3 == 0 ? Homes::gray : i % 3 == 1 ? scale(slate, 1.57) : Homes::clay;
    const Mat finish = i % 2 ? Homes::lime : scale(stucco, 1.05);
    // Every loose stack rests on two sleepers. Leave a gap between the lumber
    // and the long wall so the stock can remain in place while the wall rises.
    if (stage == 3) {
        P stock = X * (-x * .588f) + Z * z;
        for (int sign : {-1, 1})
            box(stock + Y * (sign * y * .4) + Z * .055, .79, .118, .11, scale(wood, .45));
        for (int row = 0; row < 3; row++)
            for (int col = -1; col <= 1; col++)
                box(stock + X * col * .205 + Z * (.164 + .108 * row), .192,
                    len * (.638 + .036 * randf(i + row * 17 + col)), .108, row == 2 ? fir : ply);
        for (int s : {-1, 1})
            box(stock + Z * .446 + Y * (s * y * .4), .62, .056, .029, slate);
    }
    if (t <= 0)
        return;
    float rise = contact(t, 1.031, .014);
    float high = z + height * rise;
    if (stage == 3) {
        // A braced rear panel, full wall and a short return. Leave the front open.
        for (int j = 0; j < 3; j++) {
            float lift = contact(t - j * .435, 1.018, .013);
            if (lift < .001)
                continue;
            P right = j == 0 ? X : Y;
            P mid = j == 0 ? Y * y : X * (j == 1 ? x : -x);
            float half = j == 0 ? x : y - .072f;
            if (j == 2) {
                mid += Y * .43 * half;
                half *= .57;
            }
            P a = mid - right * half + Z * z, b = mid + right * half + Z * z;
            int n = j == 2 ? 4 : 7;
            float h = (height - .082) * lift;
            for (int k = 0; k <= n; k++) {
                if (j == 0 && k == 3)
                    continue;
                P p = mixp(a, b, k / float(n));
                box(p + Z * (.5 * h), .118, .118, h, fir);
            }
            P side = crossp(right, Z);
            for (float l : {.044f, h})
                block(mid + Z * (z + l), right * (half * 2 + .119), side * .153, Z * .105, ply);
            block(mid + Z * (z + h * .539), right * (half * 2), side * .103, Z * .093, fir);
            beam(a + side * .094, b + side * .094 + Z * h, .076, .092, scale(wood, .67), side);
        }
        return;
    }
    if (rise < .002)
        return;
    if (stage == 2) {
        // A deep blue door under an unfinished portico. The short stepped
        // parapet and the white projecting room recall the catalog bungalows.
        const float setback = .94, front = -y + setback;
        float body = height * rise;
        box(Y * (.5 * setback) + Z * (z + .5 * body), 2 * x, 2 * y - setback, body, finish);
        if (near) {
            // The joists already committed to the wall plate stay beneath the
            // rolled roof. Leave a return around the shaded courtyard.
            for (int j = 0; j < 9; j++) {
                float a = x * (j - 4) * .239f;
                float run = ramp(.076 + j * .049, .57 + j * .049, t);
                if (run < .001)
                    continue;
                float l = (2 * y - setback) * run;
                box(X * a + Y * (y - l * .5f) + Z * (z + body + .028), .089, l, .056, fir);
            }
            for (float side : {-1.f, 1.f}) {
                box(X * (side * x) + Y * (setback * .5) + Z * (z + body + .016), .114, 2 * y - setback,
                    .069, ply);
            }
        }
        float wing = height * contact(t - .188, 1.051, .016);
        if (wing > .001)
            box(X * (.548 * x) + Y * (-y + .5 * setback) + Z * (z + .5 * wing), .904 * x, setback, wing,
                finish);
        if (t > 1.29) {
            float ready = ramp(1.29, 1.88, t);
            float d = 1.51 * ready;
            box(X * (-.554 * x) + Y * (front - .041) + Z * (z + d * .5), .754, .093, d, Homes::marine);
            if (ready > .01) {
                Homes::window(X * (.545 * x) - Y * y + Z * (z + 1.004), X, .55 * x * ready, .917 * ready,
                              2, 0, true);
                if (near)
                    Homes::window(-X * x + Y * .785 + Z * (z + 1.07), -Y, .981 * ready, .86 * ready, 3,
                                  0, true);
            }
            for (int j : {-1, 1}) {
                float h = 1.746 * contact(t - 1.41 - .14 * j, .531, .022);
                if (h > .001)
                    box(X * ((j < 0 ? -.953f : .022f) * x) - Y * (y - .078) + Z * (z + h * .5), .125,
                        .132, h, fir);
            }
            float span = ramp(2.12, 2.46, t);
            if (span > .001)
                box(X * (-.953 * x + span * .516 * x) - Y * (y - .078) + Z * (z + 1.784),
                    x * span * 1.031, .159, .1, ply);
            for (int j = 0; j < 5; j++) {
                float run = ramp(2.46 + j * .106, 2.818 + j * .106, t);
                if (run > .002) {
                    P tail = X * x * (-.936f + .23f * j) + Y * front + Z * (z + 1.924);
                    beam(tail, tail + (-Y * 1.037 - Z * .059) * run, .097, .087, fir, X);
                }
            }
            float cap = ramp(1.591, 2.39, t);
            if (cap > .002) {
                box(Y * (y - (y - .399) * cap) + Z * (high + .039), 2 * x + .162, (2 * y - .798) * cap,
                    .096, scale(slate, 1.339));
                for (int j : {-1, 1})
                    box(X * x * j + Y * (y - (y - .399) * cap) + Z * (high + .111), .106,
                        (2 * y - .798) * cap, .133, paper);
                box(Y * y + Z * (high + .111), 2 * x, .118, .131, paper);
            }
            // The projecting room remains open between its exposed ceiling joists.
            for (int j = 0; j < 4; j++) {
                float run = ramp(1.917 + .163 * j, 2.388 + .163 * j, t);
                if (run > .001)
                    box(X * x * (.178f + j * .239f) + Y * (front - .556 * run) + Z * (high + .066), .105,
                        1.112 * run, .136, fir);
            }
        }
        return;
    }
    // A low pitched roof. A sliver of exposed timber, foil, and two
    // unfinished courses stay visible even after the final strip is nailed.
    float body = height * rise;
    box(Z * (z + body * .5), 2 * x, 2 * y, body, i % 2 ? siding : finish);
    if (t < .89)
        return;
    float trim = ramp(.885, 1.29, t);
    if (near) {
        Homes::window(-Y * y - X * x * .51 + Z * (z + 1.11), X, .731 * trim, 1.006 * trim, 2, 0, true);
        // Through the side glazing, a work light under the unfinished roof.
        float task =
            i == 2 ? 1.52f * ramp(80.622f, 80.813f, day) * (1 - ramp(84.818f, 85.72f, day)) : 0.f;
        Homes::window(-X * x + Y * y * .314 + Z * (z + 1.11), -Y, .922 * trim, .981 * trim, 2, task,
                      true);
    }
    box(X * x * .425 - Y * (y + .031) + Z * (z + .79 * trim), .719, .085, 1.58 * trim,
        scale(Homes::marine, .811));
    int n = near ? 6 : 4;
    float step = x * 2 / n, peak = .872 + .221 * randf(3 * i);
    for (int j = 0; j <= n; j++) {
        float lift = ramp(1.05 + j * .076f, 1.673 + j * .076f, t);
        if (lift < .001)
            continue;
        P apex = X * (-x + j * step) + Z * (high + .022);
        for (int s : {-1, 1}) {
            P tail = apex + Y * s * y;
            beam(tail, tail + (Z * peak - Y * s * y) * lift, .106, .11, fir, X);
        }
    }
    if (t < 1.706)
        return;
    float spine = ramp(1.702, 2.15, t);
    box(-X * x * (1 - spine) + Z * (high + peak + .016), (2 * x + .164) * spine, .124, .131, ply);
    for (int s : {-1, 1}) {
        P slope = -Y * s * y + Z * peak, normal = unit(Y * s * peak + Z * y);
        for (int j = 0; j < n; j++) {
            int k = s < 0 ? j : n - 1 - j;
            P heel = X * (-x + step * (k + .5)) + Y * y * s + Z * (high + .022);
            float limit = s > 0 ? 1.f : (j < n - 2 ? 1.f : j == n - 2 ? .593f : 0.f);
            float sheet = limit * ramp(2.159f + j * .076, 2.697f + j * .076, t);
            if (sheet < .002)
                continue;
            block(heel + slope * (.5 * sheet) + normal * .081, X * (step - .011), slope * sheet,
                  normal * .059, ply);
            // Expose a band of undersheet and its flashing up against the ridge.
            float foil = ramp(2.368 + j * .076, 2.92 + j * .076, t);
            if (foil > .002 && limit == 1.f)
                block(heel + slope * (.41 * foil) + normal * .114, X * (step - .018),
                      slope * (.82 * foil), normal * .012, scale(Homes::gray, 1.66));
            int rows = near ? 5 : 3;
            for (int row = 0; row < rows; row++) {
                float depth = (row + 1.f) / rows;
                if (depth > limit || row >= rows - (s < 0 ? 2 : 1))
                    break;
                float strip = ramp(2.689 + j * .061 + row * .062, 2.933 + j * .061 + row * .062, t);
                if (strip < .002 || sheet < depth)
                    continue;
                P center = heel + slope * ((row + .5) / rows) + normal * (.144 + .001 * row) +
                           X * ((strip - 1) * step * .5);
                block(center, X * ((step - .012) * strip), slope * (.986 / rows), normal * .058,
                      scale(cover, .772 + .399 * randf(i * 111 + j * 23 + row)));
            }
        }
    }
}
