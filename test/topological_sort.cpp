#include <bits/stdc++.h>
using namespace std;
#include "library/graph/topological_sort.cpp"

int main() {
    vector<vector<int>> g{{2}, {2}, {}};
    auto order = topological_sort(g);
    assert(order && order->back() == 2);
    assert(topological_sort({})->empty());
    assert(!topological_sort({{0}}));
    assert(!topological_sort({{}, {2}, {1}}));
    assert(topological_sort({{1, 1}, {}}).value() == vector<int>({0, 1}));
    mt19937 rng(123);
    for (int t = 0; t < 1500; ++t) {
        int n = 1 + rng() % 12;
        vector<vector<int>> adj(n);
        vector reach(n, vector<bool>(n));
        for (int i = 0, m = rng() % (3 * n); i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            adj[u].push_back(v);
            reach[u][v] = true;
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (reach[i][k] && reach[k][j]) reach[i][j] = true;
        bool cycle = false;
        for (int i = 0; i < n; ++i) cycle |= reach[i][i];
        auto result = topological_sort(adj);
        assert(result.has_value() == !cycle);
        if (cycle) continue;
        assert((int)result->size() == n);
        vector<int> pos(n, -1);
        for (int i = 0; i < n; ++i) {
            int v = (*result)[i];
            assert(0 <= v && v < n && pos[v] == -1);
            pos[v] = i;
        }
        for (int i = 0; i < n; ++i)
            for (int j : adj[i]) assert(pos[i] < pos[j]);
    }
}
