// Width limits in the local axes of each model. Site centres, vertical travel
// and time stay fixed. Measured over the deployed and folded silhouettes.
P lease(P p) {
    auto here = [&](float x, float y) { return hypotf(p.x - x, p.y - y) < .00002f; };
    if (here(12.876, -5.5349))
        return {.752, .921, 1}; // Wilshire Grand beside Figueroa
    if (here(12.9833, -5.4616))
        return {.565, .874, 1};
    if (here(13.1991, -5.3784))
        return {.973, .896, 1};
    if (here(13.28563, -5.26406))
        return {.777, .777, 1}; // round Bonaventure drums
    if (here(13.4399, -5.4305))
        return {.928, .928, 1}; // round lantern
    if (here(13.5388, -5.1478))
        return {.692, .856, 1};
    if (here(13.5491, -5.5419))
        return {.619, .903, 1};
    if (here(13.6224, -5.0895))
        return {.621, .803, 1};
    if (here(13.7184, -5.3621))
        return {.943, .756, 1};
    return {1, 1, 1};
}
