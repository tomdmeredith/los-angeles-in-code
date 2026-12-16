// Podium coordinates, before the separate scales of the tower and its wings.
namespace civicworks {
// Folded copper leaves on a forked trunk. Keep the broad crowns at the
// outer corners so there is still daylight behind the row of fan palms.
void shadeTree(P root, int seed, float height) {
    Mat bark = {{.173, .081, .034}, .42, .47}, laurel = {{.077, .183, .089}, .48, .368};
    P fork = root + Z * (height * .41) + polar(seed) * .068;
    tube(root, fork, .063, bark, 9, .039);
    for (int j = 0; j < 9; j++) {
        P u = polar(seed + j * 2.4f), v = crossp(Z, u);
        float level = j / 8.f;
        P elbow = fork + u * (.22 - .145 * level) + Z * (.096 + .235 * level);
        P crown = root + u * (.484 - .364 * level) + Z * (height * (.591 + .409 * level));
        tube(fork, elbow, .034, bark, 7, .023);
        tube(elbow, crown, .024, brass, 6, .012);
        for (int k = -1; k <= 1; k++) {
            P node = crown + v * k * .144 + u * (.062 * randf(seed * 27 + j * 3 + k)) +
                     Z * (.074 * (1 - abs(k)));
            tube(crown, node, .013, bark, 5, .006);
            for (int i = 0; i < 7; i++) {
                int id = seed * 201 + 21 * j + 7 * k + i;
                P a = polar(i * 2.4f + j), b = crossp(Z, a);
                P tip = node + a * (.112 + .124 * randf(id)) + Z * (.17 * randf(id + 271) - .046);
                P mid = mixp(node, tip, .54f), ridge = mid + Z * .055;
                Mat leaf = scale(i % 4 ? laurel : jade, .64 + .98 * randf(id + 419));
                for (int s : {-1, 1})
                    quad(node, mid + b * .084 * s, tip, ridge, s < 0 ? leaf : scale(leaf, 1.19));
            }
        }
    }
}
void springStreet() {
    Mat base = {{.264, .158, .093}, .17, .54}, bronze = {{.113, .081, .048}, .71, .323};
    // A stone landing under the last tread. Step the retaining wall down
    // into the street plate, staying inside the two neighbouring corner lots.
    box(-Z * .304 - Y * 2.91, 10.87, 1.47, .747, base);
    box(Z * .085 - Y * 2.91, 10.87, 1.45, .059, granite);
    for (int j = -8; j <= 8; j++) {
        P p = X * j * .634 - Y * 2.923 + Z * .115;
        box(p, .629, 1.391, .012, scale(shell, .668 + .097 * randf(j + 13)));
    }
    for (int i = 0; i < 6; i++) {
        float z = .056f - .071f * i, w = 4.46f + .142f * i;
        P p = -Y * (3.708 + .126 * i);
        box(p + Z * ((z - .584) * .5), w, .14, z + .584, granite);
        box(p + Z * z, w + .044, .148, .022, shell);
    }
    box(-Y * 4.391 - Z * .465, 5.32, .114, .259, base);
    for (int side : {-1, 1}) {
        // Retaining beds, cut stone rim, recessed bronze panel and top lip.
        P out = X * side;
        P bed = out * 3.928 - Y * 2.914;
        box(bed + Z * .171, 2.879, 1.198, .124, granite);
        box(bed + Z * .229, 2.931, 1.244, .052, shell);
        box(bed + Z * .262, 2.729, 1.081, .032, scale(soot, 1.87));
        for (int k = 0; k < 5; k++) {
            P p = out * (2.638 + .61 * k) - Y * 3.659 - Z * .103;
            box(p, .592, .092, .394, granite);
            box(p - Y * .047, .497, .031, .27, bronze);
            box(p - Y * .065, .459, .016, .229, jade);
            for (int d : {-1, 1})
                box(p - Y * .081 + X * d * .18, .014, .024, .23, gold);
        }
        box(out * 3.858 - Y * 3.69 + Z * .09, 3.112, .181, .062, shell);
        // The paired lanterns grow from the newel blocks. The narrow top
        // lights sit behind a bronze cage with a projecting eight-sided cap.
        P foot = out * 2.646 - Y * 3.323 + Z * .261;
        box(foot + Z * .112, .329, .364, .238, shell);
        box(foot + Z * .236, .381, .404, .042, granite);
        tube(foot + Z * .249, foot + Z * .334, .135, bronze, 8, .082);
        tube(foot + Z * .334, foot + Z * .791, .069, bronze, 8, .038);
        P head = foot + Z * .799;
        tube(head - Z * .046, head, .043, gold, 8, .118);
        tube(head, head + Z * .228, .093, lit(1.227), 8, .116);
        for (int k = 0; k < 8; k++) {
            P axis = polar(PI * k / 4);
            tube(head + axis * .094, head + axis * .119 + Z * .235, .012, bronze, 6);
        }
        tube(head + Z * .225, head + Z * .264, .146, bronze, 8, .133);
        tube(head + Z * .264, head + Z * .339, .135, jade, 8, .022);
        sphere(head + Z * .343, .033, gold, 8);
        shadeTree(bed + out * .853 + Z * .274, side + 19, side > 0 ? 1.117 : 1.306);
        // Rosettes form a low, broken line below the branches.
        for (int j = 0; j < 13; j++) {
            int seed = 22 * side + j;
            P root = bed + out * (.194 * j - 1.136) + Y * (.269 * sinf(2.51 * j + side)) + Z * .276;
            if (j == 0)
                root += Y * .13;
            float h = .127 + .147 * randf(seed);
            for (int k = 0; k < 12; k++) {
                P axis = polar(k * 2.4 + seed), tan = crossp(Z, axis);
                float t = k / 12.f;
                P tip = root + axis * (.236 - .178 * t) + Z * (h * (.31 + .78 * t));
                P knee = mixp(root, tip, .57) + Z * .048;
                Mat enamel = scale(k % 3 ? green : jade, .47 + .712 * randf(seed * 13 + k));
                for (int s : {-1, 1})
                    quad(root, knee + tan * s * .058, tip, knee + Z * .044, enamel);
            }
        }
        // Follow the upper flight. Both returns clear the swing of the doors.
        // The arcade is scaled after construction in metropolis::civic.
        // Seat each shoe in the exposed half of an actual scaled tread.
        // Its inner edge overlaps the tread above, hence the .052 offset.
        auto footAt = [&](int i) -> P {
            float y = (1.952f + i * .105f) * 1.08f + .052f;
            float z = (.303f - .016f - i * .032f + .0185f) * 1.224f + .114f;
            return out * (1.458f + i * .039f) - Y * y + Z * z;
        };
        P top = footAt(1) + Z * .19f, bottom = footAt(9) + Z * .19f;
        tube(top, bottom, .018, gold, 8);
        for (int i : {1, 4, 7, 9}) {
            P foot = footAt(i), q = foot + Z * .19f;
            tube(foot - Z * .007, foot + Z * .022, .034, bronze, 10, .029);
            tube(foot + Z * .016, q, .014, bronze, 8);
            tube(q - Z * .015, q + Z * .014, .023, gold, 8);
        }
    }
}
} // namespace civicworks
