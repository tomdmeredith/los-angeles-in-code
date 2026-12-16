// A few rows of houses and two curbs per street. Every position below is
// generated around a single origin shared with the local lamp and dolly.
struct Road {
    float ax, ay, bx, by, major;
};
struct District {
    vector<Group> homes;
    vector<CurbLight> lamps;
    vector<Paving> pavement;
    vector<Road> roads;
    District() {
        const P x = polar(.199f), y = crossp(Z, x);
        auto at = [&](float u, float v) { return focus + u * x + v * y; };
        auto lot = [&](P p, int i, float scale) {
            homes.push_back({p.x, p.y, .199f, randf(i + 321), randf(i + 477), scale});
        };
        lot(focus, 0, .0059f);
        lot(at(.093f, 0), 1, .0059f);
        for (int j = -5; j <= 5; ++j) {
            for (int i = -9; i <= 9; ++i) {
                if (j == 0 && (i == 0 || i == 1))
                    continue;
                lot(at(i * .093f, j * .109f), int(homes.size()), .0047f);
            }
            float v = j * .109f - .048f;
            for (int i = -20; i < 20; ++i) {
                float l = i * .048f, r = l + .048f;
                P p = at(l, v), q = at(r, v);
                roads.push_back({p.x, p.y, q.x, q.y, 0});
                if (i % 9 == 0 && j % 2 == 0) {
                    P s = at(l, v + .012f);
                    lamps.push_back({s.x, s.y, .199f, 0.f, 76.f + randf(i + 13 * j), 0});
                }
                auto strip = [&](float front, float back, float band) {
                    P a = at(l, v + front), b = at(r, v + front), c = at(r, v + back),
                      d = at(l, v + back);
                    pavement.push_back({a.x, a.y, b.x, b.y, c.x, c.y, band});
                    pavement.push_back({a.x, a.y, c.x, c.y, d.x, d.y, band});
                };
                strip(-.008f, .008f, 0);
                strip(-.012f, -.008f, 2);
                strip(.008f, .012f, 2);
            }
        }
    }
};

const District &district() {
    static const District instance;
    return instance;
}
