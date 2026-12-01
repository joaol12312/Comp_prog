// -------------------------------------------------------------------------------
// 76. MODELO: CONVEX HULL (Monotone Chain / Andrew's Algorithm)
// -------------------------------------------------------------------------------
// Constrói o fecho convexo de um conjunto de pontos em ordem ANTI-HORÁRIA (CCW).
// Complexidade de Tempo: O(N log N) | Espaço: O(N)

// Utilidade: constrói o fecho convexo de um conjunto de pontos.
// Contrato: remove duplicatas automaticamente. Retorna vértices em ordem ANTI-HORÁRIA (CCW).
//           include_collinear = false -> descarta pontos intermediários nas arestas (padrão).
//           include_collinear = true  -> mantém pontos colineares na borda.
//           Complexidade: O(N log N).
vector<Point> convexHull(vector<Point> pts, bool include_collinear = false) {
    sort(all(pts));
    pts.erase(unique(all(pts)), pts.end());
    int n = pts.size();
    if (n <= 1) return pts;

    auto bad = [&](Point a, Point b, Point c) {
        ll o = orient(a, b, c);
        return include_collinear ? (o < 0) : (o <= 0);
    };

    vector<Point> lower, upper;
    for (const auto& p : pts) {
        while (lower.size() >= 2 && bad(lower[lower.size() - 2], lower.back(), p))
            lower.pop_back();
        lower.pb(p);
    }
    if (include_collinear && (int)lower.size() == n) return lower;

    FORr(i, n - 1, 0) {
        const auto& p = pts[i];
        while (upper.size() >= 2 && bad(upper[upper.size() - 2], upper.back(), p))
            upper.pop_back();
        upper.pb(p);
    }

    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), all(upper));
    return lower;
}
// ===============================================================================