#pragma once

struct centroid_decomposition {
    struct node { int v, parent, dist; };
    using branch = span<const node>;

private:
    vector<int> par;

public:
    template<class G = vector<vector<int>>>
    explicit centroid_decomposition(const G& g)
        : centroid_decomposition(g, nullptr) {}

    template<class F, class G = vector<vector<int>>>
    centroid_decomposition(const G& g, F visit) {
        assert(g.size() <= INT_MAX);
        int n = g.size();
        par.assign(n, -2);
        if (!n) return;
        vector<int> prev(n), size(n), order;
        vector<pair<int, int>> pending{{0, -1}};
        vector<node> nodes;
        vector<branch> branches;
        if constexpr (!is_same_v<F, nullptr_t>) nodes.reserve(n);
        while (!pending.empty()) {
            auto [root, p] = pending.back();
            pending.pop_back();
            order.clear();
            order.push_back(root);
            prev[root] = -1;
            for (int i = 0; i < int(order.size()); ++i) {
                int v = order[i];
                size[v] = 1;
                for (int u : g[v]) {
                    if (u == prev[v] || par[u] != -2) continue;
                    prev[u] = v;
                    order.push_back(u);
                }
            }
            // 逆順で最初に過半数を含む部分木の根を選ぶ。
            int c = root;
            for (auto it = order.rbegin(); it != order.rend(); ++it) {
                int v = *it;
                if (size[v] > int(order.size()) / 2) {
                    c = v;
                    break;
                }
                size[prev[v]] += size[v];
            }
            par[c] = p;
            nodes.clear();
            branches.clear();
            for (int u : g[c]) {
                if (par[u] != -2) continue;
                pending.emplace_back(u, c);
                if constexpr (!is_same_v<F, nullptr_t>) {
                    size_t first = nodes.size();
                    nodes.push_back({u, c, 1});
                    for (size_t i = first; i < nodes.size(); ++i) {
                        auto [v, from, d] = nodes[i];
                        for (int w : g[v]) if (w != from && par[w] == -2)
                            nodes.push_back({w, v, d + 1});
                    }
                    // nodes は n 要素分を確保済みなので、他の枝を追加しても参照が保たれる。
                    branches.emplace_back(nodes.data() + first, nodes.size() - first);
                }
            }
            if constexpr (!is_same_v<F, nullptr_t>) visit(c, span<const branch>(branches));
        }
    }

    int parent(int v) const {
        assert(0 <= v && v < int(par.size()));
        return par[v];
    }
};
