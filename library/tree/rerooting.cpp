#pragma once

template<class S, class Merge, class Lift>
vector<S> rerooting(const vector<vector<int>>& g, S id, Merge merge, Lift lift) {
    assert(g.size() <= INT_MAX);
    int n = g.size();
    if (!n) return {};
    vector<int> parent(n, -1), order;
    order.reserve(n);
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
        int v = order[i];
        for (int u : g[v]) {
            if (u == parent[v]) continue;
            assert(0 < u && u < n && parent[u] == -1);
            parent[u] = v;
            order.push_back(u);
        }
    }
    assert((int)order.size() == n);
    vector<S> down(n, id), ans(n, id), prefix;
    for (int i = n - 1; i > 0; --i) {
        int v = order[i];
        S acc = id;
        for (int u : g[v])
            if (u != parent[v]) acc = merge(acc, down[u]);
        down[v] = lift(acc, v, parent[v]);
    }
    for (int v : order) {
        // 処理前の ans[v] は親からの寄与。親も隣接リスト上の位置で合成する。
        auto incoming = [&](int u) -> S {
            return u == parent[v] ? ans[v] : down[u];
        };
        prefix.clear();
        prefix.push_back(id);
        for (int u : g[v]) prefix.push_back(merge(prefix.back(), incoming(u)));
        S suffix = id;
        for (int j = (int)g[v].size() - 1; j >= 0; --j) {
            int u = g[v][j];
            if (u != parent[v]) ans[u] = lift(merge(prefix[j], suffix), v, u);
            suffix = merge(incoming(u), suffix);
        }
        ans[v] = move(prefix.back());
    }
    return ans;
}
