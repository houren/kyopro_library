#include <bits/stdc++.h>
using namespace std;
#include "library/graph/gomory_hu_tree.cpp"

int main() {
    gomory_hu_tree<> g(4);
    g.add_edge(0, 1, 5);
    g.add_edge(1, 2, 3);
    g.add_edge(0, 2, 2);
    g.add_edge(2, 3, 4);
    g.build();
    assert(g.min_cut(0, 1) == 7);
    assert(g.min_cut(0, 3) == 4);

    for (int n : {0, 1}) {
        gomory_hu_tree<> empty(n);
        empty.build();
        assert(empty.edges().empty());
    }
    gomory_hu_tree<unsigned long long> big(3);
    big.add_edge(0, 1, ULLONG_MAX);
    big.build();
    assert(big.min_cut(1, 0) == ULLONG_MAX && big.min_cut(0, 2) == 0);

    mt19937 rng(370);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 2 + rng() % 8, m = rng() % 40;
        gomory_hu_tree<int> tree(n);
        vector<int> cuts(1 << n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, c = rng() % 11;
            tree.add_edge(u, v, c);
            for (int s = 0; s < (1 << n); ++s)
                if (((s >> u) ^ (s >> v)) & 1) cuts[s] += c;
        }
        tree.build();
        for (int i = 0; i < n; ++i) for (int j = i + 1; j < n; ++j) {
            int best = INT_MAX;
            for (int s = 0; s < (1 << n); ++s)
                if (((s >> i) ^ (s >> j)) & 1) best = min(best, cuts[s]);
            assert(tree.min_cut(i, j) == best && tree.min_cut(j, i) == best);
        }
        auto edges = tree.edges();
        assert(int(edges.size()) == n - 1);
        for (auto [u, v, value] : edges) {
            int side = 1 << u;
            for (int step = 0; step < n; ++step) {
                for (auto [a, b, c] : edges) {
                    if (a == u && b == v) continue;
                    int both = (1 << a) | (1 << b);
                    if (side & both) side |= both;
                }
            }
            assert(!(side >> v & 1));
            assert(cuts[side] == value && value == tree.min_cut(u, v));
        }
    }
}
