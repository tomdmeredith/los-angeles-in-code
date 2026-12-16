// Street relief for the two southbound crossings. Distances are kilometres.
// These are groups of roofs, like cuts in a woodblock, not surveyed structures.
namespace Basin {
enum Form { COURTS, SHOPS, SHEDS, TANKS };
struct Parcel {
    P p;
    float width, depth;
    int seed;
    Form type;
};
void reserveRail(vector<unsigned char> &, int, int);
vector<Parcel> compose() {
    // Cut the silhouettes around the street grid.
    constexpr int W = 1750, H = 3125, U = 4096 + 7 * 125, V = 2096 + 11 * 125;
    vector<unsigned char> mask(W * H);
    for (int j = 0; j < H; ++j)
        for (int i = 0; i < W; ++i)
            mask[j * W + i] = relief::mask(U + i, V + j, 1);
    reserveRail(mask, W, H);
    vector<Parcel> out;
    auto place = [&](int i, int j, int w, int h, int seed, Form style) {
        int u = i - w / 2, v = j - h / 2;
        if (u < 2 || v < 2 || u + w > W - 2 || v + h > H - 2)
            return;
        for (int y = v - 1; y <= v + h; y++)
            for (int x = u - 1; x <= u + w; x++)
                if (mask[y * W + x])
                    return;
        P p = {7 + (u + w * .5f) * .008f, -11 - (v + h * .5f) * .008f, 0};
        float z = groundAlong(p).z;
        for (int dx : {-1, 0, 1})
            for (int dy : {-1, 0, 1}) {
                if (abs(groundAlong(p + X * (dx * w * .004f) + Y * (dy * h * .004f)).z - z) > .008f)
                    return;
            }
        for (int y = v; y < v + h; y++)
            fill_n(&mask[y * W + u], w, 1);
        out.push_back({p, w * .008f, h * .008f, seed, style});
    };
    // Large compounds first, then smaller cuts between the long streets.
    for (int pass = 0; pass < 3; pass++) {
        int step = pass == 0 ? 5 : 3;
        for (int j = 60; j < H - 120; j += step)
            for (int i = 4; i < W; i += step) {
                int seed = 17 * (i + j * W + pass * H * W);
                float x = 7 + i * .008f, d = 11 + j * .008f;
                bool south = d > 18;
                float path = south ? 14.7f - 2.1f * ramp(26, 35, d) : 10.4f + 4.3f * ramp(10, 18, d);
                float edge = 1 - ramp(south ? 3.4 : 2.5, south ? 6.7 : 5.1, abs(x - path));
                float falloff = ramp(11.5, 12.7, d) * ramp(35, 33.8, d) *
                                ramp(1.3, 2.6, hypotf(x - wat.x, d + wat.y));
                if ((d > 17.88f && d < 19.23f) || (south && randf(seed + 13) > .37f))
                    continue;
                // Reserve Compton/Woodley Airport and the open ground of Dominguez Hills.
                if ((x > 13.2 && x < 15.23 && d > 22.66 && d < 24.08) ||
                    (x > 12.2 && x < 14.2 && d > 24.5 && d < 27.03))
                    continue;
                int patch = int(x * 1.87f) + int(d * 2.6f) * 177;
                float score = edge * falloff * powf(randf(patch * 33), 1.49f);
                bool refinery = (d > 30.06f && d < 32.35f && x > 12.1f && x < 16.2f) ||
                                (d > 31.7f && d < 34.45f && x > 9.1f && x < 11.66f);
                bool works = refinery || x > 15.2f || d > 24.4f || (x > 13.4f && d < 13.8f);
                if (randf(seed) > score * (pass == 0 ? .91f : pass == 1 ? .69f : .27f))
                    continue;
                int w = pass == 0 ? 23 : pass == 1 ? 16 : 9, h = pass == 0 ? 11 : pass == 1 ? 7 : 5;
                if (!works) {
                    w = pass == 0 ? 24 : pass == 1 ? 15 : 8;
                    h = pass == 0 ? 7 : pass == 1 ? 6 : 5;
                }
                if (pass == 0 && refinery && randf(seed + 3) < .59f) {
                    place(i, j, 25, 12, seed, TANKS);
                    continue;
                }
                if (randf(patch + 7) < .41f)
                    swap(w, h);
                Form type = (works && pass < 2) ? SHEDS : randf(seed + 6) < .23f ? SHOPS : COURTS;
                place(i, j, w, h, seed, type);
            }
    }
    return out;
}
// The land mesh includes a time-dependent grade change towards the harbor.
float datum(size_t origin, P p) {
    float i = p.x / .16384f + 200, j = (p.y + 16.f) / .16384f + 200;
    float u = i - floorf(i), v = j - floorf(j);
    size_t n = origin + (int)j * 401 + (int)i;
    float a = vs[n].p.z, b = vs[n + 1].p.z, c = vs[n + 401].p.z, d = vs[n + 402].p.z;
    return u + v <= 1 ? a + (b - a) * u + (c - a) * v : d + (c - d) * (1 - u) + (b - d) * (1 - v);
}
void crossing(float t, size_t origin) {
    bool south = t > 40;
    if (south ? (t <= 43.89f || t >= 48.65f) : (t <= 29.17f || t >= 32.85f))
        return;
    static const vector<Parcel> districts = compose();
    for (const auto &lot : districts) {
        P p = lot.p;
        if (south != (p.y < -18))
            continue;
        int k = lot.seed;
        // Follow the leading edge of the flyover. Each die lifts as a rigid piece
        // from below the relief. Leave space before the next landmark comes near.
        float wave = south ? 43.90f + (-p.y - 19) * .14f : 29.18f + (-p.y - 11.5f) * .29f;
        float r = ramp(wave, wave + .64f, t - .19f * randf(k + 8));
        r *= south ? ramp(48.65, 47.8, t) : ramp(32.85, 32.28, t);
        if (r <= 0)
            continue;
        float w = lot.width * .96f, h = lot.depth * .96f;
        float z = datum(origin, p);
        float high = lot.type == TANKS   ? .059f
                     : lot.type == SHEDS ? .038f
                     : lot.type == SHOPS ? .044f
                                         : .021f;
        float eave = high * (.67f + .63f * randf(k + 1));
        p.z = z + eave - (1 - r) * .117f;
        if (p.z < z - .034f)
            continue;
        P depth = Z * (eave + .044f);
        Mat wall = scale(citySeal::walnut, .57f + .41f * randf(k + 2));
        int patch = int(p.x * 2.09f) - int(p.y * 2.31f) * 149;
        float paint = .72f * randf(patch * 31) + .28f * randf(k + 4);
        // Read each block at a glance rather than repeating a single roof
        // across the basin. Matte paper and paint mute direct sun on the flight.
        const Mat zinc = {{.37, .381, .317}, .371, .517}, clay = {{.457, .161, .066}, .079, .61},
                  sage = {{.193, .331, .285}, .211, .522}, tar = {{.149, .133, .119}, .107, .696};
        Mat roof = scale(paint < .235f   ? sage
                         : paint < .528f ? clay
                         : paint < .775f ? zinc
                                         : limestone,
                         .423f + .371f * randf(k + 5));
        const float kind = randf(patch * 157 + 5) * .69f + randf(k + 11) * .31f;
        if (lot.type == SHEDS)
            wall = scale(zinc, .411f + .247f * randf(k + 18));
        if (lot.type == TANKS) {
            for (int i : {-1, 1}) {
                P q = p + i * X * (w * .25f);
                // The pale cones at Wilmington give way to darker floating roofs.
                float radius = (i == 1 && kind < .46f ? .354f : .424f) * h;
                bool cone = kind > .41;
                tube(q - depth, q, radius, scale(zinc, .671), 12, radius, false);
                tube(q - Z * .001, q + Z * .004f, radius * 1.051f, scale(brass, .748), 12,
                     radius * 1.047f);
                tube(q + Z * .004f, q + Z * (cone ? .012f : .006f), radius * .943f,
                     scale(cone ? milk : zinc, cone ? .864 : .629), 12, radius * (cone ? .254f : .942f));
            }
            continue;
        }
        P a = w > h ? X * w : Y * h, b = w > h ? Y * h : -X * w;
        P start = p - (a + b) * .5f;
        for (int j : {0, 1}) {
            P u = start + a * j, v = start + b * j;
            quad(u - depth, u + b - depth, u + b, u, wall);
            quad(v - depth, v + a - depth, v + a, v, wall);
        }
        if (lot.type == SHOPS) {
            quad(start, start + a, start + a + b, start + b, roof);
            if (kind < .34) {
                // Lower, open center, with the long shaded galleries flanking it.
                for (int side : {-1, 1})
                    block(p + b * (.354f * side) + Z * .006f, a * .959f, b * .277f, Z * .012f, zinc);
                block(p - a * .362f + Z * .006f, a * .236f, b * .43f, Z * .012f, zinc);
            } else {
                block(p - a * .113f + Z * .006f, a * .68f, b * .73f, Z * .014f, scale(roof, .67));
                if (kind > .577)
                    block(p + a * .355f + Z * .011f, a * .231f, b * .689f, Z * .022f, scale(zinc, .749));
            }
            continue;
        }
        bool shed = lot.type == SHEDS;
        if (shed && kind < .567f) {
            // Low, broad factory roofs with alternating strips of roof lights.
            quad(start, start + a, start + a + b, start + b,
                 scale(kind < .235f ? tar : limestone, .702));
            for (int j : {-1, 1}) {
                P c = p + b * (.232f * j) + Z * .003f;
                block(c, a * .761f, b * .103f, Z * .006f, kind < .235f ? zinc : scale(sage, .583));
            }
            continue;
        }
        int count = shed ? (kind > .757f ? 2 : 3) : max(w, h) > .15f ? 4 : max(w, h) > .085f ? 2 : 1;
        a /= count;
        P rise = Z * (shed ? .018f : .007f + .01f * kind);
        for (int i = 0; i < count; i++) {
            P u = start + a * i, v = u + a, ridge = u + a * (shed ? .84f : .5f) + rise;
            quad(u, ridge, ridge + b, u + b, roof);
            quad(ridge, v, v + b, ridge + b, lot.type == SHEDS ? glass : scale(roof, .84));
            // Close the ends below the ridge.
            for (int j : {0, 1}) {
                uint32_t n = vs.size();
                for (P q : {u, v, ridge})
                    vertex(q + b * j, unit(b) * (j * 2 - 1), wall);
                ids.insert(ids.end(), {n, n + 1, n + 2});
            }
        }
    }
}

// U.S. Census TIGERweb Transportation/MapServer/9 (Railroads), 2026-12-14.
// Query envelope [-118.327,33.78,-118.17,34], EPSG:4326. Clip to map crop,
// simplify to one texel and round to 8 m. A negative x encodes a fresh path
// starting at -x-1. Sweep a conservative 56 m corridor before fitting eaves.
void reserveRail(vector<unsigned char> &mask, int width, int height) {
    static const short track[][2] = {
        {-988, 86},    {985, 64},     {-1292, 2080}, {1302, 2109},  {1323, 2169},  {-855, 3125},
        {878, 3098},   {894, 3076},   {909, 3050},   {924, 3017},   {992, 2799},   {995, 2781},
        {-940, 50},    {934, 56},     {932, 65},     {-933, 235},   {932, 255},    {-933, 180},
        {933, 211},    {-934, 211},   {932, 235},    {-1692, 110},  {1714, 127},   {1738, 151},
        {1750, 155},   {-888, 3125},  {933, 3095},   {956, 3085},   {963, 3081},   {973, 3072},
        {987, 3050},   {-1388, 348},  {1391, 374},   {1400, 403},   {-1499, 0},    {1524, 18},
        {1540, 26},    {1642, 99},    {1653, 118},   {1697, 150},   {1741, 203},   {-1682, 79},
        {1678, 90},    {1679, 97},    {1691, 110},   {-1652, 81},   {1656, 83},    {1668, 85},
        {1676, 83},    {1681, 79},    {-1652, 81},   {1691, 110},   {-111, 2129},  {81, 2129},
        {62, 2131},    {0, 2131},     {-715, 2725},  {703, 2722},   {689, 2722},   {615, 2725},
        {343, 2730},   {335, 2729},   {320, 2725},   {310, 2718},   {295, 2704},   {0, 2380},
        {-1738, 0},    {1750, 5},     {-127, 2275},  {124, 2276},   {-1385, 244},  {1385, 292},
        {-83, 2283},   {29, 2225},    {18, 2220},    {0, 2219},     {-1538, 0},    {1555, 13},
        {1568, 19},    {1576, 27},    {1651, 81},    {-1000, 2981}, {995, 2898},   {991, 2878},
        {987, 2870},   {934, 2797},   {928, 2790},   {921, 2785},   {-991, 3066},  {999, 3056},
        {1008, 3053},  {1173, 3039},  {-998, 2940},  {1001, 2970},  {1006, 2979},  {1012, 2982},
        {1020, 2981},  {1027, 2976},  {1032, 2970},  {-1386, 292},  {1387, 348},   {-1381, 0},
        {1384, 244},   {-1544, 569},  {1656, 678},   {1679, 705},   {1691, 728},   {1750, 893},
        {-1123, 2464}, {1112, 2441},  {1112, 2421},  {-1401, 403},  {1418, 440},   {1440, 470},
        {1543, 569},   {-961, 3117},  {967, 3084},   {978, 3064},   {-1544, 569},  {1546, 574},
        {1547, 582},   {1543, 612},   {1545, 617},   {1551, 622},   {1576, 627},   {-1135, 2857},
        {1156, 2772},  {1161, 2708},  {-1162, 2708}, {1161, 2706},  {-1130, 2476}, {1122, 2464},
        {-940, 50},    {945, 48},     {974, 49},     {-175, 1051},  {164, 1054},   {35, 1119},
        {16, 1126},    {0, 1129},     {-499, 1373},  {497, 1423},   {492, 1432},   {483, 1437},
        {-933, 163},   {932, 180},    {-1004, 197},  {1034, 363},   {1047, 425},   {1051, 464},
        {1058, 494},   {-1004, 197},  {1335, 238},   {-962, 193},   {1003, 197},   {-984, 0},
        {991, 110},    {997, 162},    {1003, 197},   {-1297, 116},  {1372, 131},   {-1297, 116},
        {1303, 123},   {1305, 128},   {1306, 182},   {1308, 192},   {1324, 229},   {1331, 236},
        {1335, 238},   {-1211, 113},  {1284, 113},   {1296, 116},   {-937, 2981},  {940, 2975},
        {947, 2970},   {955, 2968},   {961, 2968},   {-484, 1437},  {429, 1457},   {379, 1478},
        {375, 1482},   {373, 1488},   {372, 1498},   {378, 1632},   {378, 1660},   {376, 1665},
        {369, 1672},   {362, 1675},   {299, 1676},   {291, 1681},   {284, 1691},   {282, 1719},
        {288, 1747},   {289, 1761},   {285, 1883},   {285, 2154},   {-287, 2203},  {285, 2154},
        {-127, 2275},  {137, 2268},   {165, 2261},   {176, 2256},   {275, 2173},   {281, 2166},
        {285, 2154},   {-375, 1012},  {322, 1014},   {247, 1037},   {198, 1048},   {174, 1051},
        {-1111, 2401}, {1088, 2486},  {1040, 2642},  {1027, 2671},  {996, 2773},   {995, 2781},
        {-1111, 563},  {1133, 573},   {1147, 576},   {1750, 647},   {-1059, 494},  {1068, 518},
        {1077, 533},   {1096, 552},   {1110, 563},   {-304, 1675},  {281, 1684},   {157, 1684},
        {117, 1690},   {-934, 211},   {936, 201},    {941, 196},    {947, 193},    {961, 193},
        {-934, 0},     {932, 128},    {933, 169},    {936, 178},    {943, 186},    {951, 190},
        {961, 193},    {-531, 1011},  {536, 1007},   {614, 978},    {746, 925},    {779, 914},
        {800, 911},    {883, 910},    {901, 906},    {916, 894},    {926, 880},    {928, 870},
        {934, 829},    {-814, 2955},  {818, 2939},   {820, 2916},   {816, 2849},   {811, 2816},
        {-814, 2955},  {813, 2953},   {-818, 3059},  {814, 3017},   {813, 2955},   {-814, 2953},
        {817, 2931},   {811, 2816},   {-814, 2953},  {814, 2943},   {811, 2924},   {807, 2859},
        {811, 2816},   {-715, 2725},  {728, 2732},   {796, 2780},   {807, 2792},   {811, 2809},
        {-949, 2941},  {948, 2953},   {951, 2960},   {961, 2968},   {-975, 49},    {979, 51},
        {983, 55},     {985, 64},     {-525, 1017},  {513, 1029},   {507, 1045},   {500, 1108},
        {498, 1129},   {498, 1373},   {-525, 1017},  {530, 1014},   {-520, 1017},  {524, 1017},
        {-1059, 494},  {1076, 587},   {-935, 829},   {936, 861},    {941, 880},    {1048, 1124},
        {-1111, 2401}, {1110, 2413},  {-1162, 2246}, {1138, 2322},  {1129, 2345},  {1110, 2401},
        {-812, 2809},  {814, 2799},   {819, 2793},   {825, 2789},   {832, 2788},   {-812, 2816},
        {811, 2809},   {-1, 1051},    {26, 1049},    {134, 1050},   {169, 1048},   {206, 1040},
        {328, 1008},   {350, 1005},   {376, 1005},   {-1, 1046},    {36, 1044},    {134, 1045},
        {155, 1044},   {200, 1036},   {326, 1002},   {350, 999},    {398, 999},    {-933, 255},
        {932, 262},    {-1222, 3054}, {1241, 3067},  {1333, 3099},  {-300, 1676},  {303, 1675},
        {353, 1675},   {-518, 1015},  {530, 1011},   {524, 1017},   {-375, 1012},  {376, 1012},
        {-988, 3050},  {993, 3041},   {999, 3024},   {1001, 3006},  {999, 2981},   {-932, 249},
        {930, 249},    {-1228, 2025}, {1234, 1980},  {-990, 2779},  {989, 2785},   {-1111, 2413},
        {1112, 2421},  {-1162, 2246}, {1198, 2128},  {1227, 2029},  {-1301, 118},  {1287, 114},
        {-1373, 131},  {1379, 138},   {1382, 147},   {-1135, 2857}, {1133, 2864},  {1137, 2877},
        {1138, 2888},  {-818, 3059},  {821, 3125},   {-797, 2780},  {806, 2785},   {816, 2788},
        {887, 2784},   {913, 2783},   {921, 2785},   {-1130, 2345}, {1114, 2371},  {1102, 2408},
        {1094, 2427},  {1093, 2447},  {-933, 134},   {931, 137},    {-933, 214},   {931, 137},
        {-933, 163},   {931, 137},    {-933, 214},   {933, 211},    {-933, 235},   {932, 214},
        {-83, 2283},   {88, 2285},    {105, 2286},   {116, 2282},   {124, 2276},   {-518, 1015},
        {478, 1012},   {376, 1012},   {-1682, 79},   {1691, 71},    {1702, 70},    {1750, 90},
        {-1049, 1124}, {1136, 1328},  {1146, 1356},  {1151, 1410},  {1168, 1714},  {1188, 1784},
        {1291, 2082},  {1323, 2169},  {1371, 2308},  {1407, 2387},  {1455, 2475},  {1474, 2505},
        {1490, 2535},  {1555, 2705},  {-1556, 3107}, {1555, 2727},  {-933, 255},   {932, 214},
        {-1345, 3113}, {1339, 3105},  {1333, 3099},  {1311, 3085},  {1297, 3079},  {1072, 3005},
        {1014, 2988},  {961, 2968},   {-991, 3066},  {1025, 3004},  {1032, 2996},  {1040, 2991},
        {1050, 2987},  {1091, 2984},  {1103, 2981},  {1116, 2972},  {1126, 2956},  {1135, 2898},
        {1184, 2732},  {1185, 2547},  {1187, 2534},  {1273, 2324},  {1286, 2295},  {1295, 2280},
        {1308, 2268},  {1324, 2260},  {1369, 2241},  {1380, 2238},  {1498, 2187},  {1750, 2083},
        {-1077, 587},  {1120, 833},   {1237, 1732},  {1238, 1747},  {1245, 1802},  {1250, 1831},
        {1251, 1848},  {1249, 1880},  {1241, 1940},  {1234, 1980},  {-1232, 1906}, {1234, 1921},
        {1224, 2002},  {1221, 2035},  {1190, 2133},  {1126, 2342},  {1105, 2379},  {1099, 2397},
        {1092, 2422},  {1089, 2457},  {1035, 2629},  {1021, 2681},  {1016, 2695},  {1006, 2715},
        {995, 2749},   {989, 2769},   {989, 2779},   {-933, 262},   {934, 829},    {-1162, 2708},
        {1168, 2697},  {1170, 2688},  {1169, 2614},  {1149, 2498},  {1146, 2491},  {1129, 2476},
        {-1162, 2706}, {1158, 2698},  {1141, 2671},  {1140, 2666},  {1139, 2624},  {1119, 2500},
        {1123, 2474},  {1122, 2464},  {-1162, 2706}, {1159, 2688},  {1158, 2614},  {1138, 2493},
        {1129, 2476},  {-314, 2038},  {314, 2134},   {309, 2140},   {306, 2143},   {301, 2143},
        {293, 2142},   {286, 2136},   {-1077, 587},  {1077, 578},   {1085, 568},   {1095, 563},
        {1110, 563},   {-1, 278},     {195, 168},    {213, 162},    {465, 161},    {784, 158},
        {974, 161},    {1051, 160},   {1066, 159},   {1080, 153},   {1093, 143},   {1102, 132},
        {1107, 118},   {1108, 107},   {1109, 0},     {-1336, 238},  {1750, 289},
    };
    int x = 0, y = 0;
    for (auto &point : track) {
        int u = point[0], v = point[1];
        if (u < 0) {
            x = -1 - u;
            y = v;
            continue;
        }
        int n = max(1, max(abs(u - x), abs(v - y)));
        for (int i = 0; i <= n; i++) {
            int cx = x + (u - x) * i / n, cy = y + (v - y) * i / n;
            for (int row = max(0, cy - 3); row <= min(height - 1, cy + 3); row++)
                fill(mask.begin() + row * width + max(0, cx - 3),
                     mask.begin() + row * width + min(width, cx + 4), 1);
        }
        x = u;
        y = v;
    }
}
} // namespace Basin
