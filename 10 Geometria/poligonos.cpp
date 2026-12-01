// -------------------------------------------------------------------------------
// 74. MODELO: POLÍGONOS (Área Shoelace, Sub-polígono O(1) e Teorema de Pick)
// -------------------------------------------------------------------------------
// Calcula área de polígonos simples (CW ou CCW), responde área de cortes (l, r)
// em O(1) com prefix sum e conta pontos inteiros internos e na borda (Pick).
// Complexidade de Tempo: Shoelace O(N) | Query O(1) | Pick O(N log(coord))

// Utilidade: calcula o DOBRO da área com sinal de um polígono simples (Shoelace).
// Contrato: vértices devem estar em ordem (CW ou CCW).
//           Retorno > 0 se CCW, < 0 se CW. Use abs() para área sem sinal. O(N).
// Atenção: se N * coord^2 puder passar de 9e18, acumule em __int128.
ll signedArea2(const vector<Point>& poly) {
    ll ans = 0;
    int n = poly.size();
    FOR(i, 0, n) ans += poly[i].cross(poly[(i + 1) % n]);
    return ans;
}

ll area2(const vector<Point>& poly) { return abs(signedArea2(poly)); }

// Utilidade: responde o DOBRO da área do sub-polígono formado pelo corte (l, r) em O(1).
// Contrato: passe o polígono em ordem (CW ou CCW). Suporta l > r (dá a volta no polígono).
//           Build O(N), query O(1).
struct ShoelacePS {
    int n;
    vector<Point> poly;
    vector<ll> ps;

    ShoelacePS(const vector<Point>& p) : n(p.size()), poly(p), ps(n + 1, 0) {
        FOR(i, 0, n) ps[i + 1] = ps[i] + poly[i].cross(poly[(i + 1) % n]);
    }

    ll query(int l, int r) const {
        ll val = (l <= r) ? (ps[r] - ps[l]) : (ps[n] - ps[l] + ps[r]);
        return abs(val + poly[r].cross(poly[l]));
    }
};

// Utilidade: Teorema de Pick — conta pontos inteiros dentro e na borda do polígono.
// Contrato: polígono simples com vértices inteiros em ordem (CW ou CCW).
//           Retorna {pontos_estritamente_dentro, pontos_na_borda}. O(N log(coord)).
pair<ll, ll> pickTheorem(const vector<Point>& poly) {
    ll a2 = area2(poly);
    ll boundary = 0;
    int n = poly.size();
    FOR(i, 0, n) {
        Point d = poly[(i + 1) % n] - poly[i];
        boundary += gcd(abs(d.x), abs(d.y));
    }
    ll inside = (a2 - boundary + 2) / 2;
    return {inside, boundary};
}
// ===============================================================================