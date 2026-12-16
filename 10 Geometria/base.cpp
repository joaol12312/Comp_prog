// -------------------------------------------------------------------------------
// 72. MODELO: GEOMETRIA BASE (Ponto, Orientação, Segmentos e Retas)
// -------------------------------------------------------------------------------
// Base obrigatória para os demais arquivos de geometria 2D.
// Inclui produto escalar/vetorial, orientação (CCW/CW), interseção e distâncias.
// Complexidade de Tempo: O(1) por operação | Espaço: O(1)

using ld = long double;

struct Point {
    ll x, y;

    Point operator+(const Point& p) const { return {x + p.x, y + p.y}; }
    Point operator-(const Point& p) const { return {x - p.x, y - p.y}; }
    Point operator*(ll k) const { return {x * k, y * k}; }

    // Produto escalar (Dot): > 0 agudo (<90°), == 0 reto (90°), < 0 obtuso (>90°)
    ll dot(const Point& p) const { return x * p.x + y * p.y; }

    // Produto vetorial (Cross): > 0 p à esquerda, == 0 colinear, < 0 p à direita
    ll cross(const Point& p) const { return x * p.y - y * p.x; }

    // Norma ao quadrado: use para comparar distâncias sem erro de sqrt()
    ll norm2() const { return x * x + y * y; }

    // Metade do plano para ordenação polar: [0°, 180°) -> 0 | [180°, 360°) -> 1
    int half() const { return (y < 0 || (y == 0 && x < 0)); }

    // Ordenação padrão por (x, y) (C++20/23)
    bool operator<(const Point& p) const { return tie(x, y) < tie(p.x, p.y); }
    bool operator==(const Point& p) const { return x == p.x && y == p.y; }
};

int sgn(ll x) { return (x > 0) - (x < 0); }

// Utilidade: indica de que lado C está ao olhar de A para B.
// Contrato: > 0 esquerda (CCW), == 0 colinear, < 0 direita (CW). O(1).
// Atenção: se |coord| <= 1e9, o resultado cabe em ll (até ~4e18).
ll orient(Point a, Point b, Point c) {
    return (b - a).cross(c - a);
}
// Retorna o menor ângulo entre os vetores u e v em radianos: [0, pi]
ld angle(Point u, Point v) {
    return atan2l(abs(u.cross(v)), u.dot(v));
}
// Retorna true se o ângulo entre (u1, v1) é MENOR que entre (u2, v2)
bool menor_angulo(Point u1, Point v1, Point u2, Point v2) {
    __int128 d1 = u1.dot(v1), c1 = abs(u1.cross(v1));
    __int128 d2 = u2.dot(v2), c2 = abs(u2.cross(v2));

    // Ângulo agudo (dot >= 0) é sempre menor que obtuso (dot < 0)
    if ((d1 >= 0) != (d2 >= 0)) return d1 >= 0;

    // Quanto maior dot / |cross|, menor o ângulo em [0, pi]
    return d1 * c2 > d2 * c1;
}
// Utilidade: verifica se o ponto P pertence ao segmento fechado AB.
// Contrato: retorna true inclusive se P == A ou P == B (funciona se A == B). O(1).
bool onSegment(Point p, Point a, Point b) {
    return orient(a, b, p) == 0 && (a - p).dot(b - p) <= 0;
}

// Utilidade: verifica se os segmentos fechados AB e CD se intersectam.
// Contrato: retorna true para cruzamento próprio, toque em ponta ou sobreposição. O(1).
bool segInter(Point a, Point b, Point c, Point d) {
    int o1 = sgn(orient(a, b, c)), o2 = sgn(orient(a, b, d));
    int o3 = sgn(orient(c, d, a)), o4 = sgn(orient(c, d, b));
    if (o1 * o2 < 0 && o3 * o4 < 0) return true;
    return onSegment(c, a, b) || onSegment(d, a, b) ||
           onSegment(a, c, d) || onSegment(b, c, d);
}

// Utilidade: calcula o ponto exato de interseção entre as retas infinitas AB e CD.
// Contrato: EXIGE que as retas não sejam paralelas -> (b - a).cross(d - c) != 0. O(1).
pair<ld, ld> lineInter(Point a, Point b, Point c, Point d) {
    ll num = (c - a).cross(d - c);
    ll den = (b - a).cross(d - c);
    ld t = (ld)num / den;
    return {a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
}

// Utilidade: menor distância do ponto P à reta infinita AB.
// Contrato: retorna em long double. Se A == B, retorna distância P até A. O(1).
ld distPointLine(Point p, Point a, Point b) {
    if (a == b) return sqrt((ld)(p - a).norm2());
    return abs((b - a).cross(p - a)) / sqrt((ld)(b - a).norm2());
}

// Utilidade: menor distância do ponto P ao segmento fechado AB.
// Contrato: trata projeções fora do segmento automaticamente. O(1).
ld distPointSeg(Point p, Point a, Point b) {
    if (a == b) return sqrt((ld)(p - a).norm2());
    if ((p - a).dot(b - a) < 0) return sqrt((ld)(p - a).norm2());
    if ((p - b).dot(a - b) < 0) return sqrt((ld)(p - b).norm2());
    return distPointLine(p, a, b);
}

// Utilidade: menor distância entre os segmentos fechados AB e CD.
// Contrato: retorna 0.0 se eles se intersectam. O(1).
ld distSegSeg(Point a, Point b, Point c, Point d) {
    if (segInter(a, b, c, d)) return 0.0L;
    return min({
        distPointSeg(a, c, d), distPointSeg(b, c, d),
        distPointSeg(c, a, b), distPointSeg(d, a, b)
    });
}
// ===============================================================================