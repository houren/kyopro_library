#pragma once

#include "max_flow.cpp"

template<class Cap = long long>
struct lower_bound_flow {
    static_assert(is_integral_v<Cap> && is_signed_v<Cap> && sizeof(Cap) <= 8);
private:
    struct edge { int u, v; Cap lo, hi; };
    int n;
    vector<edge> edges;
    vector<__int128> balance;

    void check(int v) const { assert(0 <= v && v < n); }

    // 下限を流した後の不足分を補う。追加流量は t から s に戻す辺で表す。
    optional<pair<__int128, vector<Cap>>> find_flow(int s, int t, __int128 limit) const {
        max_flow<__int128> g(n + 2);
        for (auto [u, v, lo, hi] : edges) g.add_edge(u, v, __int128(hi) - lo);
        __int128 supply = 0, demand = 0;
        for (int v = 0; v < n; ++v) {
            if (balance[v] > 0) {
                g.add_edge(n, v, balance[v]);
                supply += balance[v];
            } else if (balance[v] < 0) {
                g.add_edge(v, n + 1, -balance[v]);
                demand -= balance[v];
            }
        }
        if (supply != demand) return nullopt;
        // 補助始点からの流れに閉路は不要なので、戻り辺の容量は supply で足りる。
        int back = s < 0 ? -1 : g.add_edge(t, s, min(supply, limit));
        if (supply && g.flow(n, n + 1, supply) != supply) return nullopt;
        vector<Cap> f(edges.size());
        for (int i = 0; i < int(edges.size()); ++i) f[i] = Cap(edges[i].lo + g.get_edge(i));
        return pair{back < 0 ? __int128(0) : g.get_edge(back), move(f)};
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
        balance[u] -= lo;
        balance[v] += lo;
        edges.push_back({u, v, lo, hi});
        return int(edges.size()) - 1;
    }

    void add_supply(int v, Cap b) {
        check(v);
        balance[v] += b;
    }

    void add_demand(int v, Cap b) {
        check(v);
        balance[v] -= b;
    }

    optional<vector<Cap>> solve() const {
        auto result = find_flow(-1, -1, 0);
        if (!result) return nullopt;
        return move(result->second);
    }

    optional<pair<__int128, vector<Cap>>> flow(
        int s, int t, __int128 limit = numeric_limits<__int128>::max()) const {
        check(s);
        check(t);
        assert(s != t && limit >= 0);
        auto result = find_flow(s, t, limit);
        if (!result || result->first == limit) return result;
        auto& [value, f] = *result;
        // 補助頂点と戻り辺を除いた残余グラフで、下限を守って増やせるだけ増やす。
        max_flow<__int128> g(n);
        for (int i = 0; i < int(edges.size()); ++i) {
            auto [u, v, lo, hi] = edges[i];
            g.add_edge(u, v, __int128(hi) - f[i]);
            g.add_edge(v, u, __int128(f[i]) - lo);
        }
        value += g.flow(s, t, limit - value);
        for (int i = 0; i < int(edges.size()); ++i)
            f[i] = Cap(f[i] + g.get_edge(2 * i) - g.get_edge(2 * i + 1));
        return result;
    }
};
