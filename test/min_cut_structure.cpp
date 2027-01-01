#include <bits/stdc++.h>
using namespace std;
#include "library/graph/min_cut_structure.cpp"

int main() {
    max_flow<> g(4);
    g.add_edge(0, 1, 1);
    g.add_edge(1, 2, 1);
    g.add_edge(2, 3, 1);
    g.flow(0, 3);
    min_cut_structure cuts(g, 0, 3);
    assert(!cuts.unique());
    assert(cuts.implies(2, 1) && !cuts.implies(1, 2));

    max_flow<> fixed(4);
    fixed.add_edge(0, 1, 2);
    fixed.add_edge(1, 2, 1);
    fixed.add_edge(2, 3, 2);
    fixed.flow(0, 3);
    min_cut_structure one(fixed, 0, 3);
    assert(one.unique() && one.always_source(1) && one.always_sink(2));

    mt19937 rng(161);
    for (int rep = 0; rep < 1500; ++rep) {
        int n = 2 + rng() % 7, m = rng() % 32;
        int s = rng() % n, t = (s + 1 + rng() % (n - 1)) % n;
        max_flow<int> net(n);
        vector<int> cost(1 << n);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, c = rng() % 5;
            net.add_edge(u, v, c);
            for (int x = 0; x < (1 << n); ++x)
                if ((x >> u & 1) && !(x >> v & 1)) cost[x] += c;
        }
        int best = rep % 2 ? net.flow(s, t) : net.push_relabel(s, t);
        min_cut_structure info(net, s, t);
        vector<int> opt;
        for (int x = 0; x < (1 << n); ++x)
            if ((x >> s & 1) && !(x >> t & 1) && cost[x] == best) opt.push_back(x);
        assert(!opt.empty() && info.unique() == (opt.size() == 1));
        for (int u = 0; u < n; ++u) {
            bool source = true, sink = true;
            for (int x : opt) {
                if (x >> u & 1) sink = false;
                else source = false;
            }
            assert(info.always_source(u) == source && info.always_sink(u) == sink);
            for (int v = 0; v < n; ++v) {
                bool implies = true, same = true;
                for (int x : opt) {
                    if ((x >> u & 1) && !(x >> v & 1)) implies = false;
                    if (((x >> u) ^ (x >> v)) & 1) same = false;
                }
                assert(info.implies(u, v) == implies);
                assert((info.component(u) == info.component(v)) == same);
            }
        }
        const auto& dag = info.dag();
        for (int i = 0; i < int(dag.size()); ++i) {
            int prev = i;
            for (int j : dag[i]) {
                assert(prev < j && j < int(dag.size()));
                prev = j;
            }
        }
    }
    int n = 200000;
    max_flow<int> chain(n);
    for (int i = 1; i < n - 2; ++i) chain.add_edge(i, i + 1, 1);
    chain.flow(0, n - 1);
    min_cut_structure deep(chain, 0, n - 1);
    assert(deep.dag().size() == size_t(n - 2) && deep.implies(1, n - 2));
}
