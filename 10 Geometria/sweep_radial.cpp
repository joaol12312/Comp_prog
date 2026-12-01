// -------------------------------------------------------------------------------
// 73. MODELO: SWEEP RADIAL (Ordenação Polar sem atan2)
// -------------------------------------------------------------------------------
// Comparador para ordenar vetores/pontos em sentido anti-horário ao redor
// da origem (0, 0) em [0°, 360°), evitando erros de precisão de ponto flutuante.
// Complexidade de Tempo: O(N log N) | Espaço: O(1)

// Utilidade: comparador para ordenar vetores/pontos em sentido anti-horário
//            ao redor da origem (0, 0), começando do eixo +X [0°, 360°).
// Contrato: passe em sort(all(v), cmp_ang). Empates de ângulo
//           são desempatados por menor distância à origem. Evite incluir (0,0).
//           Para girar em torno de um pivô O, subtraia O antes de comparar.
bool cmp_ang(Point p, Point q) {
    if (p.half() != q.half()) return p.half() < q.half();
    ll cr = p.cross(q);
    if (cr != 0) return cr > 0;
    return p.norm2() < q.norm2();
}
// ===============================================================================