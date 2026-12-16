#include <metal_stdlib>
using namespace metal;
struct Cam {
    float3 eye, r, u, f, sun, sx, sy, center, lamp;
    float4 par, atmo, misc, light, day, points, boulevard[48];
};
struct V {
    float3 p, n, c;
    float4 m, edge;
};
struct O {
    float4 pos [[position]];
    float3 p, n, c;
    float4 m, edge;
};
float3 shadow(float3 p, constant Cam &a) {
    p -= a.center;
    return float3(dot(p, a.sx), dot(p, a.sy), .5 - dot(p, a.sun) / a.par.w * .2);
}
vertex float4 shade(uint i [[vertex_id]], device V *v [[buffer(0)]], constant Cam &a [[buffer(1)]]) {
    return float4(shadow(v[i].p, a), 1);
}
// Stop down on the berth and expose through the entrance pupil.
// Blend back into the wider photographic treatment before the next set.
float pupilWeight(float t) {
    return smoothstep(37.27, 38.21, t) * (1. - smoothstep(42.1, 44.03, t)) +
           smoothstep(46.63, 48.48, t) * (1. - smoothstep(68.25, 70.94, t)) +
           smoothstep(94.13, 95.33, t) * (1. - smoothstep(98.78, 99.95, t));
}
// Pair opposite points around the central shutter sample. Radii are
// stratified in area. The 11-sample subset uses the even entries, with
// nearly equal second moments and low correlation with shutter time.
constant float2 pupilDisc[12] = {float2(0.),
                                 float2(-.07164, -.65548),
                                 float2(-.06011, .93057),
                                 float2(.29213, -.78122),
                                 float2(.49778, -.60076),
                                 float2(.15106, -.38871),
                                 float2(.90657, .36695),
                                 float2(.56432, .45087),
                                 float2(-.15179, -.25281),
                                 float2(.47180, .19564),
                                 float2(-.58756, .05101),
                                 float2(-.88224, .06529)};
vertex O vert(uint i [[vertex_id]], device V *v [[buffer(0)]], constant Cam &a [[buffer(1)]]) {
    V b = v[i];
    float3 p = b.p - a.eye;
    float z = dot(p, a.f);
    float2 screen = float2(dot(p, a.r), dot(p, a.u));
    // Shift each projection sideways about the working plane. Both scales
    // share the aperture phase and the same focus point in world space.
    // Even on a wide survey, see around the nearer rooflines before
    // reconstructing the remaining defocus. Keep the title plate fixed.
    float d = mix(.31 * (1. - smoothstep(85., 88., a.day.w)), 1., pupilWeight(a.day.w));
    int q = int(a.points.w * 23.) - 11;
    float2 pupil = pupilDisc[abs(q)] * (q < 0 ? -1. : 1.);
    float stop = smoothstep(48.31, 50.33, a.day.w) * (1. - smoothstep(58.5, 59.9, a.day.w));
    float exposure = min(.0086, a.par.z * mix(.476, .33, stop));
    // Open the lens on the near ribs. Let the street drop out of focus
    // through the lattice while keeping the light on the houses steady.
    float grille = smoothstep(40.06, 41.03, a.points.z) * (1. - smoothstep(43.62, 45.68, a.points.z));
    exposure *= 1. + .796 * grille;
    screen += pupil * (d * exposure * 2. * (z - a.par.y)) * float2(.5625, 1.);
    return {float4(screen, z - a.par.x, z), b.p, b.n, b.c, b.m, b.edge};
}
float h(float2 p) {
    float3 x = fract(p.xyx * .1031);
    x += dot(x, x.yzx + 33.33);
    return fract((x.x + x.y) * x.z);
}
float ns(float2 p) {
    float2 i = floor(p), u = fract(p);
    u = u * u * (3 - 2 * u);
    return mix(mix(h(i), h(i + float2(1, 0)), u.x), mix(h(i + float2(0, 1)), h(i + 1), u.x), u.y);
}
constexpr sampler sm(filter::linear, mip_filter::linear, address::clamp_to_edge);
// Bridge across the tiny survey silhouette of the original pier
// under the enlarged model. sea depth is packed at eight metres.
float4 coastInk(float4 ink, float2 p) {
    float k = smoothstep(-10.54, -10.32, p.y) * (1. - smoothstep(-10.083, -10.014, p.y));
    float shore = -8.82 - 1.18 * (p.y + 10.23);
    float dist = (shore - p.x) * .645;
    float water = smoothstep(-.005, .005, dist);
    return mix(ink, float4(ink.rg, water, saturate(dist / 2.04)),
               k * (1. - smoothstep(.41, .69, abs(dist))));
}
constexpr sampler pc(filter::linear, compare_func::less_equal);
// Skylight above the marine inversion. In clear air the blue end of the
// spectrum dominates side scatter. At grazing angles a warm, forward-
// scattering veil hides the open Pacific and successive coastal ranges.
float3 atmosphere(float3 dir, float4 day, float stage, bool detail) {
    float h = max(0., dir.z), mu = dot(dir, day.xyz), ep = saturate(mu);
    float z = day.z, sunUp = smoothstep(-.084, .15, z);
    float blue = smoothstep(-.151, .013, z), high = smoothstep(.064, .48, z);
    float west = pow(ep, 7.), streak = exp(-h * 9.3);
    float3 overhead = mix(float3(.009, .022, .085), float3(.028, .094, .307), blue);
    overhead = mix(overhead, float3(.023, .171, .51), high);
    float3 distance = mix(float3(.073, .142, .355), float3(.356, .457, .646), blue);
    distance = mix(distance, float3(.56, .752, 1.01), high);
    float3 ray = mix(overhead, distance, exp2(-h * 9.21)) * (.86 + .36 * mu * mu);
    float3 low = mix(float3(.266, .155, .28), float3(.847, .489, .319), sunUp);
    low = mix(low, float3(1.04, 1.057, 1.094), high);
    float3 c = mix(ray, low, .63 * exp(-h * 14.));
    float pink = exp(-abs(z + .051) * 12.);
    c += pink * float3(.271, .031, .033) * exp(-abs(h - .144) * 6.);
    float haze = exp(-abs(z - .042) * 5.1);
    c += float3(.283, .27, .19) * west * high;
    c += float3(1.738, .282, .012) * west * haze * (streak + .213);
    c += float3(.569, .089, .032) * haze * exp(-h * 4.85) * pow(ep, 2.);
    float3 gold = mix(float3(1., .254, .037), float3(1., .734, .44), smoothstep(-.025, .319, z));
    float aerosol = pow(ep, 29.) * .27 + pow(ep, 179.) * .45;
    c += gold * aerosol * smoothstep(-.13, .056, z);
    if (detail) {
        // Two independent decks. The streaks bend with the upper wind
        // while the low stratus hugs the western horizon.
        float2 across = dir.xy;
        // Follow the surveyed horizon even inside the rotated hero sets.
        if (stage == 0 && day.w < 10.)
            across = float2(-dir.y, dir.x);
        if (stage == 3)
            across = float2(.704 * dir.x - .710 * dir.y, .710 * dir.x + .704 * dir.y);
        float2 deck = across / (.132 + h) + float2(.0154, -.0041) * day.w;
        float2 w = deck + float2(.27, -.22) * ns(deck * 2. + .1);
        float2 uv = float2(dot(w, float2(.84, .54)), dot(w, float2(-.54, .84)));
        uv *= float2(2.51, 6.96);
        uv.y += .73 * ns(uv * .29) + .29 * ns(uv * 1.556);
        float v = .46 * ns(uv) + .29 * ns(uv * 2.23) + .159 * ns(uv * 4.51) + .091 * ns(uv * 10.27);
        float vap = .47 * ns(deck * float2(3., 6.)) + .34 * ns(deck * 15.) + .19 * ns(deck * 36.);
        float cirrus = smoothstep(.554, .779, v) * smoothstep(.02, .152, h) * (.58 + .42 * ns(.45 * uv));
        // Below the cloud plane, fade the last angular sample into the
        // inversion instead of projecting it vertically to the water.
        float horizonSoft = mix(1., smoothstep(-.021, .057, dir.z), smoothstep(75.3, 79.4, day.w));
        if (stage == 4 && day.w >= 67. && day.w < 71.833334)
            horizonSoft = mix(1., smoothstep(-.026, .059, dir.z), smoothstep(67., 68.4, day.w));
        float bank = horizonSoft * (1. - smoothstep(.026, .084, h + .146 * (.5 - vap))) *
                     smoothstep(.265, .651, vap);
        float coral = exp(-abs(z + .045) * 10.);
        float3 lit = mix(float3(.117, .11, .217), float3(1.25, .419, .165), blue);
        lit += float3(.501, .044, .067) * coral;
        lit = mix(lit, float3(1.3, 1.236, 1.159), high);
        c = mix(c, lit * (.56 + v),
                cirrus * (.115 + .54 * haze) * (1. - .42 * smoothstep(53., 72., day.w)));
        c = mix(c, mix(float3(.099, .097, .169), float3(.682, .723, .777), sunUp) * (.59 + vap * .59),
                bank * .52);
        float gap = length(dir - day.xyz);
        float limb = (1. - smoothstep(.0056, .0076, gap)) * smoothstep(-.003, .001, dir.z);
        float halo = exp(-gap * 15.) * .69 + exp(-gap * 55.) * 3.78;
        c += (1. - .61 * bank - .57 * cirrus) * gold *
             ((37. * limb + halo) * smoothstep(-.02, .065, z) + limb * 15.);
    }
    float sunrise = 1. - smoothstep(1.75, 7.46, day.w);
    if (day.w > 52.) {
        float low = smoothstep(52., 65., day.w);
        float sunset = smoothstep(69., 76., day.w);
        float warm = exp(-abs(z - .018) * 6.23);
        float edge = exp(-h * 6.) * pow(ep, 4.);
        c *= mix(float3(1.), float3(1.173, .886, .569), low * warm * (.39 + .59 * edge));
        c += float3(.93, .153, .018) * edge * low * (.243 + .617 * warm) * smoothstep(-.105, -.002, z);
        float night = smoothstep(78.58, 82.27, day.w);
        c *= 1. - .264 * smoothstep(78.45, 79.67, day.w) * (1. - smoothstep(80.37, 82.21, day.w));
        c *= 1. - float3(.565, .386, .148) * night * (1. - .61 * streak);
        c = mix(c, float3(.054, .089, .253) + float3(.282, .076, .047) * exp(-h * 10.), .292 * night);
        c += float3(.046, .003, .002) * low * streak;
        float hot = pow(ep, 62.) * smoothstep(-.062, .023, z) * sunset;
        c *= 1. - hot * float3(.001, .162, .53);
        c += hot * float3(.73, .112, .013);
        c *= 1. - night * (1. - .852 * streak) * float3(.52, .143, .002);
        c += night * (1. - streak) * float3(.001, .018, .102);
    }
    return mix(c, c * float3(.59, .591, .669) + float3(.201, .064, .024) * exp(-abs(dir.z - .066) * 9.),
               sunrise);
}

