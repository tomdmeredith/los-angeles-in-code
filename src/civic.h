// Hill Street and Spring Street. One pulse = 8 1/2 frames.
namespace civicworks {
const Mat copper = {{.71, .242, .071}, .71, .32}, parchment = {{.787, .532, .241}, .146, .46},
          orange = {{.97, .232, .012}, .25, .32}, soot = {{.011, .015, .026}, .37, .29},
          jade = {{.016, .115, .107}, .45, .35}, wine = {{.23, .027, .012}, .33, .41},
          shell = {{.91, .815, .641}, .105, .47}, granite = {{.51, .384, .267}, .17, .56};
float latch(float t, float start, float duration) {
    float q = (t - start) / duration;
    return ramp(0, .82, q) * 1.022f - ramp(.82, 1, q) * .022f;
}
void pivot(size_t start, P p, P axis, float angle) {
    if (angle == 0)
        return;
    auto twist = [&](P u) {
        return u * cosf(angle) + crossp(axis, u) * sinf(angle) +
               axis * simd_dot(u, axis) * (1 - cosf(angle));
    };
    for (size_t j = start; j < vs.size(); j++) {
        V &v = vs[j];
        v.p = p + twist(v.p - p);
        v.n = twist(v.n);
    }
}
// Hand-cut raised letters. Outlines are local coordinates on the sign face.
const char *outline(char letter) {
    const char *path = "";
    switch (letter) {
    case 'C':
        path = "7869190801106071";
        break;
    case 'U':
        path = "090110607179";
        break;
    case 'A':
        path = "003970 1454";
        break;
    case 'N':
        path = "00097079";
        break;
    case 'G':
        path = "78691908011060717444";
        break;
    case 'E':
        path = "79090070 0464";
        break;
    case 'L':
        path = "090070";
        break;
    case 'S':
        path = "7869190806156473611001";
        break;
    case 'F':
        path = "790900 0464";
        break;
    case 'I':
        path = "3039";
        break;
    case 'H':
        path = "0900 7079 0474";
        break;
    case 'T':
        path = "0979 3930";
        break;
    case 'B':
        path = "00095978655505 556463615000";
        break;
    case 'P':
        path = "00095978655404";
        break;
    case 'O':
        path = "100108196978716010";
        break;
    case 'M':
        path = "0009357970";
        break;
    case 'R':
        path = "00095978655404 3470";
        break;
    case 'D':
        path = "00094978614000";
        break;
    case 'V':
        path = "093079";
        break;
    }
    return path;
}
void nameplate(P p, string word, float spacing, float height, Mat ink) {
    for (int i = 0; i < word.size(); i++) {
        const char *path = outline(word[i]);
        P base = p + X * spacing * (i - .5f * (word.size() - 1));
        bool on = false;
        P prev = O;
        for (int j = 0; path[j];) {
            if (path[j] == ' ') {
                on = false;
                j++;
                continue;
            }
            P q = base + X * ((path[j] - '0' - 3.5f) * spacing * .10f) +
                  Z * ((path[j + 1] - '0' - 4.5f) * height / 9);
            if (on && simd_length(q - prev) > .0001)
                beam(prev, q, height * .149, height * .148, ink, Y);
            tube(q - Y * .047 * height, q + Y * .047 * height, .074 * height, ink, 8);
            prev = q;
            j += 2;
            on = true;
        }
    }
}
void flyPennant(P p, float s, float t) {
    tube(p, p + Z * .76 * s, .014 * s, gold, 8);
    sphere(p + Z * .76 * s, .032 * s, gold, 8);
    P prev = p + Z * .71 * s;
    for (int j = 1; j <= 8; j++) {
        float q = j / 8.f;
        P f = p + s * (Z * (.71f - .36f * q + .035f * q * sinf(t * 6 - 6 * q)) + X * .38f * q +
                       Y * .095f * sinf(5 * t + 7 * q) * q);
        quad(prev, f, f - Z * (.003 + .33 * (1 - q)) * s, prev - Z * (.003 + .33 * (1.125 - q)) * s,
             j % 3 ? orange : gold);
        prev = f;
    }
}
// The carved cheeks, rolled feet and oval over the Hill Street sign.
// Keep the face clear for the raised lettering. The outer edge curves
// back into the cap and the scroll returns onto the sign at the foot.
void signCarving(P face) {
    Mat lacquer = scale(orange, .87f), edge = scale(gold, .82f);
    auto carving = [&](P a, P b, P c, P d, Mat m) {
        uint32_t k = vs.size();
        P n = unit(crossp(b - a, d - a));
        for (P q : {a, b, c, d}) {
            P v = q - face;
            vertex(q, n, m);
            vs.back().dist = {v.x, v.z, v.y, -1};
        }
        ids.insert(ids.end(), {k, k + 1, k + 2, k, k + 2, k + 3});
    };
    for (int sign : {-1, 1}) {
        P out = X * sign;
        auto at = [&](float x, float z, float depth) { return face + out * x + Z * z - Y * depth; };
        // Sweep the whole depth of the sign, including its exposed top edge.
        P prev = at(1.39, -.341, .314);
        P back = Y * .628;
        auto course = [&](P next) {
            P a = at(1.079, prev.z - face.z, .314), b = at(1.079, next.z - face.z, .314);
            carving(a, prev, next, b, orange);
            carving(a + back, prev + back, next + back, b + back, lacquer);
            carving(prev, next, next + back, prev + back, lacquer);
            prev = next;
        };
        carving(prev, prev + back, at(1.079, -.341, -.314), at(1.079, -.341, .314), lacquer);
        course(at(1.39, -.157, .314));
        for (int i = 1; i <= 16; i++) {
            float u = i * PI / 32;
            course(at(1.39 - .248 * sinf(u), .231 - .388 * cosf(u), .314));
        }
        course(at(1.142, .342, .314));
        P lip = at(1.39, -.157, .332);
        for (int i = 1; i <= 16; i++) {
            float u = i * PI / 32;
            P b = at(1.39 - .248 * sinf(u), .231 - .388 * cosf(u), .332);
            carving(lip, b, b + Y * .018, lip + Y * .018, brass);
            carving(lip, b, b - out * .031, lip - out * .031, edge);
            carving(lip - out * .031, b - out * .031, b - out * .031 + Y * .02,
                    lip - out * .031 + Y * .02, brass);
            lip = b;
        }
        // The ends of the relief curl in on themselves. Their backs sink
        // into the cheek and the little top roll bridges the cornice joint.
        for (bool foot : {false, true}) {
            P center = foot ? at(1.232, -.229, .326) : at(1.114, .271, .327);
            uint32_t start = vs.size();
            P q = O, head = O;
            for (int i = 0; i <= 32; i++) {
                float v = i / 32.f, a = (foot ? .204f : -.376f) * PI + v * tau * 1.21f;
                float r = 1 - .81f * v;
                P u = out * (foot ? .166f : .057f), w = Z * (foot ? .098f : .055f);
                P ray = u * cosf(a) + w * sinf(a);
                q = center + ray * r;
                P tangent = (w * cosf(a) - u * sinf(a)) * r * tau * 1.21f - ray * .81f;
                P across = unit(crossp(Y, tangent));
                for (int j = 0; j <= 10; j++) {
                    float b = j * tau / 10;
                    P n = across * cosf(b) - Y * sinf(b);
                    P p = q + n * (.025f - .009f * v);
                    vertex(p, n, foot ? brass : edge);
                    vs.back().dist = {p.x - face.x, p.z - face.z, p.y - face.y, -1};
                    if (i && j) {
                        uint32_t k = start + i * 11 + j;
                        ids.insert(ids.end(), {k - 12, k - 11, k, k - 12, k, k - 1});
                    }
                }
                if (!i)
                    head = q;
            }
            sphere(head, .025, foot ? brass : edge, 12);
            sphere(q, .023, edge, 12);
        }
        for (int i = 0; i < 4; i++) {
            P tip = at(1.063, .143 - .073 * i, .334);
            for (int k : {-1, 1})
                tube(tip, tip + out * (.039 * k) - Z * .041, .019, edge, 8, .008);
        }
    }
    // Turn the cartouche and squeeze the casting to its oval section.
    P p = face + Z * .478 - Y * .274;
    size_t base = vs.size();
    tube(p + Y * .249, p - Y * .091, .209, orange, 36);
    tube(p - Y * .091, p - Y * .128, .209, brass, 36, .182);
    tube(p - Y * .128, p - Y * .144, .182, gold, 36, .157);
    tube(p - Y * .144, p - Y * .158, .144, soot, 36, .138);
    for (size_t i = base; i < vs.size(); i++) {
        auto &v = vs[i];
        v.p.x = p.x + .653f * (v.p.x - p.x);
        v.n = unit(v.n / P{.653f, 1, 1});
    }
    for (int j : {-1, 1})
        for (int i = 0; i < 5; i++) {
            float a = (i - 1) * .466f;
            P q = p + X * j * .131f * cosf(a) + Z * .191f * sinf(a) - Y * .091;
            P tip = q + X * j * .081f * cosf(a) + Z * .063f * sinf(a) + Y * .034;
            tube(q, tip, .042, orange, 9, .012);
            sphere(q, .033, edge, 12);
        }
    sphere(p + Z * .201 - Y * .076, .041, brass, 14);
}
void gate(P foot, float beat, float t, bool upper) {
    float rise = upper ? 1 : latch(beat, 6.36, 3.35);
    P p = foot + Z * (rise * 2.69f);
    Mat iron = soot;
    for (int j : {-1, 1}) {
        P b = foot + X * j * 1.89f;
        tube(b - Z * .3, b + Z * (2.69 * rise), .332, orange, 28, .311);
        for (int i = 0; i < 4; i++)
            tube(b + Z * (.06 * i), b + Z * (.06 * i + .061), .472 - i * .034, i == 3 ? gold : iron, 24);
        P top = p + X * j * 1.89f;
        for (int i = 0; i < 4; i++)
            box(top + Z * (i * .041 - .075), .98 - i * .04, 1.13 - i * .03, .046, i == 2 ? brass : iron);
        for (int k : {-1, 1}) {
            P pin = top - Y * .49 + X * k * .033;
            tube(pin, pin - Y * .055, .083, gold, 16);
            tube(pin - Y * .055, pin - Y * .076, .035, iron, 6);
        }
        size_t from = vs.size();
        float a0 = j > 0 ? 0 : PI * .5, a1 = a0 + PI * .5;
        ring(p, 1.675, .411, .741, orange, 38, X, Z, a0, a1);
        for (float d : {-1.f, 1.f}) {
            ring(p + Y * d * .393, 1.514, .15, .068, iron, 32, X, Z, a0, a1);
            ring(p + Y * d * .431, 1.591, .034, .028, gold, 32, X, Z, a0, a1);
        }
        for (int k = 0; k < 10; k++) {
            float theta = (k + .5f) * PI / 20;
            P n = X * j * cosf(theta) + Z * sinf(theta), q = p + n * 1.441;
            tube(q, q - n * .057, .042, iron, 7);
            sphere(q - n * .086, .068, lit(upper ? .65 : ramp(9.51, 10.07, beat - k * .142) * 3.12), 8);
            P u = p + n * 1.661 - Y * .377;
            tube(u, u - Y * .031, .032, brass, 6);
        }
        float close = upper ? 1 : latch(beat, 6.31, 3.28);
        pivot(from, top, Y, -j * (1 - close) * 1.09f);
        for (size_t k = from; k < vs.size(); k++)
            vs[k].p.z -= 1.12f * (1 - close);
    }
    float lift = upper ? 1 : latch(beat, 5.8, 4.01);
    // Entablature and spandrels ride up in the guide channels on the back.
    P h = foot + Z * (-.88f + 5.25f * lift) - Y * ((1 - lift) * .62f);
    for (int j : {-1, 1}) {
        P b = p + X * j * 1.83 + Y * .311;
        if (h.z > b.z + .014)
            tube(b, h + X * j * 1.83 + Y * .311, .102, brass, 9);
    }
    box(h + Z * .31, 4.54, .943, .667, orange);
    for (int i = 0; i < 4; i++) {
        P q = h + X * (i - 1.5) * .884 - Y * .47 + Z * .286;
        tube(q, q - Y * .08, .152, brass, 22, .113);
        tube(q - Y * .08, q - Y * .094, .107, iron, 22);
        for (int k : {-1, 1})
            box(q + X * k * .326, .036, .106, .452, scale(orange, .82));
    }
    for (int i = 0; i < 7; i++) {
        bool cap = i > 1;
        box(h + Z * (cap ? .54 + .056 * (i - 2) : -.028 + .041 * i), cap ? 4.72 + i * .112 : 4.65,
            cap ? 1.124 + i * .071 : 1.013, .057,
            i >= 4   ? iron
            : i == 0 ? brass
                     : orange);
    }
    for (int j : {-1, 1}) {
        P q = h + X * j * 1.812;
        box(q - Z * .77, .542, .715, 1.64, orange);
        for (int k = 0; k < 3; k++)
            box(q - Z * (k * .068 + .115), .857 - .07 * k, .922 - .062 * k, .072, k == 1 ? brass : iron);
        for (int i = 0; i < 9; i++) {
            float x = 1.08 + i * .058, z = sqrtf(1.83 * 1.83 - x * x);
            box(h + X * x * j - Z * (1.68 - z) * .5, .06, .715, 1.68 - z, orange);
        }
        tube(q - Y * .36 + X * (-j * .411) - Z * .31, q - Y * .402 + X * (-j * .411) - Z * .31, .157,
             brass, 20);
        P top = q + Z * .78;
        box(top + Z * .57, .79, .824, 1.19, orange);
        for (int k : {-1, 1})
            box(top + X * k * .307 - Y * .414 + Z * .51, .107, .124, 1.156, scale(orange, .8));
        for (int k = 0; k < 4; k++)
            box(top + Z * (.97 + .081 * k), k % 2 ? .914 : .833, 1.013, .081, k % 2 ? iron : orange);
        for (int k = -1; k <= 1; k++)
            tube(top - Y * .47 + Z * .27 + X * .06 * k, top - Y * .47 + Z * .903 + X * .06 * k, .055,
                 gold, 9, .031);
        sphere(top + Z * 1.254, .36, orange, 22);
        flyPennant(top + Z * 1.556, .85, t + j);
        for (int k = 0; k < 13; k++)
            tube(q - Y * .784 + Z * (.56 - k * .16), q - Y * .784 + Z * (.4 - k * .16), .015,
                 k % 2 ? brass : soot, 6);
    }
    box(h + Z * 1.06, 3.101, .67, .586, orange);
    box(h + Z * 1.038 - Y * .341, 2.649, .054, .251, wine);
    for (int i = 0; i < 7; i++) {
        if (i > 1 && i < 5)
            continue;
        P q = h + Z * 1.039 - Y * .384 + X * (i - 3) * .37;
        for (int s : {-1, 1})
            beam(q - X * .16 + Z * .101 * s, q + X * .16 - Z * .101 * s, .039, .041, gold, Y);
    }
    P seal = h + Z * 1.039 - Y * .384;
    box(seal, 1.117, .096, .261, scale(orange, .641));
    nameplate(seal - Y * .057, "BPOE", .234, .166, milk);
    for (int i = 0; i < 4; i++)
        sphere(seal - Y * .056 + X * ((i - 1.5) * .234 + .103) - Z * .071, .013, gold, 8);
    P face = h + Z * 1.691;
    box(face, 2.173, .643, .77, orange);
    for (int j : {-1, 1}) {
        box(face + Z * j * .378, 2.292, .731, .074, j > 0 ? iron : brass);
    }
    signCarving(face);
    if (!upper) {
        box(face - Y * .322, 1.966, .011, .613, parchment);
        nameplate(face - Y * .334 + Z * .141, "ANGELS", .276, .203, soot);
        nameplate(face - Y * .334 - Z * .144, "FLIGHT", .267, .202, soot);
    }
}
void ratchet(P p, float r, float angle, int count) {
    tube(p, p - Y * r * .16, r * .396, brass, 30);
    ring(p - Y * .083 * r, r * .834, r * .21, r * .153, brass, 52, X, Z);
    ring(p - Y * .166 * r, r * .815, r * .037, r * .045, gold, 52, X, Z);
    for (int i = 0; i < count; i++) {
        float a = i * tau / count + angle;
        P n = X * cosf(a) + Z * sinf(a), d = crossp(n, Y);
        block(p + n * .944 * r - Y * .079 * r, n * .114 * r, d * .43f * tau * r / count, Y * .14 * r,
              gold);
        if (i % 4 == 0) {
            block(p + n * .551 * r - Y * .071 * r, n * .51 * r, d * .136 * r, Y * .133 * r, brass);
            P q = p + n * .294 * r - Y * .155 * r;
            tube(q, q - Y * .048 * r, .046 * r, gold, 6);
        }
    }
    tube(p - Y * .163 * r, p - Y * .232 * r, .226 * r, soot, 18);
    tube(p - Y * .232 * r, p - Y * .278 * r, .136 * r, gold, 6);
}
void gantry(float beat) {
    P run = Y + Z * grade;
    for (int i = 0; i < 16; i++) {
        float mid = -15 + i * 2, lift = latch(beat, i * .255f + 1.52f, 1.59);
        float height = .42 + lift * 2.12f, width = sqrtf(2.77 * 2.77 - height * height);
        P b = run * mid - Z * (3.021f), p = b + Z * height;
        for (int j : {-1, 1}) {
            P c = b + X * j * 1.464;
            box(c - Z * 2.45, .48, 1.14, 4.91, dark);
            for (int d : {-1, 1}) {
                P u = c + X * d * .071 - Y * d * width * .5, v = u + Y * d * width + Z * height;
                beam(u, v, .103, .156, d < 0 ? gold : brass);
                for (P q : {u, v, (u + v) * .5f})
                    tube(q - X * .136, q + X * .136, .101, soot, 8);
            }
            beam(p + X * j * 1.478 - run, p + X * j * 1.478 + run, .276, .397, j > 0 ? jade : dark);
        }
        for (int k = 0; k < 5; k++) {
            float y = mid - 1 + .4 * k;
            P q = run * y - Z * (.167 + 2.12 * (1 - lift));
            block(q, X * 4.42, run * .271, Z * .202, scale(wood, .29 + .34 * randf(i * 17 + k)));
            for (int j : {-1, 1}) {
                P v = track(y, j) - Z * (2.12 * (1 - lift)),
                  u = track(y + .4, j) - Z * (2.12 * (1 - lift));
                beam(v - Z * .022, u - Z * .022, .036, .039, dark);
                for (int s : {-1, 1}) {
                    if (s < 0 && j < 0 && fabs(y + .2f) > 8)
                        continue;
                    P offset = X * .49 * j * s;
                    beam(v + offset - Z * .033, u + offset - Z * .033, .099, .098, brass);
                    beam(v + offset + Z * .026, u + offset + Z * .026, .093, .029, milk);
                }
                P pin = q + X * j * 1.847;
                tube(pin + Z * .101, pin + Z * .16, .067, brass, 6);
            }
        }
        if (i % 2 == 1) {
            P c = p + Z * .487;
            ring(c + Z * 1.834, 2.17, .038, .037, brass, 40, X, Z, 0, PI);
            for (int j : {-1, 1}) {
                P k = c + X * 2.17 * j;
                tube(k - Z * .19, k + Z * 1.837, .023, brass, 8);
                tube(k - Z * .19, k + Z * .29, .057, soot, 7);
            }
        }
    }
}
void tram(float y, int j) {
    coach(y, j);
    P p = track(y, j);
    float u = (track(y + 1, j).x - track(y - 1, j).x) * .5;
    P along = Y + X * u + Z * grade, right = unit(X - u * Y), front = unit(Y + X * u);
    // Enamel count marks on the two counterweights.
    P normal = unit(crossp(right, along));
    P hatch = p + Z * 2.458;
    block(hatch, right * .752, along * 1.416, normal * .061, jade);
    for (int i = 0; i < 3; i++) {
        float radius = .323 - .043 * i;
        ring(hatch + normal * .052, radius, .027, .032, i == 1 ? copper : gold, 32, right, unit(along));
    }
    for (int i = 0; i < (j == 1 ? 2 : 1); i++)
        block(hatch + normal * .081 + right * (j == 1 ? (i - .5f) * .149f : 0), right * .082,
              along * .302, normal * .055, white);
    for (int d : {-1, 1})
        for (int k = 0; k < 3; k++)
            block(hatch + normal * .046 + along * d * (.389 + .088 * k), right * (.589 - .151 * k),
                  along * .04, normal * .043, gold);
    for (int s : {-1, 1}) {
        for (float z : {.916f, 1.185f, 2.023f})
            block(p + right * s * .82 + Z * z, right * .041, along * 4.041, Z * .068, soot);
        for (int k = -3; k <= 3; k++)
            block(p + right * s * .83 + along * k * .634 + Z * 1.533, right * .041, along * .057,
                  Z * 1.077, soot);
        P end = p + along * s * 2.096;
        for (int k : {-1, 1}) {
            P q = end + right * k * .67;
            tube(q + Z * .53, q + Z * 2.062, .039, soot, 8);
            tube(q + Z * .566, q + Z * 1.073, .042, gold, 7);
        }
        P plate = end + Z * 1.889 + front * s * .071;
        block(plate, right * 1.316, front * .043, Z * .204, soot);
        if (s < 0) {
            size_t start = vs.size();
            nameplate(plate - Y * .026, j == 1 ? "OLIVET" : "SINAI", .158, .125, milk);
            pivot(start, plate, Z, -atanf(u));
        }
        for (int k = -3; k <= 3; k++) {
            P r = end + right * k * .17 + Z * .49;
            tube(r, r + front * s * .058, .019, gold, 6);
        }
    }
}
} // namespace civicworks
namespace civicworks {
void opening(P p, float radius, float ht, bool entry) {
    Mat stone = entry ? shell : milk;
    box(p + Z * ht * .5 + Y * .061, radius * 2, .15, ht, soot);
    tube(p + Z * ht - Y * .012, p + Z * ht + Y * .11, radius, soot, 22);
    ring(p + Z * ht - Y * .042, radius + .021, .055, .078, stone, 27, X, Z, 0, PI);
    ring(p + Z * ht - Y * .06, radius, .013, .049, gold, 24, X, Z, 0, PI);
    for (int j : {-1, 1}) {
        P c = p + X * j * (radius + .024);
        tube(c, c + Z * ht, .041, stone, 12, .033);
        for (int i = 0; i < 3; i++)
            tube(c + Z * (ht - i * .021), c + Z * (ht - i * .021 + .02), .061 - .004 * i,
                 i == 2 ? brass : stone, 10);
    }
    if (entry) {
        P ctr = p + Z * ht - Y * .032;
        for (int j = 1; j < 8; j++) {
            P spoke = X * cosf(PI * j / 8) + Z * sinf(PI * j / 8);
            tube(ctr, ctr + spoke * radius, .006, brass, 5);
        }
        ring(ctr, radius * .62, .011, .017, brass, 16, X, Z, 0, PI);
        box(ctr - Z * .044, 2 * radius, .044, .036, jade);
        box(ctr - Z * .066, 2 * radius, .051, .014, gold);
        sphere(p + Z * ht - Y * .031, .034, bulb, 10);
        for (int i = -2; i <= 2; i++)
            box(p + X * i * .072 + Z * ht * .32 - Y * .025, .008, .022, ht * .64, brass);
    } else
        for (int i = -2; i <= 2; i++)
            for (int j : {-1, 1}) {
                P c = p + X * i * radius * .316 - Y * .028;
                beam(c - X * j * radius * .332, c + X * j * radius * .332 + Z * ht, .009, .011, brass,
                     Y);
            }
}
void window(P p, float w, float h, int seed, float light) {
    box(p, w + .024, .026, h + .018, granite);
    box(p - Y * .016, w, .024, h, soot);
    float r = randf(seed);
    box(p - Y * .031, w * .816, .01, h * .837, r > .47 ? lit((.101 + 1.25 * r * r) * light) : glass);
    box(p - Y * .041, .009, .012, h, brass);
    box(p - Y * .042 + Z * h * .142, w, .014, .012, jade);
    box(p - Y * .023 - Z * h * .54, w + .03, .081, .018, shell);
}
void arcade(float b) {
    for (int side : {-1, 1}) {
        size_t wing = vs.size();
        float lift = latch(b, .22 + (side > 0 ? .47f : 0), 5.37);
        P p = X * side * 2.813 + Z * (lift * 3.41 - 3.41);
        box(p + Z * 1.69, 3.566, 2.192, 3.38, limestone);
        box(p + Z * 3.39, 3.583, 2.28, .092, wine);
        // Rolled copper roof leaves rise from both eaves. Folded ridge caps
        // and a row of rivets catch the sun in the overhead view.
        for (int i = 0; i < 13; i++) {
            float f = latch(b, 3.54 + .29 * i, 2.28);
            P beamRoot = p + X * (i - 6) * .27 * side + Z * 3.453;
            for (int j : {-1, 1}) {
                P hinge = beamRoot + Y * j * 1.141;
                P crest = hinge - Y * j * (1.151 * cosf(.171 * f)) + Z * (1.151 * sinf(.171 * f));
                beam(hinge, crest, .268, .049, i % 2 ? copper : scale(copper, .74));
                tube(hinge + Z * .032 - X * .125, crest + Z * .032 - X * .125, .017, gold, 6);
                sphere(crest + Z * .051, .028, brass, 8);
            }
        }
        for (int i = 0; i < 2; i++) {
            box(p + Z * (3.024 + i * .13), 3.69, 2.30, .054, shell);
            box(p + Z * (1.62 + i * .113), 3.612, 2.224, .028, granite);
        }
        for (float z : {.291f, 1.332f, 1.524f, 2.924f}) {
            box(p + Z * z, 3.624, 2.245, .057, granite);
            box(p + Z * (z + .042), 3.674, 2.287, .034, shell);
        }
        for (int i = 0; i < 6; i++) {
            P q = p + X * side * (i - 2.5) * .543 - Y * 1.11;
            opening(q + Z * .416, .167, .583, false);
            for (int s : {-1, 1}) {
                P pilaster = q + X * .237 * s;
                box(pilaster + Z * 2.237, .068, .072, 1.274, shell);
                box(pilaster + Z * .807, .062, .118, .957, milk);
                box(pilaster + Z * 1.254, .079, .146, .088, granite);
            }
            window(q + Z * 3.276, .141, .12, side * 169 + i, .284);
            for (int k = 0; k < 4; k++)
                for (int d : {-1, 1})
                    window(q + Z * (1.888 + .32 * k) + X * .093 * d, .106, .18, k * 71 + side * i, .64);
        }
        for (int i = 0; i < 24; i++) {
            P c = p + Z * 3.087 - Y * 1.111 + X * (i - 11.5) * .145;
            box(c, .051, .076, .103, shell);
            box(c + X * .031 + Z * .027, .078, .082, .041, shell);
        }
        size_t from = vs.size();
        P corner = p + X * side * 1.783;
        for (int i = -3; i <= 3; i++)
            for (int k = 0; k < 7; k++)
                window(corner + X * .289 * i + Z * (.667 + .346 * k), .121, .19, i + 54 * k, .53);
        pivot(from, corner, Z, side * PI * .5);
        // The central lift runs in an open well. Keep the outside corner pin
        // fixed and return the masonry short of the moving flutes.
        for (size_t j = wing; j < vs.size(); j++) {
            auto &v = vs[j];
            v.p.x = 4.596f * side + (v.p.x - 4.596f * side) * .768f;
            v.n = unit(v.n / P{.768f, 1, 1});
        }
    }
    P base = -Y * 1.952 + Z * .303;
    // A shallow backing behind the arcade clears the lift guide.
    box(base + Y * .344 + Z * .59, 3.824, .197, 1.26, granite);
    // Return the masonry to the two wings behind the moving pilasters.
    for (int side : {-1, 1}) {
        P wall = X * side * 1.649 - Y * 1.29;
        box(wall + Z * .681, .428, .444, 1.364, granite);
        box(wall + Z * 1.374, .45, .457, .064, shell);
    }
    for (int i = 0; i < 10; i++)
        box(base - Y * (i * .105) - Z * (.016 + i * .032), 3.047 + .071 * i, .213, .037,
            i % 2 ? shell : limestone);
    for (int i = -2; i <= 2; i++) {
        size_t start = vs.size();
        P p = base + X * i * .508;
        box(p + Y * .102 + Z * .681, .508, .201, 1.36, shell);
        // Recessed, louvred spandrels over the Spring Street doors.
        P frieze = p + Z * 1.088;
        box(frieze, .452, .036, .298, granite);
        box(frieze - Y * .019, .405, .017, .244, jade);
        for (int k = -3; k <= 3; k++) {
            P bar = frieze + X * k * .052 - Y * .033;
            box(bar, .021, .025, .229, brass);
            box(bar + Z * .069, .037, .032, .048, parchment);
        }
        for (int s : {-1, 1})
            box(frieze + Z * s * .143, .476, .094, .035, milk);
        opening(p - Y * .026, .209, .614, true);
        for (int j = 0; j < 3; j++) {
            P q = p + Z * (1.301 + .033 * j);
            box(q, .511, .26 + .044 * j, .04, j == 1 ? gold : milk);
        }
        for (int j : {-1, 1}) {
            P q = p + X * .123 * j + Z * 1.391;
            tube(q, q + Z * .109 - Y * .237, .008, gold, 6);
            quad(q + Z * .118 - Y * .229, q + Z * .185 - Y * .228 + X * .155,
                 q + Z * .10 - Y * .173 + X * .143, q + Z * .078 - Y * .172, wine);
        }
        float f = latch(b, 1.65 + abs(i) * .461, 2.734);
        pivot(start, p, X, (1 - f) * PI * .49);
        tube(p - X * .219, p + X * .219, .048, brass, 12);
    }
    for (int j : {-1, 1}) {
        P q = base + X * j * 1.567;
        // Stone plinth and a bronze shoe ground the drive before the
        // telescoping pier and its cap start their travel.
        box(q + Y * .204 - Z * .156, .634, .667, .318, granite);
        box(q + Y * .204 - Z * .022, .667, .689, .046, shell);
        box(q + Y * .205 + Z * .008, .629, .681, .022, brass);
        float f = latch(b, 1.35, 3.612);
        box(q + Y * .243 + Z * (.737 * f), .611, .63, 1.487 * f + .041, shell);
        // The reveals follow the lifting portico stones.
        float h = 1.366f * f + .016f;
        for (int i = -3; i <= 3; i++) {
            P flute = q + X * (.071f * i) - Y * .083;
            box(flute + Z * (h * .5f + .027f), .052, .047, h, i % 2 ? parchment : limestone);
            box(flute + Z * (h + .034), .064, .069, .04, milk);
        }
        for (int n = 0; n < 3; n++)
            box(q + Y * .212 + Z * (h + .068 + n * .039), .633 + .022 * n, .664 + .017 * n, .043,
                n == 1 ? granite : shell);
    }
}
// The roof pays out twin lift bands as the jack opens. The drums
// reverse on the same bearings to recover the travelling stone face.
void shutterHoist(P sill, float top) {
    constexpr float pitch = .143f;
    float drop = top - sill.z;
    for (int j : {-1, 1}) {
        P axle = X * (j * .49f) - Y * 1.187 + Z * (top + .271f);
        P tangent = axle + X * (j * pitch);
        P foot = tangent + Z * (sill.z - .059f - tangent.z);
        // The band passes in front of the frieze, just inside each flute.
        P lug = foot + X * (.026f * j);
        box(lug, .094, .072, .103, jade);
        tube(lug - Y * .036, lug - Y * .054, .036, gold, 16);
        tube(lug - Y * .054, lug - Y * .064, .017, brass, 6);
        // Two bronze cords and a dark web seat in the groove between the cheeks.
        beam(foot, tangent, .042, .026, scale(copper, .54), Y);
        for (int s : {-1, 1}) {
            P strand = X * s * .012 - Y * .012;
            tube(foot + strand, tangent + strand, .009, s > 0 ? parchment : gold, 8);
        }
        P mount = axle + Y * .119;
        box(mount, .231, .146, .274, granite);
        for (int s : {-1, 1}) {
            P q = mount + X * .076 * s - Y * .071;
            tube(q, q - Y * .012, .019, brass, 6);
        }
        ring(axle, pitch, .042, .047, copper, 28, X * j, Z, 0, PI * 1.5f);
        // One inlaid sector marks the turn of each deep-flanged drum.
        tube(axle + Y * .182, axle + Y * .04, .023, brass, 16);
        tube(axle + Y * .044, axle + Y * .027, .158, brass, 32);
        tube(axle + Y * .027, axle - Y * .027, pitch - .021, copper, 32);
        tube(axle - Y * .027, axle - Y * .045, .158, gold, 32);
        P face = axle - Y * .045;
        tube(face, face - Y * .012, .131, scale(brass, .293), 32);
        tube(face - Y * .012, face - Y * .029, .046, jade, 16);
        tube(face - Y * .029, face - Y * .04, .028, gold, 6);
        float turn = 1.105f - drop / pitch;
        ring(face - Y * .014, .128, .009, .011, parchment, 36, X, Z);
        for (int k = 0; k < 8; k++) {
            float a = turn + tau * k / 8;
            P radial = X * j * cosf(a) + Z * sinf(a);
            block(face - Y * .017 + radial * .084, radial * .085, Y * .013, crossp(Y, radial) * .022,
                  copper);
        }
        ring(face - Y * .026, .09, .064, .012, parchment, 14, X * j, Z, turn - .784f, turn + .784f);
        for (int d : {-1, 1}) {
            float a = turn + d * 2.21f;
            P pin = face + X * (j * .086f * cosf(a)) + Z * (.086f * sinf(a));
            tube(pin - Y * .012, pin - Y * .026, .016, gold, 8);
        }
    }
}
#include "dtcraftLift.h"
void liftTower(float b) {
    // Four pairs of crossing links unfold as the stone shutters slide up.
    float expansion = latch(b, 4.61, 5.71), h = .209 + expansion * 1.173;
    float top = 1.723 + 4 * h;
    pantograph(h, top);
    // The two lower clamps park in narrow slots behind the pedestal lip.
    box(Z * 1.091, 2.307, 2.79, 2.151, shell);
    P curb = Z * 2.2965;
    box(curb - Y * 1.334, 2.307, .122, .26, shell);
    box(curb + Y * .138, 2.307, 2.514, .26, shell);
    box(curb - Y * 1.196, 1.196, .154, .26, shell);
    for (int j : {-1, 1})
        box(curb - Y * 1.196 + X * (j * .93675), .4335, .154, .26, shell);
    for (int i = -2; i <= 2; i++) {
        for (int k = 0; k < 2; k++)
            window(X * i * .273 - Y * 1.397 + Z * (1.914 + .272 * k), .133, .162, i * 41 + k,
                   ramp(8, 12, b));
    }
    for (int j : {-1, 1}) {
        box(X * j * .841 - Y * 1.422 + Z * 2.068, .118, .075, .717, milk);
        for (int k = 0; k < 5; k++)
            box(X * j * .841 - Y * 1.466 + Z * (1.846 + k * .108), .082, .025, .037, brass);
    }
    box(Z * 2.405 - Y * 1.405, 2.313, .135, .049, milk);
    box(Z * top, 2.018, 2.041, .169, milk);
    for (int side : {-1, 1}) {
        P c = X * side * 1.217;
        float f = latch(b, 5.15, 5.85);
        box(c + Z * 3.565 * f, .533, 1.65, 7.13 * f + .003, limestone);
        for (int k = 0; k < 3; k++) {
            float slide = latch(b, 5.7 + .49 * k, 4.46);
            float z = .16 + (6.614 - .633 * k) * slide;
            P q = c + X * side * (.238 + .105 * k);
            box(q + Z * z * .5, .137, 1.588 - .15 * k, z, k == 2 ? parchment : shell);
            box(q + Z * z, .151, 1.613 - .15 * k, .066, copper);
            for (int j : {-1, 1})
                box(q + Z * z * .5 + Y * j * (.798 - .075 * k), .039, .066, z, gold);
        }
        for (int j = 0; j < 3; j++) {
            P p = c + Z * (7.11 * f + .031 * j);
            box(p, .557 - .029 * j, 1.69 - .047 * j, .042, j == 1 ? brass : milk);
        }
    }
    for (int side = 0; side < 4; side++) {
        size_t start = vs.size();
        float f = latch(b, side ? 5.34 : 6.67, side ? 5.16 : 4.62);
        P p = Z * ((top - 2.298) * f + 2.298) - Y * 1.024;
        if (!side)
            shutterHoist(p, top);
        box(p - Z * 2.922 + Y * .094, 2.012, .18, 5.97, shell);
        for (int i = -2; i <= 2; i++)
            for (int k = 0; k < 17; k++) {
                P q = p + X * .273 * i - Z * (.16 + k * .316);
                window(q, .133, .197, k * 55 + side * 212 + i, ramp(8.04, 11.14, b - .14 * (16 - k)));
            }
        for (int i = -3; i < 3; i++) {
            P q = p + X * .273 * (i + .5) - Z * 2.199;
            box(q - Y * .025, .038, .059, 4.079, milk);
        }
        for (int j : {-1, 1}) {
            P q = p + X * j * .854;
            box(q - Z * 2.83, .341, .401, 6.52, shell);
            box(q + X * j * .116 - Z * 2.838, .073, .442, 6.47, milk);
            // Twin flutes run uninterrupted from the base to the crown.
            for (int k : {-1, 1})
                box(q + X * j * (.025 + .047 * k) - Z * 2.838 - Y * .209, .022, .022, 6.45, copper);
            for (int k = 0; k < 7; k++) {
                P d = q - Y * .206 + Z * (.322 - .054 * k);
                for (int m : {-1, 1})
                    beam(d, d + X * m * .093 + Z * .079, .018, .024, gold, Y);
            }
            for (int k = 0; k < 3; k++)
                box(q + Z * (.395 + .091 * k), .347 - .031 * k, .401 - .045 * k, .117,
                    k == 2 ? milk : shell);
        }
        for (float z : {-.313f, -4.343f, .107f})
            box(p + Z * z, 1.429, .153, .051, milk);
        for (int i = -7; i <= 7; i++) {
            P q = p + X * i * .087 + Z * .037 - Y * .048;
            block(q, (X + Z) * .044, (X - Z) * .044, Y * .041, i % 2 ? gold : granite);
        }
        pivot(start, O, Z, side * PI * .5f);
    }
}
void cupola(float b) {
    float lift = latch(b, 9.11, 3.42), unfold = latch(b, 10.04, 3.74);
    P p = Z * (1.723 + 4 * (.209 + 1.173 * latch(b, 4.61, 5.71)));
    box(p + Z * .225, 1.681, 1.681, .402, shell);
    for (int i = 0; i < 4; i++) {
        size_t from = vs.size();
        for (int j = -2; j <= 2; j++)
            window(p + X * (i ? .251 : .102) * j - Y * .854 + Z * .234, i ? .122 : .072, .14, j * 10 + i,
                   .75);
        pivot(from, p, Z, i * PI * .5);
    }
    P deck = p + Z * .404;
    // A recessed lantern leaves a sightline between the gallery piers.
    box(deck + Z * .374 * lift, .704, .704, .761 * lift + .015, soot);
    for (int i = 0; i < 4; i++) {
        size_t from = vs.size();
        for (int j = -1; j <= 1; j++) {
            P q = deck + X * j * .191 - Y * .363;
            box(q + Z * .405 * lift, .101, .027, .553 * lift + .01, lit(.162 * lift));
            box(q - Y * .023 + Z * .405 * lift, .015, .033, .584 * lift + .01, brass);
        }
        for (int j = -3; j <= 2; j++) {
            P q = deck + X * (j + .5) * .254 - Y * .811;
            box(q + Z * .371 * lift, .114, .123, .746 * lift + .024, shell);
            for (int k = 0; k < 3; k++)
                box(q + Z * (.725 * lift - .027 * k), .162 - .019 * k, .167 - .013 * k, .031,
                    k == 1 ? gold : milk);
        }
        P c = deck + (X - Y) * .786;
        box(c + Z * .41 * lift, .222, .222, .817 * lift + .024, shell);
        pivot(from, p, Z, i * PI * .5);
    }
    P cap = deck + Z * (.738 * lift);
    for (int i = 0; i < 5; i++)
        box(cap + Z * .053 * i, 1.88 - .046 * i, 1.88 - .046 * i, .064, i == 1 ? gold : milk);
    for (int i = 0; i < 4; i++) {
        P n = polar(PI * .5 * i), u = crossp(Z, n);
        P course = cap + n * .919 + Z * .117;
        block(course, u * 1.806, n * .051, Z * .098, granite);
        for (int k = -9; k <= 9; k++)
            block(course + u * .092 * k + n * .029, u * .046, n * .049, Z * .081, milk);
        block(course + Z * .062, u * 1.916, n * .085, Z * .037, shell);
    }
    P bezel = cap + Z * .22;
    for (int j : {-1, 1})
        for (int i : {-1, 1}) {
            P c = bezel + (X * j + Y * i) * .738;
            tube(c, c + Z * .39, .012, brass, 8);
            sphere(c + Z * .401, .023, gold, 8);
        }
    box(bezel + Z * .124, 1.349, 1.349, .25, granite);
    for (int i = 0; i < 4; i++) {
        size_t from = vs.size();
        for (int j = -2; j <= 2; j++)
            box(bezel + X * .084 * j - Y * .689 + Z * .114, .049, .045, .189, soot);
        for (int j : {-1, 1}) {
            P c = bezel + X * .411 * j - Y * .705 + Z * .141;
            for (int i = -1; i <= 1; i++) {
                box(c + X * i * .058, .042, .029, .139, soot);
                box(c + X * i * .058 - Z * .079, .055, .064, .018, parchment);
            }
        }
        pivot(from, p, Z, i * PI * .5);
    }
    // The pyramid collapses into a square grille. Each hollow brass-lined
    // sleeve clears the next and carries the smaller ones up on its shoulder.
    P peak = bezel + Z * .249;
    float height = .128f;
    for (int i = 0; i < 9; i++) {
        if (i)
            height += .109f * contact(b - 10.04f - (i - 1) * .39f, 1.08f, .012f);
        float w = .694f - .068f * i;
        P q = peak + Z * height;
        for (int j = 0; j < 4; j++) {
            P n = polar(j * PI * .5f), u = crossp(Z, n);
            auto face = [&](float r1, float z1, float r2, float z2, Mat m) {
                P a = q + n * r1 + Z * z1, d = q + n * r2 + Z * z2;
                quad(a - u * r1, a + u * r1, d + u * r2, d - u * r2, m);
            };
            // Return the lip inside each course. The polished bevel catches the
            // sun just before the darker metal joint below reaches its stop.
            face(w - .009f, -.128f, w + .009f, -.128f, copper);
            face(w + .009f, -.128f, w + .009f, -.117f, copper);
            face(w + .009f, -.117f, w - .009f, -.117f, copper);
            face(w - .009f, -.117f, w - .009f, -.081f, copper);
            face(w - .009f, -.081f, w, -.071f, gold);
            face(w, -.071f, w, -.014f, i == 8 ? gold : shell);
            face(w, -.014f, w - .014f, 0, milk);
            face(w - .014f, 0, w - .065f, 0, i == 8 ? gold : shell);
            face(w - .065f, 0, w - .065f, -.007f, granite);
            face(w - .065f, -.007f, w - .057f, -.007f, copper);
            face(w - .057f, -.007f, w - .057f, -.128f, granite);
        }
    }
    P tip = peak + Z * height;
    box(tip + Z * .007, .21, .21, .014, gold);
    tip += Z * .014;
    // City Hall's historic revolving beacon. A single turn in a brass
    // yoke sends a brief warm-white reflection toward the passing lens.
    float travel = latch(b, 12.78, 1.618);
    // The close lens gets a larger practical lamp with a matching yoke.
    // Preserve the outline of the smaller model on the city views.
    bool closeLamp = displayGate >= 450 && displayGate < 549;
    P bearing = tip + Z * (.027 + (closeLamp ? .244 : .197) * travel);
    P yoke = bearing - Z * (.018 + (closeLamp ? .134 : .104) * travel);
    tube(tip, yoke, .063, copper, 12, .042);
    float sweep = ramp(13.085, 15.302, b);
    P n = polar(-4.036f + 4.762f * sweep), side = crossp(Z, n);
    float radius = .006f + (closeLamp ? .124f : .094f) * travel;
    tube(bearing - n * radius, bearing + n * radius, radius, soot, 20);
    float glint = ramp(13.47, 14.014, b) * (1 - ramp(14.198, 14.841, b));
    for (float j : {-1.f, 1.f}) {
        P face = bearing + n * (j * radius);
        tube(face, face + n * (j * .023), radius, brass, 20, .923 * radius);
        tube(face + n * (j * .024), face + n * (j * .032), radius * .826,
             lit(.091f + (j > 0 ? 13.71f * glint : 0.f)), 20);
        tube(yoke + side * j * (radius + .012), bearing + side * j * (radius + .012), .012, gold, 8);
    }
    tube(yoke - side * (radius + .012), yoke + side * (radius + .012), .009, gold, 8);
    tube(bearing + Z * radius, bearing + Z * (radius + .154 * travel + .007), .008, gold, 8);
    for (int j : {-1, 1})
        for (int i : {-1, 1}) {
            P q = bezel + (X * j + Y * i) * .739;
            tube(q, q + Z * .127, .069, copper, 8, .039);
            tube(q + Z * .117, q + Z * .547, .019, gold, 9);
            sphere(q + Z * .55, .042, lit(2 * ramp(14.61, 15.91, b)), 10);
        }
}
} // namespace civicworks
