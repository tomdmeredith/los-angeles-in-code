// Generate the title distance field directly from the same line segments
// that form the cast relief on the gateway. Only one quarter of the original
// 4096-square atlas contained title data, so store just that quarter.
vector<uint8_t> titleDie() {
    constexpr int width = 4096, height = 1024;
    vector<uint8_t> die(width * height);
    auto word = [&](string name, float y, float spacing, float size, float stroke) {
        for (int i = 0; i < int(name.size()); ++i) {
            float x = (float(i) - .5f * (name.size() - 1)) * spacing;
            P previous = O;
            bool drawing = false;
            const char *path = civicworks::outline(name[i]);
            while (*path) {
                if (*path == ' ') {
                    ++path;
                    drawing = false;
                    continue;
                }
                P next = {x + (path[0] - '0' - 3.5f) * spacing * .1f,
                          y - (path[1] - '0' - 4.5f) * size / 9.f, 0};
                path += 2;
                if (drawing) {
                    P delta = next - previous;
                    int margin = ceilf(stroke + 65);
                    for (int j = max(0, int(min(previous.y, next.y)) + 512 - margin);
                         j < min(height, int(max(previous.y, next.y)) + 512 + margin); ++j) {
                        for (int k = max(0, int(min(previous.x, next.x)) + 2048 - margin);
                             k < min(width, int(max(previous.x, next.x)) + 2048 + margin); ++k) {
                            P offset = P{k - 2047.5f, j - 511.5f, 0} - previous;
                            float t = sat(simd_dot(offset, delta) / simd_length_squared(delta));
                            float sdf = stroke - simd_length(offset - t * delta);
                            auto &pixel = die[j * width + k];
                            pixel = max(pixel, uint8_t(clamp(128.f + 2.f * sdf, 0.f, 255.f)));
                        }
                    }
                }
                previous = next;
                drawing = true;
            }
        }
    };
    word("L S", -334.5f, 279.f, 204.f, 17.f); // The shader cuts the central O.
    word("ANGELES", 99.f, 408.f, 384.f, 34.f);
    return die;
}
