// Twin guide rails flank a laced mast. Each line turns over a grooved
// sheave and returns inside the tower, clear of the moving seats.
void dropTower(float b, float lift, Mat enamel, Mat yellow) {
    size_t first = vs.size();
    P p = {-5.73, -3.18, 0};
    Mat trim = scale(yellow, .756), steel = Boardwalk::spindle;
    box(p + Z * .042, .579, .453, .084, Boardwalk::oiled);
    box(p + Z * .097, .451, .327, .032, enamel);
    float travel = 3.1 * ramp(4.12, 6.84, b) * (1 - ramp(7.23, 7.93, b));
    P q = p + Z * (.51 + travel);
    for (int s : {-1, 1}) {
        // Top and bottom sockets leave the full stroke clear for the bush.
        P rail = p + X * (.19 * s);
        tube(rail, rail + Z * 3.775, .023, steel, 10);
        for (float z : {.112f, 3.735f})
            tube(rail + Z * (z - .016), rail + Z * (z + .025), .035, red, 10);
        for (int t : {-1, 1}) {
            P leg = p + X * (.127 * t) + Y * (.102 * s);
            tube(leg, leg + Z * 3.827, .026, enamel, 8);
            tube(leg + Z * .112, leg + Z * .206, .041, red, 8, .033);
        }
        for (int j = 0; j < 10; j++) {
            P at = p + Z * (.148 + j * .363);
            float side = j % 2 ? .127f : -.127f;
            P face = at + Y * (.102 * s);
            beam(face - X * side, face + X * side + Z * .363, .029, .023, enamel, Y);
            box(face, .255, .029, .027, scale(enamel, 1.47));
            box(at + X * (s * .127), .031, .228, .038, red);
        }
        // Spindle and cheek plates sit behind the short enamel fascia.
        P center = p + X * (s * .151) + Z * 3.922;
        tube(center - Y * .045, center + Y * .045, .101, Boardwalk::oiled, 20);
        for (int k : {-1, 1}) {
            P edge = center + Y * (k * .037);
            tube(edge, edge + Y * (k * .019), .115, trim, 20);
            tube(edge + Y * (k * .019), edge + Y * (k * .023), .082, red, 20);
            tube(center + Y * (.056 * k), center + Y * (.109 * k), .033, steel, 12);
            P plate = center + Y * (.104 * k);
            tube(plate, plate + Y * (.024 * k), .056, enamel, 12);
            block(plate + Y * (.012 * k) - Z * .064, X * .11, Y * .024, Z * .131, enamel);
            Boardwalk::axleEnd(plate + Y * (.024 * k), Y * k, .038);
        }
        tube(center - X * (s * .101), p + X * (s * .05) + Z * .1, .009, steel, 6);
        P end = q + X * (s * .252);
        tube(center + X * (s * .101), end + Z * .063, .009, steel, 6);
        tube(end + Z * .059, end + Z * .129, .027, steel, 8, .016);
        box(end - Y * .102, .077, .297, .126, red);
        tube(end - X * (s * .062) - Z * .087, end - X * (s * .062) + Z * .093, .04, trim, 12);
        box(end - X * (s * .029), .029, .066, .092, red);
        Boardwalk::axleEnd(end + X * (s * .039), X * s, .045);
    }
    // Leave an open throat for the return lines below the drums.
    for (int s : {-1, 1}) {
        box(p + Z * 3.787 + Y * (s * .102), .563, .092, .073, enamel);
        box(p + Z * 3.746 + Y * (s * .102), .509, .065, .024, red);
        box(p + Z * 3.773 + X * (s * .18), .093, .124, .051, enamel);
    }
    box(p + Z * 4.052, .588, .374, .055, yellow);
    box(p + Z * 4.018, .594, .382, .013, trim);
    box(p + Z * 4.089, .511, .318, .02, trim);
    for (int s : {-1, 1})
        box(p + Z * 3.922 + Y * (s * .126), .054, .044, .204, enamel);
    // Each moulded chair has a recessed pad, twin rails and a footrest.
    box(q - Y * .298, .904, .217, .092, red);
    box(q - Y * .406 - Z * .031, .908, .026, .027, trim);
    for (int j = -2; j <= 2; j++) {
        P seat = q + X * (.167 * j) - Y * .233;
        block(seat + Z * .139, X * .146, Y * .066, Z * .214 + Y * .02, yellow);
        tube(seat + Z * .244 - X * .073, seat + Z * .244 + X * .073, .036, yellow, 10);
        box(seat - Y * .042 + Z * .159, .111, .024, .153, enamel);
        box(seat - Y * .074 + Z * .064, .143, .134, .041, yellow);
        for (int s : {-1, 1}) {
            P hinge = seat + X * (.063 * s) - Y * .026 + Z * .218;
            tube(hinge, hinge - Y * .109 - Z * .091, .011, red, 6);
        }
        P bar = seat - Y * .135 + Z * .127;
        tube(bar - X * .067, bar + X * .067, .014, red, 8);
    }
    for (size_t j = first; j < vs.size(); ++j) {
        auto &v = vs[j];
        v.p.z *= lift;
        v.n = unit(v.n * P{lift, lift, 1});
    }
}
// Two return turns at opposite ends of a high lift hill. A colourful
// coaster train loops through the opening in the wheel's silhouette.
void midway(float b) {
    Mat plum = {{.14, .02, .278}, .37, .34}, yellow = {{1, .614, .006}, .18, .26, .19},
        ocean = {{.01, .203, .46}, .2, .27}, berry = {{.62, .026, .185}, .18, .31};
    Mat spectrum[] = {teal, red, plum, ocean, green, berry};
    // West Coaster winds around two actual open spaces, the second holding
    // the Scrambler. Sample by distance so the couplings stay nearly rigid.
    static vector<P> rail;
    static vector<float> walked;
    if (rail.empty()) {
        auto add = [&](P p) {
            float delta = rail.empty() ? 0 : simd_length(p - rail.back());
            if (!rail.empty() && delta < .00001)
                return;
            walked.push_back(rail.empty() ? 0 : walked.back() + delta);
            rail.push_back(p);
        };
        auto spiral = [&](P center, float r, float low, float high, float orientation) {
            for (int j = 0; j <= 160; j++) {
                float u = j / 160.f, a = (3 * u - .5) * PI;
                float size = r + .166f * cosf(PI * u);
                add(center + orientation * polar(a) * size + Z * (high - (high - low) * ease(u)));
            }
        };
        auto bend = [&](P p, P c1, P c2, P q) {
            for (int j = 0; j <= 55; j++) {
                float u = j / 55.f, v = 1 - u;
                add(p * v * v * v + c1 * (3 * u * v * v) + c2 * (3 * u * u * v) + q * u * u * u);
            }
        };
        // Up the lift, around the landward tower, then off towards the wheel.
        spiral(P{11.72, -1.61, 0}, 1.916, 1.49, 4.46, 1);
        bend(rail.back(), P{10.18, .14, 1.49}, P{10.16, -2.21, 1.355}, P{9.12, -2.91, 1.46});
        bend(rail.back(), P{8.2, -3.57, 1.64}, P{7.68, -3.871, 1.29}, P{7.21, -3.871, 1.29});
        bend(rail.back(), P{6.28, -3.871, 1.29}, P{5.59, -3.721, 3.44}, P{4.86, -3.27, 3.44});
        bend(rail.back(), P{4.31, -2.76, 3.44}, P{4.127, -.637, 1.838}, P{2.296, .693, 1.79});
        bend(rail.back(), P{.73, 2.49, 1.946}, P{-2.1, 2.32, 3.538}, P{-3.619, 2.32, 3.538});
        spiral(P{-3.619, .184, 0}, 1.97, .894, 3.538, -1);
        bend(rail.back(), P{-2.43, -1.62, .894}, P{-1.935, .158, .54}, P{-.41, .211, .54});
        bend(rail.back(), P{1.28, .281, .54}, P{3.38, .47, .581}, P{4.88, .37, .76});
        bend(rail.back(), P{6.63, .25, .99}, P{6.51, -3.692, 3.094}, P{8.651, -3.692, 3.692});
        bend(rail.back(), P{9.397, -3.692, 4.11}, P{10.61, -3.692, 4.46}, rail.front());
    }
    auto point = [&](float travel, bool rest = false) {
        travel = fmodf(travel + walked.back(), walked.back());
        size_t k = clamp<size_t>(upper_bound(walked.begin(), walked.end(), travel) - walked.begin(), 1,
                                 walked.size() - 1);
        P p = mixp(rail[k - 1], rail[k], (travel - walked[k - 1]) / (walked[k] - walked[k - 1]));
        float born = 1.33f + 1.915f * ramp(14.25f, -5.92f, p.x);
        p.z = .036 + p.z * (rest ? 1.f : contact(b - born, .713, .054));
        return p;
    };
    // Round the short vertical transitions by arc length. Both axles
    // follow this same eased centreline, including in the two helices.
    static bool eased = false;
    if (!eased) {
        vector<P> out;
        for (float t : walked) {
            P q = O;
            float weight = 0;
            for (int k = -9; k <= 9; k++) {
                float w = expf(-.055f * k * k);
                q += (point(t + k * .179f, true) - Z * .036f) * w;
                weight += w;
            }
            out.push_back(q / weight);
        }
        rail = out;
        for (size_t i = 1; i < rail.size(); i++)
            walked[i] = walked[i - 1] + simd_length(rail[i] - rail[i - 1]);
        eased = true;
    }
    float step = walked.back() / 414;
    for (int j = 0; j < 414; j++) {
        float t = step * j;
        P p = point(t), q = point(t + step);
        if (p.z < .067)
            continue;
        P v = unit(crossp(q - p, Z)), n = unit(crossp(v, q - p));
        float angle = simd_dot(v, unit(point(t + step * 2) - q));
        v = unit(v + n * clamp(angle * 3.f, -.46f, .46f));
        n = unit(crossp(v, q - p));
        for (int k : {-1, 1})
            tube(p + v * k * .176, q + v * k * .176, .042, yellow, 7);
        beam(p - n * .137, q - n * .137, .114, .116, yellow);
        beam(p - v * .187, p + v * .187, .037, .059, yellow);
        if (j % 2 == 0)
            sphere(p + Z * .028 + v * .212, .029, lit(.15 + 3.11 * ramp(4., 6.3, b)), 6);
        if (j % 6 == 0 && p.z > .24) {
            P foot = p - Z * p.z;
            int k = j / 6;
            // Keep uprights clear of the track's lower crossing on each turn.
            P base = foot, top = point(t, true);
            if (base.x > -3.39 && base.x < 2.f && base.y < -.83f)
                base.y = -.83f;
            bool blocked = false;
            for (P r : rail) {
                if (r.z > top.z - .48f)
                    continue;
                P at = mixp(base, top, sat((r.z + .287f) / top.z));
                at.z = r.z;
                if (simd_length(at - r) < .53f) {
                    blocked = true;
                    break;
                }
            }
            if (blocked)
                continue;
            tube(base, base + Z * .097, .119, dark, 8);
            Mat m = p.z > 3.06 ? milk : spectrum[k % 6];
            tube(base, p - n * .132, .074, m, 9, .055);
            tube(p - n * .141, p - n * .094, .123, brass, 7);
            if (j % 12 == 0 && p.z > 1.32)
                tube(base + v * .165, p - n * .194, .036, brass, 6);
            sphere(p + Z * .047, .031, lit(1.17), 8);
        }
    }
    // Lift dogs release into the drop. Five coupled coaches, three rows of two.
    if (b > 4.17)
        for (int j = 0; j < 5; j++) {
            float dt = b - 4.17;
            // A single distance clock for the coupled cars. Integrate faster
            // at the foot of each hill and coast over the crown without a step.
            static vector<float> run;
            if (run.empty()) {
                float x = 1.74f;
                for (int n = 0; n <= 1800; n++) {
                    run.push_back(x);
                    float altitude = 0;
                    for (int i = 0; i < 5; i++)
                        altitude += point(x - i * .834f, true).z * .2f;
                    x += sqrtf(29.76f + 25.7f * max(0.f, 4.51f - altitude)) / 100.f;
                }
            }
            float sample = min(dt * 100.f, 1799.99f);
            int seg = int(sample);
            float t = lerp1(run[seg], run[seg + 1], sample - seg) - j * .834;
            P p = point(t), u = unit(point(t + .128) - point(t - .128)), v = unit(crossp(u, Z)),
              n = crossp(v, u);
            float pop = contact(dt - .037 * j, .291);
            if (pop < .01)
                continue;
            // Open the coach above the running gear, with the wheelsets on the two rails.
            p += n * .146f;
            for (int side : {-1, 1})
                for (int end : {-1, 1}) {
                    P w = point(t + .141f * end) + v * (side * .176f) + n * .092f;
                    tube(w - v * .029, w + v * .029, .051 * pop, dark, 8);
                    tube(w + v * side * .03, w + v * side * .036, .026 * pop, brass, 8);
                }
            size_t seat = vs.size();
            block(p + n * .13, v * .39, u * .468, n * .154, ocean);
            block(p + n * .246, v * .446, u * .471, n * .17, red);
            // Reflected late light on the warm enamel of the side rail.
            Mat railPaint = {{.886, .513, .177}, .228, .35, .227};
            block(p + n * .287, v * .46, u * .479, n * .054, railPaint);
            for (int k : {-1, 1})
                for (int row = -1; row <= 1; row++) {
                    P r = p + n * .314 + v * .108 * k + u * (.143 * row);
                    block(r - u * .065, v * .16, u * .04, n * .161, red);
                    sphere(r + n * .06, .071, scale(ocean, .39), 7);
                }
            for (size_t i = seat; i < vs.size(); ++i)
                vs[i].p -= n * (simd_dot(vs[i].p - p, n) * (1.f - .88f * pop));
        }
    P top = point(.44);
    if (top.z > .32) {
        top -= Y * .515;
        tube(top - Z * (top.z - .14), top + Z * 1.07, .019, milk, 8);
        for (int j = 0; j < 7; j++) {
            P p = top + Z * (.75 + j * .053);
            for (int l = 0; l < 7; l++)
                box(p + X * l * .123 + Y * (.081 * sinf(b * 5 - .92 * l)), .133, .029, .054,
                    j < 3 || l > 2 ? j % 2 ? milk : red : ocean);
        }
    }
    // A second spinner in the hollow of the seaward turn.
    float spin = contact(b - 2.754, .749, .033);
    if (spin > .003) {
        P axis = P{-3.619, .184, .024};
        tube(axis, axis + Z * spin * .19, 1.223, scale(ocean, .59), 42);
        tube(axis, axis + Z * spin * .713, .174, red, 16, .125);
        for (int i = 0; i < 3; i++) {
            P p = axis + Z * .589 * spin;
            P r = p + polar(i * tau / 3 + 2.69 * b) * .78 * spin;
            beam(p, r, .102, .118, yellow);
            tube(r - Z * .06, r + Z * .18, .125, ocean, 10);
            for (int l = 0; l < 3; l++) {
                P u = polar(l * tau / 3 - 4 * b);
                P chair = r + u * .422 * spin + Z * .141;
                beam(r, chair, .066, .046, milk);
                block(chair, u * .316, crossp(Z, u) * .269, Z * .173, red);
                sphere(chair + Z * .089, .036, white, 7);
            }
        }
    }
    // Off-centre arcade sheds, colourful canopies and flags
    for (int j = 0; j < 16; j++) {
        float x = j * 1.079 - 4.26;
        P p = P{x, 3.418f + .096f * sinf(j * .9f), 0};
        float f = contact(b - 1.07 - (16 - j) * .105, .54);
        if (f < .01)
            continue;
        float h = (.52 + .52 * randf(495 + j) + .43 * (j % 6 == 0)) * f;
        Mat m = spectrum[(j / 3) % 6];
        box(p + Z * h * .5, 1.06, 1.47, h, j % 2 ? m : milk);
        for (int i : {-1, 1})
            block(p + Z * (h + .113) + Y * .391 * i, X * 1.09, P{0, .819f * i, -.29}, Z * .063, m);
        for (int k = -2; k <= 2; k++) {
            P v = p + X * k * .206 - Y * .751;
            box(v + Z * h * .54, .144, .031, h * .56, lit(.16 + 1.7 * f * randf(k + j * 331)));
            block(v + Z * h * .92 - Y * .17, X * .207, P{0, .37, .129}, Z * .043, k % 2 ? m : milk);
            sphere(v + Z * (h + .047), .041, white, 8);
        }
    }
    // The drop tower, below and to seaward of the wheel, and the inland tents.
    float go = contact(b - 2.9, .84);
    if (go > .012)
        dropTower(b, go, ocean, yellow);
    for (int k = 0; k < 6; k++) {
        P p = P{3.339f + k * .814f, 1.66f, 0};
        float f = contact(b - 1.84 + .071 * k, .6);
        if (f < .008)
            continue;
        for (int i = 0; i < 4; i++) {
            P u = polar(PI * .5 * i + .785), v = polar(PI * .5 * i + 2.356);
            tube(p + u * .479, p + u * .479 + Z * 1.2 * f, .025, milk, 7);
            P c = p + Z * 1.2 * f;
            quad(c + u * .682, c + v * .682, c + v * .01 + Z * .67 * f, c + u * .01 + Z * .67 * f,
                 i % 2 == 0 ? milk : spectrum[k]);
        }
        tube(p, p + Z * .63 * f, .342, spectrum[k], 9);
        sphere(p + Z * .69 * f, .089, white, 8);
    }
    // Looff Hippodrome. Concave pavilion roof with a vented cap and paired arcades.
    for (int k = 0; k < 2; k++) {
        float f = contact(b - (k ? 3.05 : .7), .718);
        if (f <= .004)
            continue;
        P p = k ? P{-23, 3.57, 0} : P{17.2, -1.43, 0};
        float w = k ? 4.33 : 4.66, h = (k ? 1.9 : 2.41) * f;
        box(p + Z * h * .5, w, 4.38, h, milk);
        for (int j = -5; j <= 5; j++) {
            P q = p + X * (.082 * w * j) - Y * 2.22;
            for (int i : {0, 1}) {
                P t = q + Z * (.18 + i * .48) * h;
                box(t, .307, .085, h * .285, ocean);
                tube(t + Z * h * .142 - Y * .052, t + Z * h * .142 + Y * .052, .154, ocean, 14);
                box(t - Y * .048, .224, .046, .24 * h, lit(.35 + .81 * randf(i * 103 + j)));
            }
        }
        if (!k) {
            for (int j = 0; j < 9; j++) {
                float z = j / 9.f;
                tube(p + Z * (h + z * 1.68 * f), p + Z * (h + (z + .112) * 1.68 * f),
                     .446 + 2.16 * powf(1 - z, 2), scale(ocean, .51), 12,
                     .446 + 2.16 * powf(1 - z - .111, 2));
            }
            tube(p + Z * (h + 1.646 * f), p + Z * (h + 2.11 * f), .433, dark, 12);
            tube(p + Z * (h + 2.114 * f), p + Z * (h + 2.254 * f), .51, green, 12, .25);
            for (int s : {-1, 1}) {
                P v = p + X * s * (w * .431) - Y * 1.74;
                tube(v, v + Z * h * 1.18, .64, limestone, 8);
                tube(v + Z * h * 1.18, v + Z * h * 1.24, .7, ocean, 8);
                for (int j = 0; j < 8; j++) {
                    P u = polar(PI * (j + .5) * .25);
                    block(v + u * .6 + Z * (h * .849), crossp(u, Z) * .319, u * .045, Z * h * .43,
                          glass);
                }
            }
        } else {
            for (int j : {-1, 1})
                block(p + Z * (h + .27) + Y * 1.15 * j, X * 4.77, P{0, 2.364f * j, -.76f}, Z * .1,
                      yellow);
            P q = p - X * 1.35 - Y * 1.89;
            tube(q, q + Z * 5.24 * f, .053, milk, 8, .014);
            for (int n = 0; n < 4; n++)
                box(q + Z * (3.1 + n * .38) * f, 1.81 - .41 * n, .034, .037, brass);
            sphere(q + Z * 5.24 * f, .063, red, 8);
        }
    }
}
