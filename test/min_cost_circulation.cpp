#include <bits/stdc++.h>
using namespace std;
#include "library/graph/min_cost_circulation.cpp"

// ABC397 G の最短距離を d 以上にできるか。
bool possible(int n, const vector<pair<int, int>>& edges, int k, int d) {
    min_cost_circulation<> net(n);
    int limit = int(edges.size()) + 1;
    for (auto [u, v] : edges) {
        net.add_edge(u, v, 0, 1, 0);
        net.add_edge(u, v, 0, limit, 1);
    }
    net.add_edge(n - 1, 0, 0, limit, -d);
    return -net.solve()->cost <= k;
}

int main() {
    min_cost_circulation<> paths(2);
    paths.add_edge(0, 1, 5, 4);
    paths.add_edge(0, 1, 3, 1);
    auto limited = paths.flow(0, 1, 5);
    assert(limited && limited->value == 5 && limited->cost == 11);
    assert(limited->flow == vector<long long>({2, 3}));
    auto full = paths.flow(0, 1);
    assert(full && full->value == 8 && full->cost == 23);
    assert(paths.flow(0, 1, 10)->value == 8);

    min_cost_circulation<> bounded(2);
    bounded.add_edge(0, 1, 3, 7, 2);
    assert(!bounded.flow(0, 1, 2));
    bounded.add_supply(0, 1);
    bounded.add_demand(1, 1);
    auto extra = bounded.flow(0, 1, 2);
    assert(extra && extra->value == 2 && extra->cost == 6);

    min_cost_circulation<> g(3);
    g.add_edge(0, 1, 0, 10, -5);
    g.add_edge(1, 2, 0, 10, 1);
    g.add_edge(2, 0, 0, 10, 1);
    auto a = g.solve();
    assert(a && a->cost == -30 && a->flow == vector<long long>({10, 10, 10}));
    auto zero = g.flow(0, 2, 0);
    assert(zero && zero->value == 0 && zero->cost == -30);

    min_cost_circulation<> h(3);
    h.add_supply(0, 5);
    h.add_demand(2, 5);
    h.add_edge(0, 1, 0, 5, 1);
    h.add_edge(1, 2, 0, 3, 1);
    assert(!h.solve());
    h.add_edge(0, 2, 1, 5, 4);
    auto b = h.solve();
    assert(b && b->cost == 14 && b->flow == vector<long long>({3, 3, 2}));

    static_assert(is_same_v<decltype(a->cost), long long>);
    static_assert(is_same_v<decltype(full->value), long long>);
    static_assert(is_same_v<decltype(full->potential), vector<long long>>);
    min_cost_circulation<> boundary(1);
    boundary.add_edge(0, 0, 1, 1, LLONG_MAX);
    assert(boundary.solve()->cost == LLONG_MAX);
    boundary.add_edge(0, 0, 1, 1, 1);
    bool overflow = false;
    try { boundary.solve(); } catch (const overflow_error&) { overflow = true; }
    assert(overflow);
    min_cost_circulation<> product(1);
    product.add_edge(0, 0, 2, 2, LLONG_MIN);
    overflow = false;
    try { product.solve(); } catch (const overflow_error&) { overflow = true; }
    assert(overflow);
    min_cost_circulation<> scaled(2);
    scaled.add_edge(0, 1, 1, LLONG_MAX);
    overflow = false;
    try { scaled.solve(); } catch (const overflow_error&) { overflow = true; }
    assert(overflow);
    min_cost_circulation<> width(2);
    overflow = false;
    try { width.add_edge(0, 1, LLONG_MIN, LLONG_MAX, 0); }
    catch (const overflow_error&) { overflow = true; }
    assert(overflow);

    min_cost_circulation<long long, long long, __int128> big(2);
    big.add_edge(0, 1, LLONG_MIN, LLONG_MAX, LLONG_MIN);
    big.add_edge(1, 0, 0, LLONG_MAX, 0);
    big.add_edge(0, 0, -2, 7, LLONG_MAX);
    auto wide = big.solve();
    assert(wide && wide->cost == (__int128(LLONG_MIN) - 2) * LLONG_MAX);
    assert(min_cost_circulation<>(0).solve()->cost == 0);

    mt19937 rng(315);
    for (int rep = 0; rep < 100; ++rep) {
        int n = 2 + rng() % 5, m = n + rng() % 5, k = 1 + rng() % m;
        vector<pair<int, int>> edges;
        for (int i = 1; i < n; ++i) edges.emplace_back(i - 1, i);
        while (int(edges.size()) < m) {
            int u = rng() % n, v = rng() % n;
            if (u != v) edges.emplace_back(u, v);
        }
        int best = 0;
        for (int mask = 0; mask < (1 << m); ++mask) if (popcount(unsigned(mask)) == k) {
            vector<int> d(n, n);
            d[0] = 0;
            for (int step = 1; step < n; ++step) for (int i = 0; i < m; ++i) {
                auto [u, v] = edges[i];
                d[v] = min(d[v], d[u] + (mask >> i & 1));
            }
            best = max(best, d.back());
        }
        for (int d = 0; d <= n; ++d) assert(possible(n, edges, k, d) == (d <= best));
    }
    for (int rep = 0; rep < 3000; ++rep) {
        int n = 1 + rng() % 6, m = rng() % 9;
        min_cost_circulation<int, int> net(n);
        vector<int> balance(n);
        vector<array<int, 5>> edges;
        for (int i = 0; i < m; ++i) {
            int u = rng() % n, v = rng() % n, c = int(rng() % 17) - 8;
            int lo = int(rng() % 5) - 2, hi = lo + rng() % 3;
            int f = lo + rng() % (hi - lo + 1);
            balance[u] += f;
            balance[v] -= f;
            int id = net.add_edge(u, v, lo, hi, c);
            assert(id == i);
            edges.push_back({u, v, lo, hi, c});
        }
        if (rep % 3 == 0) ++balance[0];
        if (rep % 6 == 0) --balance.back();
        for (int v = 0; v < n; ++v) net.add_supply(v, balance[v]);
        int best = INT_MAX, limit = rep % 5, sent = -1, cheapest = INT_MAX;
        auto dfs = [&](auto&& self, int i, int cost) -> void {
            if (i == m) {
                if (balance == vector<int>(n)) best = min(best, cost);
                if (n < 2 || balance.front() + balance.back() != 0) return;
                for (int v = 1; v + 1 < n; ++v) if (balance[v]) return;
                int value = balance.back();
                if (0 <= value && value <= limit &&
                    (value > sent || (value == sent && cost < cheapest))) {
                    sent = value;
                    cheapest = cost;
                }
                return;
            }
            auto [u, v, lo, hi, c] = edges[i];
            for (int f = lo; f <= hi; ++f) {
                balance[u] -= f;
                balance[v] += f;
                self(self, i + 1, cost + f * c);
                balance[u] += f;
                balance[v] -= f;
            }
        };
        dfs(dfs, 0, 0);
        auto check = [&](const auto& ans, int value, int expected) {
            assert(ans.cost == expected && int(ans.flow.size()) == m && int(ans.potential.size()) == n);
            int cost = 0;
            auto b = balance;
            b.front() += value;
            b.back() -= value;
            for (int i = 0; i < m; ++i) {
                auto [u, v, lo, hi, c] = edges[i];
                int f = ans.flow[i];
                assert(lo <= f && f <= hi);
                auto reduced = c + ans.potential[u] - ans.potential[v];
                assert(f == hi || reduced >= 0);
                assert(f == lo || reduced <= 0);
                b[u] -= f;
                b[v] += f;
                cost += c * f;
            }
            assert(b == vector<int>(n) && cost == expected);
        };
        auto ans = net.solve();
        assert(bool(ans) == (best != INT_MAX));
        if (ans) check(*ans, 0, best);
        if (n > 1) {
            auto res = net.flow(0, n - 1, limit);
            assert(bool(res) == (sent >= 0));
            if (res) {
                assert(res->value == sent);
                check(*res, sent, cheapest);
            }
        }
    }
}