// Store the first sunlit surface as a secondary diffuse emitter. Its
// projection already accounts for incidence. The alpha channel records
// the normal incidence left after the surface finish, for glossy objects.
struct Incident {
    float4 pos [[position]];
    half4 exitance;
};
vertex Incident incident(uint i [[vertex_id]], device V *v [[buffer(0)]],
                         constant Cam &a [[buffer(1)]]) {
    V b = v[i];
    float3 pigment = b.m.w == 1 ? float3(.263, .151, .074) : b.c;
    float matte = 1. - .81 * b.m.x;
    float cosine = abs(dot(b.n, a.sun));
    return {float4(shadow(b.p, a), 1), half4(half3(saturate(pigment) * matte), half(cosine))};
}
fragment half4 radiance(Incident o [[stage_in]]) {
    return o.exitance;
}
// Exponential marine inversion, integrated along the ray in survey km.
// Adapted from Meridian outdoor.metal. Elevation on the table is exaggerated.
float denseAir(float h0, float h1) {
    float low = max(0., min(h0, h1)), high = max(h0, h1);
    float span = (high - low) / .216;
    float above = span < .001 ? 1. - span * .5 + span * span / 6. : (1. - exp(-span)) / span;
    float base = saturate(-min(h0, h1) / max(.00001, abs(h1 - h0)));
    return high <= 0. ? 1. : mix(above * exp(-low / .216), 1., base);
}
// Reflect the moving, opaque miniature about the surface of the
// channel. Ground and sky are already supplied by the water material.
struct Ghost {
    float4 position [[position]];
    float4 tint;
    float height;
};
vertex Ghost mirrorVert(uint i [[vertex_id]], device V *v [[buffer(0)]], constant Cam &a [[buffer(1)]]) {
    V b = v[i];
    float3 p = b.p;
    if (b.m.w == 6. || b.m.w == 13. || b.m.w == 2.)
        return {float4(0., 0., -2., 1.), float4(0.), -1.};
    p.z = -.023 - p.z;
    p -= a.eye;
    float z = dot(p, a.f);
    float2 uv = float2(dot(p, a.r), dot(p, a.u));
    float lit = .18 + .54 * abs(dot(b.n, a.sun));
    float3 side = b.c * lit + b.c * min(4.8, b.m.z) * 1.7;
    return {float4(uv, z - a.par.x, z), float4(side, 1.), b.p.z + .0115};
}
fragment half4 mirrorLight(Ghost o [[stage_in]]) {
    if (o.height < 0.)
        discard_fragment();
    return half4(o.tint);
}
// The water, sky dome and the last surveyed tessellation all meet
// the same bank of sea air. Nothing here varies with screen x or y.
float3 channelAir(float3 view) {
    float h = smoothstep(-.083, .13, view.z);
    float warm = pow(saturate(.59 + .41 * dot(view.xy, float2(.81, .585))), 3.);
    float3 low = mix(float3(.296, .302, .363), float3(.421, .329, .302), warm);
    return mix(low, float3(.097, .178, .338), h);
}
fragment float4 frag(O o [[stage_in]], constant Cam &a [[buffer(1)]],
                     depth2d<float> depth [[texture(0)]], texture2d<float> atlas [[texture(1)]],
                     texture2d<float> lanes [[texture(2)]], depth2d<float> canopy [[texture(3)]],
                     texture2d<float> flux [[texture(4)]], texture2d<float> reflected [[texture(5)]],
                     constant float4 &field [[buffer(2)]]) {
    float3 p = o.p, eye = a.eye - p, N = normalize(o.n), E = normalize(eye), L = a.sun;
    if (dot(N, E) < 0)
        N = -N;
    float dist = length(eye), tm = a.misc.x, kind = o.m.w, met = o.m.x, rough = o.m.y, glow = o.m.z;
    // Keep the source finish and underlying stock distinct. Derivatives
    // are taken before any branch on a piece of the miniature.
    int ink = int(round(kind));
    kind = float(ink);
    bool dockFinish = (ink >= 201 && ink <= 207);
    bool vitreous = ink >= 213 && ink <= 215;
    if (vitreous || ink == 216)
        kind = 0;
    bool cargoWood = ink == 210;
    // Independent surfaces at the Bank lantern. These selectors come from
    // construction, never from a change in the light falling on a panel.
    bool prism = ink == 217, ashlar = ink == 218, plaza = ink == 219;
    if (prism || ashlar || plaza || ink == 220 || ink == 221 || ink == 222)
        kind = 0;
    if (dockFinish || ink == 208 || ink == 209 || cargoWood || ink == 211 || ink == 212)
        kind = 0;
    float2 footprint = fwidth(o.edge.xy);
    // Express the landing in the coordinate system of the boardwalk on
    // both charts. The ochre beach tucks below the Pacific at x = 16.024.
    float2 ea = float2(.70384531565, .71035327242);
    float2 upCoast = float2(-ea.y, ea.x);
    float2 seaMark = p.xy - float2(-9.18, -9.97) + .446 * ea;
    float2 strand = a.misc.w == 3 ? p.xy : float2(dot(seaMark, ea), dot(seaMark, upCoast)) / .026;
    float km = a.misc.w == 3 ? .026 : 1.;
    float3 px = dfdx(p), py = dfdy(p);
    float reliefFoot = length(abs(px) + abs(py)) * km;
    bool beach = kind == 12;
    if (beach) {
        if (a.misc.w == 4) {
            // Respect the street survey on the return to the map. Let the
            // incoming tide run up the sand a little further on the approach.
            float2 uv = .5 + (p.xy + float2(0, 16)) / float2(65.536, -65.536);
            float water = coastInk(atlas.sample(sm, uv), p.xy).b;
            float d = 16.024 + 3.526 * smoothstep(20., 43., abs(strand.y)) +
                      34.70 * smoothstep(39., 83., abs(strand.y));
            if ((a.day.w > 82.5 && water > .5) || (a.day.w <= 82.5 && strand.x < d))
                discard_fragment();
        }
        kind = 0;
    }
    if (kind == 14) {
        // Continue the engraved street grid as the towers fill the frame.
        float2 km = float2(14.665, -17.895) + p.xy * .0098;
        float4 ink = atlas.sample(sm, .5 + (km + float2(0, 16)) / float2(65.536, -65.536));
        float grain = ns(p.xy * float2(.58, 21.) + ns(p.xy * .37) * 1.31);
        float road = smoothstep(.092, .52, ink.r) * smoothstep(9., 28., length(p.xy));
        float3 tone = mix(o.c * (.72 + .29 * grain), float3(.574, .337, .139), road * .86);
        float bank = smoothstep(12., 79., dist);
        tone = mix(tone, float3(.186, .184, .218), bank * .831);
        // Bury the edge of the table in an air sample on the same ray.
        float3 skyRay = atmosphere(-E, a.day, a.misc.w, true);
        float3 aglow =
            skyRay * mix(float3(.436, .544, .69), float3(1.), smoothstep(.65, .977, dot(-E, a.day.xyz)));
        float wisp = .45 * ns(p.xy * .092) + .55 * ns(p.xy * .321);
        tone *= float3(.65, .64, .71);
        tone = mix(tone, aglow, smoothstep(28., 108., dist + 6.1 * wisp));
        return float4(tone, dot(-eye, a.f));
    }
    if (ink == 223 || ink == 224) {
        // Matte miniatures beyond the working set. Share a physical distance
        // through the change in camera units. Keep the diffuse key and fill
        // on the same scale as the ground, outside the hero's focus exposure.
        bool inland = ink == 224;
        float distanceKM = dist * (a.misc.w == 0 ? .058 : 1.);
        float up = saturate(N.z), facing = saturate(dot(N, L));
        float slope = pow(saturate(dot(N, normalize(float3(-.55, -.46, .71)))), 3.);
        float3 light = float3(.18, .189, .241) * (.69 + .52 * up);
        light += float3(.45, .272, .145) * (.66 * facing + .34 * slope);
        float3 panel = light * o.c + float3(.017, .013, .017) * up;
        if (!inland)
            panel += float3(.019, .012, .009) + o.c * float3(.159, .106, .071) * (.42 + .58 * up);
        panel += o.c * glow * .39;
        float airDepth = smoothstep(.29, inland ? 7.8 : 5.4, distanceKM);
        float3 veil = inland ? float3(.282, .153, .151) : float3(.138, .119, .142);
        float3 tone = mix(panel, veil, .09 + .53 * airDepth);
        // On the long approach, houses and ground enter the marine layer
        // together. Preserve the contrast of the near handmade pieces.
        if (inland)
            tone = mix(tone, float3(.527, .322, .259), .83 * smoothstep(8., 21., distanceKM));
        return float4(tone, dot(-eye, a.f));
    }
    if (kind == 13) {
        float2 uv = .5 + (o.c.xy + float2(0, 16)) / float2(65.536, -65.536);
        float4 ink = atlas.sample(sm, uv);
        float2 rel = o.c.xy - float2(11.54, -38.49);
        float2 dock = float2(dot(rel, float2(.94765, .31931)), dot(rel, float2(-.31931, .94765))) / .058;
        if ((dock.x > -1.19 && dock.x < 3.1 && dock.y > -6.89 && dock.y < 4.8) || ink.b > .52)
            discard_fragment();
        float earth = smoothstep(.028, .62, o.c.z);
        float strata = smoothstep(.65, .84, fract(o.c.z * 16.));
        float gleam = saturate(dot(N, L));
        float fibers = ns(o.c.xy * float2(18., 551.) + 1.49 * ns(o.c.xy * 26.));
        float3 clay = mix(float3(.186, .126, .079), float3(.089, .129, .157), earth);
        clay *= .84 + .29 * fibers;
        float groove = smoothstep(.14, .77, ink.r);
        float2 cuts = fract(o.c.xy * float2(17., 9.));
        float seam = smoothstep(.959, 1., max(cuts.x, cuts.y));
        // Engraving on the flat apron, in a quieter register than the load.
        float2 courses = o.c.xy * float2(78., 163.);
        float2 aa = max(fwidth(courses), float2(.004));
        float2 rim = 1. - smoothstep(float2(.026), .026 + aa, abs(fract(courses) - .5));
        float inked = dot(rim, 1. - smoothstep(.29, .81, aa));
        clay *= .94 + .178 * ns(floor(o.c.xy * 17.)) - .083 * inked * (1. - earth);
        clay += float3(.201, .138, .059) * groove;
        clay *= 1. - .108 * seam;
        clay += float3(.093, .058, .028) * (1. - earth) * smoothstep(.04, .21, ink.r);
        clay *= .73 + .56 * gleam - .093 * strata;
        clay += float3(.085, .058, .021) * ink.r;
        float ridge = smoothstep(11., 128., dist);
        float3 tint = mix(float3(.373, .396, .51), float3(.602, .537, .53), smoothstep(46., 155., dist));
        float3 tone = mix(clay, tint, .036 + .572 * ridge) * float3(.59, .566, .674);
        // Atmospheric perspective includes the low saddle behind the
        // gantry. Match sky colour on a single ray at the edge of the mesh.
        float3 backdrop = atmosphere(-E, a.day, 0, true);
        float through = smoothstep(.65, .977, dot(-E, a.day.xyz));
        float exchange = smoothstep(8., 14., a.day.w) * (1. - smoothstep(61., 69., a.day.w));
        backdrop *= mix(float3(1.), float3(.436, .544, .69), exchange * (1. - through));
        float distant = smoothstep(54., 149., dist);
        float mountains = smoothstep(.017, .256, o.c.z);
        tone =
            mix(tone, backdrop, distant * (1. - .639 * mountains * (1. - smoothstep(105., 146., dist))));
        if (a.misc.w == 0 && a.points.z >= 1199. / 24. && a.points.z < 1290. / 24.) {
            float2 plot =
                float2(dot(dock, float2(.917, .398)), dot(dock, float2(-.398, .917))) * float2(.58, .85);
            float2 block = floor(plot), pad = abs(fract(plot) - .5);
            float bay = ns(block * 4.87);
            float open = (1. - smoothstep(.31, .404, pad.x)) * (1. - smoothstep(.22, .36, pad.y));
            float berth = open * smoothstep(.31, .66, bay);
            float apron = (1. - smoothstep(.019, .15, o.c.z)) * smoothstep(12., 23., dist);
            float light = exp(-length((pad - float2(.365, .36)) * float2(1., 1.6)) * 25.) *
                          smoothstep(.61, .78, bay) * (.16 + .84 * ns(floor(plot * 1.75) * 1.73));
            float3 sheds = mix(float3(.077, .071, .083), float3(.217, .17, .136), bay);
            tone = tone * float3(.69, .68, .79) +
                   apron * (sheds * berth + float3(1., .46, .124) * light * 4.1);
            tone = mix(tone, channelAir(-E), smoothstep(23., 78., dist));
        }
        return float4(tone, dot(-eye, a.f));
    }
    if (kind == 8)
        return float4(o.c * glow, dot(-eye, a.f));
    float4 day = a.day;
    float altitude = day.z, dayTime = day.w;
    float noon = smoothstep(.04, .62, altitude), litSky = smoothstep(-.158, .118, altitude);
    float beamUp = smoothstep(-.009, .106, altitude);
    float after = 1. - smoothstep(-.157, -.004, altitude);
    if (kind == 6) {
        float3 sky = atmosphere(-E, day, a.misc.w, true);
        float blue = smoothstep(8., 14., dayTime) * (1. - smoothstep(61., 69., dayTime));
        float fromDisk = smoothstep(.65, .977, dot(-E, day.xyz));
        sky *= mix(float3(1.), float3(.436, .544, .69), blue * (1. - fromDisk));
        if (a.misc.w == 0 && a.points.z >= 1199. / 24. && a.points.z < 1290. / 24.)
            sky = mix(channelAir(-E), sky * float3(.66, .76, .86), smoothstep(.009, .146, -E.z));
        return float4(sky, 400);
    }
    float3 col = o.c;
    if (beach) {
        float2 s = strand * float2(1., .143);
        float r = ns(s * float2(47., 8.));
        float ripple = ns(s * float2(6.12, 1.87));
        float tide = 16.42 + .36 * sin(.43 * strand.y + 1.6 * tm) + .68 * ripple;
        float sand = smoothstep(tide - .73, tide + 1.19, strand.x);
        float matte = .862 + .303 * r + .131 * (ns(s * 1.31) - .5);
        col *= matte * mix(float3(.421, .476, .608), float3(.814, .918, 1.), sand);
        rough = .316 + .473 * sand;
        N = normalize(N + float3((.05 * r + .068 * ripple - .059), .054 * (r - .5), 0.));
    }
    float tL = a.misc.x;
    float vintage = 1. - .47 * smoothstep(81.91, 82.85, tL);
    float timber = 0.;
    // Quads carry distances from the cut. Turned parts and the concert
    // sheets carry rest positions instead. Survey surfaces stay on the map.
    bool rest = o.edge.w < -.5;
    float2 wh = rest ? float2(20.) : o.edge.xy + o.edge.zw;
    bool panel = !rest && !all(abs(wh - 20.) < .001);
    float3 stock = rest ? o.edge.xyz : panel ? float3(o.edge.xy, 0.) : p;
    if (kind == 1 || kind == 2 || beach || (kind >= 15 && kind <= 17))
        stock = p;
    if (kind == 9 && !panel)
        stock.z = 0.; // roofs lift straight up
    // A lens move may change the visible frequencies, never the pitch
    // of the tooling. Use the units of each set, independent of distance.
    float scaleF = a.misc.w == 4   ? .93
                   : a.misc.w == 3 ? .96
                   : dayTime < 10. ? 1.331
                   : dayTime < 47. ? 1.46
                                   : 1.58;
    if (kind == 7 || kind == 9 || kind >= 20)
        scaleF = 19.;
    float2 loc = stock.xy + stock.z * float2(.49, .84);
    float ident = met * .713 + rough * .361;
    float2 q = loc * scaleF;
    // The pigment of each fixed stock in the harbour distinguishes
    // adjacent battens without using the crane's changing position.
    if (a.misc.w == 0 && dayTime > 47. && panel && kind == 0 && glow < .12 && !cargoWood) {
        float batch = dot(o.c, float3(.71, .47, .13));
        q += batch * float2(.59, 1.37);
        ident += batch * .41;
    }
    float2 dq = fwidth(q);
    float spanQ = length(dq);
    float fine = (ns(q * 176) - .5) * (1. - smoothstep(.32, 1.26, spanQ * 176.));
    float grain = (ns(q * 59) - .5) * (1. - smoothstep(.4, 1.48, spanQ * 59.));
    float cloud = (ns(q * 3) - .5) * (1. - smoothstep(.47, 1.66, spanQ * 3.));
    float scratch =
        (ns(q * float2(9, 430)) - .5) * (1. - smoothstep(.33, 1.23, length(dq * float2(9, 430))));
    bool dressed = ashlar || (panel && ink == 0 && dayTime < 31. && o.c.g > .298 && o.c.r > o.c.g &&
                              met < .245 && rough > .36 && glow < .1);
    bool painted = a.misc.w == 0 && dayTime > 47. && !cargoWood && !dockFinish;
    if (painted) {
        grain *= .57;
        fine *= .48;
        cloud *= .75;
    }
    float3 rad = float3(0);
    float dashMask = 0.;
    float3 laneLight = 0.;
    if (cargoWood) {
        // The ribs are cut vertically and the recessed courses run fore
        // and aft. A batten's pigment is fixed at assembly in crate().
        float2 board = wh.x > wh.y ? loc.yx : loc;
        float2 pitch = wh.x > wh.y ? footprint.yx : footprint;
        float2 st = board + o.c.r * float2(.873, 2.91);
        float bend = ns(st * float2(13., 2.7)) + .31 * ns(st * float2(37., 6.4)) - .655;
        float across = st.x + .0105 * bend;
        float figure = ns(float2(across * 31., st.y * 2.31)) - .5;
        float ray = ns(float2(across * 158., st.y * 6.32)) - .5;
        float strand = ns(float2(across * 496., st.y * 17.1) + .52 * ray) - .5;
        float base = 1. - smoothstep(.29, 1.27, 31. * pitch.x);
        float lines = 1. - smoothstep(.31, 1.17, 158. * pitch.x);
        float pore = 1. - smoothstep(.33, 1.14, 496. * pitch.x);
        float growth = sin(across * 558. + 1.67 * figure + 1.28 * ray);
        cloud = figure * base;
        grain = (1.22 * ray - .229 * growth) * lines;
        fine = strand * pore * .84;
        scratch = (smoothstep(.21, .49, strand) - .097) * pore;
        float salt = smoothstep(.49, .8, ns(st * float2(18., 25.))) * scratch;
        float3 honey = float3(.877, .504, .218) * o.c.r;
        col = honey * (.985 + .067 * bend - .088 * scratch) + float3(.071, .058, .046) * salt;
        rough = .387 + .07 * ray * lines + .042 * salt;
    } else if (kind != 1 && kind != 2 && glow < .12 && !dockFinish && !vitreous) {
        // Waxed veneer, with long grain following the long axis of each sawn face.
        // On a square cut the grain has no preferred axis. Fade the
        // anisotropic layer there so a growing face never flips its grain.
        float aspect = abs(wh.x - wh.y) / max(.0001, max(wh.x, wh.y));
        float sawn = panel ? smoothstep(.025, .28, aspect) : 1.;
        float2 f = (panel && wh.x > wh.y ? q.yx : q) + ident;
        float drift = ns(f * float2(6., 1.67)) + .42 * ns(f * float2(16., 4.1));
        float ring = 74. * f.x + 3.7 * drift;
        float ray = ns(float2(ring, f.y * 4. + ns(f * 2.))) - .5;
        float early = sin(ring * 1.74 + ray * 2.8) * .5;
        float Late = ns(float2(ring * .221, f.y * 1.11)) - .5;
        float cracks = smoothstep(.763, .95, ns(float2(ring * 2.71, f.y * 10.1) + drift));
        float pitch = fwidth(ring);
        float keep = sawn * (1. - smoothstep(.28, 1.36, pitch));
        Late *= sawn * (1. - smoothstep(.37, 1.46, pitch * .222));
        cracks *= 1. - smoothstep(.29, 1.13, pitch * 2.71);
        timber = (1. - smoothstep(.34, .86, met)) * vintage;
        if (dressed || prism || plaza || ink == 220 || ink == 221 || ink == 222)
            timber = 0.;
        // Intact painted signs and housings have a finer tooth. Avoid
        // stamping the same split in every pair of enamel plates.
        if (painted) {
            keep *= .31;
            Late *= .45;
            cracks = 0.;
        }
        // Fired shards keep their glaze. Reserve long pores for the wood
        // and the backing, with a fine stipple on the coloured inlays.
        if (a.misc.w == 0 && dayTime > 33. && dayTime < 47.) {
            float glaze = 1. - smoothstep(.22, .53, rough);
            timber *= 1. - .53 * glaze;
            keep *= 1. - .66 * glaze;
            Late *= 1. - .66 * glaze;
            // The two halves of a broken tile share an uncut interior edge.
            // Do not draw a wood seam across it, even on the white chips.
            if (abs(o.edge.w - 1.) < .00001 || abs(o.edge.x - 1.) < .00001) {
                keep = 0.;
                Late = 0.;
                grain *= .58;
                cloud *= .45;
            }
        }
        float lum = dot(col, float3(.29, .61, .1));
        float3 pigment =
            mix(float3(.38, .129, .056), float3(1., .823, .578), smoothstep(.135, .89, lum));
        pigment = mix(pigment, float3(.26, .453, .411), smoothstep(.0, .085, col.g - col.r));
        float3 stain = mix(col, pigment * sqrt(lum), .58 * timber);
        col = stain * (1. + timber * (.43 * Late + keep * (.38 * ray + .167 * early - .54 * cracks)));
        rough += timber * (.074 + keep * (.24 * ray + .19 * cracks - .073 * early));
        scratch = mix(scratch, keep * (ray + .41 * early), timber);
    }
    if (kind == 1) {
        if (a.misc.w == 2 && length(p.xy - float2(-.45, -1.58)) >= 14.67)
            return float4(.009, .013, .019, dot(-eye, a.f));
        float2 uv = float2(.5) + (p.xy + float2(0, 16)) / float2(65.536, -65.536);
        float4 r = atlas.sample(sm, uv);
        if (dayTime > 82.5 && a.misc.w == 4)
            r = coastInk(r, p.xy);
        // Replace the survey pier and its distance contours only inside
        // the landing during the inbound move. Use the local sand slope.
        if (a.misc.w == 4 && dayTime > 67. && dayTime < 71.84) {
            float gap = 16.024 + 3.526 * smoothstep(20., 43., abs(strand.y)) - strand.x;
            float seal =
                (1. - smoothstep(19., 30., abs(strand.y))) * (1. - smoothstep(38., 58., abs(gap)));
            float4 tideline = float4(r.rg, smoothstep(-.13, .12, gap), saturate(.026 * gap / 2.04));
            r = mix(r, tideline, seal * smoothstep(67., 68.8, dayTime));
        }
        float2 core = float2(10.3435, -9.54);
        float radial = length(core - p.xy);
        float age = tm - 2.86 - 1.53 * (1. - smoothstep(10.3, 14.45, tm));
        // At first the street front is slow enough to see each turn in
        // the grid. Accelerate as the frame grows to contain the basin.
        float travel = max(0., tm - 5.771);
        float reach = travel * (.623 + min(3.88, travel * travel * .255));
        // Stagger each inlaid street rather than illuminating a circular rim.
        float index = floor(p.x * 8.33 + p.y * 3.7);
        float tooth = (h(float2(index, 2.)) - .5) * .196;
        float built = smoothstep(radial - .094, radial + .094, reach + tooth);
        float highway = smoothstep(radial - .53, radial + .53, max(0., (tm - 8.21) * 7.46));
        float line = smoothstep(.011, .384, r.r) * built * (mix(1., .018, smoothstep(81.28, 82.53, tm)));
        // Leave the engraving visible beyond the modeled blocks. The
        // bronze spurs bridge the difference in scale at the edge.
        if (tm > 42.12 && tm < 48.) {
            float2 local = abs((p.xy - float2(14.665, -17.895)) / .0098 + float2(.8, 5.));
            float inset = max(local.x - 19.6, local.y - 28.35);
            line *= 1. - (1. - smoothstep(-1., 7., inset)) * smoothstep(42.12, 43.07, tm) *
                             (1. - smoothstep(45., 48., tm));
        }
        // The strip follows both surveyed carriageways and each connector.
        // Read phase as a vector. Trilinear filtering dissolves distant lamps.
        float4 strip = lanes.sample(sm, uv);
        float highwayInk = strip.r * (1. - smoothstep(81.28, 82.53, tm));
        float2 run = (strip.ba - 128. / 255.) * (255. / 127.);
        float direction = run.x * dfdy(run.y) - run.y * dfdy(run.x);
        float2 arc = float2(cos(tm * 3.297), sin(tm * 3.297));
        float lampTrain = pow(max(.0, min(1., dot(run, arc))), 5.);
        float edgework = strip.g * highway;
        float heading = smoothstep(-.016, .016, direction);
        float3 traffic = mix(float3(1., .112, .029), float3(1., .822, .529), heading);
        line *= 1. - (1. - highway) * highwayInk;
        float relief = fract(p.z * 24 + cloud * .21);
        float layer = smoothstep(.72, .94, relief);
        float fib = ns(q * float2(4., 119.) + ns(q * 7.) * 4.);
        col = mix(float3(.322, .235, .139), float3(.096, .127, .12), smoothstep(.21, 1., p.z)) *
              (1 - .34 * layer) * (.76 + .46 * fib);
        // Staggered strips of walnut end grain. The relief carries the
        // engraving. Each strip has a separate tilt to catch the low sun.
        float2 offset = float2(.946 * p.x - .324 * p.y, .324 * p.x + .946 * p.y);
        float2 pieces = offset * float2(1.276, 3.418);
        float2 fw = max(float2(.002), fwidth(pieces));
        pieces.x += .5 * fract(floor(pieces.y) * .5);
        float2 gap = abs(fract(pieces + .5) - .5);
        float2 inkDist = (1. - smoothstep(.003, fw + .006, gap)) * (1. - smoothstep(.113, .44, fw));
        float sp = h(floor(pieces));
        float soft = (1. - smoothstep(.08, .41, max(fw.x, fw.y))) * (1. - smoothstep(.211, .624, p.z));
        float weave = ns(offset * float2(13., 178.) + sp * 32.) - .5;
        float inlay = soft * (1. - smoothstep(.172, .493, line));
        // Let each board return one face of the sunrise. The streak in
        // the varnish belongs to its grain and travels with the view.
        float handMap = a.points.z < 13.667 ? smoothstep(6.14, 7.78, a.points.z) : 0.;
        float2 swing = offset * float2(.24, .33);
        float mark = .137 * ns(swing) + .08 * ns(offset * float2(1.89, .61));
        float3 facing = normalize(float3(-.379 + .19 * sp, .226 + .44 * mark, .856));
        float glint = exp(-abs(dot(E, facing) - .862) * 34.);
        float reliefInk = max(inkDist.x, inkDist.y);
        col *= 1. + handMap * inlay * ((sp - .5) * .096 - .071 * reliefInk + .129 * glint);
        N = normalize(N + float3(.027 * (sp - .5), .019 * (h(floor(pieces) - 61.) - .5), 0.) * inlay *
                              handMap);
        col *= 1. + inlay * ((sp - .5) * .194 - .39 * max(inkDist.x, inkDist.y) +
                             .153 * weave * (1. - smoothstep(.2, 1.4, fw.y * 52.)));
        N = normalize(N + float3(.034 * (sp - .5), .061 * (h(floor(pieces) + 75.) - .5), 0.) * inlay);
        float cut =
            smoothstep(.28, .78, ns(p.xy * .255 + float2(.079 * tm, .031 * tm)) + .17 * ns(p.xy * .52));
        col *= .58 + .62 * cut;
        col = mix(col, float3(.74, .446, .193), line * .94);
        met = .13 + line * .71;
        float gleam = exp(-abs(radial - reach) * mix(11., 2.84, smoothstep(6.32, 8.94, tm))) * .41;
        rad += float3(1., .46, .13) * gleam * line * 5.29;
        float band = exp(-abs(radial - (tm - 8.21) * 7.46) * 1.3);
        rad += float3(1, .55, .17) * band * highwayInk * 4.;
        // A lower, slower second line runs inside the road etching. It keeps
        // the Coliseum in view between the street build and the lens diving back.
        float radius = (tm - 8.783) * 2.821;
        float follow = exp(-abs(radial - radius) * 2.065) * smoothstep(8.413, 9.014, tm) *
                       (1. - smoothstep(11.816, 12.507, tm));
        rad += float3(1., .59, .182) * line * follow * 2.381;
        float echoTime = max(0., tm - 7.946);
        float echo =
            exp(-abs(radial - echoTime * (1.25 + min(2.21, .311 * echoTime * echoTime))) * 6.53) *
            smoothstep(7.946, 8.144, tm) * (1. - smoothstep(9.76, 11.43, tm));
        rad += float3(1., .417, .106) * line * echo * 3.74;
        // A narrow running glint in the brass, pitched toward the next town.
        float route = smoothstep(28.92, 29.97, tm) * (1. - smoothstep(32.26, 32.83, tm));
        float south = smoothstep(43.11, 44.91, tm) * (1. - smoothstep(48.23, 48.92, tm));
        float k = smoothstep(29.25, 33.84, tm);
        float j = smoothstep(43.36, 49.03, tm);
        float2 dest = mix(mix(float2(13.68, -5.39), float2(14.665, -17.895), k) +
                              float2(-.73 * sin(k * 3.1415926), 0.),
                          mix(float2(14.665, -17.895), float2(11.54, -38.49), j) +
                              float2(1.34 * sin(j * 3.1415926), 0.),
                          step(40., tm));
        bool relay = a.points.z < -1.;
        if (relay)
            dest = a.points.yz;
        float lead = length((p.xy - dest + float2(0., relay ? 0. : .61)) * float2(1.02, .69));
        float reveal = exp(-lead * .837);
        float flight = relay ? a.boulevard[45].z : 0.;
        rad += flight * reveal * (.33 * line + highwayInk * 2.7) * float3(1., .49, .097);
        col *= 1. - .36 * flight * (1. - reveal);
        // Let a line of light run out of the field toward Hill Street.
        float dart = smoothstep(7.973, 11.733, tm);
        float2 beacon =
            mix(core, float2(13.68, -5.39), dart) + float2(-.23, .109) * sin(dart * 3.141593);
        float civic = smoothstep(8.03, 8.89, tm) * (1. - smoothstep(11.28, 11.93, tm));
        float tail = length((p.xy - beacon) * float2(1.21, .785));
        rad += civic * exp(-tail * 1.969) * line * float3(2.73, 1.216, .394);
        float reprise = 0.;
        float trail = exp(-abs(radial - (tm - 29.49) * 2.22) * 3.77);
        rad += float3(1., .453, .121) * reprise * (1.77 * trail * line + highwayInk * .243);
        float dusk = smoothstep(25., 42., age);
        float beads = smoothstep(.64, .86, ns(p.xy * 42 + float2(tm * .39, 0)));
        // Soft nickel on the outer lip, thin brass shoulders and lane dashes
        // in petrol enamel. Seat the roads in the relief, including the onramps.
        float pavement = highway * highwayInk;
        line *= 1. - pavement * .97;
        col = mix(col, float3(.023, .061, .068) * (.904 + .29 * fib), pavement);
        col += edgework * float3(.92, .561, .165);
        met = mix(met, .48, pavement) + .33 * edgework;
        rad += float3(1, .404, .076) * line * (.226 + dusk * (.236 + beads * 1.057));
        dashMask = pavement;
        rad *= 1. - .84 * pavement;
        float outline = smoothstep(.065, .686, edgework);
        laneLight = float3(1., .528, .162) * (.941 * outline + .077 * pavement);
        laneLight += traffic * (4.41 + 2.7 * dusk) * lampTrain * pavement;
        // A line of street keys catches the light in succession. Take the
        // print from the same TIGER atlas, including the interruptions.
        if (a.misc.w == 4 && tm > 28.72 && tm < 49.18) {
            float pulse = flight;
            float edge = atlas.sample(sm, uv + float2(.000121, -.000049)).r;
            float before = atlas.sample(sm, uv - float2(.000121, -.000049)).r;
            float reliefEdge = (edge - before) * pulse;
            col *= clamp(1. + .943 * reliefEdge, .271, 1.54);
            float runout = dest.y - p.y;
            float march = abs(runout - .314 * abs(p.x - dest.x));
            float sweep = exp(-march * 2.57) * exp(-abs(p.x - dest.x) * .532);
            rad += pulse * line * sweep * float3(2.815, 1.495, .336);
            float metalEdge = saturate(reliefEdge) * .34;
            rad += float3(.961, .619, .213) * metalEdge;
            laneLight += pavement * traffic * lampTrain * pulse * (1.57 + 3.49 * sweep);
        }
        // S Hill Street on the actual grade. Project the TIGER segment
        // through the lower gate and let the near view resolve the curb.
        if (tm > 5.9 && tm < 26.5) {
            float2 off = p.xy - float2(13.85198, -5.42674);
            float along = dot(off, float2(.61264, .79036));
            // Preserve the surveyed line at either end. A short flared walk
            // at the enlarged station keeps the closing stair clear of traffic.
            float turn = 1. - smoothstep(.022, .092, abs(along));
            float across = dot(off, float2(.79036, -.61264)) - .02012 - .00866 * turn;
            float d = abs(across);
            float fade = (1. - smoothstep(.097, .30, abs(along + .003))) * smoothstep(7.68, 9.04, tm) *
                         (1. - smoothstep(23.86, 26.5, tm));
            float curb = fade * (1. - smoothstep(.0125, .0142, d));
            float groove = smoothstep(.009, .00939, d);
            float stripe =
                (1. - smoothstep(.00009, .00029, d)) * smoothstep(.31, .53, fract(along * 121.));
            col = mix(col, mix(float3(.036, .078, .081), float3(.489, .326, .159), groove), curb);
            col += curb * float3(.483, .32, .114) *
                   (stripe + 1. - smoothstep(.00017, .00037, abs(d - .00924)));
            met = mix(met, .296, curb);
            rad *= 1. - curb * .946;
        }
        // The long block from Hill to the civic buildings. Local survey in km.
        // Carry the north-east street direction through the change of scale.
        // Close focus resolves enamel gutters, scoring at the curb and brass
        // dashes. This is an inlay in the board, with no raised curbs in space.
        if (dayTime > 18.3 && dayTime < 23.82 && a.misc.w == 4) {
            float q = smoothstep(18.3, 19.51, dayTime) * (1. - smoothstep(22.07, 23.82, dayTime));
            float2 north = float2(.6126, .7904), east = float2(.7904, -.6126);
            float2 rel = p.xy - float2(14.4516, -5.3025); // Main at First
            float2 site = float2(dot(rel, east), dot(rel, north));
            float2 far = abs(p.xy - float2(14.223, -5.337));
            q *= (1. - smoothstep(.356, .541, far.x)) * (1. - smoothstep(.272, .38, far.y));
            float4 avenue =
                abs(site.x + float4(.3775, .2518, .1269, 0.)); // Hill, Broadway, Spring, Main
            float2 gate = p.xy - float2(13.85198, -5.42674);
            avenue.x = abs(dot(gate, east) - .02012 -
                           .00866 * (1. - smoothstep(.022, .092, abs(dot(gate, north)))));
            float3 crossStreet = abs(site.y + float3(0., .1726, .374));
            float dx = min(min(avenue.x, avenue.y), min(avenue.z, avenue.w));
            float dy = min(crossStreet.x, min(crossStreet.y, crossStreet.z));
            float across = min(dx, dy), along = dx < dy ? site.y : site.x;
            float dist = max(dx, dy);
            float woodJoint = .5 - abs(fract(along * 164.) - .5);
            float line = 1. - smoothstep(.00012, .00071, abs(across - .0087));
            float lip = 1. - smoothstep(.0003, .00091, abs(across - .0112));
            float sidewalk = smoothstep(.0084, .0091, across);
            float3 enamel = mix(float3(.028, .061, .072), float3(.33, .202, .099), sidewalk);
            enamel += float3(.078, .056, .041) * (1. - step(.076, woodJoint)) * sidewalk;
            float divider =
                (1. - smoothstep(.00012, .00049, across)) * smoothstep(.31, .49, fract(along * 136.));
            float paint = smoothstep(.013, .017, dist) * (line + .37 * lip + .497 * divider);
            float crosswalk = (1. - smoothstep(.001, .00183, abs(dist - .016))) *
                              step(.43, fract(across * 761.)) * step(across, .007);
            float mask = q * (1. - smoothstep(.0124, .015, across));
            float3 gilding = float3(.951, .604, .234);
            col = mix(col, enamel + gilding * (paint + .329 * crosswalk), mask);
            met = mix(met, .287 + .481 * paint, mask);
            rad = mix(rad, gilding * (.22 * paint + .039 * crosswalk), mask);
        }
        // Reflected light picks out the etched grid in the Alameda corridor,
        // with a longer falloff behind the advancing front. Distances in km.
        if (a.misc.w == 4 && tm > 43.2 && tm < 48.91) {
            float down = -p.y;
            float spine = (down < 25.7   ? 15.99 + .134 * (down - 18.)
                           : down < 27.2 ? 17.02 - .112 * (down - 25.7)
                           : down < 35.4 ? 16.85 - .307 * (down - 27.2)
                                         : 14.33 - .766 * (down - 35.4));
            float crossfall = abs(p.x - spine);
            float head = -dest.y + mix(-.63, .91, smoothstep(44.4, 45.91, tm));
            float along = head - down;
            float light = exp(-abs(along) * (along < 0. ? 2.75 : .484));
            float fade = smoothstep(17.9, 18.64, down) * (1. - smoothstep(35.45, 36.22, down));
            float passage = smoothstep(43.2, 44.8, tm) * (1. - smoothstep(47.48, 48.45, tm));
            rad *= 1. - .33 * passage;
            rad += float3(1., .397, .083) * passage * fade * light *
                   ((.043 + line) * (2.89 * exp(-crossfall * 3.5) + 11.5 * exp(-crossfall * 23.)));
        }
        if (tm >= 77.5) {
            float quiet = (1. - smoothstep(80.09, 82.21, tm)) * smoothstep(77.49, 78.41, tm);
            float unlit = smoothstep(77.49, 77.61, tm);
            float3 board =
                mix(float3(.043, .030, .021), float3(.135, .135, .128), smoothstep(.2, 1., p.z)) *
                (.64 + .44 * fib);
            float within = smoothstep(.12, .74, r.a) * step(.001, r.g);
            col = mix(col, board, quiet);
            col = mix(col, float3(.157, .145, .126) * (.68 + .29 * grain), within * (1. - quiet) * .795);
            col += line * float3(.27, .167, .064) * (1. - quiet);
            if (tm > 81.06) {
                float2 fibre = p.xy * float2(358., 1147.);
                float grain = (ns(fibre + .19 * ns(p.xy * 71.)) - .5);
                float longPores = ns(fibre * float2(.283, .721) + ns(fibre * .045));
                float fade = (1. - smoothstep(.22, .91, length(fwidth(fibre)))) * (1. - quiet);
                col *= 1. + (.53 * grain + .33 * (longPores - .5)) * fade;
            }
            rad *= mix(1., .02 + .079 * (1. - quiet), unlit);
            rad += line * float3(.059, .021, .012) * quiet;
            if (quiet > 0) {
                float surf = 1. - smoothstep(0., .036, abs(p.z - .034));
                col += float3(.343, .251, .133) * quiet * surf;
            }
        }
        rough = .40;
        if (r.b > .5) {
            kind = 2;
            float sea = r.a * 255.;
            float tide = 1. - smoothstep(.061, .18, abs(fract(sqrt(sea + 1.) * .888 + .016 * fib) - .5));
            float etched = tide * (1. - smoothstep(74., 176., sea)) *
                           (1. - smoothstep(.31, .93, fwidth(sea) * .093));
            col = mix(float3(.016, .123, .171), float3(.011, .053, .078), smoothstep(0., 120., sea));
            // The bridge cables carry the eye across the channel. Leave only a
            // faint impression of the chart lines below them as we rise.
            etched *= 1. - .86 * smoothstep(64.73, 65.10, tm) * (1. - smoothstep(66.25, 67.27, tm));
            float quay = smoothstep(48.21, 49.79, dayTime) * (1. - smoothstep(51.3, 52.2, dayTime));
            etched *= 1. - .907 * quay;
            col = mix(col, float3(.018, .074, .104), .73 * quay);
            rad = float3(.594, .554, .327) * (.237 * etched + .069 * exp(-sea * .057));
            // The relief already has the shape of the public pier cut into
            // its coast. Lose that etched silhouette before the bents lift.
            rad *= 1. - smoothstep(67.32, 68.14, tm) * (1. - smoothstep(69.12, 71., tm));
            // Let the engraved contours break into Pacific swell well before
            // the deck appears. Keep the active edge on the survey's coastline.
            if (dayTime > 67. && dayTime < 71.84) {
                float turn = smoothstep(67.45, 68.67, dayTime);
                float lace = .29 + .49 * ns(p.xy * 5.1) + .37 * ns(p.xy * 14.);
                float wave = .5 + .5 * cos(1.47 * sea + 2.23 * tm + lace * 2.09);
                float line = exp(-.125 * sea) * lace * (.23 + .56 * wave);
                rad = rad * (1. - .86 * turn) + turn * float3(.297, .362, .367) * line;
                col += float3(.004, .066, .084) * turn * exp(-.07 * sea);
                float outer = (1. - smoothstep(2., 5., p.x)) * smoothstep(67.49, 68.36, dayTime) *
                              (1. - smoothstep(70.28, 71.24, dayTime));
                // Marina del Rey is sheltered. Keep the breakers outside its
                // entrance and let the fingers of water fall into evening shade.
                float inner = smoothstep(-6.18, -5.69, p.x) * smoothstep(-16.28, -15.61, p.y) *
                              (1. - smoothstep(-14., -12.65, p.y));
                outer *= 1. - inner;
                float fringe = exp(-.051 * sea) * (.594 + .64 * wave) * (.36 + .63 * lace);
                rad += outer * float3(.327, .297, .233) * fringe;
                col += float3(.012, .124, .121) * outer * exp(-.019 * sea);
                float basin =
                    inner * smoothstep(69.29, 69.99, dayTime) * (1. - smoothstep(70.55, 71.4, dayTime));
                col *= 1. - .34 * basin;
                rad *= 1. - .76 * basin;
            }
            if (tm >= 77.5) {
                float ebb = .49 + .19 * ns(float2(p.x * 13, p.y * 4)) +
                            .19 * sin(sea * 1.8 - 2.91 * tm + .81 * fib);
                float exitPier = smoothstep(77.5, 78.61, tm);
                rad = mix(rad, float3(.35, .494, .502) * (.52 * ebb * exp(-sea * .35) + .016 * etched),
                          exitPier);
                col = mix(col, float3(.009, .065, .099), exitPier);
            }
        }
    }
    if (kind == 2) {
        float2 b = p.xy * scaleF;
        float w = ns(b * float2(14, 2) + float2(.84, -.27) * tm) - .5,
              f = ns(b * float2(5, .77) + float2(-.99, -.23) * tm) - .5;
        float crest = sin(b.x * 11. - tm * 2.1 + f * 3.7 + ns(b) * 1.8);
        N = normalize(
            float3(.34 * f + .134 * w + .038 * crest + .04 * fine, .16 * w + .16 * f + .035 * grain, 1));
        rough = .127;
        met = .45;
        col += .022 * (f + w);
        col *= .63 + .53 * ns(b * 1.3);
        if (a.misc.w == 0 && tm > 47.57 && tm < 65.89) {
            // A broken reflection at the painted waterline. The water moves,
            // while the sampled beam follows the flared bow of the berthed ship.
            float2 axis = float2(.947651, .319309);
            float2 xy = float2(dot(p.xy, axis) - .807, dot(p.xy, float2(-axis.y, axis.x)) + 1.157);
            float beam =
                .927 - .914 * smoothstep(3.56, 5.016, -xy.y) - .29 * smoothstep(3.38, 4.46, xy.y);
            float beyond = xy.x - beam + .05 * w + .11 * f;
            float d = smoothstep(-.068, .11, beyond) * (1. - smoothstep(.17, 1.261, beyond));
            float glitter = smoothstep(-.19, .408, .63 * crest + .812 * w + .57 * f);
            float reflected =
                d * (1. - smoothstep(4.16, 4.54, xy.y)) * (1. - smoothstep(4.47, 5.03, -xy.y));
            rad += reflected *
                   mix(float3(.017, .063, .075), float3(.267, .068, .014), exp(-max(0., beyond) * 4.8)) *
                   (.197 + glitter);
        }
        if (a.misc.w == 4 && dayTime > 67. && dayTime < 71.84) {
            // Fixed-frequency bands in world space. No texture swimming as
            // the water changes from a cartographer's engraving to model glass.
            float seaAir = smoothstep(67.31, 69.86, dayTime);
            float ripple = ns(strand * float2(.716, .108) + float2(.78, -.236) * tm) - .5;
            float comb = ns(strand * float2(2.88, .566) - float2(.968, .121) * tm) - .5;
            float3 slope = normalize(N + float3(ripple * .39 + comb * .19, .23 * comb, 0.));
            float3 reflection = reflect(-E, slope);
            float3 marine = atmosphere(reflection, day, 4., false);
            float edge = pow(saturate(1. - reflection.z), 3.);
            rad += marine * seaAir * (.073 + .238 * edge) * (.587 + .63 * ripple + .44 * comb);
            N = normalize(mix(N, slope, seaAir));
            float cove = smoothstep(67.3, 68.85, dayTime) * (1. - smoothstep(26., 52., abs(strand.y)));
            float surf = strand.x - 3.526 * smoothstep(20., 43., abs(strand.y)) - 15.28 +
                         .53 * sin(tm * 1.64 + strand.y * .34) + .38 * f;
            float froth = (1. - smoothstep(.0, .56, abs(surf))) +
                          .58 * (1. - smoothstep(.0, .41, abs(surf + 2.15)));
            col = mix(col, float3(.63, .64, .55), froth * cove * .832);
        }
        if (a.misc.w == 3) {
            float arc = 3.526 * smoothstep(20., 43., abs(p.y)) + 34.70 * smoothstep(39., 83., abs(p.y));
            float wash = p.x - arc - 15.44 + .51 * sin(tm * 1.64 + p.y * .34) + .4 * f + .12 * w;
            float foam = (1. - smoothstep(.0, .37, abs(wash))) +
                         .51 * (1. - smoothstep(.0, .26, abs(wash + 2.18 + .45 * crest)));
            col = mix(col, float3(.7, .67, .56),
                      foam * (1. - smoothstep(37., 62., abs(p.y))) * smoothstep(.18, .62, ns(b * 32)));
            float tilt = smoothstep(75.22, 80.68, dayTime);
            // The light and disturbance from one pile travel outwards together.
            // Derive position and immersion times from the bent spacing in pierDeck.
            float bayIndex = clamp(round((20.17 - p.x) / 1.04), 0., 46.);
            float low = bayIndex < 26. ? -3. : bayIndex < 39. ? 2. : 0.;
            float high = bayIndex < 39. ? 3. : 5.;
            float2 foot = float2(20.17 - 1.04 * bayIndex,
                                 1.54 * clamp(round((p.y + .22) / 1.54), low, high) - .22);
            float beat = .88 * (dayTime - 71.5);
            float since =
                beat - (.044 * bayIndex + .16) + .36 + .612 * (1. - smoothstep(7., 16., bayIndex));
            float radial = length(p.xy - foot);
            // The top crosses z=-1.707 at 0.188 on the contact curve.
            since -= .188;
            float splash = smoothstep(.0, .108, since) * (1. - smoothstep(.27, .688, since));
            splash *= 1. - smoothstep(.39, .519, radial);
            float wake = exp(-abs(radial - .15 - since * .54 + .028 * f) * 18.) * splash;
            col = mix(col, float3(.43, .641, .632), wake * .40);
            rad += float3(.125, .079, .051) * wake;
            float2 chop = normalize(p.xy - foot + float2(.0001, .0002)) * wake;
            N = normalize(N + float3(chop * .174, 0.));
            float tremor = sin(39. * p.y - 1.11 * tm + ns(p.xy * 3.) * 11.);
            float2 surf = float2(.101 * f + .027 * crest, .132 * w + .081 * f + .027 * tremor);
            float3 toward = reflect(-E, normalize(float3(surf, 1.)));
            float2 slope = toward.xy / max(.056, toward.z);
            float2 imagePos = p.xy + (.968 - p.z) * slope;
            float2 deckPos = p.xy - p.z * slope;
            float deckWidth = 1. - smoothstep(4.58, 5.92, abs(deckPos.y + .22));
            float shadowPier =
                deckWidth * smoothstep(-8.3, -5.46, deckPos.x) * (1. - smoothstep(17., 22., deckPos.x));
            col *= 1. - .66 * shadowPier;
            // Reflected dusk light is still present beyond the pool of colored LEDs.
            float3 skyColor = atmosphere(toward, day, a.misc.w, false);
            float lowView = pow(saturate(1. - toward.z), 3.);
            float wrinkled = .644 + .65 * w + .194 * crest + .11 * tremor;
            rad += skyColor * (.159 + .345 * lowView) * (.48 + .52 * tilt) * (1. - .87 * shadowPier) *
                   wrinkled;
            // Outboard arm lamps on alternating bents. Their streaks lengthen at grazing angles.
            float bay = clamp(round((19.81 - imagePos.x) / 2.08), 0., 23.);
            float xp = 19.81 - bay * 2.08;
            float yp = bay < 13. ? -5.715 : bay < 20. ? 1.982 : -1.096;
            float2 offset = imagePos - float2(xp, yp);
            float line = abs(offset.y) * .81 + .32 * abs(offset.x);
            float mirrored = exp(-line * 2.45) + 1.06 * exp(-line * 8.23);
            float alive = smoothstep(bay * .092 + .9, bay * .092 + 1.17, beat);
            float patch = ns(p.xy * float2(1.64, 3.71) + tm * float2(.181, -.351));
            float warm = alive * mirrored * mix(.093, .716, tilt) * (.16 + 1.29 * patch);
            float rail = exp(-abs(imagePos.y + 5.71) * .592) * smoothstep(-5., 0., imagePos.x) *
                         (1. - smoothstep(9., 11., imagePos.x));
            rad += float3(1., .394, .096) * (warm + .20 * rail * tilt) *
                   smoothstep(.08, .285, toward.z) * max(0., wrinkled - .21);
            // Intersect reflected rays with the actual plane of the Pacific Wheel.
            float2 across = float2(.750504, .660866);
            float2 axis = float2(-across.y, across.x);
            float dn = dot(toward.xy, axis);
            float2 delta = float2(-.364, -2.27) - p.xy;
            float ray = dot(delta, axis) / max(.01, dn);
            float2 rc = float2(dot(toward.xy * ray - delta, across), p.z + toward.z * ray - 4.77);
            float len = length(rc), angle = atan2(rc.y, rc.x);
            float rim = exp(-2.78 * abs(len - 3.61));
            float spokes =
                pow(.5 + .5 * cos(20. * (angle - tm * .241)), 4.) * (1. - smoothstep(3.1, 4., len));
            float u = smoothstep(10.32, 11.34, beat + 4.) * step(.0, ray) * smoothstep(.02, .28, dn);
            float3 neon = mix(float3(.044, .19, 1.), float3(1., .047, .026),
                              smoothstep(-.31, .4, sin(angle * 6. + len * 2.3 - 6.53 * tm)));
            float veil = exp(-abs(len - 3.16) * .736);
            float3 reflected =
                neon * ((.072 + .298 * spokes) * (1. - smoothstep(3.1, 4.2, len)) + .081 * veil);
            rad += u * (reflected + float3(1., .484, .16) * .625 * rim) * (.67 + .36 * wrinkled);
        }
    }
    if (kind == 3) {
        float s = ns(q * 4) * 4. + ns(q * 14) * .34;
        float2 stripe = q * float2(126, 1.9) + s;
        float fiber = (ns(stripe) - .5) * (1. - smoothstep(.28, 1.16, length(fwidth(stripe))));
        float bands =
            (ns(q * float2(26., .81) + s * .4) - .5) * (1. - smoothstep(.3, 1.22, spanQ * 26.));
        col *= 1.06 + .53 * fiber + .27 * bands;
        scratch = fiber;
    }
    if (kind == 4 && abs(N.z) < .3) {
        float2 g = float2(dot(o.p.xy, float2(.71, .71)), o.p.z) * float2(6, 9);
        float2 b = fract(g);
        float l = step(.84, b.y) + step(.94, b.x);
        if (l > 0)
            col *= .25;
        else if (h(floor(g)) > .76)
            rad += float3(1, .49, .16) * .63;
    }
    if (kind == 5)
        col *= .92 + .1 * sin(82 * length(loc) + .4 * cloud) * (1. - smoothstep(.012, .054, spanQ));
    if (kind >= 20. && kind < 25.) {
        // Facades follow their real edge lengths. Half bays at each return.
        // Register floors at grade so the windows stay fixed while the wall rises.
        float run = wh.x, level = o.edge.y;
        float span = kind == 20   ? .0045
                     : kind == 21 ? .0068
                     : kind == 22 ? .0038
                     : kind == 23 ? .0082
                                  : .0052;
        float bay = max(1., round(run / span));
        float floorHeight = kind == 21 ? .0058 : kind == 22 ? .0042 : kind == 23 ? .0074 : .0049;
        float2 grid = float2(bay * o.edge.x / max(run, .0001), level / floorHeight);
        float2 q = fract(grid) - .5, b = abs(q);
        float2 w = fwidth(grid);
        float visible = 1. - smoothstep(.27, 1.06, max(w.x, w.y));
        float occupied = h(floor(grid) + floor(float2(run * 4130., kind)));
        float xx = b.x, yy = b.y;
        float wx = .295, wy = .306;
        if (kind == 20) {
            wx = .236;
            wy = .352;
        }
        if (kind == 21) {
            xx = abs(fract(2. * grid.x) - .5);
            wx = .359;
            wy = .349;
        }
        if (kind == 22) {
            wx = .472;
            wy = .298;
        }
        if (kind == 23) {
            wx = .391;
            wy = .35;
            yy = max(yy, length(float2(.89 * xx, max(0., q.y - .03))));
        }
        if (kind == 24) {
            wx = .341;
            wy = .446;
        }
        float e = max(xx - wx, yy - wy);
        float trim = 1. - smoothstep(.006, .048, abs(e - .037));
        float seal = 1. - smoothstep(-.022, .021, e);
        float muntin = kind == 22 ? 0. : (1. - smoothstep(.008, .035, min(xx, abs(q.y - .065))));
        float pane = mix(kind == 22   ? .53
                         : kind == 20 ? .26
                                      : .425,
                         seal * (1. - .62 * muntin), visible);
        pane *= smoothstep(.00048, .0013, min(o.edge.x, o.edge.z)) *
                smoothstep(.00067, .0026, min(level, o.edge.w));
        float3 glass = kind == 22   ? float3(.009, .115, .131)
                       : kind == 20 ? float3(.037, .042, .054)
                                    : float3(.018, .063, .086);
        col *= 1. + visible * (.312 * trim - .237 * smoothstep(.36, .48, yy));
        col = mix(col, glass, pane * .947);
        met = mix(met, .667, pane);
        rough = max(.158, rough - .112 * pane);
        rad += float3(1., .497, .157) * pane *
               mix(.043, .026 + .72 * smoothstep(.895, .99, occupied), visible);
    }
    float edge = panel ? min(min(o.edge.x, o.edge.y), min(o.edge.z, o.edge.w)) * scaleF : 10.;
    // A polished rim has two shoulders. Do not turn a narrow strip into
    // one continuous highlight when the stock is thinner than the router.
    float widthLimit = panel ? max(.00027, .176 * scaleF * min(wh.x, wh.y)) : .01;
    float fillet = 1. - smoothstep(.0001, min(widthLimit, .0094 * (.84 + cloud * .62)), edge);
    float lip = smoothstep(.003, .012, edge) * (1. - smoothstep(.012, .024, edge)) *
                smoothstep(.002, .008, widthLimit);
    float rub = fillet * (.7 + .69 * grain + .27 * cloud);
    if (kind != 1 && kind != 2 && kind != 17) {
        col = mix(col, mix(float3(.86, .47, .196), float3(.96, .84, .65), 1. - met),
                  rub * (.15 + met * .4));
        // Reconstruct the bevel in the face tangent plane, as on a milled
        // edge. A screen-space slope swings the reflection with the camera.
        float2 de = float2(dfdx(edge), dfdy(edge));
        float3 plane = cross(px, py);
        float3 slope = de.x * cross(py, plane) + de.y * cross(plane, px);
        float roll = fillet * (.53 + .18 * met) * (1. - smoothstep(.004, .024, length(de)));
        N = normalize(N - slope * (roll * rsqrt(max(1.e-36, dot(slope, slope)))));
        rough -= rub * .128;
        // Thin seams of bright metal under rubbed lacquer and dark oxide in the shoulder.

        col *= 1. - lip * (.11 + .114 * met) * (.89 + grain);
        if (panel && met > .55) {
            float patina =
                smoothstep(.48, .83, ns(loc * 19.7) * .72 + .4 * cloud + .16 * grain + .28 * lip);
            patina *= 1. - smoothstep(.28, 1.14, spanQ * 19.7 / scaleF);
            col = mix(col, float3(.048, .122, .102), patina * .42 * (1. - rub));
            rough += patina * .139;
        }
    }
    float tarnish = smoothstep(.19, .51, .61 * cloud + .33 * grain + .16 * fine + .11 * scratch);
    col *= 1. - tarnish * met * .55;
    col *= max(.12, 1. + cloud * .28 + grain * .26 + fine * .31 + scratch * met * .28);
    rough = clamp(rough + .11 * fine + .055 * grain + .06 * cloud, .075, .9);
    // Lift the tiny scratches in the material's own tangent frame.
    // The two inverse-Jacobian columns turn with a hinge or wheel.
    float2 dx = dfdx(loc), dy = dfdy(loc);
    float3 tangent = px * dy.y - py * dx.y, bitangent = py * dx.x - px * dy.x;
    float direction = sign(dx.x * dy.y - dx.y * dy.x);
    tangent *= direction * rsqrt(max(1.e-30, dot(tangent, tangent)));
    bitangent *= direction * rsqrt(max(1.e-30, dot(bitangent, bitangent)));
    float3 tooth = tangent * (grain + .32 * scratch) + bitangent * (fine + .57 * scratch);
    N = normalize(N + tooth * (.012 + .095 * rough));
    // Miniature painting. Retain the direct sun and specular response.
    // Pigment rubbed through at folded edges, salt blooms down from the rail.
    float press = 0.;
    if (dockFinish) {
        float2 st = loc;

        float age = ns((st + ident) * float2(6., 14.));
        float bristle = ns(st * float2(131., 11.) + ident * 27.) - .5;
        float chip = ns(st * float2(37., 57.) + .31 * age);
        float legible = 1. - smoothstep(.31, 1.28, length(footprint) * 53.);
        float worn = panel ? 1. - smoothstep(.0, .021 + footprint.y, edge / scaleF) : 0.;
        float scratches = legible * (.18 * bristle + .26 * (chip - .5));
        col *= 1. + scratches + .17 * (age - .5);
        rough = clamp(rough + .18 * (age - .51) + scratches * .42, .21, .68);
        if (ink == 201 || ink == 203) {
            float lane = ns(float2(st.y * 23. + ident, st.x * 2.));
            float drip = smoothstep(.60, .84, lane) * smoothstep(.019, .37, st.x + .16 * age);
            col = mix(col, float3(.291, .091, .037), drip * (.44 + .25 * chip));
            col *= .77 + .4 * age - .218 * worn;
        }
        if (ink == 205 || ink == 207) {
            col = mix(col, float3(.751, .533, .28),
                      worn * (.021 + .254 * smoothstep(.58, .84, chip) * legible));
            if (ink == 205 && wh.x > .33 && wh.x < .41 && wh.y > .93 && N.z > .76) {
                float cycles = st.y * 14.24;
                float k = 1. - smoothstep(.24, 1.09, footprint.y * 14.24);
                float window = smoothstep(.018, .038, min(o.edge.x, o.edge.z)) *
                               smoothstep(.021, .061, min(o.edge.y, o.edge.w));
                press = window * k * sin(cycles * 6.283185);
                float2 along = float2(-.319309, .947651);
                N = normalize(N + float3(along * .158 * press, 0));
                col *= 1. + press * .155;
                rough = clamp(rough - .086 * press, .18, .66);
            }
        }
    }
    // Relief in the Watts cement and clear glaze. The stock coordinates
    // are continuous over each chip, independent of its current position.
    if (vitreous) {
        float scale = ink == 215 ? 311. : 147.;
        float freq = spanQ * scale / scaleF;
        float keep = 1. - smoothstep(.43, 1.25, freq);
        float pits = ns(loc * scale + 17.7);
        float dimples = (pits - .5) * keep;
        if (ink == 215) {
            float voids = smoothstep(.71, .96, pits) * keep;
            col = o.c * (.82 - .44 * voids + .37 * dimples + .33 * grain + .32 * cloud);
            rough = .791 + .161 * dimples;
            N = normalize(N + (.16 * dimples + .09 * grain) * tangent + bitangent * (.145 * fine));
        } else {
            float fleck = ns(loc * 54. + ns(loc * 19.) * .29);
            float kiln = ns(loc * 18. + .24 * fleck);
            float flow = smoothstep(.09, .73, kiln);
            float grit = smoothstep(.89, .998, pits) * keep;
            rough = clamp(o.m.y + .086 * dimples + .049 * grain + .169 * grit, .088, .46);
            col = o.c * (.76 + .384 * flow + .091 * dimples + .094 * grain);
            // Irregular, fine crazing in the clearcoat. Hairlines are
            // measured from the closest two nuclei, never screen aligned.
            if (ink == 213 && rest) {
                float2 lattice = loc * 93. + .27 * fleck;
                float d0 = 12., d1 = 12.;
                for (int i = -1; i < 2; i++)
                    for (int j = -1; j < 2; j++) {
                        float2 cell = floor(lattice) + float2(i, j);
                        float2 delta = cell + .13 + .74 * float2(h(cell), h(cell + 118.)) - lattice;
                        float d = dot(delta, delta);
                        d1 = min(d1, max(d0, d));
                        d0 = min(d0, d);
                    }
                float vein = (1. - smoothstep(.013, .089, d1 - d0)) * smoothstep(.318, .77, kiln) * keep;
                col *= 1. - .36 * vein;
                rough += .052 * vein;
                // Remnants of rings on broken plates. The shards move in local
                // coordinates, each carries only a fragment of the decoration.
                float2 plate = fract(loc * 2.65) - .5;
                float pitch = abs(length(plate) - .293 + .006 * (fleck - .52));
                float band = (1. - smoothstep(.008, .011 + .006 * (1. - keep), pitch)) +
                             .73 * (1. - smoothstep(.002, .004 + .004 * (1. - keep), abs(pitch - .021)));
                float ivory = smoothstep(.37, .63, o.c.g) * smoothstep(.57, .76, o.c.r);
                float2 uv = float2(loc.x * .87 + loc.y * .49, loc.x * .49 - loc.y * .87);
                float brush = ns(uv * float2(41., 696.) + fleck * 1.47) - .5;
                float tooth = 1. - smoothstep(.29, 1.19, spanQ * 696. / scaleF);
                col *= 1. + .38 * (kiln - .5) + .205 * brush * tooth + .144 * grain;
                col =
                    mix(col, float3(.057, .131, .171) * (.88 + .37 * grain), ivory * band * .722 * keep);
                rough += .117 + .069 * flow;
            }
            float matte = ink == 214 ? .054 : .043;
            rough += matte;
            float luma = dot(col, float3(.271, .622, .107));
            col = mix(col, float3(luma) * float3(1.27, .85, .54), ink == 214 ? .089 : .119);
            N = normalize(N + tangent * (.062 * dimples + .027 * grain) +
                          bitangent * (.033 * grain + .009 * cloud));
        }
    }
    // Circular tool marks follow the part. Filter the finest ones as the lens recedes.
    if (ink == 211) {
        float2 cut = o.edge.xy;
        float radial = length(cut);
        float pitch = radial * 565.;
        float keep = 1. - smoothstep(.23, .68, fwidth(pitch));
        float scribe = sin(6.283185 * pitch) * keep;
        float blot = ns(cut * 127.);
        col = mix(col, o.c, .51) * (.93 + .12 * blot + .064 * scribe);
        rough = clamp(o.m.y + .096 * (blot - .5) + .047 * scribe, .129, .4);
        float2 v = cut / max(.00001, radial);
        N = normalize(N + .024 * scribe * (tangent * v.x + bitangent * v.y));
    }
    if (ink == 207) {
        rad *= .04;
        rough = max(.275, rough);
        col *= .768;
    }
    // Work in cut stock coordinates. Match the grain at the scale of the
    // component, attenuating it before a detail falls between samples.
    float faceWidth = length(dq);
    float2 faceUV = q;
    if (dressed) {
        // Cream calcite, fine open pits and dragged honing scratches. The
        // chisel follows the bedding. The dark lip of a pore faces away from
        // the sun, so it inverts with a turn of the actual casting.
        float density = ashlar ? 2.6 : (a.misc.w == 4 ? .54 : 1.);
        float2 slab = faceUV * density + float2(o.c.b * 7.123, o.c.g * 2.71);
        float flow = ns(slab * float2(5.7, 14.));
        float2 seam = slab * float2(17., 40.) + flow * .71;
        float tooth1 = ns(seam) - .5;
        float bed = ns(seam * float2(.36, 1.46) + tooth1 * .75) - .5;
        float2 detail = slab * 186. + tooth1 * 1.14;
        float fade = 1. - smoothstep(.3, 1.05, 186. * faceWidth * density);
        float mineral = ns(detail);
        float pore = smoothstep(.737, .933, mineral + .134 * bed);
        float ring = 1. - smoothstep(.016, .071, abs(mineral - .751));
        float line = ns(slab * float2(7., 223.) + .76 * bed) - .5;
        float course = 1. - smoothstep(.29, 1.1, 43. * faceWidth * density);
        float dull = course * (.124 * bed + .127 * tooth1);
        col *= 1. + dull + fade * (.132 * line - .42 * pore + .078 * ring);
        col *= 1. + course * float3(.053, .011, -.081) * bed;
        rough = clamp(rough + .069 * dull + fade * (.121 * pore + .051 * line), .26, .8);
        float2 grad = float2(ns(detail + float2(.24, 0.)), ns(detail + float2(0., .24))) - mineral;
        N = normalize(N + fade * ((.145 + .63 * pore) * (grad.x * tangent + grad.y * bitangent) +
                                  .035 * line * bitangent));
    }
    if ((panel || rest) && (ink == 0 || dockFinish || ink == 211) && !dressed && glow < .17 &&
        met > .18) {
        // Film of enamel over base stock, thicker in the sheltered lip and
        // burnished where exposed. Along the edge the dull substrate and a
        // thin bright strip meet, with very little wear out on the face.
        float family = dot(o.c, float3(2.36, .79, 3.91));
        float2 uv = faceUV + float2(.71 * family, .197 * family);
        float fade = 1. - smoothstep(.31, 1.07, faceWidth * 104.);
        float micro = 1. - smoothstep(.25, 1.14, faceWidth * 357.);
        float2 stipple = uv * 107.;
        float peak = ns(stipple);
        float peel = peak - .5;
        float fibre = ns(uv * float2(7., 367.) + peel * .46) - .5;
        float dust = ns(uv * float2(35., 51.));
        float score = smoothstep(.284, .45, fibre) * smoothstep(.52, .78, dust) * micro;
        float brassBody = smoothstep(.48, .84, met);
        float interrupted = fade * smoothstep(.41, .67, dust * .75 + .42 * peel + .222 * cloud);
        float bare = interrupted * fillet;
        float rimshade = interrupted * lip;
        float2 grad = float2(ns(stipple + float2(.19, 0.)), ns(stipple + float2(0., .19))) - peak;
        float thick = fade * (.064 - .034 * brassBody);
        N = normalize(N + (tangent * grad.x + bitangent * grad.y) * thick +
                      bitangent * micro * fibre * (.012 + .046 * brassBody));
        col *= 1. + fade * (.105 * peel + .076 * (dust - .5)) + .18 * fibre * micro - .31 * rimshade;
        col = mix(col, mix(float3(.561, .498, .361), float3(.83, .523, .231), brassBody),
                  bare * .44 + .27 * score);
        rough =
            clamp(rough + .088 * fade * peel + .081 * rimshade - .137 * score - .071 * bare, .103, .79);
    }
    // Galvanized wrapping is wound at a slight helix below the paint.
    // Integer turns in azimuth keep the two sides of atan2 in register.
    if (ink == 220) {
        float2 bearing = stock.xy / max(1.e-7, length(stock.xy));
        // Constant-z cap triangles have no turns; their axis is undefined.
        float turns = stock.z * 178. + atan2(bearing.y, bearing.x + 1.e-8) * .15915494;
        float sampleWidth = 178. * fwidth(stock.z) + length(fwidth(bearing)) * .15915494;
        float fine = (1. - smoothstep(.19, .56, sampleWidth)) * step(1.e-9, fwidth(stock.z));
        float spin = sin(6.2831853 * turns);
        float valley = smoothstep(.57, .995, cos(6.2831853 * turns));
        float3 radial = normalize(o.n);
        float3 axis = dfdx(p) * dfdy(stock.z) - dfdy(p) * dfdx(stock.z);
        float3 slope = cross(radial, axis);
        slope *= rsqrt(max(1.e-32, dot(slope, slope)));
        slope *= sign(dot(slope, dfdx(p)) * dfdx(stock.z) + dot(slope, dfdy(p)) * dfdy(stock.z));
        N = normalize(N + .068 * spin * fine * slope);
        col *= 1. - .121 * valley * fine;
        rough += .054 * valley * fine;
    }
    // Convolve polished reflections with the normal variance under a
    // pixel. Preserve distinct faces while suppressing subpixel glints.
    float3 nxPixel = dfdx(N), nyPixel = dfdy(N);
    float slopeVariance = dot(nxPixel, nxPixel) + dot(nyPixel, nyPixel);
    rough = sqrt(rough * rough + min(.043, .112 * slopeVariance));
    float3 B = shadow(p + N * (a.par.w * .00046), a);
    float2 uv = B.xy * float2(.5, -.5) + .5;
    // Contact-hardening solar penumbra. Measure occluder distance
    // before setting the filter width. Radii in light-plane UV units.
    constexpr sampler pointDepth(coord::normalized, filter::nearest, address::clamp_to_edge);
    float pitch = 1. / float(depth.get_width());
    float border = 1. - smoothstep(.91, .995, max(abs(B.x), abs(B.y)));
    float turn = a.points.w * 6.2831853;
    float2 phi = float2(cos(turn), sin(turn));
    float reach = 0., hits = 0.;
    float bias = .000045 + .000112 * (1. - saturate(dot(N, L)));
    for (int i = 0; i < 7; i++) {
        float z = depth.sample(pointDepth, uv + phi * (.000296 + .000317 * i));
        float delta = B.z - z;
        float blocker = smoothstep(.00076, .0031, delta);
        reach += blocker * max(0., delta);
        hits += blocker;
        phi = float2(-.73737 * phi.x - .67549 * phi.y, .67549 * phi.x - .73737 * phi.y);
    }
    float spread = min(.0034, (.018 + .036 * (1. - beamUp)) * reach / max(2., hits));
    float radius = max(pitch * 1.39, spread + .000143);
    float vis = 0.;
    for (int i = 0; i < 13; i++) {
        float2 st = uv + phi * (radius * sqrt((i + .5) / 13.));
        // At dusk a grazing ray crosses several millimetres of the little
        // slab per shadow texel. Compare to the receiver under this tap,
        // rather than to the depth at the centre of the kernel.
        float corrected = B.z - bias;
        if (dayTime > 82.5 && a.misc.w == 4) {
            float face = dot(N, L);
            float2 xy = float2(dot(a.sx, N), dot(a.sy, N)) * a.par.w;
            float slope = .4 * dot((st - uv) * float2(1., -1.), xy) / max(.08, face);
            float envelope = smoothstep(82.5, 83.46, dayTime) * smoothstep(.045, .161, face);
            corrected +=
                envelope * (clamp(slope, -.007, .007) - .42 * pitch * length(xy) / max(.15, face));
        }
        vis += depth.sample_compare(pc, st, corrected) / 13.;
        phi = float2(-.73737 * phi.x - .67549 * phi.y, .67549 * phi.x - .73737 * phi.y);
    }
    vis = mix(1., vis, border);
    // Gather reflected colors over two scales of the moving miniature.
    // The virtual lights live on the actual shutter pose. Use depth
    // rejection to avoid bringing remote hills into the inside of a joint.
    float3 returned = 0.;
    if (border > 0. && kind != 1 && kind != 2 && kind < 11) {
        float3 nx = a.sx * a.par.w, ny = a.sy * a.par.w;
        for (int i = 0; i < 14; i++) {
            float r = .0024 * exp2(i * .302);
            float2 tap = phi * r;
            float2 st = uv + tap * float2(1., -1.);
            float depthStep = 2.5 * (B.z - depth.sample(pointDepth, st));
            float3 delta = nx * tap.x + ny * tap.y + L * depthStep;
            float d2 = max(dot(delta, delta), .000001);
            float cosine = saturate(dot(N, delta) * rsqrt(d2) - .112);
            float4 source = flux.sample(pointDepth, st);
            float viewFactor = saturate(.35 + .65 * source.a);
            returned += source.rgb * (viewFactor * cosine * r * r / d2);
            phi = float2(-.73737 * phi.x - .67549 * phi.y, .67549 * phi.x - .73737 * phi.y);
        }
        returned *= border * beamUp * .186;
    }
    float nl = saturate(dot(N, L)), nv = saturate(dot(E, N)), nh = saturate(dot(N, normalize(E + L)));
    float rr = rough * rough;
    rr *= rr;
    float k = nh * nh * (rr - 1) + 1;
    float3 R = reflect(-E, N), F = mix(float3(.041), col, met);
    F = mix(F, float3(1), pow(1. - nv, 5.));
    float3 env =
        mix(float3(.058, .047, .051), atmosphere(R, day, a.misc.w, false), smoothstep(-.12, .17, R.z));
    // Large diffused key with a travelling slit and the reflected cool edge of the fill.
    float2 gn = (p.xy + float2(-.58, .44) * p.z) / max(2., a.par.w);
    float silk = ns(gn * 4.65 + float2(tm * .054, -tm * .031)) * .73 + .27 * ns(gn * 13.6);
    float spot = saturate(1.06 - length(gn - float2(sin(tm * .47) * .147, 0.)) * .89);
    float gobo = .23 + .77 * smoothstep(.12, .94, silk + .29 * spot);
    vis *= mix(1., gobo, .237);
    if (a.misc.w == 4) {
        // The disk has set. Hold only a hint of direct occlusion in the
        // soft sky source. Near shadows remain in the overhead depth pass.
        float skyFill = smoothstep(82.5, 84.57, dayTime);
        vis = mix(vis, .69, .78 * skyFill);
    }
    // Fade contrast as the shadow source moves from the last direct
    // light to the broad band above the western horizon.
    float twilight = 1. - smoothstep(.01, .073, abs(altitude));
    vis = mix(vis, .57, .69 * twilight);
    float setpiece = 1. - step(3.5, a.misc.w);
    float portReturn = (1. - smoothstep(62.02, 63.365, tm)) * step(62., tm);
    if (portReturn > 0. && kind == 1) {
        float shore = 1. - smoothstep(0.43, .87, length(p.xy - float2(11.54, -38.49)));
        col = mix(col, float3(.019, .085, .097), shore * portReturn);
        rad *= 1. - .99 * shore * portReturn;
    }
    if (a.misc.w == 4 && kind == 1) {
        float horizon = smoothstep(64., 65.1, tm) * (1. - smoothstep(67., 68.55, tm));
        rad *= 1. - .91 * horizon * (1. - smoothstep(2.21, 6.41, length(p.xy - float2(11.54, -38.49))));
        rad *= 1. - .94 * smoothstep(67.25, 68.04, tm) *
                        (1. - smoothstep(2.08, 6.66, length(p.xy - float2(-9.18, -9.97))));
    }
    if (tm >= 12. && tm < 30.48 && kind == 1)
        rad *= 1. - .87 * smoothstep(12., 14.33, tm) * (1. - smoothstep(29.08, 30.48, tm));
    // The stadium gives the 110 one more downbeat. Lead the dolly
    // with a wave in the actual road studs, then fan out on Hill Street.
    if (a.misc.w == 4 && a.points.z > 9.20 && a.points.z < 13.78) {
        float score = a.points.z;
        float2 q = p.xy - float2(10.3435, -9.54);
        // At the first bow light the field, carry it through the peristyle
        // with the second pickup, then launch up the freeways on the held B.
        float east = q.x, north = q.y;
        float ignition = smoothstep(9.384, 9.512, score) * (1. - smoothstep(9.539, 10.022, score));
        float glint = smoothstep(9.714, 9.87, score) * (1. - smoothstep(9.953, 10.294, score));
        float fire = length(q - float2(.345 * smoothstep(9.42, 9.91, score), 0.));
        rad += float3(1., .472, .102) * (.91 * ignition + 3.351 * glint) * exp(-11.07 * fire);
        float run = smoothstep(9.872, 10.33, score);
        float distance = length(float2(east - .328 - .456 * run, north));
        rad += float3(1., .52, .109) * smoothstep(9.845, 9.992, score) *
               (1. - smoothstep(10.254, 10.56, score)) * exp(-6.03 * distance) * 4.432;
        float road = .784 + .671 * smoothstep(.16, 1.86, north) +
                     1.975 * pow(smoothstep(1.54, 5.33, north), 1.79);
        float edge = abs(east - road);
        float z = 4.28 * smoothstep(10.142, 13.301, score) - north;
        float fade = 1. - smoothstep(13.32, 13.764, score);
        float chase = smoothstep(10.096, 10.39, score) * fade * smoothstep(-.19, .075, north) *
                      (1. - smoothstep(4.45, 4.83, north));
        float lane = 1. - smoothstep(.066, .31, edge);
        float brassRun = chase * lane * smoothstep(-.096, .076, z) * exp(-.888 * abs(z));
        float pin = exp(-abs(z) * 4.66);
        float rim = chase * pin * exp(-edge * 4.09);
        float narrow = kind == 1 ? .37 : .91;
        rad += float3(1., .468, .088) * (brassRun * narrow * (1.853 + pin * 4.71) + rim * 1.51);
        float handoff = length(p.xy - float2(13.85198, -5.42674));
        float key = smoothstep(12.772, 13.409, score) * fade * exp(-2.501 * handoff);
        rad += float3(1., .493, .133) * key * (kind == 1 ? .76 : .417);
    }
    float up = saturate(.5 + .5 * N.z);
    float3 ground = mix(float3(.055, .051, .098), float3(.19, .157, .149), litSky);
    float3 zenith = mix(float3(.095, .203, .535), float3(.168, .411, .866), litSky);
    float3 ambient = mix(ground, zenith, up * up);
    float3 sunlight =
        mix(float3(1., .335, .085), float3(1., .936, .808), smoothstep(.03, .562, altitude));
    float shade = smoothstep(.014, .31, nl * vis);
    float darkSide = (1. - shade) * setpiece;
    float scenic = smoothstep(83.91, 86.881, dayTime) * (1. - smoothstep(96.4, 99., dayTime));
    float fill = mix(.62, .86, litSky) + .17 * noon;
    ambient *= mix(.54, a.atmo.y, .53) * fill * (1. - darkSide * .212);
    float court = (1. - smoothstep(5.21, 8.37, tm)) * smoothstep(1.82, 3.42, tm);
    float shore = smoothstep(50., 52., dayTime) * (1. - smoothstep(83., 85., dayTime));
    ambient += float3(.089, .057, .048) * court + .033 * shore * float3(.225, .589, .99);
    float3 keyColor = mix(float3(.294, .45, .929), sunlight, beamUp);
    float keyEnergy = mix(.59, 1., beamUp) * mix(1., .765, noon);
    float gain = a.atmo.x * keyEnergy;
    // The east-facing white marble and the cream arms of the
    // peristyle have nearly normal incidence. Hold their highlights.
    float dawn = 1. - smoothstep(2.31, 5.47, dayTime);
    gain *= 1. - .67 * dawn;
    keyColor *= mix(float3(1.), float3(1., .785, .574), dawn);
    float face = mix(.66, 1., smoothstep(.09, .53, altitude));
    gain *= mix(1., face, shore);
    // A grazing amber sky catches the ridge tiles and exposed pine.
    float street = smoothstep(85.1, 87.37, dayTime) * (1. - smoothstep(89.12, 92.33, dayTime));
    ambient += float3(.126, .149, .222) * scenic;
    if (kind != 1 && kind != 2) {
        float bounce = .48 + .52 * saturate(dot(N, normalize(float3(-.88, -.51, .29))));
        ambient += float3(.463, .296, .175) * street * bounce;
    }

    keyColor += scenic * float3(.311, .175, .111);
    gain *= 1. + scenic * .253;
    float timberFrame = smoothstep(90.2, 92.11, dayTime) * (1. - smoothstep(96.18, 97.73, dayTime));
    ambient *= 1. - .29 * timberFrame * (1. - shade);
    gain *= 1. + .16 * timberFrame;
    // Soft ocean bounce on the wood underneath the pier.
    ambient += float3(.035, .05, .068) * shore * (1. - up);

    if (kind == 1) {
        vis *=
            .46 + .54 * smoothstep(.17, .93,
                                   ns(p.xy * .21 + float2(.13 * tm, .027 * tm)) + .24 * ns(p.xy * .53));
        gain *= .454;
        float coast = smoothstep(67.54, 68.49, dayTime) * (1. - smoothstep(70.46, 71.21, dayTime));
        gain *= 1. + coast * (1.41 + .34 * N.z);
        ambient += float3(.134, .089, .05) * coast;
        rad += coast * float3(.34, .192, .078) * smoothstep(.41, .89, ns(floor(p.xy * 11.))) * .114;

        ambient *= .76;
    }
    env *= 1. - darkSide * .32;
    float glancing = smoothstep(51.29, 55.4, dayTime) * (1. - smoothstep(65.21, 68.25, dayTime));
    keyColor *= 1. + glancing * float3(.331, .019, -.216);
    ambient += glancing * float3(.078, .026, .008) * (1. - .61 * up);
    // Rise of the local roof horizon in eight directions. Read the world
    // directly so the sunlit lip of a roof never inherits a screen halo.
    if (field.w > 0.) {
        constexpr sampler roofSample(coord::normalized, filter::linear, address::clamp_to_edge);
        float3 side = normalize(o.n);
        if (dot(side, E) < 0.)
            side = -side;
        float2 centre = (p.xy - field.xy) / (2. * field.w);
        float strength = smoothstep(11., 14., dayTime) * (1. - smoothstep(30., 34., dayTime));
        if (dayTime < 7.)
            strength = .64 * (1. - smoothstep(4.5, 6.3, dayTime));
        if (dayTime > 34. && dayTime < 46.)
            strength = .58 * smoothstep(34.75, 36.3, dayTime) * (1. - smoothstep(43.71, 45.38, dayTime));
        if (dayTime > 51.)
            strength = .69 * smoothstep(51., 53., dayTime) * (1. - smoothstep(65., 67., dayTime));
        if (a.misc.w == 3)
            strength = .69 * smoothstep(71., 73., dayTime) * (1. - smoothstep(82.2, 84., dayTime));
        if (dayTime > 87.)
            strength = .61 * smoothstep(87., 90., dayTime);
        strength *= 1. - smoothstep(.39, .478, max(abs(centre.x), abs(centre.y)));
        float horizon = 0., sum = 0.;
        for (int j = 0; j < 8; j++) {
            float phi = .254 + float(j) * .78539816;
            float2 dir = float2(cos(phi), sin(phi));
            float weight = max(0., dot(dir, side.xy)) + .39 * abs(side.z);
            float elevation = 0.;
            for (int k = 0; k < 3; k++) {
                float r = field.w * (k == 0 ? .00286 : k == 1 ? .011 : .04286);
                float2 st = .5 + (centre + dir * (r / (2. * field.w))) * float2(1., -1.);
                float h = field.z + (.5 - canopy.sample(roofSample, st)) * (5. * field.w);
                float rise = max(0., h - p.z - .00061 * field.w);
                float sky = rise * rsqrt(r * r + rise * rise);
                elevation = max(elevation, sky * (k == 0 ? 1. : k == 1 ? .795 : .59));
            }
            horizon += weight * elevation;
            sum += weight;
        }
        float mask = strength * horizon / max(sum, .01);
        // From overhead the trolley looks like a full-height wall whenever
        // its lip crosses a sky tap. The vertical veneer sees open air below
        // that lip. Give those sides the broad shade of the gantry instead.
        // The lid, direct shadows, rib contacts and deck keep their own depth.
        if (cargoWood)
            mask = mix(mask, .89 * strength, .95 * (1. - abs(side.z)));
        ambient = ambient * (1. - .81 * mask) + float3(.054, .028, .014) * mask * (.42 + .58 * up);
        env *= 1. - .66 * mask;
    }
    // The ochre stair and walk return the light on the shadow side of the arch.
    if (dayTime > 14. && dayTime < 21.) {
        float spill = smoothstep(14., 16., dayTime) * (1. - smoothstep(19., 21., dayTime));
        float2 landing = (p.xy - float2(13.85198, -5.42674)) / .038;
        ambient += float3(.136, .097, .059) * spill * exp(-dot(landing, landing)) * (1. - shade);
    }
    // The 107th Street houses are in tree shade beyond the sunlit wire.
    // The break-up follows the sun across the roofs in object space.
    float yard =
        (a.misc.w == 0 ? 1. : 0.) * smoothstep(33.31, 34.17, tm) * (1. - smoothstep(40.27, 42.04, tm));
    if (yard > 0.) {
        float grove = smoothstep(3.36, 6.18, -p.y);
        float2 onFloor = p.xy - p.z * L.xy / max(.23, L.z);
        float cut = smoothstep(.38, .79, ns(onFloor * .179) + .17 * ns(onFloor * .739));
        float open = mix(.114, .645, cut);
        gain *= mix(1., mix(1.29, open, grove), yard);
        keyColor *= mix(float3(1.), float3(1.09, .938, .743), yard);
        ambient *= mix(float3(1.), mix(float3(.644, .711, .892), float3(.31, .479, .743), grove), yard);
        env *= 1. - .31 * grove * yard;
    }
    // Let the lacquered wood warm the lower planes. The sky fills
    // the underside much less than a sunlit story above it.
    float fieldLight = (1. - .63 * scenic) * (1. - .51 * court);
    // Side light along the west spires, held into the wider survey.
    float spires = smoothstep(34., 35.9, dayTime) * (1. - smoothstep(45., 47.4, dayTime));
    float civic = smoothstep(11., 15.3, dayTime) * (1. - smoothstep(28.2, 32.6, dayTime));
    // A break in the high cloud admits a shaft of sun at Hill Street,
    // then over City Hall. Project onto the sun plane so the same cut
    // crosses a roof and the adjoining street without a seam.
    if (civic > 0. && a.misc.w == 4) {
        float east = smoothstep(16.3, 20.4, dayTime);
        float wide = smoothstep(21.7, 25.6, dayTime);
        float3 mark = mix(float3(13.852, -5.427, .365), float3(14.509, -5.141, .468), east);
        mark = mix(mark, float3(13.214, -5.571, .643), wide);
        float radius = mix(mix(.037, .17, east), .89, wide);
        float2 offset = float2(dot(p - mark, a.sx), dot(p - mark, a.sy)) * a.par.w;
        float r = length(offset * float2(.93, .61)) / radius;
        float open = 1. - smoothstep(.51, 2.23, r);
        gain *= 1. + civic * (.55 * open - .46);
        ambient *= 1. - civic * (.24 - .16 * open);
    }
    float neg = fieldLight * (1. - .94 * shore * after);
    ambient *= mix(float3(1.), float3(.435, .566, .814), neg * (1. - .29 * shade));
    env *= 1. - neg * (.334 - .18 * shade);
    ambient += returned * keyColor * (.37 + .38 * (1. - shade)) * min(gain, 3.4);
    // Fold the sky into the dry side of standing panels. A broad, high
    // reflection separates the sheet edge from adjacent parked volumes.
    float lobe = exp(-abs(R.z - .279) * mix(32., 4., rough));
    env += float3(.444, .529, .722) * lobe * (.36 + .64 * vis) * beamUp;
    float profile = smoothstep(.26, .71, met) * (1. - smoothstep(.36, .67, rough));
    env += profile * float3(.762, .484, .212) * exp(-abs(R.z - .042) * 26.) * beamUp;
    float low = (1. - smoothstep(.1, .66, abs(N.z)));
    gain *= 1. + .21 * civic * low + .32 * spires + .125 * glancing;
    keyColor *= 1. + float3(.193, .042, -.121) * civic;
    // Dawn grazes the red banks. Return a broad strip from the
    // illuminated court rather than crushing the seats under the canopy.
    float arena = smoothstep(1.14, 2.94, dayTime) * (1. - smoothstep(6.49, 8.78, dayTime));
    float skyView = arena * (.279 + .721 * saturate(N.z));
    ambient += float3(.195, .129, .086) * skyView * (1. - .47 * shade);
    env += float3(.233, .119, .074) * skyView * (.237 + .743 * max(0., R.z));
    gain *= 1. + .209 * arena;
    // Let the morning on the orange truss begin on the wide. The
    // painted metal gets the warm edge, the water stays a cool recess.
    float berthLight = smoothstep(48.79, 50.52, dayTime) * (1. - smoothstep(51.72, 52.63, dayTime));
    if (berthLight > 0. && kind == 0) {
        float steel = smoothstep(.135, .61, col.r - .53 * col.b);
        float lip = .22 + .78 * steel;
        ambient += float3(.341, .193, .116) * berthLight * lip;
        gain *= 1. + .42 * berthLight * lip;
        env += float3(.26, .148, .062) * berthLight * lip;
    }
    // Across the quay the water is the fill card. Return blue under the
    // truss and keep a thin warm edge where the steel faces the bright shore.
    float crossing = smoothstep(63.01, 65.17, dayTime) * (1. - smoothstep(67.08, 68., dayTime));
    if (crossing > 0. && kind != 1 && kind != 2) {
        float2 relative = a.misc.w == 4 ? (p.xy - float2(11.54, -38.49)) / .058 : p.xy;
        float2 d = relative - float2(3.87, -11.89);
        float offset = dot(d, float2(.16327, .98658));
        float span = crossing * (1. - smoothstep(1.11, 3.27, abs(offset)));
        float rim = smoothstep(-.63, .21, R.x) * exp(-abs(R.z - .18) * 6.);
        ambient += span * float3(.087, .211, .267) * (1. - .54 * N.z);
        env += span * (float3(.24, .32, .45) + float3(1.14, .694, .392) * rim);
        gain *= 1. + .74 * span;
    }
    // Separate the front planes of the civic group from the sunlit roof
    // field behind it. The moving joint shadow stays with the actual sky.
    if (dayTime > 18.75 && dayTime < 29.26 && kind != 1 && kind != 2) {
        float passage = smoothstep(18.75, 21.2, dayTime) * (1. - smoothstep(27.51, 29.26, dayTime));
        float line = smoothstep(.405, .586, p.z) * passage;
        float high = exp(-abs(R.z - .41) * 8.);
        env += float3(.51, .433, .346) * line * high;
        gain *= 1. + .168 * line;
        ambient *= 1. - .167 * passage * (1. - line);
    }
    // Keep the actual Los Angeles sun path. The paired warm bounce and
    // cool strip are reflected in metal and clearcoat but do not lift the
    // shadow everywhere. Screen exposure is set by the moving focus plane.
    float lensDepth = max(.00001, dot(-eye, a.f));
    float focusSpan = abs(log2(lensDepth / max(.00001, a.par.y)));
    float sunCut = 1. - smoothstep(.24, 1.46, focusSpan);
    float handpiece = 1. - smoothstep(82.2, 86.4, dayTime);
    float onObject = (kind == 1 || kind == 2 || kind == 12 || kind == 10 || kind == 11) ? 0. : 1.;
    float sector = mix(.65, 1., smoothstep(.07, .66, abs(dot(N, L))));
    float3 railTint = float3(1., .812, .52);
    float quartz = 1. - smoothstep(.165, .77, rough);
    float spreadCard = .042 + .28 * rough;
    float bandAngle = dot(R, normalize(float3(-.74, .34, .51)));
    float silkArc = exp(-abs(bandAngle - .69) / spreadCard);
    float keySlot = exp(-abs(dot(R, normalize(float3(.82, .23, .517))) - .16) / (.023 + rough * .092));
    float skySlot = smoothstep(-.12, .09, R.z) * exp(-abs(R.z - .213) / (.048 + .32 * rough));
    float fall = onObject * mix(.82, 1., sunCut) * (.34 + .66 * handpiece);
    float upperSky = saturate(.07 + .93 * N.z);
    // The dark side of the object sees stained wood and a narrow cobalt sky.
    ambient *= mix(float3(1.), float3(.58, .599, .65) + .13 * upperSky, fall);
    gain *= mix(1., .66 + .36 * sunCut, handpiece * onObject);
    env *= 1. - fall * (.355 - .18 * upperSky);
    env += fall * quartz * (.42 + .58 * vis) *
           (railTint * keySlot * 1.49 + float3(.431, .645, .946) * skySlot * .94 +
            float3(1.03, .76, .473) * silkArc * .83);
    if (ink == 26) {
        // Break the beam across curved brushed steel, retaining its cool face.
        env *= .93 + .28 * silkArc;
        env += float3(.48, .648, .834) * keySlot * skySlot;
    }
    float3 c = col * (1. - met * .84) * (ambient + keyColor * nl * vis * gain);
    float3 edgeTint = mix(keyColor, float3(1.), .23);
    c += F * (env * (1. - rough * .92) * (.18 + .41 * a.atmo.y) +
              min(21., rr / (k * k + .00004) * .087) * vis * gain * nl * edgeTint);
    if (vitreous) {
        float flash = exp(-abs(dot(R, normalize(float3(.783, .22, .58))) - .39) / (.025 + .058 * rough));
        float fillEdge = exp(-abs(R.z - .479) / (.057 + rough * .071));
        if (ink == 214) {
            // Green and cobalt glass return a narrow, dyed bounce from the rim.
            float body = .31 + .69 * pow(saturate(1. - dot(E, N)), .43);
            // Internal reflection in the pushed-up heel of a bottle. The
            // rolled rim picks up the sky far from the direct return.
            float pull = saturate(.54 - .46 * R.z);
            float3 pigment = sqrt(max(float3(.001), o.c));
            float shelf = exp(-abs(R.z + .42) * 14.);
            float lid = pow(saturate(dot(R, normalize(float3(-.46, .385, .79)))), 28.);
            c += pigment * (.028 * pull + .294 * shelf * body) + float3(.378, .496, .529) * lid;
            c += col * body * (.18 + .47 * fillEdge) +
                 (.003 + flash * .341 + skySlot * .253) * float3(.91, 1., 1.04) * (.29 + .71 * body);
        }
        if (ink == 213)
            c += float3(.93, .875, .78) * (.077 * flash + .014 * fillEdge) * (.62 + .38 * sunCut);
        if (ink == 215 && a.misc.w == 0 && p.y < -3.302 && p.y > -3.353 && p.z < .71) {
            // An approximation of the tinted bounce on the seat under the
            // bottle. Light from the front card, displaced down and to one side.
            float recess = round(p.x * 31. / 14.);
            float2 q = (p.xz - float2(recess * 14. / 31. + .039, .523)) * float2(.76, 1.);
            float crescent = .57 * exp(-abs(length(q) - .074) * 100.) * smoothstep(.0, .072, -q.y);
            float3 tint =
                abs(fmod(recess, 3.)) < .5 ? float3(.009, .077, .18) : float3(.008, .161, .047);
            c += tint * crescent;
        }
    }
    // Amber light reflected from the spreader and the open quay.
    if (a.misc.w == 0 && tm > 53.51 && (cargoWood || tm < 59.51) && !dockFinish && kind == 0) {
        float2 dockAxis = float2(.947651, .319309);
        float y = dot(p.xy, float2(-dockAxis.y, dockAxis.x)) + 1.157;
        float face = smoothstep(.037, .79, dot(N.xy, dockAxis));
        float reach = smoothstep(53.51, 55.08, tm);
        if (cargoWood) {
            // The oiled face still sees the warm quay below the spreader.
            // Ease into shelter across the apron and out as the truck departs.
            float apron = smoothstep(.05, 2.73, -dot(p.xy, dockAxis));
            reach *= mix(.96, .73, apron) * (1. - smoothstep(.91, 3.71, abs(y)));
        } else {
            float skirt = smoothstep(1.48, 1.701, p.z) * (1. - smoothstep(3.69, 3.93, p.z));
            reach *= (1. - smoothstep(57.31, 59.51, tm)) * (1. - smoothstep(.48, .57, abs(y))) * skirt;
        }
        c += float3(1., .725, .413) * reach * face * (.24 * col + .028 * met);
    }
    if (a.misc.w == 0 && tm > 48. && tm < 69.) {
        float shoulder = smoothstep(49., 51.61, tm) * (1. - smoothstep(64.57, 67.11, tm));
        float sunrim = pow(saturate(1. - dot(N, E)), 2.);
        float saltEdge = smoothstep(.13, .61, met);
        float wrap = (.13 + .87 * pow(saturate(dot(R, float3(-.37, .182, .911))), 7.));
        float bounce = saturate(.25 + .68 * N.x + .17 * N.z);
        float near = smoothstep(.31, .875, sunCut);
        float hue = shoulder * near * (.33 + .67 * bounce);
        if (ink == 207)
            c += col * (.204 + .22 * wrap) * hue * float3(1., .679, .43);
        if (ink == 211 || ink == 212)
            c += saltEdge * float3(.73, .827, 1.) * hue * (.27 * wrap + .085 * sunrim + .041);
        if (cargoWood) {
            float2 st = loc + o.c.r * .31;
            float stream = ns(st * float2(28., 4.1));
            float cut = smoothstep(.3, .84, stream);
            c += hue * col * (.046 + .073 * cut + .18 * sunrim) * float3(1., .792, .62);
        }
    }
    // A painted door and three small panes. The half-built house has
    // no power. Only the side of the glass facing the curb catches the lamp.
    if (ink == 208 || ink == 209) {
        float on = smoothstep(86.086, 86.331, tm) * (1. - smoothstep(87.92, 89.67, tm));
        float3 l = normalize(a.lamp - p);
        float returnLight = on * saturate(dot(l, N));
        if (ink == 209) {
            float glint = pow(saturate(dot(N, normalize(l + E))), 41.);
            c += returnLight * float3(.965, .558, .243) * (.124 + .44 * glint);
        } else {
            float2 st = o.edge.xy;
            float visible = 1. - smoothstep(.17, 1.16, footprint.x * 119.);
            float brush = ns(st * float2(119., 4.1) + ns(st * 3.2) * 1.67) - .5;
            c *= 1. + .27 * brush * visible;
            c += returnLight * o.c * float3(.52, .301, .176);
        }
    }
    // A cool return from the water shapes the sunward enamel. Keep the
    // highlights narrow, with the brightest painted line under the rail.
    if (dockFinish) {
        float blue = dot(N, normalize(float3(.97, .29, .08)));
        float fall = .37 + .63 * smoothstep(-.21, .97, blue);
        float skim = exp(-abs(R.z + .075) * 6.);
        float shadow = 1. - .66 * shade;
        float3 bounce = float3(.68, .893, 1.08);
        if (ink == 201 || ink == 203 || ink == 204) {
            float z = a.misc.w == 4 ? (p.z - .011) / .058 : p.z;
            float waterline = smoothstep(-.05, .186, z);
            float caustic = .43 + .57 * ns(float2(o.edge.y * 3.6, o.edge.x * 17.));
            c += col * fall * (.58 + .63 * skim * caustic) * bounce * shadow * waterline;
            c += float3(.019, .036, .045) * fall * skim * waterline;
            c *= .53 + .47 * waterline;
        } else if (ink == 205) {
            c += col * fall * shadow * (.072 + .218 * (1. - abs(N.z)) + .054 * skim) * bounce;
            // Tuck the stacks back as the lens passes between them.
            float close = smoothstep(53.21, 55.39, tm) * (1. - smoothstep(57.66, 59.51, tm));
            c = mix(c, float3(dot(c, float3(.26, .64, .10))) * float3(1., .872, .68),
                    .224 + .146 * close);
            c *= .762 - .49 * close;
        } else if (ink == 207) {
            float flag = 1. - .72 * smoothstep(57.01, 59.41, tm);
            c += flag * col * (.055 + .077 * skim) * shadow * fall * float3(1., .857, .621);
            c *= .84 + .16 * flag;
        } else {
            c += col * shadow * (.317 + .20 * skim) * fall;
        }
    }
    if (yard > 0.) {
        float rim = pow(1. - saturate(dot(E, N)), 3.);
        float enamel = (1. - smoothstep(.2, .404, rough)) * smoothstep(.101, .302, met);
        float glimmer = exp(-abs(R.z - .35) * 9.) * smoothstep(-.54, .29, R.x);
        float flare = pow(saturate(dot(R, L)), 67.) * vis;
        float lens = yard * smoothstep(-3.48, -3.21, p.y);
        c += lens * enamel * (float3(.47, .73, .98) * glimmer * (.29 + rim) + edgeTint * 1.86 * flare);
        c += lens * col * enamel * pow(saturate(-dot(E, L)), 3.) * (.48 + rim);
        c += lens * float3(.141, .089, .044) * rim * vis * (.604 + .52 * enamel);
    }
    if (dayTime > 15. && dayTime < 34.) {
        float skyEdge = smoothstep(15., 18., dayTime) * (1. - smoothstep(28.32, 33.8, dayTime));
        float glassLight = smoothstep(.41, .77, met) * smoothstep(.2, .78, col.b / (.083 + col.r));
        float gradient = smoothstep(.01, .57, R.z);
        c +=
            skyEdge * glassLight * float3(.029, .089, .174) * (.31 + .69 * gradient) * (.58 + .42 * vis);
    }
    float strip = exp(-abs(R.z - .077) * 13.) * smoothstep(.09, .987, dot(R, L));
    c += edgeTint * strip * F * met * (1. - rough) * .376;
    // Sun flecks breaking across the water. The sheen narrows to the disk
    // in the distance. Direction comes from the same sun that lights the crane.
    if (kind == 2) {
        float facet = saturate(dot(R, day.xyz));
        float gradient = smoothstep(-.018, .04, altitude);
        float caustic = pow(facet, 97.) * .39 + pow(facet, 621.) * 1.54 + pow(facet, 1651.) * 4.55;
        c += sunlight * gradient * vis * caustic;
        c += float3(.005, .028, .03) * litSky;
    }

    if (dayTime > 82.5 && kind == 1) {
        float3 tone = mix(float3(.031, .018, .008), float3(.014, .028, .013), ns(p.xy * 27.));
        c += tone * (1. - smoothstep(.57, 1.25, distance(p.xy, float2(-11.1936, -6.0098)))) *
             (.42 + .583 * ns(p.xy * 168.));
    }
    if (kind == 17) {
        float2 earth = float2(dot(p.xy, float2(.98026, .19769)), dot(p.xy, float2(-.19769, .98026)));
        float ruts = ns(earth * float2(312., 27.));
        float grit = (ns(p.xy * 523.) - .5) * .412 + (ns(p.xy * 2265.) - .5) * .632 + (ruts - .5) * .331;
        c *= mix(.81, 1.19, ns(p.xy * 119.));
        c *= 1. + grit * (1. - smoothstep(.24, 1.38, length(fwidth(p.xy)) * 465.));
    }
    if (kind == 15 || kind == 16) {
        float2 m = float2(dot(p.xy, float2(.98355, .18066)), dot(p.xy, float2(-.18066, .98355)));
        float fleck = ns(m * 1191.);
        float pore = ns(m * 361.);
        float2 seam = abs(fract(m * 367.) - .5);
        float join = 1. - smoothstep(.007, .028, min(seam.x, seam.y));
        c *= 1. + ((fleck - .5) * .32 + (pore - .5) * .21 - (kind == 16 ? .25 : 0.) * join) *
                      (1. - smoothstep(.26, 1.409, length(fwidth(m)) * 721.));
    }
    // Contact in the rotated quay frame (harbor.h). Keep the weight on
    // the receiving surfaces, never paint the side of the moving wheels.
    if (tm > 59.52 && tm < 65.1 && p.z < .551 && a.misc.w == 0 && N.z > .5) {
        float2 quay = float2(cos(.325), sin(.325));
        float u = max(0., tm - 62.106);
        if (u > 2.46)
            u = 2.46 + .47 * (1. - exp(-(u - 2.46) / .47));
        float shift = .766 * u * u / (1. + .325 * u);
        float2 q =
            float2(dot(p.xy, quay), dot(p.xy, float2(-quay.y, quay.x))) - float2(-2.863, -1.157 - shift);
        float fade =
            smoothstep(59.52, 59.86, tm) * (1. - smoothstep(64.69, 65.1, tm)) * smoothstep(.5, .96, N.z);
        if (p.z > .49) {
            float2 edge = abs(q) - float2(.1915, .4915);
            float v = saturate((tm - 59.523) / 1.537);
            float gap = max(0., 2.6565 * (1. - v * v * (2.82 - 1.82 * v)));
            c *= 1. - .59 * fade * (1. - smoothstep(-.007, .008 + gap * .49, max(edge.x, edge.y))) *
                          exp(-4.1 * gap);
        } else if (abs(p.z - .344) < .003) {
            float body = 1. - smoothstep(-.066, .102, max(abs(q.x) - .15, abs(q.y + .284) - .775));
            float4 d = abs(q.y - float4(-.894, -.404, .179, .355));
            float2 axles = min(d.xy, d.zw);
            float2 sole = float2(abs(q.x) - .149, min(axles.x, axles.y)) / float2(.043, .058);
            float tire = 1. - smoothstep(.11, 1.32, dot(sole, sole));
            c *= 1. - fade * (.39 * body + .44 * tire);
        }
    }
    // Rebuilt curbs. Warm-white pools belong to the surface and fade
    // into the same sky fill as the houses. Lamp positions in world km.
    if (a.points.x > .5) {
        float pool = 0.;
        for (int i = 0; i < int(a.points.x); i++) {
            float4 data = a.boulevard[i];
            float3 ray = data.xyz - p;
            float r = dot(ray.xy, ray.xy);
            float roll = saturate(1. - r / .00057);
            pool += .55 * roll * roll * data.w * (.24 + .76 * saturate(dot(N, normalize(ray))));
        }
        c += float3(1., .526, .227) * pool * (.124 + .763 * col);
    }
    float3 D = a.lamp - p;
    float power = a.light.x / (.13 + dot(D, D));
    c += power * mix(float3(1., .445, .19), float3(.93, .875, .79), noon) * (.38 - .22 * after) *
         (col * (.15 + saturate(dot(N, normalize(D)))) +
          .8 * F * pow(saturate(dot(R, normalize(D))), 34.));
    float edgeLight = pow(1. - nv, 3.) * saturate(dot(N, normalize(float3(.68, .71, .23))));
    c += float3(.41, .523, .61) * edgeLight * (.119 + .26 * met);
    c *= mix(float3(1.), float3(.875, .887, .903), vintage);
    if (tm > 81.86)
        c *= 1. + .36 * smoothstep(81.86, 82.82, tm);
    if (tm >= 1988. / 24.) {
        // Curbside light grazing the walk, calibrated in kilometers.
        float3 lamp = a.lamp - p;
        float on = smoothstep(86.124, 86.204, tm);
        float local = on * .000210 / (.0000716 + dot(lamp, lamp));
        c += float3(1., .526, .227) * local * (.109 + col * (.26 + max(0., dot(N, normalize(lamp)))));
        float night = smoothstep(86.43, 89.67, tm);
        c *= mix(float3(1.), float3(.36, .441, .568), night);
    }
    // Hot opal core. The outer leaves stay amber against the dawn.
    if (dayTime < 6. && glow > 0. && p.z > 7.62 && length(p.xy) < .72) {
        float flame = 1. - smoothstep(3.51, 6., dayTime);
        c *= 1. - .88 * flame;
        c += float3(1.16, .051, .004) * glow * flame;
        glow *= 1. - .79 * flame;
    }
    if (kind == 1 && tm < 81.12) {
        float ready = smoothstep(8.12, 8.671, tm) * (1. - smoothstep(74.71, 78.21, tm));
        c *= 1. - .483 * ready * dashMask;
        c += ready * laneLight * (.62 + .321 * smoothstep(24., 33., tm));
    }
    c += o.c * glow * (.87 - .24 * vintage) + rad * .74;
    if (a.misc.w == 4 && tm >= 22.25 && tm < 29.99) {
        float focus = smoothstep(22.25, 22.64, tm) * (1. - smoothstep(28.16, 29.99, tm));
        float beam = .36 + .64 * smoothstep(-1.4, .91, p.z - .28 * (p.x - 13.6) + .14 * sin(tm * 1.47));
        float zone = exp(-1.16 * length((p.xy - float2(13.56, -5.4)) * float2(.52, .91)));
        c *= 1. + focus * zone * beam * float3(.413, .454, .549);
        // A reflected, broken horizon in the glass, locked to world
        // space. Granite is left matte. The low pink band is the west sky.
        float facing = 1. - smoothstep(.17, .481, abs(N.z));
        float high = smoothstep(.383, .72, p.z);
        float glass = smoothstep(.356, .698, met) * (1. - smoothstep(.269, .489, rough));
        float az = dot(R.xy, float2(.836, .549));
        float west = pow(saturate(.5 - .5 * R.x), 4.);
        float band = exp(-abs(R.z + .171 + .07 * az) * 6.3);
        float terrace = ns(R.xy * 3.91 + p.xy * .67);
        float rise = smoothstep(-.241, .032, R.z + .134 * terrace + .172 * p.z);
        float strand = (.633 + .367 * ns(float2(az * 47. + p.x * 5., p.z * 1.86)));
        float3 ribbon = mix(float3(.273, .474, .579), float3(.981, .542, .203), west);
        c += focus * zone * glass * facing * high * (.03 + .427 * band) * ribbon * strand *
             (.31 + .69 * rise);
        // Satin curved skins reflect a broad warm horizon under a cool zenith.
        // Local tangent striations break up the reflected street, even in shadow.
        if (kind == 26) {
            // Brushed steel picks up light from the plaza, the breaks in the
            // street wall and the actual moving spans of the facing leaves.
            float2 brush = rest ? stock.yx : float2(p.z, p.x + .57 * p.y);
            float footprintY = fwidth(brush.x);
            float fineCut = 1. - smoothstep(.31, 1.26, footprintY * 4500.);
            float hair = ns(brush * float2(4500., 42.)) - .5;
            float lap =
                (ns(brush * float2(577., 28.)) - .5) * (1. - smoothstep(.34, 1.34, footprintY * 577.));
            float3 rollNormal = normalize(o.n);
            if (dot(rollNormal, E) < 0.)
                rollNormal = -rollNormal;
            // Very slight oil-canning between standing locks bends the sky
            // reflection. The bend, parallel abrasions and wipe travel with each
            // sheet, the mirror image moves in the opposite direction.
            float2 uvb = brush + float2(.071, .043) * o.edge.w;
            float billow =
                (ns(uvb * float2(157., 56.)) - .5) * (1. - smoothstep(.29, 1.1, spanQ * 157. / scaleF));
            float satinTwist = ns(uvb * float2(46., 82.)) - .5;
            float3 polished =
                normalize(mix(N, rollNormal, .71) +
                          bitangent * (.021 * lap + .009 * hair * fineCut + .053 * billow) +
                          tangent * .034 * satinTwist);
            float3 refl = reflect(-E, polished);

            // A rough, low-pass horizon with no angular seam at north.
            float3 offset = p - float3(13.8444, -4.9478, .41);
            float2 azimuth = refl.xy + offset.xy * .46;
            azimuth *= rsqrt(dot(azimuth, azimuth) + .0121);
            float skyWall = ns(azimuth * 6.3);
            float skyline = .208 * skyWall - .013 + .071 * ns(azimuth * 17.) - .51 * offset.z;
            float alt = refl.z;
            float edgeSky = alt - skyline;
            float bandSky = exp(-abs(edgeSky - .098) * 6.7);
            float3 vault =
                mix(float3(.741, .927, 1.274), float3(.039, .153, .364), smoothstep(.084, .799, alt));
            float3 sidewalk =
                mix(float3(.276, .217, .19), float3(.671, .588, .478), smoothstep(-.853, -.448, alt));
            float3 walls = mix(float3(.021, .035, .063), float3(.181, .138, .095), skyWall);
            float3 street = mix(sidewalk, walls, smoothstep(-.69, -.213, alt));
            float3 env = mix(street, vault, smoothstep(-.075, .091, edgeSky));
            env += bandSky * float3(.354, .244, .144);
            // Daylight bouncing off tall glazed neighbours stretches into
            // vertical bars in the back of the two deeply concave returns.
            float2 alongStreet = azimuth + .44 * offset.xy;
            float column = dot(alongStreet, float2(.842, .539));
            float strip = ns(float2(column * 6.57, 1.93));
            float skylineFill = 1. - smoothstep(-.631, -.079, alt);
            float3 reflectedSky = float3(.494, .712, .973) * (.52 + .74 * strip);
            float ribbonLight = smoothstep(.463, .89, strip);
            env = mix(env, reflectedSky, skylineFill * (.204 + .531 * ribbonLight));
            env += float3(.51, .505, .429) * skylineFill * pow(strip, 8.);
            float occ = 0., shadowLeaf = 0.;
            int panelID = int(round(-o.edge.w - 2.));
            for (int i = 0; i < 14; i++) {
                float4 center = a.boulevard[i * 3], u = a.boulevard[i * 3 + 1],
                       v = a.boulevard[i * 3 + 2];
                if (center.w <= 0. || panelID == i)
                    continue;
                float3 delta = center.xyz - p;
                float norm2 = dot(delta, delta) + .000001;
                float3 dir = delta * rsqrt(norm2);
                float3 faceN = normalize(cross(u.xyz, v.xyz));
                float area = u.w * v.w * abs(dot(faceN, dir));
                float block = saturate(dot(polished, dir)) * area / (area + 2.44 * norm2);
                occ += block;
                float angle = dot(refl, faceN);
                float t = dot(delta, faceN) / (angle < 0. ? min(angle, -.0001) : max(angle, .0001));
                float3 diff = refl * t - delta;
                float blur = .002 + .169 * abs(t);
                float2 d =
                    abs(float2(dot(diff, u.xyz) / u.w, dot(diff, v.xyz) / v.w)) - .5 * float2(u.w, v.w);
                float2 hit = 1. - smoothstep(-blur, blur, d);
                shadowLeaf = max(shadowLeaf, hit.x * hit.y * smoothstep(.001, .017, t) *
                                                 smoothstep(.02, .34, abs(angle)));
            }
            // Reflection cards occupy fixed angles over Grand Avenue. Broad
            // shadows should wrap over a moving curve, never slide on the image.
            float flag = exp(-pow(abs((refl.x - .39 * refl.y + .116 * alt - .08) / .28), 2.));
            float ribbon = exp(-pow(abs((refl.x - .39 * refl.y + .116 * alt - .416) / .094), 2.));
            float low = exp(-pow(abs((alt + .246) / .214), 2.));
            env *= mix(float3(.78, .893, 1.05), float3(.19, .25, .32), flag);
            env += float3(.987, .69, .371) * low * (.37 + .61 * strip);
            env += float3(.59, .728, .849) * ribbon;
            env = mix(env, float3(.067, .102, .147) + .19 * env, .86 * shadowLeaf);
            float occluded = exp(-occ * 1.72);
            float3 satin =
                (c * .217 + env * (.41 + .54 * met) * (.29 + .71 * vis)) * (.27 + .73 * occluded);
            float waviness = ns(uvb * float2(64., 93.)) - .5;
            float brushed = (ns(uvb * float2(1891., 24.) + float2(.94 * waviness, 0.)) - .5) *
                            (1. - smoothstep(.26, 1.11, footprintY * 1891.));
            satin *= 1. + .196 * lap + fineCut * hair * .33 + .24 * brushed + .085 * billow;
            satin *= mix(float3(.913, .943, .992), float3(1.068, 1.029, .974),
                         saturate(.5 + (met - .801) * 7.4));
            if (!rest)
                satin = mix(c * .814, satin, .68);
            c = mix(c, satin, focus);
        }
        // A little aerial perspective holds the San Gabriels behind the towers.
        float ridge = smoothstep(4.17, 10.63, dist);
        c = mix(c, float3(.132, .23, .471), ridge * .42 * focus);
    }
    if (a.misc.w == 4 && tm >= 77.5 && tm < 82.56) {
        if (kind > 2.5 || kind < .5)
            c *= 1. - .769 * smoothstep(77.72, 78.94, tm) * (1. - smoothstep(81.15, 82.084, tm));
        c *= 1. - .18 * smoothstep(77.5, 77.99, tm) * (1. - smoothstep(77.99, 78.66, tm));
    }
    // The last light from the west stays on the water after the
    // wheel leaves the frame. Follow the thread of breakers round the
    // point and pick up the winding street before we close to the sill.
    if (a.misc.w == 4 && dayTime > 82.5 && dayTime < 91.3) {
        float dusk = smoothstep(82.5, 84.27, dayTime) * (1. - smoothstep(87.21, 90.81, dayTime));
        float2 q = .5 + (p.xy + float2(0, 16)) / float2(65.536, -65.536);
        float4 mapInk = coastInk(atlas.sample(sm, q), p.xy);
        float waterline = mapInk.a * 255.;
        float along = smoothstep(-11.96, -7.68, p.y);
        float soft = ns(8. * p.xy + tm * .09);
        if (kind == 2) {
            float pink = pow(saturate(dot(R, normalize(float3(-.76, .26, .384)))), 3.);
            float crest = exp(-.144 * waterline) *
                          (.38 + .35 * soft + .27 * sin(waterline * 1.06 - 4.28 * tm + 2. * soft));
            c += dusk * (float3(.012, .036, .079) * (.37 + .66 * soft) +
                         pink * float3(.154, .062, .051) + crest * float3(.167, .226, .232));
        } else if (kind == 1) {
            float striation = .42 + .58 * saturate(dot(N, normalize(float3(-.75, .41, .18))));
            float catchLight = exp(-abs(p.z - .075) * 31.);
            float shine = mapInk.r * mapInk.r * (.35 + .65 * soft) * along;
            c += dusk * (float3(.057, .058, .115) * striation * (.38 + .64 * soft) +
                         float3(.094, .063, .037) * catchLight + float3(.46, .202, .048) * shine);
        } else if (kind != 6) {
            c += dusk * (.048 + .117 * saturate(dot(N, normalize(float3(-.811, -.344, .361))))) * col *
                 float3(1., .663, .536);
        }
    }
    // The raking glint on the west edge comes from the sun. A warm
    // reflection off the pale ground opens up the north face.
    if (dayTime > 33. && dayTime < 47.36 && kind != 6 && kind != 11) {
        float turn = smoothstep(34., 35.31, dayTime) * (1. - smoothstep(45.05, 47.32, dayTime));
        float3 lamp = normalize(float3(.74, .92, .326));
        float l = saturate(dot(N, lamp));
        float3 slate = normalize(float3(-.514, .779, .11));
        float b = saturate(dot(N, slate));
        float e = pow(saturate(dot(R, slate)), 9.);
        float hot = pow(saturate(dot(R, lamp)), 26.);
        float lift = 1. - smoothstep(37.06, 39.5, dayTime);
        float weight = a.misc.w == 0 ? 1. - smoothstep(21., 38., dist) : 1. - smoothstep(.22, .41, dist);
        float fresnel = 1. - saturate(dot(N, E));
        c += turn * weight *
             ((.49 + .382 * lift) * col * (.119 + .977 * l + .216 * b) * float3(1., .847, .656) +
              (F * (.267 * b + hot * 1.175 + e * .414) + .087 * fresnel) * float3(1., .941, .882));
    }
    // Flag the north and west galleries as the last seat banks open.
    // Twin pools of light from the press gallery sweep into midfield.
    if (tm > 3.93 && tm < 7.83 && (a.misc.w == 0 || a.misc.w == 4)) {
        float2 eastNorth = (p.xy - float2(10.3435, -9.54)) / .0226;
        float2 field = a.misc.w == 4 ? float2(eastNorth.y, -eastNorth.x) : p.xy - float2(0., 18.764);
        float closing = smoothstep(3.93, 4.45, tm) * (1. - smoothstep(5.56, 6.66, tm));
        float flag = smoothstep(19., 24., max(field.x, field.y));
        c *= 1. - .789 * flag * closing;
        float power = smoothstep(4.95, 5.56, tm) * (1. - smoothstep(6.28, 7.83, tm));
        float pan = mix(-9., .41, smoothstep(4.95, 5.75, tm));
        float2 area = float2(field.x - pan, abs(field.y) - 4.05);
        float beam = exp(-dot(area, area) / 44.);
        c += power * beam * (col * float3(.692, .588, .463) + float3(.017, .012, .004)) *
             (.27 + .73 * saturate(N.z));
    }
    if (tm > 5.53 && tm < 10.715 && a.misc.w == 4 && kind != 1) {
        float v = length(p.xy - float2(10.3435, -9.54));
        float fire = 0.;
        for (int j = 0; j < 4; j++) {
            float phase = tm - (j == 0 ? 5.771 : j == 1 ? 6.42 : j == 2 ? 8.21 : 8.783);
            float edge = phase * (j < 2 ? .73 : 1.733);
            fire += exp(-abs(v - edge) * 20.) * (1. - smoothstep(.467, .64, v));
        }
        c += float3(1., .391, .075) * fire * (.021 + o.m.x * .125 + max(0., N.z) * .062);
    }
    float dz = dot(eye, -a.f);
    float mist = 1. - smoothstep(-.14, .43, (-E).z);
    float scatter = pow(saturate(dot(-E, day.xyz)), 18.);
    float3 air = atmosphere(-E, day, a.misc.w, false) * mix(.395, .732, litSky);
    float optical = max(0., dz - a.atmo.w) * a.atmo.z * (.63 + mist * .838 + scatter * .89);
    if (a.misc.w == 4) {
        float leave = smoothstep(22.25, 22.54, tm) * (1. - smoothstep(28.39, 30.4, tm));
        optical *= mix(1., .102 + .49 * smoothstep(2.43, 4.75, dz), leave);
        optical *= mix(1., .263, smoothstep(.82, 4.55, a.par.y));
    }
    // Distance softens each ridge. Keep shadow blue in the foothills
    // instead of letting the whole range reach horizon white.
    float basin = smoothstep(14., 16., dayTime) * (1. - smoothstep(32.5, 34.1, dayTime));
    float port = smoothstep(51., 53., dayTime) * (1. - smoothstep(66.19, 68.4, dayTime));
    float rim = smoothstep(70., 71.8, dayTime) * (1. - smoothstep(82., 84., dayTime));
    if (basin > 0.) {
        float mountain = smoothstep(2.4, 5.6, dz);
        float3 foothills =
            mix(float3(.144, .282, .589), float3(.187, .268, .455), smoothstep(.17, .78, p.z));
        air = mix(air, mix(float3(.395, .486, .655), foothills, mountain), basin);
        optical *= 1. - .47 * basin;
    }
    // Scattering rises beyond the set. Preserve the contrast of
    // the wire against the blue shelf in both coordinate systems.
    if (spires > 0.) {
        float span = a.misc.w == 4 ? .0098 : 1.;
        float fog = smoothstep(23., 73., dz / span);
        float height = saturate(((-E).z + .12) * 4.);
        float screen = smoothstep(39.21, 40.67, dayTime) * (1. - smoothstep(41.61, 43.63, dayTime));
        optical *= mix(1., .136 + fog * .752, spires);
        float curtain = smoothstep(5.11, 10.3, dz / span);
        optical += screen * curtain * .274;
        air = mix(air, mix(float3(.162, .191, .286), float3(.46, .541, .747), height), .75 * spires);
    }
    float morning = 1. - smoothstep(6.3, 8.3, dayTime);
    optical *= 1. - morning * .65;
    optical *= 1. - yard * .41;
    air *= 1. - morning * .59;
    air *= 1. - .34 * rim;
    // A little lift for the far shore. Keep a pool of raking light on
    // the open deck before the ride itself catches the sun.
    if (a.misc.w == 3) {
        float ebb = (1. - smoothstep(74.8, 77.23, dayTime));
        c += ebb * col * float3(.478, .257, .136) * (.25 + .75 * saturate(N.z));
        c *= 1. + .77 * ebb;
        // Cool key on the seaward side of the mechanism, warm on the rim.
        float wheel = 1. - smoothstep(4.6, 6.4, length(p.xy - float2(-.364, -2.27)));
        float rimLight = smoothstep(75.16, 76.37, dayTime) * (1. - smoothstep(78.17, 79.68, dayTime));
        c += wheel * rimLight * (.13 + .87 * saturate(dot(N, E))) * col * float3(.103, .078, .066);
        c += float3(1., .453, .134) * rimLight * wheel * pow(1. - nv, 2.) * met * .184;
        if (kind == 2)
            c += float3(.006, .029, .051) * ebb;
        if (kind != 2)
            c += float3(.09, .035, .019) * max(0., N.z) * col;
        float shoreDepth = smoothstep(39., 81., dz);
        optical += shoreDepth * (kind == 2 ? 1.25 : 1.53);
        float3 headland = mix(float3(.084, .078, .189), float3(.43, .303, .34), litSky);
        air = mix(air, headland, shoreDepth * (kind == 2 ? .55 : .88));
    }
    // Unify the harbor horizon and carry the beach through the gold light.
    if (a.misc.w == 4 && dayTime > 46. && dayTime < 90.) {
        float bay = smoothstep(66.9, 68.8, dayTime) * (1. - smoothstep(70.9, 71.51, dayTime));
        float clouds = smoothstep(46., 51., dayTime) * (1. - smoothstep(70.55, 72.2, dayTime));
        float miles = smoothstep(4.7, 27., dz);
        optical += clouds * (1.48 * miles + bay * .38 * smoothstep(3., 19., dz));
        air = mix(air, float3(.609, .342, .266), bay * .52);
        if (dayTime > 67. && dayTime < 71.84 && kind != 2) {
            // Grade the two scales together before the pier fills the gate.
            float town = 1. - smoothstep(1.45, 2.92, length(p.xy - float2(-9.18, -9.97)));
            float front = smoothstep(69.61, 70.74, dayTime) * town;
            float horizon = smoothstep(.67, 2.86, dz);
            c += front * col * float3(.37, .222, .13) * (.39 + .61 * saturate(N.z));
            c *= 1. + front * .39;
            optical += front * (.056 + .79 * horizon);
            air = mix(air, float3(.509, .308, .271), .74 * front);
            float bluffs = smoothstep(68.09, 69.06, dayTime) * (1. - smoothstep(70.8, 71.39, dayTime));
            c += bluffs * float3(.051, .023, .012) * col * smoothstep(.0, .5, N.z);
        }
        if (kind == 2) {
            float sunpath = pow(saturate(dot(R, L)), 26.);
            c += float3(.018, .053, .091) * bay;
            c += float3(1., .576, .213) * sunpath * bay * .54;
        }
    }
    if (a.misc.w == 0 && dayTime > 47. && dayTime < 69.) {
        // The camera traverses two scales. Its distance *to the model*
        // is not the layer of atmosphere *behind* it. Reference the latter
        // to the quay datum on both the descent and the pull-away.
        float rack = (1. - smoothstep(49.25, 51.76, tm)) + smoothstep(63.07, 65.85, tm);
        float plane = max(.0, dot(float3(.9, -.64, .73) - a.eye, a.f));
        float back = max(0., dz - plane);
        float haze = smoothstep(23., 64., mix(dz, back + 13., rack));
        optical = mix(optical, .0039 * max(0., dz - 8.) + .018 * back, rack) + haze * 2.07;
        air = mix(air, atmosphere(-E, day, a.misc.w, false), .51 * haze);
    }
    if (kind == 11) {
        float k = smoothstep(33., 104., dz);
        float sunSlope = saturate(dot(N, L));
        c = float3(.117, .108, .129) * (.52 + .99 * sunSlope);
        air = mix(float3(.247, .274, .341), float3(.428, .449, .528), k);
        float crown = saturate((p.z + .21) * .97);
        float band = ns(p.xy * float2(.181, .52));
        c *= .59 + .52 * band + .53 * crown;
        air = mix(float3(.164, .142, .182), float3(.347, .391, .531), k);
        optical = .27 + 1.49 * k + .28 * (1. - crown);
    }
    if (a.misc.w == 0 && dayTime > 34. && dayTime < 47. && dz > 32. && kind != 11) {
        float k = smoothstep(32., 91., dz);
        optical += k * 6.;
        air = mix(air, atmosphere(-E, day, 0, false), k);
    }
    if (kind == 10) {
        float landHeight = saturate(.05 + .008 * p.z);
        c *= float3(.61, .532, .578);
        air = mix(float3(.314, .187, .18), float3(.126, .106, .173), landHeight);
        air *= .17 + .83 * litSky;
        optical = .348 + smoothstep(41., 471., dz) * 1.68;
    }
    float amber = pow(saturate(dot(-E, day.xyz)), 9.);
    air = mix(air, float3(.98, .39, .13), amber * .77 * port);
    float haze = 1. - exp(-optical * .56);
    // Extend warm reflected light down the crane legs as the lens swings west.
    c += port * amber * float3(.069, .026, .006) * (.41 + met) * (1. - rough * .6);
    if (dockFinish) {
        // Return some of the enamel hue under an overcast sky, keeping the
        // neighboring surfaces and horizon in their own aerial perspective.
        float seal = smoothstep(46.91, 48.16, tm) * (1. - smoothstep(49.63, 51.864, tm));
        c += seal * col * (ink == 207 ? .093 : .034);
        haze *= 1. - .67 * seal;
    }
    haze *= 1. - .42 * port;
    haze *= 1. - .24 * rim;
    haze *= 1. - .27 * basin;

    // Carry the last terraces of the background into morning haze.
    if (dayTime < 9. && a.misc.w == 0) {
        float bank = smoothstep(68., 127., dz);
        air = mix(air, float3(.177, .167, .246), bank);
        haze = mix(haze, .81, bank);
        float horizon = smoothstep(129., 261., dz);
        air = mix(air, atmosphere(-E, day, a.misc.w, false), horizon);
        haze = mix(haze, 1., horizon);
    }
    // A single painted range seen through the map and pier cameras.
    // Directional reflection off the lathed face, cut by the truss beyond.
    if (ink == 211) {
        float2 v = o.edge.xy / max(.00001, length(o.edge.xy));
        float3 across = normalize(tangent * v.x + bitangent * v.y + N * .000001);
        float3 key = normalize(float3(-.48, -.16, 1.) + E);
        float sheen = pow(saturate(1. - abs(dot(key, across))), 6.);
        float rimGlint = pow(saturate(.5 + .5 * dot(R, normalize(float3(-.53, -.89, .22)))), 36.);
        float depthShade = 1. - .63 * (1. - smoothstep(.035, .041, length(o.edge.xy))) *
                                    step(.072, o.edge.z) * (1. - step(.078, o.edge.z));
        c = (.88 * c + col * (.43 * sheen + .48 * rimGlint) * (.51 + .53 * vis)) * depthShade;
    }
    if (ink == 212)
        c *= .24;
    // A gap between two flags on the miniature stage. The flag is
    // projected along the key rather than following the camera.
    if (a.misc.w == 0 && dayTime < 5.6) {
        float keyHeight = p.z - .29 * p.x - .16 * p.y;
        float opening = 1. - smoothstep(1.71, 4.44, dayTime);
        float east = smoothstep(-2., 1.8, p.x + .47 * p.z - 2.18);
        float spill = smoothstep(.61, 4.68, keyHeight);
        float coverage = .691 + .321 * spill + .187 * east;
        c *= mix(float3(1.), float3(coverage, coverage * .987, coverage * 1.053), opening);
    }
    if (a.misc.w == 4 && dayTime > 13. && dayTime < 33.) {
        float rise = smoothstep(13., 15.6, dayTime) * (1. - smoothstep(29., 33., dayTime));
        float edgeFlag = .41 + .59 * sunCut;
        float flare = exp(-abs(R.z - .162 - .21 * R.x) * 11.);
        float skew = smoothstep(.01, .9, dot(R, normalize(float3(-.76, .61, .4))));
        float3 goldBand = mix(float3(.91, .69, .389), float3(.601, .858, 1.), skew);
        float gleam = 1. - smoothstep(.18, .478, rough);
        c *= mix(float3(1.), float3(.82, .84, .877) * edgeFlag, rise * onObject);
        c += F * rise * gleam * sunCut * goldBand * (.434 * flare + keySlot * .256) * (.14 + .86 * vis);
    }
    // Shaped light and projection on the physical table. At the working
    // plane the moving part is bright. The far side of the set falls away.
    float hand = 1. - smoothstep(82.6, 88., dayTime);
    float background = smoothstep(.32, 1.9, abs(log2(max(.0001, dz / max(.0001, a.par.y)))));
    float natural = mix(.86, .43, background) * hand + (1. - hand);
    float wing = 1. - smoothstep(3.35, 6.1, dayTime);
    float sectorFall =
        1. - smoothstep(.37, 1.25, length((p - a.eye - a.f * a.par.y) / max(.0001, a.par.y)));
    float piece = onObject * mix(.67, 1., sunCut);
    if (ink == 211 || ink == 212)
        piece *= .46;
    float3 pale = col * min(gain, 2.1) * nl * vis;
    float brassLight = (.06 + .94 * met) * quartz * piece * sectorFall;
    c += brassLight * (.46 + .54 * vis) *
         (.19 * skySlot * float3(.39, .64, .95) + .32 * keySlot * railTint) * F;
    c *= mix(1., natural * (.86 + .26 * sectorFall), onObject * mix(.42, 1., hand));
    // A small muslin below the peristyle keeps the returns and piers
    // separate in silhouette. Let the painted stone stay warm at dawn.
    if (a.misc.w == 0 && dayTime < 5.6) {
        float dawnHaze = (1. - smoothstep(3.37, 5.52, dayTime)) * (.43 + .57 * sunCut);
        float front = smoothstep(-.4, 1.14, dot(N, E));
        c += col * float3(.146, .118, .098) * dawnHaze * (.24 + .76 * front) * (.82 + .18 * vis);
    }
    // The cool sky is held behind the sunlit relief instead of washing
    // it back to the value of the unpainted stock.
    haze *= 1. - .47 * onObject * sunCut * hand;
    // Raking window projected across the plane of the first map.
    // The bend in the pool picks up the course of the 110 as east turns
    // toward the camera. Nothing here is a lens-space radial vignette.
    if (a.misc.w == 4 && a.points.z > 6.1 && a.points.z < 13.67) {
        float open = smoothstep(6.16, 7.89, a.points.z);
        float run = smoothstep(9.88, 13.21, a.points.z);
        float2 plan = p.xy - float2(10.344, -9.54);
        float x = plan.x - .311 * plan.y - .756;
        float bend = .158 * plan.y + .23 * run;
        float edge = ns(p.xy * float2(.43, .28)) - .5;
        float r = length(float2(x - .15 * bend + edge * .464, (plan.y - 3.25 * run) * .48));
        float band = smoothstep(.01, 1.41, sin(.86 * x - .17 * plan.y + .59 + edge * .59) + .39);
        float flag = 1. - smoothstep(.514, 5.671, r);
        float shaft = .134 + .61 * band + .286 * flag;
        float3 color = mix(float3(.47, .57, .726), float3(1.083, .973, .827), flag);
        float3 grade = mix(float3(.652, .669, .692), color * (.426 + .809 * shaft), flag);
        c *= mix(float3(1.), grade, open * (kind == 1 ? .97 : .59));
        haze *= 1. - open * .334;
    }
    // Register the internal reveal on each glass light. View parallax
    // shifts the reflection relative to the bronze glazing bead. The top
    // pane sits under a deeper head, with one return reflected up the edge.
    if ((prism || plaza) && panel) {
        float2 size = max(wh, .000001);
        float2 pane = o.edge.xy / size;
        float2 aa = footprint / size;
        float2 ref = float2(dot(tangent, E), dot(bitangent, E));
        float2 inner = pane + .072 * ref / max(.41, nv);
        float2 bevel = min(inner, 1. - inner);
        float2 seal = smoothstep(float2(.01), .047 + aa, bevel);
        float innerLight = seal.x * seal.y;
        float visit = 1. - smoothstep(.031, .32, max(aa.x, aa.y));
        float grazing = pow(1. - nv, 3.);
        float door = 1. - smoothstep(.015, .106, abs(bevel.x - .096));
        float tilt = R.x * .64 + R.y * .72 + .11 * R.z;
        float ripple = ns(float2(tilt * 11., 2.41));
        float warmth = smoothstep(.48, .62, ripple);
        float sunward = exp(-abs(R.z + .087 + .031 * ripple) * 12.);
        float line = exp(-abs(tilt + .084) * 27.);
        float3 back = mix(float3(.016, .093, .127), float3(.117, .364, .381), warmth);
        float3 band = back * (.28 + .72 * sunward) + float3(.244, .322, .397) * line + .26 * grazing;
        if (prism) {
            // Light between the inner diffuser and the tinted face, each
            // cap masks the top of the one below. Preserve the moving cue.
            float shade = .67 + .33 * smoothstep(.03, .34, 1. - pane.y);
            float bevels = innerLight * shade;
            c = mix(c,
                    (.63 * c + band * .81) * (.36 + .762 * bevels) +
                        door * .09 * innerLight * float3(.21, .684, .716),
                    visit);
        } else {
            float fins = 1. - smoothstep(.024, .048 + aa.x, abs(inner.x - .59));
            float blind = .11 + .68 * innerLight;
            c = mix(c, c * (.51 + .52 * blind) + (.026 + .4 * blind) * band * (1. - .7 * fins), visit);
        }
    }
    float3 finish = mix(c, air, haze);
    if (kind == 11) {
        float3 skyRay = atmosphere(-E, day, 0, false) * float3(.436, .544, .69);
        finish = mix(finish, skyRay, .064 + .281 * smoothstep(54., 118., dz));
    }
    if (vitreous && ink == 213) {
        float roll = smoothstep(.028, .46, abs(dot(N, float3(.727, -.353, .589))));
        finish *= float3(.808, .806, .767) * (.944 + .139 * roll);
    }
    // Carry violet skylight into the dark road cuts while the first lots
    // are still in shadow. Lose this return at the neighbor's work light.
    if ((kind == 15 || kind == 16) && dayTime > 82.5 && dayTime < 89.) {
        float reflect = smoothstep(82.6, 84.25, dayTime) * (1. - smoothstep(86.45, 88.73, dayTime));
        finish += reflect * (kind == 15 ? float3(.012, .017, .037) : float3(.041, .035, .043));
    }
    // At the turn the white surf is still in frame. Let the same sky
    // graze the pale foundations and rolled curbs before we lose the surf.
    if (a.misc.w == 4 && dayTime > 82.6 && dayTime < 87.37 && kind != 2) {
        float district = 1. - smoothstep(.62, 1.43, length(p.xy - float2(-11.1936, -6.0098)));
        float twilight =
            district * smoothstep(82.6, 84.62, dayTime) * (1. - smoothstep(85.65, 87.37, dayTime));
        float3 fill = float3(.277, .226, .234) * col * (.32 + .68 * saturate(N.z));
        if (kind == 1)
            fill = float3(.004, .006, .012);
        if (kind == 16)
            fill += float3(.103, .074, .049);
        if (kind == 15 || kind == 17)
            fill *= .61;
        finish += twilight * fill;
    }
    if ((kind == 1 || kind == 10) && dayTime > 67. && dayTime < 89.) {
        bool stage = a.misc.w == 3;
        float3 w = stage ? float3(-9.18, -9.97, .058) +
                               float3(ea * (p.x * .026 - .446) + upCoast * p.y * .026, p.z * .026)
                         : p;
        float3 n = normalize(o.n);
        n = stage ? float3(ea * n.x + upCoast * n.y, n.z) : n;
        float3 sunW = stage ? float3(ea * day.x + upCoast * day.y, day.z) : day.xyz;
        float span = dist * km;
        float site = smoothstep(-10.15, -6.93, w.y) * (1. - smoothstep(-6., 2., w.x));
        float protection = smoothstep(.55, 1.49, length(w.xy - float2(-11.1936, -6.0098)));
        float weight = site * protection * smoothstep(.095, .565, w.z + .087 * ns(w.xy * 3.02)) *
                       smoothstep(67., 68.32, dayTime) * (1. - smoothstep(85.61, 89., dayTime));
        if (weight > 0.) {
            float2 q = w.xy;
            float mottling = ns(2.15 * q + float2(9., -11.));
            float bark = ns(q * 7.2 + float2(1.3, 1.9) * mottling);
            float tooth = ns(q * float2(14., 20.) + 2.1 * bark);
            float fine = 1. - smoothstep(.012, .058, reliefFoot);
            float fiber = ns(q * float2(18., 56.) + 6.1 * tooth);
            float seam = abs(fract((w.z + .019 * (bark - .5)) * 12.4) - .5);
            float folds = 1. - fine * .21 * (1. - smoothstep(.021, .114, seam));
            float patch = smoothstep(.24, .78, .65 * mottling + .24 * bark + .11 * tooth - .15 * n.y);
            float3 straw = float3(.546, .224, .064);
            float3 oak = float3(.059, .122, .061);
            float3 pigment = mix(straw, oak, patch);
            pigment *= folds * (.81 + .29 * bark + fine * (.37 * (tooth - .5) + .18 * (fiber - .5)));
            float twilight = smoothstep(-.155, .037, day.z);
            float sunlit = smoothstep(-.084, .087, day.z + .009 * w.z);
            float grazing = smoothstep(
                -.115, .72, dot(n, normalize(sunW + float3(0, 0, .071))) + .107 * (bark - .5));
            float3 bounced = mix(float3(.012, .017, .047), float3(.022, .035, .062), twilight);
            float3 west =
                mix(float3(1., .225, .067), float3(1., .588, .262), smoothstep(-.044, .228, day.z));
            float draw = ns(float2(1.37 * q.x + .62 * q.y, 4.316 * w.z) + bark * .43);
            float damask = .5 + .5 * sin(37. * w.z + 4.5 * bark + 6.91 * draw + 4.7 * tooth);
            float groves = mix(.63, 1.11, smoothstep(.23, .74, .34 * draw + .38 * bark + .28 * tooth));
            grazing = smoothstep(.08, .99, grazing + .28 * (draw - .5) + .132 * (tooth - .5));
            pigment *= groves * (.62 + .38 * damask);
            float3 reflected = (bounced + .225 * pigment * twilight) * (.45 + .47 * n.z + .32 * bark);
            reflected += pigment * west * (.244 + 1.72 * grazing) * sunlit;
            // Denser blue air in the draws, amber only toward the sun.
            float originZ = (stage ? .058 : 0.) + a.eye.z * km;
            float marine = denseAir(originZ / 3.5 - .095, w.z / 3.5 - .095);
            float m = clamp(dot(-E, day.xyz), -1., 1.);
            float g = .63;
            float phase = (1. - g * g) / pow(1. + g * g - 2. * g * m, 1.5);
            float3 tau = span * (float3(.007, .009, .013) + marine * .028);
            float3 tr = exp(-tau);
            float3 veil =
                mix(float3(.014, .018, .079), float3(.255, .294, .448), twilight) * (.86 + .31 * m * m);
            veil += west * (.053 + .069 * phase) * marine * sunlit;
            veil += float3(.092, .021, .026) * exp(-abs(day.z + .041) * 13.);
            // Warm crown just above the inversion. Opening toward the sun
            // and height both change the pigment of this thin sunward lip.
            float crest = smoothstep(.32, 1.81, w.z);
            float western = saturate(-n.x - .54 * n.y + .17);
            reflected += west * sunlit * float3(.48, .273, .116) * pow(western, 2.) *
                         (.23 + .77 * crest) * (.61 + .41 * bark);
            float3 slopes = reflected * tr + veil * (1. - tr);
            slopes += float3(.03, .011, .015) * sunlit * crest;
            float gray = dot(slopes, float3(.26, .68, .06));
            slopes = max(float3(.001), mix(float3(gray), slopes, 1.27));
            float tier = smoothstep(3.41, 15.6, span);
            float valley = 1. - smoothstep(.24, 1.65, w.z);
            slopes = mix(slopes, air, (.023 + .071 * valley) * tier + .022 * valley * twilight);
            float airborne = twilight * smoothstep(6., 26., span);
            slopes = mix(slopes, mix(veil, air, .56), .32 * airborne);
            // Keep the coastal ridge in layers as the camera drops. Dark
            // scrub follows the washes and gives way to a lit inversion.
            float flight =
                smoothstep(73.4, 75.1, a.points.z) * (1. - smoothstep(79.3, 82.8, a.points.z));
            float scour = ns(float2(q.x * 24.3 + q.y * 17.8 + 1.84 * draw, q.y * 7.3 + 3.7 * bark));
            float ravine = smoothstep(.4, .81, scour * .58 + bark * .24 + tooth * .18);
            float3 brush = slopes * mix(float3(1.06, .994, .927), float3(.44, .576, .614), ravine);
            float3 glowBay =
                mix(float3(.158, .117, .208), float3(.411, .233, .149), saturate(.1 + 1.47 * m));
            float humidity = smoothstep(1.1, 14., span + 2.7 * draw);
            float bank = .056 + .233 * humidity + .103 * valley + .132 * (1. - bark);
            slopes = mix(slopes, mix(brush, glowBay, bank), flight);
            finish = mix(finish, slopes, weight);
        }
    }
    if (kind == 2 && (a.misc.w == 3 || a.misc.w == 4) && a.points.z > 73. && a.points.z < 80.) {
        float bay = smoothstep(73.2, 75.5, a.points.z) * (1. - smoothstep(77.58, 79.81, a.points.z));
        float2 waves = strand * float2(.32, .098);
        float body = ns(waves + .23 * tm);
        float crest = ns(waves * float2(3.5, 2.1) + body * .64 - .27 * tm);
        float3 sheen =
            mix(float3(.021, .079, .138), float3(.328, .256, .268), pow(1. - saturate(E.z), 4.6));
        float swell = 1. - smoothstep(6., 16., abs(strand.x - 14.));
        sheen += float3(.078, .124, .117) * swell * (.34 + .66 * body);
        sheen *= .87 + .16 * body + .12 * crest;
        finish = mix(finish, sheen, .58 * bay);
    }
    // Continue the dark water beyond the survey. First finish the specular
    // reflection, then extinguish it through the same air as the sky dome.
    if (a.misc.w == 4 && dayTime >= 67. && dayTime < 71.833334 && kind == 2 && dist > 14.) {
        float3 sky = atmosphere(-E, day, a.misc.w, true);
        float blue = smoothstep(8., 14., dayTime) * (1. - smoothstep(61., 69., dayTime));
        float disk = smoothstep(.65, .977, dot(-E, day.xyz));
        sky *= mix(float3(1.), float3(.436, .544, .69), blue * (1. - disk));
        // Distant capillary texture falls below one pixel on both
        // meshes. Use one sky reflection on the open-water plane so
        // the survey edge cannot appear as a second horizontal line.
        float seaDistance = max(0., a.eye.z) / max(.0001, E.z);
        float3 mirror = atmosphere(float3(-E.xy, E.z), day, a.misc.w, false);
        float3 water = float3(.039, .064, .097) + mirror * float3(.375, .332, .269);
        float3 returnLight = mix(water, sky, smoothstep(18., 93., seaDistance));
        finish = mix(finish, returnLight, smoothstep(14., 24., dist));
    }
    // The glow through the neighbor's blinds stays low. Light the frame
    // with a soft raking return from the plywood and keep the footpath dim.
    if (a.points.z > 94.08 && a.points.z < 101.98 && a.misc.w == 4) {
        float lean = smoothstep(94.12, 96.36, a.points.z) * (1. - smoothstep(99.97, 101.97, a.points.z));
        float site = 1. - smoothstep(.016, .026, length(p.xy - float2(-11.1936, -6.0098)));
        float shade = smoothstep(.02, .52, glow);
        finish *= 1. - .793 * lean * shade * (1. - site);
        float rake = saturate(dot(N, normalize(float3(-.61, -.64, .47))));
        float wood = smoothstep(.043, .361, col.r - col.b);
        finish += lean * site * wood * (.056 + .116 * rake) * float3(.93, .825, .699) * col;
    }
    // A narrow sunward return on the wire and glass. The neighborhood
    // beyond stays in open daylight.
    if (a.misc.w == 0 && a.points.z > 40. && a.points.z < 46.) {
        float pass = smoothstep(40.06, 41.03, a.points.z) * (1. - smoothstep(43.62, 45.68, a.points.z));
        float lace = 1. - smoothstep(4.64, 7.25, dz);
        float west = saturate(dot(N, normalize(float3(-.78, .48, .42))));
        finish += pass * lace * float3(1., .88, .71) *
                  (.036 * pow(1. - nv, 3.) + (.123 + .26 * west * west) * col);
    }
    // The quayside light glances off the first working pivot.
    // The same painted cheek appears in the detail on the next beat.
    if (a.day.w > 49.34 && a.day.w < 52.47 && kind == 0) {
        float3 offset = a.misc.w == 4 ? (p - float3(11.54, -38.49, .011)) / .058 : p;
        float3 local = float3(dot(offset.xy, float2(.947651, .319309)),
                              dot(offset.xy, float2(-.319309, .947651)), offset.z);
        // The front outboard pin on the third link, viewed through
        // the copper sleeve. Let it return to burnished brass as it turns.
        float3 anchor = float3(-2.207, -5.536, 1.381);
        float kick = a.day.w - 51.95;
        float rise = smoothstep(49.38, 49.84, a.day.w);
        float gain = rise * (1. - smoothstep(.014, .364, kick));
        if (a.points.z > 52.5)
            gain *= .227;
        float width = mix(.53, .239, smoothstep(49.62, 51.93, a.day.w));
        if (a.points.z > 52.5)
            width = .084;
        float d = length(local - anchor) / width;
        finish +=
            float3(1., .47, .083) * gain * (.77 + 1.16 * smoothstep(51.28, 51.92, a.day.w)) * exp(-d);
    }
    // The same amber catch from the rim of the Coliseum picks out a
    // short length of etched street. The leading edge stays in focus.
    if (a.misc.w == 4 && a.points.z < -1. && a.boulevard[45].z > 0.) {
        float4 beacon = a.boulevard[45];
        float2 spot = (p.xy - beacon.xy) / beacon.w;
        float nearness = exp(-5.09 * length(spot));
        float glint = nearness + 2.16 * nearness * nearness;
        float height = 1. - smoothstep(.28, .56, p.z - .18);
        finish += float3(1., .511, .127) * beacon.z * glint * height * (kind == 1 ? .71 : 1.261);
    }
    // Keep the glaze in the wall, give the cut shards a narrow moving sky
    // reflection, and let the silhouette of the lattice separate from the roofs.
    if (a.misc.w == 0 && dayTime > 33. && dayTime < 46.4) {
        float rosette = smoothstep(37.27, 38.01, a.points.z) * (1. - smoothstep(44., 46.2, a.points.z));
        float grade = smoothstep(6., 16., dz);
        float3 card = normalize(float3(-.47, .633, .56));
        float shine = pow(saturate(dot(R, card)), 17.);
        float glass = 1. - smoothstep(.15, .431, rough);
        float color = saturate((max(col.r, max(col.g, col.b)) - min(col.r, min(col.g, col.b))) * 3.);
        finish *= mix(float3(1.), float3(.73, .82, .88), grade * rosette);
        finish +=
            rosette * (1. - grade) * glass * (float3(.311, .554, .759) * shine + .21 * color * col);
    }
    // The metal loop in the blue rosette catches the arriving light.
    // The camera sees the central eye at the same screen position as
    // the last glint on the map. Let the collar do the rest.
    if (a.misc.w == 0 && a.points.z > 36.8 && a.points.z < 38.52) {
        float l = a.points.z - 37.666667;
        float u = length((p - float3(0., -3.221, .566)) * float3(.914, .73, 1.));
        float key = (1. - smoothstep(.051, .617, l)) * smoothstep(-.828, -.32, l);
        float catchlight = exp(-u * 29.) * 1.82 + .21 * exp(-u * 7.9);
        finish += float3(1., .487, .088) * key * catchlight;
    }
    if (kind == 2 && a.misc.w == 4 && dayTime > 48. && dayTime < 52.) {
        float q = smoothstep(48.31, 49.36, dayTime) * (1. - smoothstep(51., 52., dayTime));
        float ripple = ns(p.xy * float2(168., 32.) + float2(.36, -.37) * tm) - .5;
        float wake = ns(p.xy * float2(48., 9.) - float2(.41, -.59) * tm) - .5;
        finish *= 1. + q * (.29 * wake + .43 * ripple);
        finish += q * float3(.024, .042, .049) * smoothstep(.04, .71, wake + ripple);
        finish /= 1. + q * max(0., dot(finish, float3(.24, .65, .11)) - .089) * 3.47;
    }
    // Local exposure on the channel miniature. Broken images of the
    // deck and piers are evaluated at the unfolded height in the water.
    if (a.misc.w == 0 && a.points.z >= 1199. / 24. && a.points.z < 1290. / 24.) {
        float2 axisLR = float2(.98658, -.16327), axisUD = float2(.16327, .98658);
        float2 local = p.xy - float2(3.87, -11.89);
        float lat = dot(local, axisUD), lng = dot(local, axisLR);
        float main = (1. - smoothstep(.7, 1.17, abs(lat))) * (1. - smoothstep(9.12, 10.81, abs(lng))) *
                     smoothstep(.03, .25, p.z);
        float3 deckMinus = finish * float3(.58, .61, .78);
        float3 shoulder = normalize(float3(-.62, .46, .48));
        float3 glint = normalize(float3(.91, .36, .74));
        float gild = pow(saturate(dot(reflect(-E, N), shoulder)), 16.);
        float soft = smoothstep(-.65, .5, dot(N, glint));
        float hot = pow(saturate(dot(reflect(-E, N), glint)), 5.);
        if (kind == 2) {
            float2 water = p.xy * float2(9., 21.);
            water.y += 2.23 * ns(p.xy * float2(1.9, 2.5) + a.points.z * .38) +
                       1.08 * ns(p.xy * float2(3.2, 5.1) - a.points.z * .44);
            float rip = ns(water * float2(.254, .91) + float2(.1, 1.1) * a.points.z) - .5;
            float crest = ns(water * float2(.065, .36) + float2(0., .26) * a.points.z) - .5;
            float3 mirror = reflect(-E, normalize(float3(.054 * rip, .112 * crest + .089 * rip, 1.)));
            float3 rel = p - a.eye;
            float2 uv =
                .5 + float2(.5, -.5) * float2(dot(rel, a.r), dot(rel, a.u)) / max(.01, dot(rel, a.f));
            float2 flutter =
                float2(.012 * rip, .044 * crest + .027 * rip) * (.69 + .31 * ns(p.xy * 2.7));
            float fade = smoothstep(0., .042, min(min(uv.x, uv.y), min(1. - uv.x, 1. - uv.y)));
            float tier = clamp(log2(float(reflected.get_width()) / 800.) + .53, 0., 2.4);
            float4 image = reflected.sample(sm, uv + flutter, level(tier)) * fade;
            float gleam = pow(saturate(dot(normalize(mirror), normalize(float3(-.39, -.84, .33)))), 16.);
            finish = deckMinus * float3(.23, .31, .36) * (.91 + crest * .43 + rip * .48) +
                     float3(.013, .043, .059) * (.89 + .82 * rip + .68 * crest) +
                     float3(1., .65, .34) * (gleam * .064 * (.72 + rip + crest)) +
                     float3(.0, .051, .08) * max(0., crest);
            finish = finish * (1. - .58 * image.a) +
                     image.rgb * float3(.196, .294, .282) * (.78 + .42 * rip + .12 * crest);
            finish = mix(finish, channelAir(-E), smoothstep(23., 78., dist));
        } else {
            float3 brassline = float3(1., .61, .231);
            float3 patina = finish * float3(.58, .66, .87) + col * (.04 + soft * .254);
            float rail = smoothstep(.26, .48, abs(lat)) * smoothstep(1.3, 1.52, p.z);
            patina += brassline * (.014 + .75 * gild + .16 * hot + .038 * soft) * rail;
            patina += float3(.011, .052, .065) * soft * (.38 + pow(1. - saturate(dot(N, E)), 2.));
            patina += brassline * (.06 + .12 * hot) * saturate(N.z) * smoothstep(1.21, 1.34, p.z);
            patina += max(glow - .29, 0.) * o.c * .94;
            float paint = saturate((o.c.g - o.c.r) * 6.);
            patina = mix(patina, patina * float3(.39, 1.20, .88), paint);
            float tip = smoothstep(1.45, 1.93, p.z);
            float lineSun = exp(-abs(sin(lng * .69 - .43)) * .93);
            patina += rail * float3(1.22, .66, .227) * (.53 + .47 * soft) * (.65 * tip + .196) *
                      lineSun * max(0., N.z);
            patina *= .63 + .37 * smoothstep(.36, 1.51, p.z);
            // Bounce slate sky back into the folded arms and the ship.
            // A warm strip rides the inboard edges, leading to the hinge.
            float3 skybox = normalize(float3(.26, .92, .72));
            float steel = pow(saturate(dot(reflect(-E, N), skybox)), 7.);
            float deckCard = smoothstep(-.19, .81, dot(N, skybox));
            float clear = (1. - smoothstep(9.6, 15.14, lat)) * smoothstep(.739, 2.89, lat);
            float orange = saturate(3.17 * (col.r - col.g)) * smoothstep(.28, 1.79, p.z);
            deckMinus += clear * (col * (.021 + .083 * deckCard + .08 * orange) +
                                  float3(.66, .389, .197) * (.062 * steel + .016 * deckCard) *
                                      smoothstep(.13, .51, met));
            patina += float3(.011, .026, .022) * deckCard;
            // A soft western key on the paint, a warm strip on the fixings
            // and a cool line from the sky at grazing angles.
            float3 edgeFill = normalize(float3(-.51, .44, .71));
            float3 ref = reflect(-E, N);
            float strip = pow(saturate(dot(ref, edgeFill)), 34.);
            float line = exp(-abs(dot(ref, normalize(float3(.39, .72, .28))) + .279) * 21.);
            float head = pow(saturate(dot(ref, normalize(float3(-.33, .874, .33)))), 12.);
            float lobe = pow(saturate(1. - dot(N, E)), 3.);
            float enamel = mix(.21, .67, saturate(dot(N, edgeFill) * .86 + .27));
            float bite = (.63 + .37 * vis) * (.90 + .33 * grain + .18 * cloud);
            float3 deep = patina * float3(.53, .65, .69) * enamel * bite +
                          col * float3(.31, .32, .229) * (.31 + .58 * soft) +
                          float3(.057, .112, .152) * lobe + brassline * (strip * .64 + .086 * line);
            float3 bronze =
                (finish * float3(.62, .51, .38) + col * (.067 + .16 * soft + head * .86 + .41 * line)) *
                bite;
            bronze +=
                brassline * (.08 * hot + strip * .89 + .37 * line) + float3(.25, .37, .53) * lobe * .84;
            float metalStep = smoothstep(.54, .82, met);
            patina = 1.32 * mix(deep, bronze, metalStep) + max(0., glow - .287) * o.c * .64;
            finish = mix(deckMinus, patina, main);
            finish += step(.95, glow) * (1. - main) * col * .46;
            finish = mix(finish, channelAir(-E), smoothstep(23., 78., dist));
        }
    }
    // Reflect a low warm scrim from the south and a second sky opening
    // on the west. Keep the load out of the deep blue cast of the yard.
    if (a.misc.w == 0 && a.points.z >= 1290. / 24. && a.points.z < 73.) {
        float hold = 1. - smoothstep(71.0, 72.6, a.points.z);
        float3 nR = reflect(-E, N);
        float warm = pow(saturate(dot(nR, normalize(float3(.81, -.23, .49)))), 14.);
        float cool = pow(saturate(dot(nR, normalize(float3(-.216, .86, .35)))), 11.);
        float gloss = smoothstep(.13, .56, met) * (1. - smoothstep(.38, .68, rough));
        float3 wash = finish * float3(.95, .98, 1.093);
        wash += gloss * (float3(.344, .121, .038) * warm + float3(.068, .132, .232) * cool) *
                (.38 + .62 * vis);
        if (ink == 207 || ink == 210 || ink == 205)
            wash += col * float3(.141, .113, .102) * (.26 + .74 * pow(1. - nv, 2.));
        finish = mix(finish, wash, hold);
    }
    if (a.misc.w == 0 && a.day.w < 5.45) {
        // Catch the sun at the bevel of a single bronze fan. Set a black
        // flag across the maple to let the gold and the enamel stand out.
        float close = 1. - smoothstep(.566, 1.347, a.day.w);
        float focus = exp(-.71 * abs(p.x)) * smoothstep(.55, .88, -p.y);
        float rim = pow(saturate(dot(R, normalize(float3(-.336, -.89, .36)))), 15.);
        float gloss = smoothstep(.37, .763, met) * smoothstep(.697, .774, -p.y);
        float3 shade =
            float3(.29, .327, .461) + float3(.497, .353, .181) * smoothstep(-.45, .52, p.x - p.z * .14);
        float3 cloth = mix(finish * shade, finish * float3(1.12, 1.06, .897), gloss);
        cloth *= mix(float3(.46, .565, .68), float3(1.), gloss);
        // Break the broad lit band with a narrow source from above.
        float strip = exp(-abs(R.z + .087 * R.x - .282) * 11.);
        cloth += strip * gloss * float3(.82, .61, .341);
        cloth += float3(.912, .641, .329) * rim * gloss * (.19 + .56 * vis);
        cloth += float3(.112, .297, .431) * gloss * pow(1. - nv, 3.);
        finish = mix(finish, cloth, close);
        if (ink == 216) {
            float3 ray = reflect(-E, N);
            float window = pow(saturate(dot(ray, normalize(float3(-.392, -.57, .742)))), 36.);
            float strip = exp(-abs(ray.x + .344 + ray.z * .45) * 18.) * smoothstep(.24, .98, -ray.y);
            float3 teal = float3(.006, .063, .075) * (.41 + .82 * abs(ray.z));
            finish = mix(finish, teal + float3(.485, .747, .844) * (.42 * strip + window),
                         1. - smoothstep(1.41, 2.12, a.day.w));
        }
        if (ink != 216) {
            float front = exp(-abs(p.y + .814) * 11.);
            finish += float3(.128, .061, .025) * focus * close * gloss * front;
            finish *= mix(float3(1.), float3(.84, .86, .88), gloss * close);
        }
    }
    // A sliver of late sky below the stringer and the last red light
    // along the grain. Confine both to the camera-side wooden structure.
    if (a.misc.w == 3 && a.points.z > 77. && a.points.z < 81.) {
        float frame = smoothstep(77., 78.4, a.points.z) * (1. - smoothstep(79.85, 81., a.points.z));
        float under = smoothstep(-1.68, -.97, p.z) * (1. - smoothstep(-.13, .13, p.z));
        float soft = saturate(.29 - .66 * N.y - .22 * N.z);
        float window = pow(saturate(dot(R, normalize(float3(.27, -.91, -.34)))), 8.);
        float3 returnLight =
            col * float3(.171, .116, .089) * soft + float3(.095, .134, .157) * window * met;
        finish += returnLight * under * frame * (1. - smoothstep(6., 14., dist));
    }
    // The rolled opal at the curb is one moulding. Grade the same
    // belly across the mould seams. The blue sky runs down the side
    // facing the street. It is still visible before the lamp is lit.
    if (ink == 221) {
        float3 shell = normalize(o.n);
        float3 ray = reflect(-E, shell);
        float top = saturate(.5 + .5 * shell.z);
        float line = exp(-abs(ray.x + .27 * ray.y - .51) * 17.) * smoothstep(-.41, .43, ray.z);
        float spec = pow(saturate(dot(ray, normalize(float3(-.635, -.51, .56)))), 35.);
        float frost = ns(o.edge.xy * 47.5 + .21 * ns(o.edge.xy * 8.)) - .5;
        float path = saturate(abs(dot(shell, E)));
        float lip = pow(1. - path, 2.);
        float3 milk = mix(float3(.061, .044, .038), float3(.38, .411, .517), top * top);
        milk += float3(.658, .752, .91) * (.322 * line + .731 * spec + .074 * lip);
        milk *= 1. + .052 * frost;
        float lampPower = saturate((glow - .023) / 23.2);
        float height = (p.z - a.lamp.z) / (.00590 * .26);
        float belly = exp(-1.78 * height * height);
        float roll = .38 + .62 * smoothstep(.03, .92, path);
        float3 kelvin = mix(float3(1., .435, .128), float3(1., .709, .405), belly * roll);
        float3 hot = lampPower * kelvin * (1.29 + 6.18 * roll * belly) * (.98 + .075 * frost);
        finish = (milk + hot) * (.28 + .72 * o.c.r);
    }
    // Keep a narrow shadow either side of the sliding fluted glass instead
    // of burning a single white stripe through the edge of both tires.
    if (ink == 222) {
        float axial = min(o.edge.y, o.edge.w);
        float bead = smoothstep(.0, .041, axial);
        float face = saturate(abs(dot(normalize(o.n), E)));
        float3 tint = mix(float3(1., .263, .057), o.c, .261 + .72 * face);
        finish = tint * (.05 + glow * (.087 + .602 * bead) * (.31 + .68 * face * face));
        finish += float3(.33, .272, .197) * pow(saturate(R.z), 8.);
    }
    return float4(finish, dz);
}
// Raised metal letters. Local coordinates are measured on the face of the casting.
// Positive z runs away from the lens. The title texture contains
// the signed distance to the outlines, in half-pixel units at 4K.
// The three stepped mouldings alongside LOS slide out in opposing pairs.
// Each casting runs beneath a lip. The last few pixels take up the slack.
float rail(float2 v, float gap, float span, float width) {
    float u = v.x - gap;
    float cap = abs(v.y) + .28 * max(0., u - span + 18.) + .11 * max(0., 26. - u);
    return min(min(u - .78 * v.y, span - u + .4 * v.y), width - cap);
}
float faceDistance(texture2d<float> die, float2 p, float3 spans) {
    float2 margin = abs(p) - float2(2046, 510);
    if (max(margin.x, margin.y) > 0.)
        return -max(32., max(margin.x, margin.y));
    if (abs(p.x) > 407. && p.y < -193.) {
        float2 v = float2(abs(p.x), p.y + 332.);
        float d = rail(v + float2(0, 34), 490., spans.x, 11.);
        d = max(d, rail(v, 458., spans.y, 10.));
        return max(d, rail(v - float2(0, 31), 490., spans.z, 6.5));
    }
    // Smooth elliptical aperture even at extreme magnification.
    if (abs(p.x) < 168. && abs(p.y + 334.5) < 159.) {
        float2 v = float2(p.x, p.y + 334.5);
        return min((1. - length(v / float2(112.4475, 121.73))) * 113.,
                   (length(v / float2(71.91, 105.515)) - 1.) * 78.);
    }
    return (255. * die.sample(sm, (p + float2(2048., 512.)) / float2(4096., 1024.), level(0)).r - 128.) *
           .5;
}
float2 swing(float2 v, float a) {
    return v * cos(a) + float2(-v.y, v.x) * sin(a);
}
float softline(float x, float w) {
    return exp(-x * x / (w * w));
}
float3 lettering(float3 plate, texture2d<float> die, float2 uv, float2 wh, constant Cam &a) {
    float t = a.misc.x;
    float3 gate = float3(89.133, 89.231, 89.347);
    float3 age = t - gate;
    float3 lock = max(float3(0.), age - float3(1.025, .97, .948));
    float3 extension = smoothstep(float3(0.), float3(1.025, .97, .948), age);
    float3 spans = float3(110., 184., 63.) + extension * float3(618., 677., 499.) +
                   sin(lock * 28.) * exp(-lock * 10.) * 9.;
    float u = saturate((t - 88.04) / 1.92);
    float travel = u * u * u * (10. + u * (-15. + 6. * u));
    float finish = smoothstep(89.57, 94.85, t);
    float turn = 1. - smoothstep(88.16, 90.44, t);
    float2 film = (uv - .5) * float2(3840, 2160);
    float roll = -.127 * turn + .006 * (1. - finish);
    float yaw = .186 * turn + .074 * (1. - finish);
    float pitch = .141 * turn + .045 + .059 * (1. - finish);
    float distance = 32. + 3493. * travel + 301. * finish;
    // Keep the post clear of the rim as the camera decelerates.
    float settle = travel * (1. - smoothstep(89.55, 91.61, t));
    float2 aim = float2(-44. * sin(travel * 3.14159265) - 24. * settle,
                        -334.5 + 243. * travel - 3. * finish - 23. * settle);
    float2 p = swing(film, -roll);
    float3 ray = float3(p, 3600.);
    ray.xz = swing(ray.xz, yaw);
    ray.yz = swing(ray.yz, pitch);
    float2 dir = ray.xy / ray.z;
    float3 axis = float3(0, 0, 1);
    axis.xz = swing(axis.xz, yaw);
    axis.yz = swing(axis.yz, pitch);
    float2 front = aim + (dir - axis.xy / axis.z) * distance;
    float2 q = front;
    float d = faceDistance(die, front, spans);
    float rate = max(.06, length(dir));
    float aa = max(.12, 1.55 * distance / wh.x);
    // Very near the rim the lens is still focused on the neighborhood.
    aa += .0027 * distance * (1. - smoothstep(88.31, 88.96, t));
    float z = 0.;
    float depth = q.y < -174. ? 27. : 51.;
    // Follow oblique rays through the side walls. The inner rim of the O is
    // the near object when the camera first crosses the plane of the name.
    for (int j = 0; j < 24 && d < -.035 && z < depth; j++) {
        if (-d > rate * (depth - z) + aa)
            break;
        z = min(depth, z + max(.15, -d * .836 / rate));
        q = front + dir * z;
        d = faceDistance(die, q, spans);
    }
    float hit = smoothstep(-aa, .28 * aa, d);
    if (z > 0. && z < depth && d >= -.035)
        hit = 1.;
    float3 bg = plate;
    float shade = smoothstep(88.24, 90.43, t);
    float night = 1. - smoothstep(.26, .69, length((uv - .5) * float2(1., 1.32)));
    bg =
        bg * mix(float3(1.), float3(.551, .601, .635), shade * night) + shade * float3(.004, .011, .022);
    // Project the bulb of the streetlight at the foot of the walk (lot 0 in bluffs.h).
    // After the last tap its amber spill is the last warm point on the street.
    float3 bulb = a.lamp - a.eye;
    float2 center = float2(dot(bulb, a.r) * 1920., -dot(bulb, a.u) * 1080.) / dot(bulb, a.f);
    float radius = length(film - center);
    float last = smoothstep(92.80, 93.60, t);
    float lightHold = shade * (1.42 + .47 * last);
    bg += plate * softline(radius, 62.) * shade * .615;
    bg += float3(1., .730, .479) * lightHold *
          (.75 * softline(radius, 7.6) + .293 * softline(radius, 17.) + .121 * softline(radius, 43.));
    float2 r = front - float2(9, 29);
    float shadow = faceDistance(die, r, spans);
    bg *= 1. - shade * .67 * smoothstep(-38., 29., shadow);
    if (hit <= 0.)
        return bg;
    float w = .8;
    float gx = faceDistance(die, q + float2(w, 0), spans) - faceDistance(die, q - float2(w, 0), spans);
    float gy = faceDistance(die, q + float2(0, w), spans) - faceDistance(die, q - float2(0, w), spans);
    float2 g = float2(gx, gy) / (2. * w);
    g /= max(.25, length(g));
    bool small = q.y < -174.;
    float edge = small ? 4.3 : 9.4;
    float hgt = d / edge;
    // Oxidized returns, two raised arrises and a hand-burnished face.
    float edgeRoll = 1. - smoothstep(.68, 1.15, hgt);
    float flange = softline(hgt - .33, .078);
    float bevel =
        .69 * edgeRoll + .46 * softline(hgt - .13, .08) + .17 * (1. - smoothstep(0., 3.61, hgt));
    float hair = ns(q * float2(.119, 2.77)) * .66 + ns(q * .593) * .34;
    float veins = ns(q * .044) * .65 + ns(q * .17) * .35;
    float fox = ns(q * .0116) * .57 + .43 * veins;
    float2 grad = g * bevel + float2(.033 * (veins - .5), .081 * (hair - .5));
    float3 n = normalize(float3(grad, 1.));
    float3 v = normalize(float3(-dir, 1.));
    float3 reflection = reflect(-v, n);
    float2 e = reflection.xy;
    float draught = .23 * (t - 90.25);
    float inside = softline(e.y + .031 + e.x * .317 - .082 * sin(draught * 2.), .179);
    float window = softline(e.x + e.y * .44 + .82 - .386 * (t - 88.68), .245);
    float strip = softline(e.y - .34 - .06 * e.x, .058) + softline(e.y + .76 + .031 * e.x, .073);
    float level = .82 + .125 * cos(q.x * .0021 + .334 * t) + .141 * ns(q * .0041);
    float faded = 1. - .24 * smoothstep(92.79, 94.62, t);
    float3 raw = mix(float3(.815, .494, .219), float3(.971, .847, .625),
                     .19 + .77 * smoothstep(-.45, .54, -e.y + .16 + .113 * e.x));
    float3 face = raw * (.79 + .283 * inside + .197 * window) * level;
    face *= 1. + .234 * (hair - .5) + .326 * (fox - .5) + .164 * (veins - .5);
    float rake = saturate(dot(n, normalize(float3(-.461, -.72, .356))));
    float glint = smoothstep(.33, .98, reflection.z) * window;
    float3 rim = float3(.175, .083, .033) +
                 float3(.975, .722, .403) * (.188 + .816 * rake + .64 * strip + .285 * glint);
    rim *= .83 + .34 * fox;
    face = mix(face, rim, edgeRoll);
    face += (float3(.272, .24, .179) * glint + float3(.15, .18, .188) * strip) * (.7 + .3 * edgeRoll);
    face *= 1. - .65 * flange;
    face += float3(.2, .183, .151) * softline(hgt - .99, .096);
    float sun = softline(d - .72, .61);
    face += sun * float3(.39, .3, .16);
    // Seventeen cuts in the burnished rim. Open like the first sunrise,
    // leaving the letter, the aperture and the last lamp undisturbed.
    float2 arc = (q - float2(0., -334.5)) * float2(1.16, 1.);
    if (z == 0. && small && dot(arc, arc) < 156. * 156. && arc.y < 0.) {
        float theta = atan2(arc.x, -arc.y);
        float rake = fract(theta * 5.67 + .5) - .5;
        float band = smoothstep(4., 8., d) * (1. - smoothstep(1.39, 1.548, abs(theta)));
        float cut = softline(rake, .061);
        float lip = softline(rake + .117, .042);
        face *= 1. - band * cut * .71;
        face += float3(.722, .529, .212) * band * lip;
    }
    if (z > 0.) {
        float inc = dot(-g, normalize(float2(-.64, -.79)));
        float b = dot(g, normalize(float2(.87, -.34)));
        float sheen = .21 + .12 * ns(q * .056) + .142 * cos(atan2(g.x, g.y) * 8. + .26 * t);
        float band = softline(z / depth - .19, .031) + .77 * softline(z / depth - .874, .042);
        float3 wall = mix(float3(.068, .041, .038), float3(.635, .376, .169),
                          saturate(sheen + .24 * inc + .28 * b));
        wall *= (.83 + .34 * veins + .274 * hair) * (.56 + .5 * mix(.4, 1., saturate(inc)));
        wall += float3(.346, .238, .121) * band * (1. + inc * .38);
        wall *= .98 - .74 * smoothstep(.76, 1., z / depth);
        face = wall;
    }
    float light = smoothstep(88.401, 89.644, t);
    float vig = 1. - .32 * smoothstep(940., 2350., length(film));
    // The streetlight is reflected in the chased inside of the O.
    // The glancing highlight travels with the cast, then comes to rest.
    float2 lampVector = q - float2(0., -334.5);
    float withinO = (1. - smoothstep(119., 164., length(lampVector)));
    float glintArc = pow(saturate(dot(normalize(lampVector + float2(.014, .35)),
                                      normalize(float2(.938, -.346 + turn * 1.44)))),
                         5.);
    float trace = .34 * exp(-.00155 * length(lampVector)) + .75 * glintArc;
    face +=
        float3(1., .467, .124) * withinO * trace * (z > 0. ? .89 : .59 * edgeRoll) * (.36 + .64 * turn);
    face *= vig * faded * (.41 + .59 * light);
    // Soft shoulder keeps tooling visible in the hottest reflection.
    float peak = max(face.r, max(face.g, face.b));
    if (peak > .79)
        face *= (.79 + .21 * (1. - exp((.79 - peak) * 4.7619))) / peak;
    face *= 1. + .064 * (hair - .5) + .044 * (veins - .5);
    return mix(bg, face, hit);
}

