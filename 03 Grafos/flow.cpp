// -------------------------------------------------------------------------------
// MODELO: DINIC (Fluxo Máximo / Maximum Flow)
// -------------------------------------------------------------------------------
// Encontra o fluxo máximo entre uma origem 's' (source) e um destino 't' (sink).
// Divide a busca em fases: usa BFS para montar um Grafo de Níveis e DFS com
// ponteiro atual (ptr) para empurrar o fluxo bloqueante em caminhos mínimos.
// Complexidade de Tempo: O(V^2 * E) geral | O(E * sqrt(V)) em redes unitárias
// Complexidade de Espaço: O(V + E)

struct Dinic {
    struct Edge {
        int to;   // vértice de destino
        int rev;  // índice da aresta reversa na lista adj[to]
        ll cap;   // capacidade original (0 se for aresta reversa)
        ll flow;  // fluxo atual passando pela aresta
    };

    int n, s, t;
    vector<vector<Edge>> adj;
    vector<int> level, ptr;

    // Inicializa a estrutura para vértices de 0 até n - 1
    // Dica: para grafos 1-indexados (1..N), instancie com Dinic(N + 1, s, t)
    Dinic(int n, int s, int t) : n(n), s(s), t(t), adj(n), level(n), ptr(n) {}

    // Adiciona aresta direcionada u -> v com capacidade 'cap'
    void add_edge(int u, int v, ll cap) {
        Edge forward = {v, (int)adj[v].size(), cap, 0};
        Edge backward = {u, (int)adj[u].size(), 0, 0}; // reversa começa com cap = 0
        adj[u].pb(forward);
        adj[v].pb(backward);
    }

    // Constrói o Grafo de Níveis (distância mínima em arestas a partir de 's')
    bool bfs() {
        fill(all(level), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (auto& edge : adj[u]) {
                if (edge.cap - edge.flow > 0 && level[edge.to] == -1) {
                    level[edge.to] = level[u] + 1;
                    q.push(edge.to);
                }
            }
        }
        return level[t] != -1;
    }

    // Empurra fluxo respeitando estritamente level[u] + 1 == level[v]
    ll dfs(int u, ll pushed) {
        if (pushed == 0) return 0;
        if (u == t) return pushed;

        for (int& cid = ptr[u]; cid < (int)adj[u].size(); cid++) {
            auto& edge = adj[u][cid];
            int v = edge.to;

            if (level[u] + 1 != level[v] || edge.cap - edge.flow == 0) continue;

            ll tr = dfs(v, min(pushed, edge.cap - edge.flow));
            if (tr == 0) continue;

            edge.flow += tr;             // adiciona fluxo na aresta direta
            adj[v][edge.rev].flow -= tr; // libera saldo na aresta reversa
            return tr;
        }
        return 0;
    }

    // Retorna o fluxo máximo total de 's' até 't'
    ll max_flow() {
        ll total_flow = 0;
        while (bfs()) {
            fill(all(ptr), 0);
            while (ll pushed = dfs(s, LINF)) {
                total_flow += pushed;
            }
        }
        return total_flow;
    }
};
// ===============================================================================
// -------------------------------------------------------------------------------
// 78. MODELO: MIN-COST MAX-FLOW (MCMF com SPFA)
// -------------------------------------------------------------------------------
// Encontra o fluxo máximo de S até T com o menor custo total possível,
// empurrando fluxo sucessivamente pelo caminho residual mais barato via SPFA.
// Complexidade de Tempo: O(F * V * E) pior caso (rápido para N <= 500) | Espaço: O(V + E)

struct MCMF {
    struct Edge {
        int to;       // vértice de destino
        int rev;      // índice da aresta reversa em adj[to]
        ll cap;       // capacidade original
        ll flow;      // fluxo atual
        ll cost;      // custo por unidade de fluxo
    };

    int n, s, t;
    vector<vector<Edge>> adj;
    vector<ll> dist;
    vector<int> parent_v, parent_e;
    vector<bool> in_queue;

    MCMF(int n, int s, int t)
        : n(n), s(s), t(t), adj(n), dist(n), parent_v(n), parent_e(n), in_queue(n) {}

    // Adiciona aresta u -> v com capacidade cap e custo unitário cost
    void add_edge(int u, int v, ll cap, ll cost) {
        Edge forward = {v, (int)adj[v].size(), cap, 0, cost};
        Edge backward = {u, (int)adj[u].size(), 0, 0, -cost}; // reversa devolve o custo
        adj[u].pb(forward);
        adj[v].pb(backward);
    }

    // Encontra o caminho de menor custo de s até t usando SPFA
    bool spfa() {
        fill(all(dist), LINF);
        fill(all(parent_v), -1);
        fill(all(parent_e), -1);
        fill(all(in_queue), false);

        dist[s] = 0;
        queue<int> q;
        q.push(s);
        in_queue[s] = true;

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            in_queue[u] = false;

            FOR(i, 0, (int)adj[u].size()) {
                auto& edge = adj[u][i];
                if (edge.cap - edge.flow > 0 && dist[u] + edge.cost < dist[edge.to]) {
                    dist[edge.to] = dist[u] + edge.cost;
                    parent_v[edge.to] = u;
                    parent_e[edge.to] = i;

                    if (!in_queue[edge.to]) {
                        q.push(edge.to);
                        in_queue[edge.to] = true;
                    }
                }
            }
        }
        return dist[t] != LINF;
    }

    // Retorna par {fluxo_maximo, custo_minimo}
    pair<ll, ll> min_cost_max_flow() {
        ll max_flow = 0;
        ll min_cost = 0;

        while (spfa()) {
            ll push = LINF;
            int cur = t;
            while (cur != s) {
                int p = parent_v[cur];
                int idx = parent_e[cur];
                push = min(push, adj[p][idx].cap - adj[p][idx].flow);
                cur = p;
            }

            cur = t;
            while (cur != s) {
                int p = parent_v[cur];
                int idx = parent_e[cur];
                int rev_idx = adj[p][idx].rev;

                adj[p][idx].flow += push;
                adj[cur][rev_idx].flow -= push;
                cur = p;
            }

            max_flow += push;
            min_cost += push * dist[t];
        }

        return {max_flow, min_cost};
    }
};
// ===============================================================================