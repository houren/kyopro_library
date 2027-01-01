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
        auto verify = [&](const max_flow<int>& graph, int value) {
            vector<int> balance(n);
            auto flows = graph.edges();
            for (int i = 0; i < m; ++i) {
                auto [u, v, cap] = es[i];
                assert(0 <= flows[i] && flows[i] <= cap);
                balance[u] -= flows[i];
                balance[v] += flows[i];
            }
            assert(balance.front() == -value && balance.back() == value);
            for (int i = 1; i < n - 1; ++i) assert(balance[i] == 0);
        };
        using graph_type = max_flow<int>;
        const auto methods = array{&graph_type::flow, &graph_type::push_relabel, &graph_type::hybrid_flow};
        for (auto start : methods) for (auto resume : methods) {
            auto graph = net;
            int first = (graph.*start)(0, n - 1, limit);
            assert(first == min(limit, best));
            verify(graph, first);
            int rest = (graph.*resume)(0, n - 1, INT_MAX);
            assert(first + rest == best);
            verify(graph, best);
            auto cut = graph.min_cut(0);
            assert(cut[0] && !cut[n - 1]);
            int sum = 0;
            for (auto [u, v, cap] : es) if (cut[u] && !cut[v]) sum += cap;
            assert(sum == best);
        }
    }
    max_flow<> net(4);
    net.add_edge(0, 1, 8);
    net.add_edge(1, 3, 5);
    net.add_edge(0, 2, 4);
    net.add_edge(2, 3, 4);
    auto first = net.push_relabel(0, 3, 6);
    auto rest = net.flow(0, 3);
    assert(first == 6 && rest == 3);
    net.add_edge(1, 3, 7);
    auto extra = net.push_relabel(0, 3);
    assert(extra == 3);

    max_flow<unsigned long long> full(3);
    for (int i = 0; i < 2; ++i) {
        full.add_edge(0, 1, ULLONG_MAX);
        full.add_edge(1, 2, ULLONG_MAX);
    }
    auto p = full.push_relabel(0, 2);
    auto q = full.flow(0, 2);
    assert(p == ULLONG_MAX && q == ULLONG_MAX);

    for (bool reverse : {false, true}) {
        max_flow<int> common(1003);
        auto add = [&](int u, int v, int c) {
            if (reverse) common.add_edge(1002 - v, 1002 - u, c);
            else common.add_edge(u, v, c);
        };
        for (int i = 0; i < 501; ++i) add(i, i + 1, 1000);
        for (int i = 502; i < 1002; ++i) {
            add(501, i, 1);
            add(i, 1002, 1);
        }
        auto copy = common;
        int a = common.flow(0, 1002), b = copy.push_relabel(0, 1002);
        assert(a == 500 && b == 500);
    }
    // 各距離に 10 本ずつの独立な経路。4 フェーズ後、残りの上限は 3。
    max_flow<int> layers(2 + 10 * 10);
    int vertex = 2;
    for (int length = 1; length <= 5; ++length) {
        for (int j = 0; j < 10; ++j) {
            int u = 0;
            for (int k = 1; k < length; ++k) {
                layers.add_edge(u, vertex, 1);
                u = vertex++;
            }
            layers.add_edge(u, 1, 1);
        }
    }
    int partial = layers.hybrid_flow(0, 1, 43);
    int remaining = layers.flow(0, 1);
    assert(partial == 43 && remaining == 7 && !layers.min_cut(0)[1]);
    max_flow<int> chain(200000);
    for (int i = 1; i < 200000; ++i) chain.add_edge(i - 1, i, 2);
    int res = chain.flow(0, 199999, 1);
    int more = chain.push_relabel(0, 199999);
    assert(res == 1 && more == 1);
}