kernel void finish(texture2d<float, access::sample> src [[texture(0)]],
                   texture2d<float, access::write> out [[texture(1)]], constant Cam &a [[buffer(0)]],
                   texture2d<float> type [[texture(2)]],
                   texture2d<float, access::read_write> accum [[texture(3)]],
                   constant float4 &ext [[buffer(1)]], uint2 xy [[thread_position_in_grid]]) {
    float2 wh = float2(out.get_width(), out.get_height()), uv = (float2(xy) + .5) / wh;
    float4 cc = src.read(xy);
    float z = cc.a;
    float pupil = pupilWeight(a.day.w);
    float delta = 1. - a.par.y / max(.0001, z);
    float coc = abs(delta) * a.par.z;
    // Reconstruct only the residual footprint on the visible surface.
    float bayStop = smoothstep(67.1, 68.44, a.day.w) * (1. - smoothstep(71.33, 72.56, a.day.w));
    coc *= 1. - .53 * bayStop;
    // Protect the in-focus relief from a second low-pass filter. Keep
    // the full disc on a distant hill or a spar close to the lens.
    float shoulder = mix(.12, 1., smoothstep(.044, .235, abs(delta)));
    float blur = mix(min(.038, coc * shoulder), min(.00173, coc * .149 * shoulder), pupil);
    float3 c = cc.rgb;
    float occ = 0, weight = 1;
    // Never interpolate colour or depth across an unknown silhouette
    // before testing its visibility. Integrate the surviving taps below.
    constexpr sampler surface(filter::nearest, address::clamp_to_edge);
    float phi = 1.443 * a.points.w + .613;
    float2 j = float2(cos(phi), sin(phi));
    for (int i = 0; i < 14; i++) {
        j = float2(.362 * j.x + .932 * j.y, -.932 * j.x + .362 * j.y);
        float rr = (i + 1) * .00123;
        float d = src.sample(surface, uv + rr * j * float2(.63, 1.12)).a;
        float dd = (z - d) / max(.000001, z);
        occ += smoothstep(.58 * rr, rr * 2.56, dd) * (1 - smoothstep(.029, .093, dd));
    }
    if (blur * wh.y > .45) {
        // Rotate the aperture quadrature between subexposures. The
        // same aperture repeats from frame to frame so still edges hold.
        float phase = a.points.w * 2.399963;
        float2 v = float2(cos(phase), sin(phase));
        int count = int(min(69., 13. + blur * wh.y * 2.46));
        for (int i = 0; i < count; i++) {
            v = float2(-.73737 * v.x - .67549 * v.y, .67549 * v.x - .73737 * v.y);
            float r = sqrt((i + .14 + .72 * a.points.w) / count);
            float4 s = src.sample(surface, uv + blur * v * float2(wh.y / wh.x, 1) * r);
            // A point behind focus can reach this pixel only when its own
            // disc covers the separation. Keep an in-focus roof out of the sky.
            float keep = 1. - smoothstep(.008, .04, abs(1. - s.a / max(.000001, z)));
            float farDisc = 1. - a.par.y / max(.0001, s.a);
            float reach = smoothstep(r - .08, r + .08, farDisc / max(.0001, delta));
            float w = mix(delta > 0. ? reach : smoothstep(z * .86, z * .995, s.a), keep, pupil);
            c += s.rgb * w;
            weight += w;
        }
    }
    c = mix(cc.rgb, c / weight, smoothstep(.45, 1.32, blur * wh.y));
    float focusWeight = exp(-blur * 104);
    // The screen neighbourhood is kilometres wide out at sea. Suppress
    // false contact shadows there and at the far edge of the survey.
    if (a.misc.w == 4 && a.day.w >= 67. && a.day.w < 71.833334)
        occ *= 1. - smoothstep(12., 20., z);
    c *= 1. - min(.741, occ * mix(.149, .117, pupil)) * (.218 + .782 * focusWeight);
    float3 glow = 0;
    for (int i = 0; i < 16; i++) {
        j = float2(.737 * j.x - .675 * j.y, .675 * j.x + .737 * j.y);
        float l = float(i % 4) + 2.;
        float3 s = src.sample(sm, uv + j * exp2(l) * .82 / wh, level(l)).rgb;
        // Reserve diffusion for sources and hot reflections. Pale daylight
        // on a wall should not spill a halo across the adjacent dark face.
        glow += max(s - .87, 0.) * (.023 * (1. - .21 * (l - 2.)));
    }
    c += glow * mix(.437, .079, pupil * (1. - smoothstep(67., 72., a.day.w)));
    float2 v = uv - .5;
    float gate = 1. - mix(.392, .495, smoothstep(78., 86., a.day.w)) * smoothstep(.066, .437, dot(v, v));
    float grade = mix(.797, .921, smoothstep(77., 81., a.misc.x));
    c *= gate * grade;
    // Preserve color in the hottest gold and ivory parts.
    float hi = max(c.r, max(c.b, c.g));
    c *= mix(1., (.74 + .56 * log(1. + max(0., hi - .74) * 1.78)) / max(.74, hi), .46);
    float lum = dot(c, float3(.26, .68, .06));
    c = mix(float3(lum), c, .963);
    // A softer shoulder and a slower toe preserve the light golds while
    // allowing contact shadows below the brown ambient bounce.
    float set = 1. - step(3.5, a.misc.w);
    c *= mix(.829, .681, set) + (.152 + .31 * set) * smoothstep(.016, .271, lum);
    c -= min(c * .48, float3(.0049, .0048, .0051)) * set;

    c += mix(float3(.002, .003, .004), float3(.00027, .00042, .00068), set);

    float openShadows = (1. - smoothstep(5.13, 8.06, a.misc.x)) * smoothstep(2., 3., a.misc.x);
    openShadows += a.misc.w == 3
                       ? .81 * smoothstep(68.4, 69.73, a.misc.x) * (1. - smoothstep(77., 79., a.misc.x))
                       : 0.;
    c += openShadows * float3(.0037, .0031, .0029) * (1. - smoothstep(.012, .077, lum));
    c = max(c, 0.);
    c = (c * (2.51 * c + .03)) / (c * (2.43 * c + .59) + .14);
    c = pow(saturate(c), float3(.472, .47, .462));
    c = c * .974 + float3(.008, .011, .017) + (h(float2(xy) + floor(a.misc.x * 24)) - .5) * .014;
    // Resolve the distant filament even when the source itself subtends
    // less than a sample. Its energy hands off to the title's exposure.
    if (a.misc.x > 86.124 && a.misc.x < 90.43) {
        float3 ray = a.lamp - a.eye;
        float2 pin = float2(dot(ray, a.r) * 1920., -dot(ray, a.u) * 1080.) / dot(ray, a.f);
        float radius = length((uv - .5) * float2(3840., 2160.) - pin);
        float still = smoothstep(86.124, 86.26, a.misc.x) * (1. - smoothstep(88.24, 90.43, a.misc.x));
        c +=
            float3(.982, .717, .471) * still *
            (.954 * softline(radius, 8.4) + .283 * softline(radius, 21.) + .094 * softline(radius, 49.));
    }
    if (a.misc.x >= 88.04) {
        // Stratify the die across the full shutter. ext.y holds signed sample count.
        float n = abs(ext.y), j = floor(ext.x * .5) + .5;
        float2 aa = float2(j / n, fract(j * ((n == 7. || n == 4.) ? 3. : 1.) / n)) - .5;
        if (n == 11.)
            aa.y = (fmod(floor(j) * 4. + 2., 11.) + .5) / 11. - .5;
        c = lettering(c, type, uv + aa / wh, wh, a);
    }
    // Roll off the overlaid lamp without clipping individual channels.
    if (a.misc.x > 86.124) {
        float high = max(c.r, max(c.g, c.b));
        if (high > .901)
            c *= (.901 + .099 * (1. - exp((.901 - high) / .099))) / high;
    }
    c *= ext.z;
    if (ext.x > 0)
        c += accum.read(xy).rgb;
    if (ext.y > 0) {
        accum.write(float4(c, 1), xy);
        return;
    }
    c /= (-ext.y);
    float t = ext.w;
    // The tile arch throws a soft shadow over the lens at the crossing.
    if (t > 36.63 && t < 39.26) {
        float shade = smoothstep(36.63, 37.45, t) * (1. - smoothstep(38.28, 39.26, t));
        c = mix(c, c * .853 + float3(.043, .047, .053), shade);
    }
    c *= (1 - smoothstep(105.91, 106.60, t));
    out.write(float4(c, 1), xy);
}
