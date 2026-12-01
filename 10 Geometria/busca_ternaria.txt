// -------------------------------------------------------------------------------
// 77. MODELO: BUSCA TERNÁRIA CONTÍNUA (Otimização de Funções Unimodais)
// -------------------------------------------------------------------------------
// Otimização em intervalos contínuos para funções convexas/côncavas.
// Complexidade de Tempo: O(iters * custo(f)) | Espaço: O(1)

using ld = long double;

// Utilidade: encontra o ponto x em [l, r] que MINIMIZA uma função unimodal f(x).
// Contrato: f deve ser unimodal (só cai e depois só sobe) em [l, r].
//           Para MAXIMIZAR, passe [&](ld x){ return -f(x); } ou inverta '<' para '>'.
//           Retorna o argumento x ótimo (chame f(x) para obter o valor). O(iters * custo(f)).
template <typename F>
ld ternarySearchMin(ld l, ld r, F f, int iters = 100) {
    FOR(i, 0, iters) {
        ld m1 = l + (r - l) / 3.0L;
        ld m2 = r - (r - l) / 3.0L;
        if (f(m1) < f(m2)) r = m2;
        else l = m1;
    }
    return (l + r) / 2.0L;
}
// ===============================================================================