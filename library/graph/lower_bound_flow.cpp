#pragma once

#include "max_flow.cpp"

namespace flow_detail {
template<class T>
T add(T a, T b) {
    T value;
    if (__builtin_add_overflow(a, b, &value)) throw overflow_error("flow: addition");
    return value;
}

template<class T>
T sub(T a, T b) {
    T value;
    if (__builtin_sub_overflow(a, b, &value)) throw overflow_error("flow: subtraction");
    return value;
}
}

template<class Cap = long long, class T = __int128>
struct lower_bound_flow {
    static_assert(is_integral_v<Cap> && is_signed_v<Cap> && sizeof(Cap) <= 8);
    static_assert(is_same_v<T, long long> || is_same_v<T, __int128>);
private:
    struct edge { int u, v; Cap lo, hi; };
    int n;
    vector<edge> edges;
    vector<T> balance;

    void check(int v) const { assert(0 <= v && v < n); }

    // 下限を流した後の不足分を補う。追加流量は t から s に戻す辺で表す。
    optional<pair<T, vector<Cap>>> find_flow(int s, int t, T limit) const {
        max_flow<T> g(n + 2);
        for (auto [u, v, lo, hi] : edges) g.add_edge(u, v, T(hi) - lo);
        T supply = 0, demand = 0;
        for (int v = 0; v < n; ++v) {
            if (balance[v] > 0) {
                g.add_edge(n, v, balance[v]);
                supply = flow_detail::add(supply, balance[v]);
            } else if (balance[v] < 0) {
                demand = flow_detail::sub(demand, balance[v]);
                g.add_edge(v, n + 1, -balance[v]);
            }
        }
        if (supply != demand) return nullopt;
        // 補助始点からの流れに閉路は不要なので、戻り辺の容量は supply で足りる。
        int back = s < 0 ? -1 : g.add_edge(t, s, min(supply, limit));
        if (supply && g.flow(n, n + 1, supply) != supply) return nullopt;
        vector<Cap> f(edges.size());
        for (int i = 0; i < int(edges.size()); ++i) f[i] = Cap(edges[i].lo + g.get_edge(i));
        return pair{back < 0 ? T(0) : g.get_edge(back), move(f)};
    }

public:
    explicit lower_bound_flow(int n) : n(n) {
        assert(0 <= n && n <= INT_MAX - 2);
        balance.resize(n);
    }

    int add_edge(int u, int v, Cap lo, Cap hi) {
        check(u);
        check(v);
        assert(lo <= hi && edges.size() < INT_MAX / 2);
        if (lo < 0 && T(hi) > numeric_limits<T>::max() + lo)
            throw overflow_error("flow: capacity range");
        if (u != v) {
            T bu = flow_detail::sub(balance[u], T(lo));
            balance[v] = flow_detail::add(balance[v], T(lo));
            balance[u] = bu;
        }
        edges.push_back({u, v, lo, hi});
        return int(edges.size()) - 1;
    }

    void add_supply(int v, Cap b) {
        check(v);
        balance[v] = flow_detail::add(balance[v], T(b));
    }

    void add_demand(int v, Cap b) {
        check(v);
        balance[v] = flow_detail::sub(balance[v], T(b));
    }

    optional<vector<Cap>> solve() const {
        auto result = find_flow(-1, -1, 0);
        if (!result) return nullopt;
        return move(result->second);
    }

    optional<pair<T, vector<Cap>>> flow(
        int s, int t, T limit = numeric_limits<T>::max()) const {
        check(s);
        check(t);
        assert(s != t && limit >= 0);
        auto result = find_flow(s, t, limit);
        if (!result || result->first == limit) return result;
        auto& [value, f] = *result;
        // 補助頂点と戻り辺を除いた残余グラフで、下限を守って増やせるだけ増やす。
        max_flow<T> g(n);
        for (int i = 0; i < int(edges.size()); ++i) {
            auto [u, v, lo, hi] = edges[i];
            g.add_edge(u, v, T(hi) - f[i]);
            g.add_edge(v, u, T(f[i]) - lo);
        }
        value += g.flow(s, t, limit - value);
        for (int i = 0; i < int(edges.size()); ++i)
            f[i] = Cap(f[i] + g.get_edge(2 * i) - g.get_edge(2 * i + 1));
        return result;
    }
};
