#include <bits/stdc++.h>
using namespace std;
#include "library/graph/pseudoflow.cpp"
#include "library/graph/max_flow.cpp"

int main() {
    pseudoflow<> g(4, 0, 3);
    g.add_edge(0, 1, 10);
    g.add_edge(1, 2, 3);
    g.add_edge(2, 3, 10);
    auto [cost, side] = g.solve();
    assert(cost == 3 && side == vector<bool>({true, true, false, false}));

    pseudoflow<unsigned long long> big(4, 2, 0);
    big.add_edge(2, 1, ULLONG_MAX);
    big.add_edge(2, 1, ULLONG_MAX);
    big.add_edge(1, 0, 5);
    big.add_edge(2, 0, ULLONG_MAX - 5);
    auto [value, cut] = big.solve();
    assert(value == ULLONG_MAX && cut[1] && cut[2] && !cut[0]);

    // 余剰が残っても、そこから到達しない頂点は始点側に加えない。
    pseudoflow<int> isolated(5, 0, 4);
    isolated.add_edge(0, 1, 7);
    isolated.add_edge(1, 2, 5);
    isolated.add_edge(2, 4, 3);
    isolated.add_edge(3, 2, 4);
    auto [f, part] = isolated.solve();
    assert(f == 3 && part == vector<bool>({true, true, true, false, false}));

    mt19937 rng(5489);
    for (int rep = 0; rep < 6000; ++rep) {
        int n = 2 + rng() % 8, s = rng() % n, t = (s + 1 + rng() % (n - 1)) % n;
        pseudoflow<int> net(n, s, t);
        vector<array<int, 3>> edges;
        for (int j = rng() % (6 * n); j > 0; --j) {
            int u = rng() % n, v = rng() % n, c = rng() % 15;
            edges.push_back({u, v, c});
            net.add_edge(u, v, c);
        }
        int best = INT_MAX, smallest = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            if (!(mask >> s & 1) || (mask >> t & 1)) continue;
            int sum = 0;
            for (auto [u, v, c] : edges)
                if ((mask >> u & 1) && !(mask >> v & 1)) sum += c;
            if (sum < best) best = sum, smallest = mask;
            else if (sum == best) smallest &= mask;
        }
        auto [ans, chosen] = net.solve();
        assert(ans == best);
        for (int i = 0; i < n; ++i) assert(chosen[i] == bool(smallest >> i & 1));
    }
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 2 + rng() % 100;
        pseudoflow<> net(n, 0, n - 1);
        max_flow<> ref(n);
        for (int i = 0; i < 6 * n; ++i) {
            int u = rng() % n, v = rng() % n;
            long long c = rep % 2 ? 1 : rng() % 1000000000;
            ref.add_edge(u, v, c);
            net.add_edge(u, v, c);
        }
        auto [ans, chosen] = net.solve();
        auto expected = ref.flow(0, n - 1);
        assert(ans == expected && chosen == ref.min_cut(0));
    }
    // 各支流から 1 ずつが長い共通経路に入り、残りは近くの需要を満たす。
    for (int k : {1, 3, 64}) {
        int t = 3 * k + 1;
        pseudoflow<int> branches(t + 1, 0, t);
        branches.add_edge(0, 2 * k + 1, 1);
        for (int i = 2 * k + 1; i < t; ++i) branches.add_edge(i, i + 1, 2 * k + 1);
        for (int i = 1; i <= k; ++i) {
            branches.add_edge(0, i, 2);
            branches.add_edge(i, i + k, 1);
            branches.add_edge(i + k, t, 1);
            branches.add_edge(i, 2 * k + 1, 1);
        }
        auto [flow, source_side] = branches.solve();
        assert(flow == 2 * k + 1 && count(source_side.begin(), source_side.end(), true) == 1);
    }
    int n = 200000;
    pseudoflow<int> chain(n, 0, n - 1);
    for (int i = 1; i < n; ++i) chain.add_edge(i - 1, i, i == 1 ? 2 : 1);
    auto [ans, chosen] = chain.solve();
    assert(ans == 1 && chosen[1] && !chosen[2]);
}
