#pragma once

#include "pseudoflow.cpp"

template<class T = long long>
struct project_selection {
    static_assert(is_integral_v<T> && is_signed_v<T> && sizeof(T) <= 8);
private:
    using capacity = unsigned long long;
    struct edge { int u, v; capacity cap; };
    int n, vertices;
    capacity base = 0;
    vector<edge> edges;

    void check(int v) const { assert(0 <= v && v < n); }

    int auxiliary() {
        assert(vertices < INT_MAX);
        return vertices++;
    }

    void reward(int v, T value) {
        assert(value >= 0 && capacity(value) <= numeric_limits<T>::max() - base);
        base += value;
        edges.push_back({n, v, capacity(value)});
    }

public:
    explicit project_selection(int n) : n(n) {
        assert(0 <= n && n <= INT_MAX - 2);
        vertices = n + 2;
    }

    void add_profit(int v, T value) {
        check(v);
        if (value > 0) reward(v, value);
        if (value < 0) edges.push_back({v, n + 1, capacity(-__int128(value))});
    }

    void add_penalty(int u, int v, T cost) {
        check(u);
        check(v);
        assert(cost >= 0);
        if (cost > 0) edges.push_back({u, v, capacity(cost)});
    }

    void require(int u, int v) {
        check(u);
        check(v);
        // 容量 0 は必須条件の印。利益の総額が確定してから置き換える。
        edges.push_back({u, v, 0});
    }

    void add_bonus(const vector<int>& group, T value) {
        assert(value >= 0);
        if (!value) return;
        int z = auxiliary();
        reward(z, value);
        for (int v : group) {
            check(v);
            edges.push_back({z, v, 0});
        }
    }

    void add_shared_cost(const vector<int>& group, T cost) {
        assert(cost >= 0);
        if (!cost || group.empty()) return;
        int z = auxiliary();
        edges.push_back({z, n + 1, capacity(cost)});
        for (int v : group) {
            check(v);
            edges.push_back({v, z, 0});
        }
    }

    pair<T, vector<bool>> solve() const {
        pseudoflow<capacity> g(vertices, n, n + 1);
        // 全て不採用ならカット容量は base 以下。
        for (auto [u, v, cap] : edges) g.add_edge(u, v, cap ? cap : base + 1);
        auto [cost, chosen] = g.solve();
        chosen.resize(n);
        return {T(base - cost), move(chosen)};
    }
};
