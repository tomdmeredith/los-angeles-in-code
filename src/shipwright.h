// Surface numbers are source finishes. The grain and pressed ribs are
// evaluated in each part's own space, including when placed on the chart.
Mat finish(Mat m, float id) {
    m.k = id;
    return m;
}
const Mat enamel = {{.034, .139, .207}, .35, .389, 0, 201},
          plimsoll = {{.87, .719, .396}, .23, .32, 0, 202},
          bottom = {{.571, .072, .025}, .21, .462, 0, 203},
          redLead = {{.773, .193, .046}, .53, .349, 0, 204},
          running = {{1., .534, .144}, .19, .233, 1.85}, gasket = {{.018, .024, .037}, .38, .37};
void stamp(P p, P dir, P up, float w, float h, Mat m) {
    dir *= w * .5;
    up *= h * .5;
    quad(p - dir - up, p + dir - up, p + dir + up, p - dir + up, m);
}
