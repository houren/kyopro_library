#pragma once

namespace tree_detail {
template<class Edge, class S, class Merge, class To, class Lift>
vector<S> aggregate(const vector<vector<Edge>>& g, S id, Merge& merge, To to, Lift lift) {
    assert(g.size() <= INT_MAX);
    int n = g.size();
    if (!n) return {};
    vector<int> parent(n, -1), order;
    order.reserve(n);
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
        int v = order[i];
        for (const auto& e : g[v]) {
            int u = to(e);
            if (u == parent[v]) continue;
            assert(0 < u && u < n && parent[u] == -1);
            parent[u] = v;
            order.push_back(u);
        }
    }
    assert((int)order.size() == n);
    vector<S> down(n, id), ans(n, id), prefix;
    for (int i = n - 1; i >= 0; --i) {
        int v = order[i];
        S acc = id;
        for (const auto& e : g[v]) {
            int u = to(e);
            if (u == parent[v]) continue;
            // 受け取る側の隣接リストで辺番号を決める。
            down[u] = lift(down[u], u, v, e);
            if (v != 0) acc = merge(acc, down[u]);
        }
        down[v] = move(acc);
    }
    for (int v : order) {
        // 親から受けた集約値にも、隣接リスト上の位置で辺の処理を適用する。
        auto incoming = [&](int u) -> S {
            return u == parent[v] ? ans[v] : down[u];
        };
        prefix.clear();
        prefix.push_back(id);
        for (const auto& e : g[v]) {
            int u = to(e);
            if (u == parent[v]) ans[v] = lift(ans[v], u, v, e);
            prefix.push_back(merge(prefix.back(), incoming(u)));
        }
        S suffix = id;
        for (int j = (int)g[v].size() - 1; j >= 0; --j) {
            int u = to(g[v][j]);
            if (u != parent[v]) ans[u] = merge(prefix[j], suffix);
            suffix = merge(incoming(u), suffix);
        }
        ans[v] = move(prefix.back());
    }
    return ans;
}
}

template<class S, class Merge, class Lift>
vector<S> rerooting(const vector<vector<int>>& g, S id, Merge merge, Lift lift) {
    return tree_detail::aggregate(g, id, merge, [](int u) { return u; },
        [&](const S& x, int from, int to, int) { return lift(x, from, to); });
}

template<class S, class Merge, class PutEdge, class PutVertex>
auto rerooting(const vector<vector<pair<int, int>>>& g, S id, Merge merge,
               PutEdge put_edge, PutVertex put_vertex) {
    auto sums = tree_detail::aggregate(g, id, merge, [](auto e) { return e.first; },
        [&](const S& x, int from, int, auto e) { return put_edge(put_vertex(x, from), e.second); });
    using V = decay_t<decltype(put_vertex(id, 0))>;
    vector<V> ans;
    ans.reserve(g.size());
    for (int v = 0; v < int(g.size()); ++v) ans.push_back(put_vertex(sums[v], v));
    return ans;
}
