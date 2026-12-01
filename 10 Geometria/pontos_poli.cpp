// -------------------------------------------------------------------------------
// 75. MODELO: PONTO EM POLÍGONO (Convexo O(log N) e Simples Qualquer O(N))
// -------------------------------------------------------------------------------
// Verifica pertinência de um ponto em polígonos convexos (busca binária)
// ou côncavos/simples quaisquer (Ray Casting).
// Complexidade de Tempo: Convexo O(log N) | Simples O(N)

// Utilidade: testa se o ponto A está dentro (ou na borda) de um polígono CONVEXO.
// Contrato: EXIGE polígono estritamente convexo em ordem ANTI-HORÁRIA (CCW),
//           com n >= 3 e sem 3 vértices colineares (se tiver dúvida, rode convexHull).
//           Retorna true se dentro ou na borda. O(log N).
bool inConvex(const vector<Point>& p, Point a) {
    int n = p.size();
    if (orient(p[0], p[1], a) < 0 || orient(p[0], p[n - 1], a) > 0)
        return false;
    int l = 1, r = n - 1;
    while (r - l > 1) {
        int mid = (l + r) / 2;
        if (orient(p[0], p[mid], a) >= 0) l = mid;
        else r = mid;
    }
    return orient(p[l], p[l + 1], a) >= 0;
}

// Utilidade: testa se o ponto P está em QUALQUER polígono simples (convexo ou côncavo).
// Contrato: vértices em ordem (CW ou CCW).
//           Retorna: 0 = fora | 1 = estritamente dentro | 2 = na borda. O(N).
int inPolygon(const vector<Point>& poly, Point p) {
    int n = poly.size();
    bool inside = false;
    FOR(i, 0, n) {
        Point a = poly[i], b = poly[(i + 1) % n];
        if (onSegment(p, a, b)) return 2;
        if (a.y > b.y) swap(a, b);
        if (a.y <= p.y && p.y < b.y && orient(a, b, p) > 0)
            inside = !inside;
    }
    return inside ? 1 : 0;
}
// ===============================================================================