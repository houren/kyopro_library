#include <bits/stdc++.h>
using namespace std;
#include "library/graph/graph.cpp"
#include "library/tree/centroid_decomposition.cpp"

int main() {
    graph<> empty_graph(0);
    assert(empty_graph.size() == 0 && empty_graph.edge_count() == 0);
    graph<> g(3);
    int a = g.add_edge(0, 1, 7);
    int b = g.add_edge(1, 2);
    assert(a == 0 && b == 1 && g[1][0].id == a);
    long long sum = 0;
    for (auto [to, cost, id] : g[1]) sum += cost;
    assert(sum == 8);
    centroid_decomposition cd(g);
    assert(cd.parent(1) == -1 && cd.parent(0) == 1 && cd.parent(2) == 1);
    centroid_decomposition check(g, [](int c, auto branches) {
        if (c == 1) assert(branches.size() == 2 && branches[0][0].dist == 1);
    });
    g.add_directed_edge(2, 2, LLONG_MIN);
    g.add_edge(2, 2, LLONG_MAX);
    assert(g[2].size() == 4 && g[2][1].cost == LLONG_MIN);
    assert(g[2][2].cost == LLONG_MAX && g[2][3].id == 3);

    mt19937 rng(79);
    graph<int> h(12);
    vector<vector<tuple<int, int, int>>> expected(12);
    for (int i = 0; i < 500; ++i) {
        int u = rng() % 12, v = rng() % 12, w = int(rng() % 101) - 50;
        bool directed = rng() % 2;
        int id = directed ? h.add_directed_edge(u, v, w) : h.add_edge(u, v, w);
        assert(id == i && h.edge_count() == i + 1);
        expected[u].emplace_back(v, w, i);
        if (!directed) expected[v].emplace_back(u, w, i);
    }
    for (int v = 0; v < h.size(); ++v) {
        assert(h[v].size() == expected[v].size());
        int i = 0;
        for (auto [to, cost, id] : h[v]) {
            assert(make_tuple(to, cost, id) == expected[v][i]);
            ++i;
        }
    }
}
