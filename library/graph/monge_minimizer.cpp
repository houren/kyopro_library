#pragma once

#include "max_flow.cpp"

template<class T = long long>
struct monge_minimizer {
    static_assert(is_integral_v<T> && is_signed_v<T> && sizeof(T) <= 8);
private:
    struct edge {
        int u, v;
        T cap;
    };
    static constexpr int SOURCE = 0, SINK = 1;
    int n, k, vertices;
    T inf;
    __int128 offset = 0;
    vector<edge> edges;
    vector<int> fixed, solution;
    optional<T> result;

    int id(int i, int d) const { return 2 + i * (k - 1) + d - 1; }

    void add(int u, int v, __int128 cap) {
        assert(0 <= cap && cap <= inf);
        if (cap) edges.push_back({u, v, T(cap)});
    }

    void cost(int v, __int128 c) {
        if (c >= 0) add(v, SINK, c);
        else {
            offset += c;
            add(SOURCE, v, -c);
        }
    }

    void any(const vector<pair<int, int>>& cond, T c, bool ge) {
        assert(!result && c >= 0);
        if (!c) return;
        for (auto [i, d] : cond) {
            assert(0 <= i && i < n);
            if (ge ? d <= 0 : d >= k) {
                offset += c;
                return;
            }
        }
        int z = -1;
        for (auto [i, d] : cond) {
            if (d <= 0 || d >= k) continue;
            if (z < 0) {
                assert(vertices < INT_MAX);
                z = vertices++;
                if (ge) add(z, SINK, c);
                else add(SOURCE, z, c);
            }
            if (ge) add(id(i, d), z, inf);
            else add(z, id(i, d), inf);
        }
    }

public:
    explicit monge_minimizer(int n, int k, T inf = numeric_limits<T>::max())
        : n(n), k(k), inf(inf) {
        assert(n >= 0 && k >= 1 && inf > 0 && 1LL * n * (k - 1) <= INT_MAX - 2);
        vertices = 2 + n * (k - 1);
        fixed.assign(n, -1);
        // 始点側のしきい値 d は x[i] >= d を表し、必ず先頭から連続する。
        for (int i = 0; i < n; ++i)
            for (int d = 2; d < k; ++d) add(id(i, d), id(i, d - 1), inf);
    }

    template<class F>
    void add_unary(int i, F f) {
        assert(!result && 0 <= i && i < n);
        __int128 prev = f(0);
        offset += prev;
        for (int d = 1; d < k; ++d) {
            __int128 cur = f(d);
            cost(id(i, d), cur - prev);
            prev = cur;
        }
    }

    void add_unary(int i, const vector<T>& a) {
        assert(a.size() == (size_t)k);
        add_unary(i, [&](int x) { return a[x]; });
    }

    template<class F>
    void add_pairwise(int i, int j, F f) {
        assert(!result && 0 <= i && i < n && 0 <= j && j < n && i != j);
        vector<__int128> prev(k);
        for (int y = 0; y < k; ++y) prev[y] = f(0, y);
        offset += prev[0];
        for (int y = 1; y < k; ++y) cost(id(j, y), prev[y] - prev[y - 1]);
        for (int x = 1; x < k; ++x) {
            __int128 last = 0;
            for (int y = 0; y < k; ++y) {
                __int128 value = f(x, y), diff = value - prev[y];
                // 混合差分 -c の項 -cXY を cX(1-Y) と -cX に分ける。
                if (y) add(id(i, x), id(j, y), last - diff);
                last = diff;
                prev[y] = value;
            }
            cost(id(i, x), last);
        }
    }

    void add_pairwise(int i, int j, const vector<vector<T>>& a) {
        assert(a.size() == (size_t)k);
        for (int x = 0; x < k; ++x) assert(a[x].size() == (size_t)k);
        add_pairwise(i, j, [&](int x, int y) { return a[x][y]; });
    }

    void set(int i, int x) {
        assert(!result && 0 <= i && i < n && 0 <= x && x < k);
        assert(fixed[i] == -1 || fixed[i] == x);
        fixed[i] = x;
        if (x > 0) add(SOURCE, id(i, x), inf);
        if (x + 1 < k) add(id(i, x + 1), SINK, inf);
    }

    void add_cost_if_any_ge(const vector<pair<int, int>>& cond, T c) { any(cond, c, true); }
    void add_cost_if_any_lt(const vector<pair<int, int>>& cond, T c) { any(cond, c, false); }

    T solve() {
        if (result) return *result;
        max_flow<T> g(vertices);
        for (auto [u, v, cap] : edges) g.add_edge(u, v, cap);
        T flow = g.flow(SOURCE, SINK, inf);
        assert(flow < inf);
        auto side = g.min_cut(SOURCE);
        solution.assign(n, 0);
        for (int i = 0; i < n; ++i)
            for (int d = 1; d < k; ++d) solution[i] += side[id(i, d)];
        assert(numeric_limits<T>::min() <= offset + flow && offset + flow <= numeric_limits<T>::max());
        result = T(offset + flow);
        return *result;
    }

    vector<int> restore() {
        solve();
        return solution;
    }
};
