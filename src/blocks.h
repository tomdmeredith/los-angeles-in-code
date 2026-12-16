// The street plate. Every footprint has its own floor, cornice line,
// long axis and roof triangles. Coordinates and wall UVs in kilometres.
P groundAlong(P p);
namespace street {
struct Facade {
    float x, y, base, parapet, h, dx, dy, w, d, points, faces, coverage;
};
struct Layout {
    vector<Facade> buildings;
    vector<simd_float2> wall, top;
    Layout() {

        // Leave the centre clear for the working landmarks. The plywood
        // blocks around them have the same wall/roof format as the stage.
        for (int j = -17; j <= 17; ++j)
            for (int i = -15; i <= 15; ++i) {
                int k = i + 33 * j + 617;
                float x = 13.68f + i * .145f, y = -5.39f + j * .137f;
                if (hypotf(x - 13.68f, y + 5.39f) < 1.34f || hypotf(x - 12.27f, y + 6.32f) < .41f)
                    continue;
                float w = .06f + .053f * randf(k), d = .063f + .039f * randf(k + 1307);
                float z = elev(x, y);
                buildings.push_back(
                    {x, y, z - .03f, z, .02f + .034f * randf(k + 313), 1, 0, w, d, 4, 2, .7f});
                simd_float2 a = {x - w / 2, y - d / 2}, b = {x + w / 2, y - d / 2},
                            c = {x + w / 2, y + d / 2}, d0 = {x - w / 2, y + d / 2};
                wall.insert(wall.end(), {a, b, c, d0});
                top.insert(top.end(), {a, b, c, a, c, d0});
            }
    }
};
#include "avenue.h"
#include "midcity.h"
void city(float time) {
    using namespace citySeal;
    static const Layout la;
    midcity::draw(time, la);
    int a = 0, b = 0, index = 0;
    for (auto &s : la.buildings) {
        int id = ++index, n = int(s.points), count = int(s.faces);
        const auto *edge = la.wall.data() + a, *lid = la.top.data() + b;
        a += n;
        b += count * 3;
        // All 17 working clearances are cut into the input plate before frame zero.
        float r = hypotf(s.x - 10.3435f, s.y + 9.54f);
        float q = randf(id), seed = randf(id + 291);
        float u = contact(time - 5.911f - r * .281f - .562f * q, 1.027, .041);
        if (u < .01)
            continue;
        // Low blocks arrive with the streets. The steel city is a separate
        // movement. A stack of floor cassettes releases in two or three runs.
        float age = time - 21.89f - .866f * seed - .217f * q;
        // Three fixed parcel marks on the Hill Street and civic approaches.
        // Masonry is in place by the street movement, before the skyline rises.
        auto at = [&](float x, float y) { return hypotf(s.x - x, s.y - y) < .0004f; };
        bool arcade = at(13.9326, -5.4537), loft = at(14.3395, -5.3335);
        bool corner = at(14.2995, -5.4369);
        bool gallery = at(13.88058, -5.30646);
        bool close = arcade || loft || corner;
        float masonry = arcade ? .029f : loft ? .040f : corner ? .096f : 0.f;
        float high = min(1.f, s.h / .188f), foot = max(masonry, min(.033f, s.h * .529f));
        int family = arcade                             ? 1
                     : loft                             ? 2
                     : corner                           ? 0
                     : s.h > .075f                      ? (q < .34   ? 1
                                                           : q < .73 ? 2
                                                                     : 4)
                     : (s.w > s.d * 1.65 && s.h < .046) ? 3
                                                        : (seed < .33   ? 0
                                                           : seed < .72 ? 1
                                                           : q < .67    ? 3
                                                                        : 2);
        age -= .431f;
        int stacks = 1 + (s.h > .044) + (s.h > .103 && s.d > .031);
        float extension = 0;
        for (int j = 0; j < stacks; j++) {
            float span = 1.081f + .419f * high + .344f * q;
            float shift = (.33f + .19f * seed) * j;
            extension += contact(age - shift, span, .034f) / stacks;
        }
        float factor =
            1 + .35f * ramp(.048, .135, s.h) * ramp(.26, .77, hypotf(s.x - 13.43, s.y + 5.43));
        // Keep the sightline through the edge of the Live district open,
        // without moving the adjacent parcels to another side of the street.
        if (s.x < 12.865 && s.x > 12.189 && s.y < -6.238 && s.y > -6.884)
            factor *= .23 + .77 * ramp(24.67, 26.133, time);
        float upper = s.parapet + foot + max(0.f, s.h * factor - foot) * extension;
        float z = s.base + (upper - s.base) * u;
        float H = z - s.base;
        P p = {s.x, s.y, z};
        P x = {s.dx, s.dy, 0}, y = crossp(Z, x);
        // Roof furniture stays on its tested inscribed seat.
        P v = x * (s.w * s.coverage), w = y * (s.d * s.coverage);
        Mat bone = scale(ceramic, .778), copper = scale(oxidized, 1.29);
        Mat palette[] = {Mat{{.501, .145, .051}, .183, .52}, ceramic, copper, maple, obsidianTrim};
        Mat face = scale(palette[family], .58 + .411 * q);
        face.k = 20 + family;
        face.rough = .34f + q * .153f;
        Mat roof = scale(family == 0   ? walnut
                         : family == 1 ? bone
                         : family == 2 ? oxidized
                         : family == 3 ? maple
                                       : obsidianTrim,
                         .41 + .38 * q);
        roof.k = 9;
        Mat edgeStone = family == 0 ? bone : family == 2 ? brass : family == 4 ? copper : maple;
        if (gallery) {
            face = scale(face, .687);
            edgeStone = scale(maple, .71);
            roof = scale(roof, .69);
        }
        // The three sightlines on the civic approach share one level of detail
        // for the whole film. A second, sparser set of outlines breaks up the
        // repeated steel towers behind the skyline.
        float civic = min(hypotf(s.x - 13.882f, s.y + 5.331f),
                          min(hypotf(s.x - 14.19f, s.y + 5.45f), hypotf(s.x - 14.5f, s.y + 5.14f)));
        bool frontage = civic < .376f && s.x > 13.6f && s.h > .018f;
        bool steel = s.h > .078f && hypotf(s.x - 13.35f, s.y + 5.42f) < 1.12f;
        bool workshop = civic < .334f && s.w * s.coverage > .023f;
        bool detail = (frontage || steel) && !gallery;
        float trim = ramp(.003, .014, H);
        for (int j = 0; j < n; j++) {
            auto p = edge[j], q = edge[(j + 1) % n];
            P l = {p.x, p.y, s.base}, r = {q.x, q.y, s.base};
            float run = simd_length(l - r);
            if (run < .00001)
                continue;
            quad(l, r, r + Z * H, l + Z * H, face);
            if (run < .007 || trim < .001 || (!close && !frontage && s.h < .032))
                continue;
            P start = l + Z * H, end = r + Z * H, along = unit(r - l), normal = crossp(along, Z);
            auto line = [&](float below, float width, float height, Mat stone) {
                P h = Z * (below * trim);
                beam(start - h, end - h, width * trim, height * trim, stone);
            };
            line(.00028, .00161, .0011, edgeStone);
            if (close || s.h > .068)
                line(.00156, .00123, .00079, obsidianTrim);
            if (close)
                line(.00271, .00144, .00068, brass);
            if (family == 2 && s.h > .05) {
                for (int k = 1; k <= stacks; k++) {
                    float course = .001f + s.h * k / (stacks + 1);
                    float lock = ramp(course + .001f, course + .005f, H);
                    if (lock > .001)
                        line((H - course) / trim, .00148 * lock, .00156 * lock, copper);
                }
            }
            if (gallery && run > .021f && crossp(Z, along).y < .44f) {
                avenue::gallery(l, along, -normal, run, H, time);
                // The south wing of the L-shaped footprint has a broad, verified
                // roof seat outside the small inscribed rectangle at its centroid.
                if (run > .089f) {
                    for (int k = 0; k < 3; k++) {
                        P bearing = start + along * (.018f + k * .026f) + normal * .012f;
                        avenue::monitor(bearing, along * .021f, normal * .011f, .00483f * u, 6, copper);
                    }
                }
            }
            // Full-depth masonry piers and copper brise-soleil give the wider
            // street walls different rhythms. Register each with the window bays.
            if (detail && run > .022f && (!close || loft)) {
                float pitch = family == 0   ? .0045f
                              : family == 1 ? .0068f
                              : family == 2 ? .0038f
                              : family == 3 ? .0082f
                                            : .0052f;
                int bays = max(1, int(roundf(run / pitch)));
                int step = family == 0 ? 3 : family == 1 ? 2 : family == 2 ? 4 : family == 3 ? 2 : 3;
                P span = (r - l) / bays;
                Mat pilaster = family == 0   ? scale(walnut, 1.2)
                               : family == 1 ? bone
                               : family == 2 ? scale(copper, 1.53)
                                             : edgeStone;
                for (int k = 1; k < bays; k++) {
                    if (k % step != 0)
                        continue;
                    P foot = l + span * k;
                    float width = (family == 2 || steel) ? .00101f : .00142f;
                    block(foot + Z * (H * .5f) - normal * .00029f, along * width, normal * .00074f,
                          Z * H, pilaster);
                    if (frontage)
                        block(foot + Z * (H - .0022f * trim) - normal * .000319f,
                              along * (width * 1.71f), normal * .00087f, Z * (.00148f * trim),
                              family == 2 ? brass : edgeStone);
                }
                if (frontage)
                    line(.0043f, .00151f, .00095f, family == 0 ? scale(walnut, 1.78) : obsidianTrim);
                if (steel && family != 2)
                    line(.0091f, .00143f, .00184f, copper);
            }
            if (loft && run > .021f) {
                // Projecting steel sun hoods above the ribbon glazing on the civic
                // approach. Bronze edges are continuous around the returns.
                for (int k = 2; k < 14; k += 2) {
                    float course = .0042f * k;
                    float lock = ramp(course + .001f, course + .004f, H);
                    if (lock > .01f)
                        line((H - course) / trim, .00147f * lock, .00111f * lock,
                             k % 4 ? scale(ceramic, .55) : obsidianTrim);
                }
            }
            if (!close)
                continue;
            // Raised ceramic bars, dentils and paired lintels follow the returns.
            int bays = max(1, int(roundf(run / (family == 0 ? .0045f : family == 1 ? .0068f : .0038f))));
            P span = (r - l) / bays;
            for (int k = 0; k <= bays; k++) {
                P base = l + span * k;
                if (family != 2 && k % 2 == 0) {
                    block(base + Z * H * .49, along * .00086, normal * .00119, Z * H * .98, edgeStone);
                    block(base + Z * (H - .0023f * trim), along * .00137, normal * .00149,
                          Z * (.00152f * trim), bone);
                }
                if (k == bays)
                    continue;
                P mid = base + span * .5;
                if (family != 2)
                    block(mid + Z * (H - .0017 * trim), span * .47, normal * .00168, Z * (.00088 * trim),
                          bone);
                if (family == 1) {
                    for (int j = 1; j < 11; j++) {
                        float z0 = .0058f * j;
                        float grown = ramp(z0 + .001, z0 + .003, H);
                        if (grown > .001)
                            block(mid + Z * z0, span * .832, normal * (.00172 * grown),
                                  Z * (.00052 * grown), j % 3 ? bone : copper);
                    }
                }
            }
        }
        for (int j = 0; j < 3 * count; j += 3) {
            auto i = vs.size();
            for (int k = 0; k < 3; k++)
                vertex(P{lid[j + k].x, lid[j + k].y, z}, Z, roof);
            ids.insert(ids.end(), {uint32_t(i), uint32_t(i + 1), uint32_t(i + 2)});
        }
        if (s.coverage < .2 || s.d * s.coverage < .009)
            continue;
        float h = (.0024 + .0042 * seed) * u;
        float snap = contact(age - .856 - .53 * high, .79, .034);
        if (workshop && family == 3 && !gallery) {
            avenue::monitor(p, v * .785f, w * .627f, h, 4, seed > .4f ? roof : oxidized);
        } else if (family == 0) {
            // Brick lofts have sawtooth north lights and a separate flue.
            for (int i = -1; i <= 1; i++) {
                P at = p + v * (i * .238);
                block(at + Z * h * .22, v * .215, w * .619, Z * h * .44, obsidianTrim);
                block(at + Z * h * .604, v * .21 + Z * h * .33, w * .631, Z * h * .114, copper);
                block(at + Z * h * .606 + v * .099, v * .012, w * .596, Z * h * .34, brass);
            }
            if (workshop) {
                for (int i = -1; i <= 1; i++)
                    for (int j : {-1, 0, 1}) {
                        P at = p + v * (i * .238) + w * (.21f * j) + Z * h * .666f;
                        block(at, v * .217f + Z * h * .332f, w * .024f, Z * h * .068f, brass);
                    }
            }
            P stack = p - v * .397 + w * .31;
            tube(stack, stack + Z * h * 1.8, .00184 * u, walnut, 8, .00144 * u);
            tube(stack + Z * h * 1.75, stack + Z * h * 1.99, .00184 * u, brass, 8);
        } else if (family == 1 || family == 4) {
            float rise = h * (.554f + (high * .65f + .84f) * snap);
            int levels = family == 1 ? 2 : 4;
            // Divided roof glass at the street corner in the near foreground.
            if (arcade) {
                for (int i = -1; i <= 1; i++) {
                    P base = p + Z * (rise * 2.078f) + v * (i * .172f);
                    avenue::monitor(base, v * .147f, w * .41f, rise * .64f, 4, copper);
                }
            }
            for (int k = 0; k < levels; k++) {
                P at = p + Z * (rise * (k + .5));
                block(at, v * (.746 - .157 * k), w * (.72 - .143 * k), Z * rise, k ? edgeStone : roof);
                if (k == levels - 1)
                    block(at + Z * rise * .52, v * (.756 - .157 * k), w * (.734 - .143 * k),
                          Z * rise * .117, brass);
                if ((workshop || steel) && k == 0) {
                    // Lift enclosure doors and horizontal louvres break up the flat roof.
                    for (int side : {-1, 1}) {
                        P point = at + w * (side * .361f);
                        block(point, v * .572f, w * .014f, Z * (rise * .68f), obsidianTrim);
                        block(point + w * (side * .006f), v * .602f, w * .018f, Z * (rise * .116f),
                              copper);
                    }
                }
            }
        } else if (family == 2) {
            block(p + Z * h * .5, v * .732, w * .433, Z * h, obsidianTrim);
            for (int k : {-1, 1}) {
                P origin = p + v * (.21 * k) + Z * h;
                float r = .142 * s.d * s.coverage;
                tube(origin, origin + Z * h * .46, r, copper, 12);
                tube(origin + Z * h * .46, origin + Z * h * .52, r * .841, brass, 12);
                if (workshop || steel) {
                    tube(origin + Z * h * .52, origin + Z * h * .532, r * .72f, obsidianTrim, 12);
                    for (int j = -1; j <= 1; j++)
                        block(origin + Z * h * .535f + y * (r * .323f * j), x * (1.16f * r),
                              y * (.104f * r), Z * (.036f * h), copper);
                }
            }
        } else if (s.w > .031f) {
            for (int k : {-1, 1}) {
                block(p + Z * h * .5 + w * (k * .186), v * .749, w * .322 - Z * (h * k), Z * h * .236,
                      roof);
            }
            block(p + Z * h, v * .77, w * .066, Z * h * .173, edgeStone);
        }
    }
}
} // namespace street
