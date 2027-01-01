#include <bits/stdc++.h>
using namespace std;
#include "library/graph/bipartite_min_cover.cpp"

int main() {
    bipartite_min_cover<> g(vector<long long>{2, 5, 1});
    g.add_edge(0, 1);
    g.add_edge(1, 2);
    auto [cost, chosen] = g.solve();
    assert(cost == 3 && chosen[0] && chosen[2]);
    bipartite_min_cover<> empty;
    assert(empty.solve().second.empty());
    bipartite_min_cover<> unweighted(4);
    unweighted.add_edge(2, 0);
    unweighted.add_edge(2, 0);
    unweighted.add_edge(1, 3);
    assert(unweighted.solve().first == 2);
    mt19937 rng(78);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 1 + rng() % 10;
        vector<int> w(n), side(n);
        for (int& x : w) x = rng() % 9;
        for (int& x : side) x = rng() % 2;
        bipartite_min_cover<int> model(w);
        vector<pair<int,int>> edges;
        for (int i = 0; i < 20; ++i) {
            int u = rng() % n, v = rng() % n;
            if (side[u] == side[v]) continue;
            edges.emplace_back(u, v);
            model.add_edge(u, v);
        }
        auto [answer, cover] = model.solve();
        int value = 0;
        for (int i = 0; i < n; ++i) if (cover[i]) value += w[i];
        assert(answer == value);
        for (auto [u,v] : edges) assert(cover[u] || cover[v]);
        int best = INT_MAX;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool valid = true;
            for (auto [u,v] : edges) valid &= ((mask >> u | mask >> v) & 1);
            if (!valid) continue;
            int sum = 0;
            for (int i = 0; i < n; ++i) if (mask >> i & 1) sum += w[i];
            best = min(best, sum);
        }
        assert(best == answer);
    }
}
