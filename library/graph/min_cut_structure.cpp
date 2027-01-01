#pragma once

#include "max_flow.cpp"

struct min_cut_structure {
private:
    static constexpr int SOURCE = -1, SINK = -2, UNSEEN = -3;
    vector<int> id;
    vector<vector<int>> graph;

public:
    template<class Cap>
    min_cut_structure(const max_flow<Cap>& g, int s, int t) {
        g.check(s);
        g.check(t);
        assert(s != t);
        const auto& adj = g.adj;
        int n = adj.size();
        id.assign(n, UNSEEN);
        vector<int> q;
        auto mark = [&](int root, int label, bool reverse) {
            q.clear();
            q.push_back(root);
            id[root] = label;
            for (size_t i = 0; i < q.size(); ++i) {
                for (const auto& e : adj[q[i]]) {
                    if (id[e.to] != UNSEEN) continue;
                    if (!(reverse ? adj[e.to][e.rev].cap : e.cap)) continue;
                    id[e.to] = label;
                    q.push_back(e.to);
                }
            }
        };
        mark(s, SOURCE, false);
        assert(id[t] == UNSEEN);
        mark(t, SINK, true);

        // 固定頂点を除いた残余グラフに反復版 Kosaraju 法を適用する。
        vector<int> order, next(n);
        vector<bool> seen(n);
        for (int root = 0; root < n; ++root) {
            if (id[root] != UNSEEN || seen[root]) continue;
            q.clear();
            q.push_back(root);
            seen[root] = true;
            while (!q.empty()) {
                int u = q.back();
                if (next[u] == int(adj[u].size())) {
                    q.pop_back();
                    order.push_back(u);
                    continue;
                }
                const auto& e = adj[u][next[u]++];
                if (!e.cap || id[e.to] != UNSEEN || seen[e.to]) continue;
                seen[e.to] = true;
                q.push_back(e.to);
            }
        }
        // 逆向き探索で成分を確定すると、入辺の始点側は既に番号が付いている。
        vector<int> last;
        for (auto it = order.rbegin(); it != order.rend(); ++it) {
            if (id[*it] != UNSEEN) continue;
            int v = graph.size();
            graph.emplace_back();
            last.push_back(-1);
            mark(*it, v, true);
            for (int x : q) for (const auto& e : adj[x]) {
                int u = id[e.to];
                if (u < 0 || u == v || last[u] == v || !adj[e.to][e.rev].cap) continue;
                graph[u].push_back(v);
                last[u] = v;
            }
        }
    }

    bool unique() const { return graph.empty(); }
    bool always_source(int v) const { return component(v) == SOURCE; }
    bool always_sink(int v) const { return component(v) == SINK; }

    int component(int v) const {
        assert(0 <= v && v < int(id.size()));
        return id[v];
    }

    const vector<vector<int>>& dag() const { return graph; }

    bool implies(int u, int v) const {
        int a = component(u), b = component(v);
        if (a == b || a == SINK || b == SOURCE) return true;
        if (a == SOURCE || b == SINK || a > b) return false;
        vector<bool> reachable(b - a + 1);
        reachable[0] = true;
        for (int i = a; i < b; ++i) if (reachable[i - a])
            for (int j : graph[i]) if (j <= b) reachable[j - a] = true;
        return reachable.back();
    }
};
