#pragma once

#include "max_flow.cpp"

template<class T = long long>
struct bipartite_min_cover {
private:
    vector<T> weights;
    vector<vector<int>> adj;

public:
    explicit bipartite_min_cover(int n = 0) {
        assert(0 <= n && n <= INT_MAX - 2);
        weights.assign(n, 1);
        adj.resize(n);
    }

    explicit bipartite_min_cover(vector<T> w) : weights(move(w)), adj(weights.size()) {
        assert(weights.size() <= INT_MAX - 2);
    }

    void add_edge(int u, int v) {
        assert(0 <= u && u < (int)adj.size() && 0 <= v && v < (int)adj.size());
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    pair<T, vector<bool>> solve() const {
        int n = adj.size();
        vector<int> color(n, -1), q;
        for (int i = 0; i < n; ++i) {
            if (color[i] >= 0) continue;
            color[i] = 0;
            q.clear();
            q.push_back(i);
            for (size_t j = 0; j < q.size(); ++j) {
                int u = q[j];
                for (int v : adj[u]) {
                    if (color[v] < 0) {
                        color[v] = color[u] ^ 1;
                        q.push_back(v);
                    }
                    assert(color[u] != color[v]);
                }
            }
        }
        T inf = 1;
        for (T w : weights) {
            assert(w >= 0 && w <= numeric_limits<T>::max() - inf);
            inf += w;
        }
        max_flow<T> g(n + 2);
        for (int u = 0; u < n; ++u) {
            if (color[u]) g.add_edge(u, n + 1, weights[u]);
            else {
                g.add_edge(n, u, weights[u]);
                for (int v : adj[u]) g.add_edge(u, v, inf);
            }
        }
        T value = g.flow(n, n + 1);
        auto cover = g.min_cut(n);
        cover.resize(n);
        for (int i = 0; i < n; ++i) cover[i] = (cover[i] == color[i]);
        return {value, move(cover)};
    }
};
