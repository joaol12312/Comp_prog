-------------------------------------------------------------------------------
71. MODELO: TRIE BINÁRIA COM REMOÇÃO (Maximum XOR Pair / Subarray - STRUCT)
-------------------------------------------------------------------------------
// Árvore de prefixos binária com suporte a inserção, remoção e consulta de XOR máximo
// e mínimo em O(MAX_BIT). Ideal para problemas dinâmicos (multiset de inteiros).
// Use MAX_BIT = 29 para int (até 10^9) ou MAX_BIT = 60 para long long (até 10^18).
// Complexidade de Tempo: O(MAX_BIT) por operação | Espaço: O(N * MAX_BIT)

struct BinaryTrie {
    vector<array<int, 2>> trie;
    vector<int> cnt; // Quantos números ativos passam por este nó
    int MAX_BIT;

    BinaryTrie(int max_bit = 29, int reserve_nodes = 0) : MAX_BIT(max_bit) {
        if (reserve_nodes > 0) {
            trie.reserve(reserve_nodes);
            cnt.reserve(reserve_nodes);
        }
        trie.push_back({-1, -1}); // Raiz no índice 0
        cnt.push_back(0);
    }

    // Insere uma ocorrência de x na Trie O(MAX_BIT)
    void insert(long long x) {
        int curr = 0;
        cnt[curr]++;
        for (int bit = MAX_BIT; bit >= 0; bit--) {
            int b = (x >> bit) & 1LL;
            if (trie[curr][b] == -1) {
                trie[curr][b] = trie.size();
                trie.push_back({-1, -1});
                cnt.push_back(0);
            }
            curr = trie[curr][b];
            cnt[curr]++;
        }
    }

    // Remove UMA ocorrência de x da Trie O(MAX_BIT)
    // Pré-condição: x deve estar presente na Trie
    void remove(long long x) {
        int curr = 0;
        cnt[curr]--;
        for (int bit = MAX_BIT; bit >= 0; bit--) {
            int b = (x >> bit) & 1LL;
            curr = trie[curr][b];
            cnt[curr]--;
        }
    }

    // Retorna o maior valor de (x ^ y) para algum y ativo na Trie O(MAX_BIT)
    // Retorna -1 se a Trie estiver vazia
    long long get_max_xor(long long x) const {
        if (cnt[0] == 0) return -1;
        int curr = 0;
        long long ans = 0;
        for (int bit = MAX_BIT; bit >= 0; bit--) {
            int b = (x >> bit) & 1LL;
            int nxt = trie[curr][1 - b];
            // Só segue pelo bit oposto se o nó existir E tiver elementos ativos (cnt > 0)
            if (nxt != -1 && cnt[nxt] > 0) {
                ans |= (1LL << bit);
                curr = nxt;
            } else {
                curr = trie[curr][b];
            }
        }
        return ans;
    }

    // Bônus: Retorna o menor valor de (x ^ y) para algum y ativo na Trie O(MAX_BIT)
    long long get_min_xor(long long x) const {
        if (cnt[0] == 0) return -1;
        int curr = 0;
        long long ans = 0;
        for (int bit = MAX_BIT; bit >= 0; bit--) {
            int b = (x >> bit) & 1LL;
            int nxt = trie[curr][b];
            // Tenta seguir pelo mesmo bit para zerar o XOR
            if (nxt != -1 && cnt[nxt] > 0) {
                curr = nxt;
            } else {
                ans |= (1LL << bit);
                curr = trie[curr][1 - b];
            }
        }
        return ans;
    }
};
===============================================================================
