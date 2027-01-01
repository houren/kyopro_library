#pragma once

#include "pseudoflow.cpp"

template<class Cap = long long>
struct gomory_hu_tree {
private:
    int n;
    vector<tuple<int, int, Cap>> input;
    vector<int> depth;
    vector<vector<int>> up;
    vector<vector<Cap>> low;

    void check(int v) const { assert(0 <= v && v < n); }

public:
    explicit gomory_hu_tree(int n) : n(n) { assert(n >= 0); }

    void add_edge(int u, int v, Cap cap) {
        check(u);
        check(v);
        assert(up.empty() && cap >= 0);
        if (u != v && cap) input.emplace_back(u, v, cap);
    }

    void build() {
        assert(up.empty());
        int levels = max(1, int(bit_width(unsigned(n))));
        up.assign(levels, vector<int>(n));
        low.assign(levels, vector<Cap>(n, numeric_limits<Cap>::max()));
        auto& parent = up[0];
        auto& weight = low[0];
        for (int s = 1; s < n; ++s) {
            int t = parent[s];
            pseudoflow<Cap> g(n, s, t);
            for (auto [u, v, c] : input) {
                g.add_edge(u, v, c);
                g.add_edge(v, u, c);
            }
            auto [value, side] = g.solve();
            // 辺を除いた分割も最小カットになるよう、処理済みの子も付け替える。
            for (int v = 1; v < n; ++v)
                if (v != s && parent[v] == t && side[v]) parent[v] = s;
            if (side[parent[t]]) {
                parent[s] = parent[t];
                parent[t] = s;
                weight[s] = weight[t];
                weight[t] = value;
            } else weight[s] = value;
        }
        depth.assign(n, -1);
        if (n) depth[0] = 0;
        vector<int> path;
        for (int v = 1; v < n; ++v) {
            for (int u = v; depth[u] < 0; u = parent[u]) path.push_back(u);
            while (!path.empty()) {
                int u = path.back();
                path.pop_back();
                depth[u] = depth[parent[u]] + 1;
            }
        }
        for (int k = 1; k < levels; ++k) {
            for (int v = 0; v < n; ++v) {
                int u = up[k - 1][v];
                up[k][v] = up[k - 1][u];
                low[k][v] = min(low[k - 1][v], low[k - 1][u]);
            }
        }
    }

    vector<tuple<int, int, Cap>> edges() const {
        assert(!up.empty());
        vector<tuple<int, int, Cap>> tree;
        for (int v = 1; v < n; ++v) tree.emplace_back(v, up[0][v], low[0][v]);
        return tree;
    }

    Cap min_cut(int u, int v) const {
        check(u);
        check(v);
        assert(!up.empty() && u != v);
        if (depth[u] < depth[v]) swap(u, v);
        Cap ans = numeric_limits<Cap>::max();
        auto lift = [&](int& x, int k) {
            ans = min(ans, low[k][x]);
            x = up[k][x];
        };
        for (int k = int(up.size()) - 1; k >= 0; --k)
            if ((depth[u] - depth[v]) >> k & 1) lift(u, k);
        if (u == v) return ans;
        for (int k = int(up.size()) - 1; k >= 0; --k)
            if (up[k][u] != up[k][v]) {
                lift(u, k);
                lift(v, k);
            }
        return min({ans, low[0][u], low[0][v]});
    }
};
