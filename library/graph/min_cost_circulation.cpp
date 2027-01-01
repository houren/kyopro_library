#pragma once

#include "lower_bound_flow.cpp"

template<class Cap = long long, class Cost = long long, class T = long long>
struct min_cost_circulation {
    static_assert(is_integral_v<Cost> && is_signed_v<Cost> && sizeof(Cost) <= 8);
    struct result {
        T cost;
        vector<Cap> flow;
        vector<T> potential;
    };
    struct flow_result {
        T value, cost;
        vector<Cap> flow;
        vector<T> potential;
    };

private:
    struct edge { int u, v; Cap lo, hi; Cost cost; };
    int n;
    lower_bound_flow<Cap, T> bounds;
    vector<edge> edges;

    struct scaling {
        struct arc { int to, rev; T cap, cost; };
        int n;
        vector<vector<arc>> g;
        vector<T> price, excess;
        vector<int> cur;
        T eps = 1;

        explicit scaling(int n) : n(n), g(n), price(n), excess(n), cur(n) {}

        int add(const edge& e, Cap f) {
            auto [u, v, lo, hi, c] = e;
            T cost;
            if (__builtin_mul_overflow(T(c), n + 1, &cost) || cost == numeric_limits<T>::min())
                throw overflow_error("min_cost_circulation: scaled cost");
            eps = max(eps, max(cost, -cost));
            int i = g[u].size(), j = g[v].size();
            g[u].push_back({v, j, T(hi) - f, cost});
            g[v].push_back({u, i, T(f) - lo, -cost});
            return i;
        }

        T reduced(int u, const arc& a) const {
            return flow_detail::add(a.cost, flow_detail::sub(price[u], price[a.to]));
        }
        void push(int u, arc& a, T d) {
            a.cap -= d;
            g[a.to][a.rev].cap += d;
            excess[u] = flow_detail::sub(excess[u], d);
            excess[a.to] = flow_detail::add(excess[a.to], d);
        }
        vector<int> dist;
        vector<vector<int>> bucket;

        // 不足頂点までの距離を ε 単位で測る。全余剰頂点が確定するか n で打ち切る。
        void global_relabel(int remaining) {
            dist.assign(n, n);
            bucket.resize(n);
            for (auto& b : bucket) b.clear();
            for (int v = 0; v < n; ++v) if (excess[v] < 0) {
                bucket[0].push_back(v);
                dist[v] = 0;
            }
            int limit = n;
            for (int d = 0; d < limit; ++d) {
                auto& b = bucket[d];
                while (!b.empty()) {
                    int v = b.back();
                    b.pop_back();
                    if (dist[v] != d) continue;
                    if (excess[v] > 0 && --remaining == 0) {
                        limit = d;
                        break;
                    }
                    for (const auto& rev : g[v]) {
                        int u = rev.to;
                        if (dist[u] <= d) continue;
                        const auto& a = g[u][rev.rev];
                        if (!a.cap) continue;
                        T c = reduced(u, a);
                        // 既に負なら 0。そうでなければ厳密に負にする最小ステップ数。
                        T steps = c < 0 ? -1 : c / eps;
                        if (steps >= dist[u] - d - 1) continue;
                        int nd = d + int(steps) + 1;
                        dist[u] = nd;
                        bucket[nd].push_back(u);
                    }
                }
            }
            for (int u = 0; u < n; ++u) {
                T change;
                if (__builtin_mul_overflow(eps, min(dist[u], limit), &change))
                    throw overflow_error("min_cost_circulation: price change");
                price[u] = flow_detail::sub(price[u], change);
            }
            fill(cur.begin(), cur.end(), 0);
        }

        void optimize() {
            do {
                eps = (eps - 1) / 4 + 1;
                for (int u = 0; u < n; ++u)
                    for (auto& a : g[u])
                        if (a.cap && reduced(u, a) < 0) push(u, a, a.cap);

                queue<int> active;
                int relabels = 0;
                fill(cur.begin(), cur.end(), 0);
                for (int u = 0; u < n; ++u) if (excess[u] > 0) active.push(u);
                while (!active.empty()) {
                    if (relabels >= n) {
                        global_relabel(int(active.size()));
                        relabels = 0;
                    }
                    int u = active.front();
                    active.pop();
                    int& i = cur[u];
                    while (excess[u] > 0) {
                        if (i == int(g[u].size())) {
                            T best = numeric_limits<T>::max();
                            for (auto& a : g[u]) if (a.cap) best = min(best, reduced(u, a));
                            assert(best >= 0);
                            price[u] = flow_detail::sub(flow_detail::sub(price[u], best), eps);
                            ++relabels;
                            // 価格更新で走査済みの辺も使えるようになる。
                            i = 0;
                        }
                        auto& a = g[u][i];
                        if (!a.cap || reduced(u, a) >= 0) {
                            ++i;
                            continue;
                        }
                        T d = min(a.cap, excess[u]);
                        if (excess[a.to] <= 0 && excess[a.to] > -d) active.push(a.to);
                        push(u, a, d);
                    }
                }
            } while (eps > 1);
        }

        // 残余辺の被約費用は -1 以上。全頂点が丸め境界を避ける共通シフトなら、
        // 切り下げ後に負となる辺はない。禁止される剰余は高々 n 個。
        vector<T> potentials() {
            int scale = n + 1;
            vector<bool> used(scale);
            for (auto p : price) used[-(p % scale)] = true;
            int shift = 0;
            while (used[shift]) ++shift;
            for (auto& p : price) {
                p += shift;
                p = p / scale - (p < 0);
            }
            return move(price);
        }
    };

public:
    explicit min_cost_circulation(int n) : n(n), bounds(n) {}

    int add_edge(int u, int v, Cap hi, Cost cost) {
        return add_edge(u, v, 0, hi, cost);
    }

    int add_edge(int u, int v, Cap lo, Cap hi, Cost cost) {
        int id = bounds.add_edge(u, v, lo, hi);
        edges.push_back({u, v, lo, hi, cost});
        return id;
    }

    void add_supply(int v, Cap b) { bounds.add_supply(v, b); }
    void add_demand(int v, Cap b) { bounds.add_demand(v, b); }

    optional<result> solve() const {
        auto feasible = bounds.solve();
        if (!feasible) return nullopt;
        return optimize(move(*feasible));
    }

    optional<flow_result> flow(
        int s, int t, T limit = numeric_limits<T>::max()) const {
        auto feasible = bounds.flow(s, t, limit);
        if (!feasible) return nullopt;
        // 循環流による改善では各頂点の収支が変わらないため、最大流量も保たれる。
        auto ans = optimize(move(feasible->second));
        return flow_result{feasible->first, ans.cost, move(ans.flow), move(ans.potential)};
    }

private:
    result optimize(vector<Cap> f) const {
        scaling solver(n);
        vector<int> pos(edges.size(), -1);
        for (int i = 0; i < int(edges.size()); ++i) {
            const auto& e = edges[i];
            if (e.u == e.v) f[i] = e.cost < 0 ? e.hi : e.lo;
            else if (e.lo < e.hi) pos[i] = solver.add(e, f[i]);
        }
        solver.optimize();
        T total = 0;
        for (int i = 0; i < int(edges.size()); ++i) {
            const auto& e = edges[i];
            if (pos[i] >= 0) f[i] = Cap(e.hi - solver.g[e.u][pos[i]].cap);
            T term;
            if (__builtin_mul_overflow(T(f[i]), T(e.cost), &term) ||
                __builtin_add_overflow(total, term, &total))
                throw overflow_error("min_cost_circulation: total cost");
        }
        return result{total, move(f), solver.potentials()};
    }
};
