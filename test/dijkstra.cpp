#include <bits/stdc++.h>
using namespace std;
#include "library/graph/dijkstra.cpp"

int main() {
    dijkstra<> g(4);
    g.add_edge(0, 1, 9);
    g.add_edge(0, 1, 2);
    g.add_edge(1, 2, 3);
    auto ans = g.solve(0);
    assert(ans.dist[2] == 5 && ans.path(2) == vector<int>({0, 1, 2}));
    assert(ans.edge_id[1] == 1 && !ans.reachable(3) && ans.path(3).empty());
    dijkstra<> big(3);
    big.add_edge(0, 1, LLONG_MAX);
    big.add_edge(1, 2, 1);
    big.add_edge(1, 2, 0);
    auto b = big.solve(0);
    assert(b.reachable(2) && b.dist[2] == LLONG_MAX && b.edge_id[2] == 2);

    mt19937 rng(7);
    for (int rep = 0; rep < 400; ++rep) {
        int n = 1 + rng() % 15, m = rng() % 60;
        dijkstra<int> graph(n);
        vector<array<int, 3>> edges;
        vector<vector<int>> d(n, vector<int>(n, 10000));
        for (int i = 0; i < n; ++i) d[i][i] = 0;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, c = rng() % 9;
            graph.add_edge(u, v, c);
            edges.push_back({u, v, c});
            d[u][v] = min(d[u][v], c);
        }
        for (int k = 0; k < n; ++k) for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);
        for (int s = 0; s < n; ++s) {
            auto r = graph.solve(s);
            for (int v = 0; v < n; ++v) {
                auto p = r.path(v);
                assert(r.reachable(v) == (d[s][v] < 10000));
                if (p.empty()) {
                    assert(!r.reachable(v));
                    continue;
                }
                assert(p.front() == s && p.back() == v && int(p.size()) <= n);
                int len = 0;
                for (int i = 1; i < int(p.size()); ++i) {
                    auto [a, b, c] = edges[r.edge_id[p[i]]];
                    assert(a == p[i - 1] && b == p[i]);
                    len += c;
                }
                assert(r.dist[v] == len && len == d[s][v]);
            }
        }
    }
}
