// Downtown in relief. The atlas in optics.metal uses the same course and
// half-bay offsets. Every detail is tied to the survey wall, never the lens.
namespace avenue {
using namespace citySeal;

// The long return along Hill Street. Fixed stone architraves, with just
// the shop shades working as the cars release. Units are map metres here.
void gallery(P base, P along, P out, float length, float H, float t) {
    int bays = max(1, int(roundf(length / .0082f)));
    float bay = length * 1000 / bays;
    P A = along * .001f, B = out * .001f, C = Z * .001f;
    float top = H * 1000, up = ramp(4, 14, top);
    if (up < .01f)
        return;
    Mat sand = scale(ceramic, .68), rim = scale(maple, .74), shadow = scale(walnut, .73);
    auto fascia = [&](P root, float w, float d, float h, Mat finish) {
        block(root + B * (.46f * d), A * w, B * (1.08f * d), C * h, finish);
    };
    // A continuous green tile string course under the dentilled parapet.
    P cap = base + C * top;
    fascia(cap + A * (bay * bays * .5) - C * (1.11f * up), bay * bays, .40f * up, 1.09f * up, oxidized);
    fascia(cap + A * (bay * bays * .5) - C * (1.66f * up), bay * bays, .59f * up, .25f * up, brass);
    // A continuous socle absorbs the slope at street level. The lower
    // triangle of terrain otherwise clips through a row of open transoms.
    float plinth = min(7.546f, top);
    fascia(base + A * (bay * bays * .5) + C * (plinth * .5f), bay * bays, .202f, plinth, shadow);
    fascia(base + A * (bay * bays * .5) + C * (plinth - .15f), bay * bays, .425f, .3f, sand);
    for (int j = 0; j <= bays; j++) {
        float x = clamp(j * bay, .67f, bays * bay - .67f);
        P foot = base + A * x;
        bool spine = (j == 0 || j == bays || j % 3 == 0);
        fascia(foot + C * (.5f * top), spine ? 1.05f : .63f, spine ? .58f : .35f, top, sand);
        fascia(foot + C * (top - 1.15f * up), 1.3f, .71f * up, 1.14f * up, rim);
        if (spine) {
            fascia(foot + C * (.492f * top), .34f, .643f, .923f * top, rim);
            fascia(foot + C * (top - 2.14f * up), .81f, .66f * up, .74f * up, brass);
        }
        if (j == bays)
            continue;
        P center = base + A * ((j + .5f) * bay);
        for (int floor = 1; floor < 9; floor++) {
            float story = 7.4f * floor;
            float seat = ramp(story + 1.5f, story + 3.5f, top);
            if (seat < .001f)
                break;
            P sill = center + C * (story + .94f);
            fascia(sill - C * .28f, bay * .84f, .285f * seat, .38f * seat, shadow);
            fascia(sill, bay * .86f, .55f * seat, .32f * seat, rim);
            float show = ramp(story + 6.92f, story + 7.52f, top);
            if (show < .001f)
                continue;
            // True soffits, inboard and outboard faces. Outer stone is warmer
            // above the spring line, with a slightly proud cast key at the crown.
            P pivot = center + C * (story + 3.922f);
            P radial = A * (bay * .39f), rise = C * 2.59f;
            P front = B * (.383f * show);
            P inside = radial;
            for (int k = 1; k <= 10; k++) {
                float theta = k * (PI * .1f);
                P next = radial * cosf(theta) + rise * sinf(theta);
                P a = pivot + inside, b = pivot + next, c = pivot + next * 1.141f,
                  d = pivot + inside * 1.141f;
                quad(a, b, b + front, a + front, shadow);
                quad(a + front, b + front, c + front, d + front, k % 3 ? rim : sand);
                quad(c, d, d + front, c + front, rim);
                inside = next;
            }
            fascia(pivot + C * 2.813f, .73f, .61f * show, .87f * show, sand);
            if (floor != 1)
                continue;
            // The cloth unrolls from an axle above each shop window. Rigid
            // stays run on two vertical tracks. Solve the lower guide height
            // from a fixed stay length instead of stretching the bar.
            float q = contact(t - 14.826f - .071f * (bays - j), .834f, .018f);
            P axle = pivot + C * .22f + B * .158f;
            P roll = B * (.025f + .504f * q) - C * (.164f + 1.456f * q);
            P hem = axle + roll;
            tube(axle - A * (bay * .337f), axle + A * (bay * .337f), .000163f - .000052f * q, walnut, 8);
            for (int i = -3; i <= 3; i++) {
                P row = axle + A * (bay * .089f * i);
                block(row + roll * .5f, A * (bay * .089f), roll, (C * .343f + B) * .052f,
                      abs(i) == 2 ? scale(ceramic, .53) : oxidized);
            }
            block(hem - C * .109f, A * (bay * .63f), B * .13f, C * .229f, brass);
            for (int side : {-1, 1}) {
                P rail = axle + A * (side * .305f * bay) - B * .093f;
                P tip = hem + A * (side * .305f * bay) - C * .086f;
                float depth = simd_dot(tip - rail, out);
                P foot = tip - out * depth - Z * sqrtf(.00089f * .00089f - depth * depth);
                block(rail - C * 1.39f, A * .126f, B * .153f, C * 2.83f, walnut);
                beam(foot, tip, .000076f, .000073f, brass, along);
            }
        }
    }
}

// Parallel copper-and-glass monitors on a common curb. The long axis is
// the ridge. Both pitches and the end walls meet on the same four bearings.
void monitor(P p, P axis, P across, float height, int lights, Mat pane) {
    P sill = p + Z * (height * .42f), crest = p + Z * height;
    block(p + Z * (height * .209f), axis, across, Z * (height * .422f), obsidianTrim);
    for (int i : {-1, 1}) {
        P eave = sill + across * (.5f * i);
        quad(eave - axis * .5f, eave + axis * .5f, crest + axis * .5f, crest - axis * .5f, pane);
        P end = sill + axis * (i * .5f);
        uint32_t v = vs.size();
        for (P at : {end - across * .5f, end + across * .5f, crest + axis * (i * .5f)})
            vertex(at, unit(axis) * i, walnut);
        ids.insert(ids.end(), {v, v + 1, v + 2});
        for (int j = 0; j <= lights; j++) {
            P at = axis * (float(j) / lights - .5f);
            beam(eave + at, crest + at, .00031f, .00033f, j == 0 || j == lights ? brass : obsidianTrim);
        }
    }
    beam(crest - axis * .5f, crest + axis * .5f, .00053f, .00039f, brass);
}
} // namespace avenue
