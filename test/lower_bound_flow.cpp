#include <bits/stdc++.h>
using namespace std;
#include "library/graph/lower_bound_flow.cpp"

int main() {
    lower_bound_flow<> g(3);
    g.add_edge(0, 1, 2, 5);
    g.add_edge(1, 2, 1, 4);
    g.add_edge(0, 2, 0, 3);
    auto ans = g.flow(0, 2);
    assert(ans && ans->first == 7 && ans->second == vector<long long>({4, 4, 3}));
    assert(!g.solve());
    assert(!g.flow(0, 2, 1));
    assert(g.flow(0, 2, 2)->first == 2);
    g.add_supply(0, 2);
    g.add_demand(2, 2);
    assert(g.solve() && g.flow(0, 2)->first == 5);
    lower_bound_flow<> big(2);
    for (int i = 0; i < 2; ++i) big.add_edge(0, 1, LLONG_MIN, LLONG_MAX);
    assert(big.flow(0, 1)->first == __int128(2) * LLONG_MAX);
    assert(big.flow(0, 1, __int128(LLONG_MAX) + 1)->first == __int128(LLONG_MAX) + 1);
    assert(lower_bound_flow<>(0).solve()->empty());

    mt19937 rng(175);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 2 + rng() % 4, m = rng() % 8;
        lower_bound_flow<int> net(n);
        vector<int> balance(n);
        for (int i = 0; i < n - 1; ++i) {
            balance[i] = int(rng() % 5) - 2;
            balance.back() -= balance[i];
        }
        if (rep % 10 == 0) ++balance.back();
        for (int i = 0; i < n; ++i) net.add_supply(i, balance[i]);
        vector<array<int, 4>> edges;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n;
            int lo = int(rng() % 4) - 2, hi = lo + rng() % 3;
            edges.push_back({u, v, lo, hi});
            int id = net.add_edge(u, v, lo, hi);
            assert(id == i);
        }
        int best = -1, limit = rep % 5, limited = -1;
        bool feasible = false;
        auto dfs = [&](auto&& self, int i) -> void {
            if (i == m) {
                for (int j = 1; j + 1 < n; ++j) if (balance[j]) return;
                if (balance.front() + balance.back()) return;
                best = max(best, balance.back());
                if (balance.back() <= limit) limited = max(limited, balance.back());
                feasible |= balance.back() == 0;
                return;
            }
            auto [u, v, lo, hi] = edges[i];
            for (int f = lo; f <= hi; ++f) {
                balance[u] -= f;
                balance[v] += f;
                self(self, i + 1);
                balance[u] += f;
                balance[v] -= f;
            }
        };
        dfs(dfs, 0);
        auto check = [&](const vector<int>& f, int value) {
            auto b = balance;
            b[0] += value;
            b.back() -= value;
            assert(int(f.size()) == m);
            for (int i = 0; i < m; ++i) {
                auto [u, v, lo, hi] = edges[i];
                assert(lo <= f[i] && f[i] <= hi);
                b[u] -= f[i];
                b[v] += f[i];
            }
            assert(b == vector<int>(n));
        };
        auto a = net.solve();
        assert(bool(a) == feasible);
        if (a) check(*a, 0);
        auto b = net.flow(0, n - 1);
        assert(bool(b) == (best >= 0));
        if (b) {
            assert(b->first == best);
            check(b->second, best);
        }
        auto c = net.flow(0, n - 1, limit);
        assert(bool(c) == (limited >= 0));
        if (c) {
            assert(c->first == limited);
            check(c->second, limited);
        }
    }
}
