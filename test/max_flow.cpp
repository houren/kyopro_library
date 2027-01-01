#include <bits/stdc++.h>
using namespace std;
#include "library/graph/max_flow.cpp"

int main() {
    max_flow<> g(3);
    int id = g.add_edge(0, 1, 5'000'000'000LL);
    g.add_edge(1, 2, 6'000'000'000LL);
    auto f = g.flow(0, 2);
    assert(f == 5'000'000'000LL && g.get_edge(id) == f);
    assert(!g.min_cut(0)[1]);
    max_flow<> big(2);
    big.add_edge(0, 1, LLONG_MAX);
    f = big.flow(0, 1);
    assert(f == LLONG_MAX);
    mt19937 rng(720);
    for (int rep = 0; rep < 2000; ++rep) {
        int n = 2 + rng() % 7, m = rng() % 36;
        max_flow<int> net(n);
        vector<array<int, 3>> es;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, cap = rng() % 11;
            es.push_back({u, v, cap});
            int idx = net.add_edge(u, v, cap);
            assert(idx == i);
        }
        int best = INT_MAX;
        for (int mask = 1; mask < (1 << (n - 1)); mask += 2) {
            int sum = 0;
            for (auto [u, v, cap] : es)
                if ((mask >> u & 1) && !(mask >> v & 1)) sum += cap;
            best = min(best, sum);
        }
        int limit = rng() % 15;
        int first = net.flow(0, n - 1, limit);
        int rest = net.flow(0, n - 1);
        assert(first == min(limit, best) && first + rest == best);
        auto cut = net.min_cut(0);
        assert(cut[0] && !cut[n - 1]);
        auto flows = net.edges();
        vector<int> balance(n);
        int sum = 0;
        for (int i = 0; i < m; ++i) {
            auto [u, v, cap] = es[i];
            if (cut[u] && !cut[v]) sum += cap;
            assert(0 <= flows[i] && flows[i] <= cap);
            balance[u] -= flows[i];
            balance[v] += flows[i];
        }
        assert(sum == best && balance.front() == -best && balance.back() == best);
        for (int i = 1; i < n - 1; ++i) assert(balance[i] == 0);
    }
    max_flow<int> chain(200000);
    for (int i = 1; i < 200000; ++i) chain.add_edge(i - 1, i, 1);
    int res = chain.flow(0, 199999);
    assert(res == 1);
}
