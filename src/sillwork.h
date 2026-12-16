// The same small bench units as the original front-door mechanism.
// The raised side sill is the mouth of a real pocket below the slab.
namespace finish {
using namespace Homes;
const Mat bronze = {{.39, .178, .059}, .673, .42}, blued = {{.04, .108, .127}, .48, .498};
// A stepped washer and a hex head, measured outwards from the bearing face.
void nut(P p, P out, float r) {
    tube(p, p + out * (r * .27f), r, washer, 16, r * .92f);
    tube(p + out * (r * .27f), p + out * (r * .76f), r * .68f, iron, 6);
    tube(p + out * (r * .76f), p + out * (r * .88f), r * .68f, scale(iron, 1.58), 6, r * .55f);
}
// The two returns of a ridge strap lie flat against the opposing
// rafters. Follow each pitch separately as the ridge takes its load.
void strap(P peak, P heel, P axis, float halfHeight, float seat) {
    if (seat < .002f)
        return;
    P d = unit(heel - peak), n = unit(Z - d * simd_dot(d, Z));
    P root = peak + d * .023 + n * (halfHeight + .007f);
    scantling(root + d * (.093f * seat), d * (.186f * seat), axis * .079, n * .017, iron);
    float drive = ramp(.79f, 1.f, seat);
    if (drive > .01f)
        nut(root + d * .133 + n * .0085, n, .029f * drive);
}
void magazine(float day, float w, float len) {
    size_t first = vs.size();
    float end = w * .5f + .305f, span = len * .285f;
    // A thin cast pan, two stops and exposed cylindrical bearings. The
    // horizontal daylight between the foundation and slab is .075 units.
    box(P{2.675, 0, -.12}, 1.32, 2 * span + .34, .18, scale(ash, .59));
    for (int s : {-1, 1}) {
        P seat = Y * (s * (span + .108f)) + X * 2.675;
        scantling(seat + Z * .037, X * 1.32, Y * .188, Z * .16, blued);
        scantling(seat + Z * .123, X * 1.32, Y * .109, Z * .017, bronze);
        for (int j = 1; j < 5; j++)
            nut(seat + X * (.301f * (j - 2)) + Z * .1315, Z, .029f);
    }
    for (int j = 0; j < 11; j++) {
        P p = X * (end + .06f + j * .1185f) + Z * .015f;
        // Keep the two burnished bands flush with the roller. The contact
        // plane is .015 + .038, exactly the underside of the bottom board.
        Mat barrel = j % 4 ? scale(blued, 1.47f + .23f * randf(116 + j)) : bronze;
        tube(p - Y * (span - .192f), p + Y * (span - .192f), .038f, barrel, 16, -1, false);
        for (int s : {-1, 1}) {
            P out = Y * s, edge = p + out * span;
            tube(edge - out * .192, edge - out * .114, .038, scale(iron, 2.05f), 16, -1, false);
            tube(edge - out * .114, edge - out * .039, .038, barrel, 16, -1, false);
            tube(edge - out * .039, edge - out * .022, .038, washer, 16, .025, false);
            tube(edge - out * .022, edge + out * .021, .025, iron, 12);
            tube(edge + out * .002, edge + out * .024, .046, bronze, 16, .051);
            P cap = edge + out * .202;
            tube(cap - out * .004, cap + out * .012, .051, scale(blued, 1.38), 16, .044);
            nut(cap + out * .012, out, .034);
        }
    }
    // Each sheet travels into the pocket, indexing the sheets already
    // inside it. Retract the retaining fingers and lower the remaining stock.
    float pass[4], fall[4];
    for (int k = 0; k < 4; k++) {
        float t = day - 81.101f - .585f * k;
        pass[k] = ramp(0, .407f, t);
        fall[k] = ramp(.339f, .562f, t);
    }
    for (int k = 0; k < 4; k++) {
        float x = 2.247f - 1.018f * pass[k], z = .0735f;
        for (int i = 0; i < k; i++) {
            z += .041f * (1 - fall[i]);
            x += .103f * (1 - fall[i]);
        }
        for (int i = k + 1; i < 4; i++)
            x -= .806f * pass[i];
        for (int j = 0; j < 4; j++)
            scantling(P{x + .188f * j, 0, z}, Y * (2 * span), X * .172f, Z * .041f,
                      scale(k % 2 ? wood : rafters, .81f + .19f * randf(37 * k + j)));
    }
    for (int i : {-1, 1}) {
        // Bronze gates stop the top layers while the bottom course feeds.
        box(P{2.097f, (span - .029f) * i, .237f}, .078f, .309f, .092f, blued);
        box(P{2.097f, (span + .096f) * i, .188f}, .078f, .08f, .14f, blued);
        box(P{2.097f, (span - .18f) * i, .224f}, .078f, .123f, .225f, blued);
        box(P{2.097f, (span - .18f) * i, .339f}, .098f, .147f, .037f, bronze);
        box(P{2.097f, (span - .18f) * i, .109f}, .088f, .132f, .011f, bronze);
        nut(P{2.097f, (span - .18f) * i, .3575f}, Z, .036f);
        nut(P{2.097f, (span + .083f) * i, .283f}, Z, .031f);
    }
    // The folded door uses the front of the slab. Feed only into the
    // rear bay, with all the bearings and both gates on the same offset.
    for (; first < vs.size(); ++first)
        vs[first].p += Y * .474f;
}

void sash(P front, float scaleUp, float day) {
    // The front projection has a real opening between the two fixed rails.
    // From the same glazed blue as next door, assemble the side channels.
    // The upper light slides behind the lower one and seats under the lintel.
    float sill = .198f + .68f * scaleUp + .0455f;
    float gap = 1.25f * scaleUp - .091f;
    float set = ramp(84.493f, 84.818f, day);
    if (gap < .461f || set < .003f)
        return;
    size_t begin = vs.size();
    float tall = min(.569f, (gap - .018f) * .5f) * set;
    P foot = front + X * .852f - Y * .414f + Z * sill;
    Mat blue = scale(marine, 1.92), pale = scale(trim, .938);
    for (int side : {-1, 1}) {
        P jamb = foot + X * (side * .677f);
        box(jamb + Z * (gap * .5f * set), .072, .194, gap * set, pale);
        box(jamb + Z * (gap * .5f * set) - Y * .099, .035, .014, gap * set, blue);
    }
    box(foot - Y * .064 + Z * .006, 1.447, .217, .047 * set, pale);
    // Water table with a sloped cap, a drip edge and two little returns.
    block(foot - Y * .15, X * 1.51, Y * .125 + Z * (.019 * set), Z * (.046 * set), trim);
    box(foot - Y * .195 - Z * (.032 * set), 1.481, .023, .018 * set, scale(pale, .68));
    for (int side : {-1, 1}) {
        P center = foot + X * (side * .669f) - Y * .112;
        box(center + Z * (.5 * gap * set), .067, .026, gap * set, trim);
        box(center - Z * (.05 * set), .094, .082, .081 * set, pale);
    }
    float lift = ramp(84.807f, 85.236f, day);
    for (int k : {0, 1}) {
        P seat =
            foot + Z * (.014f + tall * .5f + (gap - tall - .023f) * lift * k) + Y * (k ? .044f : -.045f);
        Mat sky = {{.055, .159, .202}, .609, .212};
        // The glass stays unlit. The brass meeting rails are on separate tracks.
        box(seat, 1.266, .037, tall * .934, sky);
        for (int s : {-1, 1}) {
            box(seat + Z * (s * tall * .454f), 1.281, .074, .089 * tall, pale);
            box(seat + X * (s * .614f), .046, .074, tall, pale);
        }
        for (int j = -1; j <= 1; j++)
            box(seat + X * (j * .309f) - Y * .023, .028, .027, tall, blue);
        if (k == 0) {
            P catchBase = seat + Z * (tall * .449f) - Y * .044;
            box(catchBase, .162, .028, tall * .089, bronze);
            for (int sign : {-1, 1}) {
                P screw = catchBase + X * (sign * .061f) - Y * .014;
                tube(screw, screw - Y * .007, .011 * set, washer, 8);
            }
            float lock = ramp(85.188, 85.343, day) * 1.41;
            P stud = catchBase - Y * .014;
            P handle = X * cosf(lock) + Z * sinf(lock);
            tube(stud, stud - Y * .041, .023 * set, iron, 12);
            block(stud + handle * .036 - Y * .035, handle * .094, Y * .019,
                  crossp(handle, Y) * (.024 * set), washer);
        }
    }
    // Advance the cassette from the already standing right-hand channel.
    // It cannot bridge the opening before the ledge itself reaches the left.
    float reach = ramp(84.493f, 84.739f, day);
    if (reach < 1.f) {
        reach = max(reach, .004f);
        for (; begin < vs.size(); begin++) {
            V &v = vs[begin];
            v.p.x = 1.565f + (v.p.x - 1.565f) * reach;
            v.n = unit(v.n / P{reach, 1, 1});
        }
    }
}
} // namespace finish
namespace finish {
// A restrained detail shared by the occupied cottage and the new doorway.
// The motif is a glazed four-petal flower assembled from little cut lozenges.
void rosettes(P middle, P up, int count) {
    P face = crossp(X, up);
    for (int i = 0; i < count; i++) {
        P center = middle + X * ((i - (count - 1) * .5f) * .154f);
        block(center, X * .151, face * .018, up * .131, scale(marine, 1.7f));
        for (int side : {-1, 1}) {
            P d = X * (.034f * side), v = up * (.031f * side);
            P p = center + face * .011;
            quad(p + X * .003, p + v + X * .017, p + v * 1.773, p + v - X * .017, trim);
            quad(p + up * .003, p + d + up * .018, p + d * 1.73, p + d - up * .018, scale(clay, 1.17));
        }
        block(center + face * .012, X * .026, face * .007, up * .026, brass);
    }
}

// Each flag spans the bend in the walk. A narrow arris catches the
// lamp along the upper edge, with a darker vertical cut down to grade.
void flagstone(P back, P front, float width, float depth, int seed) {
    Mat stone = scale(cement, .732f + .129f * randf(773 + seed));
    stone.k = 218;
    P edge = X * (width * .5f), run = (front - back) * (.014f / (back.y - front.y));
    P shoulder = edge - X * .014f;
    P rim[] = {back - edge, front - edge, front + edge, back + edge};
    P top[] = {back + run - shoulder, front - run - shoulder, front - run + shoulder,
               back + run + shoulder};
    quad(top[0], top[1], top[2], top[3], stone);
    for (int k = 0; k < 4; k++) {
        int j = (k + 1) % 4;
        P a = rim[k] - Z * .011, b = rim[j] - Z * .011;
        quad(a, b, top[j], top[k], scale(stone, 1.07));
        quad(rim[k] - Z * depth, rim[j] - Z * depth, b, a, scale(stone, .68));
    }
}
void threshold(float x, float front, float walk) {
    // The four porch boards end .564 beyond the wall face. Two deep
    // treads share the rise with the step up to the deck at .14.
    float rise = (.14f - walk) / 3.f;
    for (int j = 0; j < 2; j++) {
        P back = X * x + Y * (front - .564f - .296f * j) + Z * (walk + (2 - j) * rise);
        flagstone(back, back - Y * .296f, 1.59f, .174f, 12 + j);
    }
    // Lay the cottage rosettes face up, bedded just below the surface
    // of the top tread. Only the glaze and the cut flowers sit proud.
    rosettes(X * x + Y * (front - .676f) + Z * (walk + 2 * rise - .004f), Y, 10);
}

void bench() {
    // A carpenter's square, scribed scale and a red pencil where the
    // blue door was set out. Everything rests on the two existing planks.
    P seat = X * (-2.742f) + Z * .6735;
    box(seat + X * .116 + Y * .352 + Z * .009, .053, .811, .018, blued);
    box(seat - X * .019 + Y * .721 + Z * .009, .241, .071, .018, blued);
    for (int i = 0; i < 15; i++)
        box(seat + X * .129 + Y * (.007 + i * .046) + Z * .019, i % 3 == 0 ? .021 : .013, .009, .004,
            brass);
    box(seat - X * .084 + Y * .319 + Z * .016, .039, .459, .032, tile);
    tube(seat - X * .084 + Y * .549 + Z * .016, seat - X * .084 + Y * .609 + Z * .016, .016, wood, 6,
         .002);
    for (int k = 0; k < 6; k++) {
        float x = -2.865f + .048f * k;
        box(P{x, -.807f, .677f}, .024, .076, .007, scale(wood, .485));
    }
}

void site(Group parcel, P origin, P ex, P ey) {
    auto g = [&](float x, float y, float lift = 0.f) {
        P here = inlay(origin + (ex * x + ey * y) * parcel.modelScale);
        return P{x, y, (here.z - origin.z - .000196f) / parcel.modelScale + lift};
    };
    Mat terra = {{.237, .141, .089}, .072, .639}, stone = scale(cement, .78), iron = scale(blued, .47);
    // Surveyed local gutter axis. Worn stone kerbs leave a break for
    // the existing driveway and a socket around the final cast post.
    auto curb = [&](float x, float offset = 0.f) {
        return g(x, -6.394f - .01691f * x + offset, .000457f / parcel.modelScale);
    };
    for (int j = 0; j < 21; j++) {
        float x = -5.224f + .511f * j;
        if ((x > -2.525f && x < -1.323f) || (x > 2.54f && x < 4.956f))
            continue;
        P a = curb(x - .25f), b = curb(x + .25f);
        beam(a + Z * .004, b + Z * .004, .077, .043, scale(stone, .824f + .248f * randf(53 + j)));
        beam(a - Y * .081, b - Y * .081, .069, .014, scale(ash, .733));
    }
    // Housing, shutters and two retaining bars of a small storm grate.
    P lid = curb(-3.72f, -.274f) - Z * (.000241f / parcel.modelScale);
    box(lid + Z * .012, .716, .357, .049, iron);
    for (int i = -5; i <= 5; i++)
        box(lid + X * (.059f * i) + Z * .039, .027, .317, .021, cast);
    for (int s : {-1, 1})
        box(lid + Y * (s * .166) + Z * .038, .704, .029, .031, cast);
    P meter = g(1.806f, -5.746f, .055f);
    box(meter, .529, .343, .051, stone);
    box(meter + Z * .03, .461, .278, .031, iron);
    for (int j = -2; j <= 2; j++)
        box(meter + X * (j * .081) + Z * .049, .051, .226, .015, scale(cast, .628));
    // Low, reused terra-cotta garden edging. Keep the open side of the
    // walkway bare. The working site, curb and neighboring lots stay clear.
    for (int side : {-1, 1}) {
        float x = side < 0 ? -4.249f : 3.995f;
        int count = side < 0 ? 23 : 15;
        for (int j = 0; j < count; j++) {
            float y = (side < 0 ? -5.661f : -1.907f) + .358f * j;
            if (j == 6 || j == 7 || j == 14)
                continue;
            P p = g(x, y, .049);
            float l = .1f + .053f * randf(j * 6 + side);
            block(p, X * .108f, Y * .334f, Z * l, scale(terra, .67f + .511f * randf(91 + j)));
        }
        for (int j = 0; j < count - 1; j++) {
            if (j % 4 == 1)
                continue;
            float y = (side < 0 ? -5.644f : -1.902f) + .364f * j + .088f * randf(21 + j);
            P p = g(x + side * (.216f + .191f * randf(44 + j)), y, .031f);
            float spread = .171f + .222f * randf(j * 7 + side);
            for (int k = 0; k < 19; k++) {
                float a = 2.399f * k + 3 * j;
                P d = polar(a), lat = crossp(d, Z);
                float reach = spread * (.45f + .57f * randf(k + j * 9));
                P tip = p + d * (reach * (1 - .035f * k)) + Z * (reach * (.35f + .051f * k));
                P mid = mixp(p, tip, .512f) + Z * (.114f * reach), edge = lat * (.119f * reach);
                Mat l = scale(k % 3 ? leaf : siding, .57f + .55f * randf(k + j + 5));
                quad(p, mid - edge, tip, mid + edge, l);
            }
            for (int k = 0; k < 7; k++) {
                P q = p + polar(2.399f * k) * (.163f + .084f * randf(k * 7 + j));
                sphere(q, .038f + .019f * randf(k * 7 + j + 2),
                       scale(ash, .6f + .54f * randf(j + k * 34)), 6, P{1.3, .91, .68});
            }
        }
    }
    // A cut curb and a tongue of brushed concrete bridge the driveway
    // to the street. The short clay joints turn in under the landing.
    for (int j = 0; j < 5; j++) {
        float x = 2.905f + j * .335f;
        P a = g(x, -6.055f, .058), b = curb(x, -.072f) + Z * .011;
        P c = curb(x + .328f, -.072f) + Z * .011, d = g(x + .328f, -6.055f, .058);
        quad(a, b, c, d, scale(stone, .781));
    }
    for (int i = 0; i < 15; i++) {
        float y = -2.883f - .207f * i;
        for (int side : {-1, 1}) {
            if (side > 0 && i >= 5 && i <= 10)
                continue;
            P p = g(3.745f + .897f * side, y, .053f);
            box(p, .091, .193, .071, scale(terra, .8f + .34f * randf(78 + i)));
        }
    }
}
} // namespace finish
