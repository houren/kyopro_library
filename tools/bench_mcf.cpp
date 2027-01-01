#include <bits/stdc++.h>
#include <atcoder/mincostflow>
using namespace std;

using integer = long long;
struct edge { int u, v; integer cap, cost; };
struct instance {
    int n;
    integer demand;
    vector<edge> edges;
};

// 比較用の固定流量版。生成器が実行可能性と数値範囲を保証する。
struct cost_scaling {
    struct arc { int to, rev; integer cap, cost; };
    int n;
    vector<vector<arc>> g;
    vector<integer> price, excess;
    vector<int> cur, pos;
    integer eps = 1;

    explicit cost_scaling(const instance& input)
        : n(input.n), g(n), price(n), excess(n), cur(n) {
        excess[0] = input.demand;
        excess[n - 1] = -input.demand;
        for (auto [u, v, cap, cost] : input.edges) {
            assert(u != v);
            // 最終段階で単純閉路の被約費用が -n 以上なら負閉路は存在しない。
            cost *= n + 1;
            eps = max(eps, cost);
            int i = g[u].size(), j = g[v].size();
            pos.push_back(i);
            g[u].push_back({v, j, cap, cost});
            g[v].push_back({u, i, 0, -cost});
        }
    }

    integer reduced(int u, const arc& a) const {
        return a.cost + price[u] - price[a.to];
    }
    void push(int u, arc& a, integer d) {
        a.cap -= d;
        g[a.to][a.rev].cap += d;
        excess[u] -= d;
        excess[a.to] += d;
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
                    integer c = reduced(u, a);
                    // 既に負なら 0。そうでなければ厳密に負にする最小ステップ数。
                    integer nd = d + (c < 0 ? 0 : c / eps + 1);
                    if (nd >= dist[u]) continue;
                    dist[u] = int(nd);
                    bucket[nd].push_back(u);
                }
            }
        }
        for (int u = 0; u < n; ++u) price[u] -= eps * min(dist[u], limit);
        fill(cur.begin(), cur.end(), 0);
    }

    integer solve(const instance& input, bool global) {
        do {
            eps = (eps + 3) / 4;
            for (int u = 0; u < n; ++u)
                for (auto& a : g[u])
                    if (a.cap && reduced(u, a) < 0) push(u, a, a.cap);

            queue<int> active;
            int relabels = 0;
            fill(cur.begin(), cur.end(), 0);
            for (int u = 0; u < n; ++u) if (excess[u] > 0) active.push(u);
            while (!active.empty()) {
                if (global && relabels >= n) {
                    global_relabel(int(active.size()));
                    relabels = 0;
                }
                int u = active.front();
                active.pop();
                int& i = cur[u];
                while (excess[u] > 0) {
                    if (i == int(g[u].size())) {
                        integer best = LLONG_MAX;
                        for (auto& a : g[u]) if (a.cap) best = min(best, reduced(u, a));
                        assert(best != LLONG_MAX && best >= 0);
                        price[u] -= best + eps;
                        ++relabels;
                        // 価格更新で走査済みの辺も使えるようになる。
                        i = 0;
                    }
                    auto& a = g[u][i];
                    if (!a.cap || reduced(u, a) >= 0) {
                        ++i;
                        continue;
                    }
                    integer d = min(a.cap, excess[u]);
                    if (excess[a.to] <= 0 && excess[a.to] + d > 0) active.push(a.to);
                    push(u, a, d);
                }
            }
        } while (eps > 1);
        integer cost = 0;
        for (size_t i = 0; i < pos.size(); ++i) {
            auto [u, v, cap, c] = input.edges[i];
            cost += (cap - g[u][pos[i]].cap) * c;
        }
        return cost;
    }
};

instance generate(string name, unsigned seed) {
    mt19937 rng(seed);
    instance x{0, 0, {}};
    auto add = [&](int u, int v, integer cap) {
        x.edges.push_back({u, v, cap, integer(rng() % 10001)});
    };
    if (name == "random" || name == "bulk") {
        x.n = 10000;
        x.demand = name == "bulk" ? 1000000000 : 1000;
        for (int i = 1; i <= 100; ++i) {
            add(0, i, x.demand / 100);
            add(i, x.n - 1, x.demand / 100);
        }
        while (x.edges.size() < 100000) {
            int u = 1 + rng() % (x.n - 2), v = 1 + rng() % (x.n - 2);
            if (u != v) add(u, v, x.demand / 100);
        }
    } else if (name == "grid") {
        int w = 200;
        x.n = w * w + 2;
        x.demand = w;
        for (int i = 0; i < w; ++i) {
            add(0, 1 + i * w, 1);
            add((i + 1) * w, x.n - 1, 1);
        }
        for (int u = 1; u <= w * w; ++u) {
            if (u % w) add(u, u + 1, 1), add(u + 1, u, 1);
            if (u <= w * (w - 1)) add(u, u + w, 1), add(u + w, u, 1);
        }
    } else {
        int k = name == "dense" || name == "transport" ? 1000 : 10000;
        int degree = name == "dense" ? k : name == "transport" ? 100 : 10;
        int supply = name == "transport" ? 1000 : 1;
        x.n = 2 * k + 2;
        x.demand = k * supply;
        for (int i = 0; i < k; ++i) {
            x.edges.push_back({0, i + 1, supply, 0});
            x.edges.push_back({k + i + 1, x.n - 1, supply, 0});
            for (int j = 0; j < degree; ++j) {
                int r = degree == k ? j : j == 0 ? i : int(rng() % k);
                int cap = name == "transport" && j ? 1 + rng() % supply : supply;
                add(i + 1, k + r + 1, cap);
            }
        }
        if (name == "small_flow") x.demand = 10;
        if (name.starts_with("sparse_")) {
            x.demand = stoi(name.substr(7));
            if (x.demand < 0 || x.demand > k) throw invalid_argument("bad demand");
        }
    }
    return x;
}

using timer = chrono::steady_clock;
void run(const instance& x, string_view solver) {
    vector<integer> flow;
    integer cost;
    auto start = timer::now(), done = start;
    if (solver == "acl") {
        atcoder::mcf_graph<integer, integer> g(x.n);
        for (auto [u, v, cap, c] : x.edges) g.add_edge(u, v, cap, c);
        auto [sent, value] = g.flow(0, x.n - 1, x.demand);
        done = timer::now();
        if (sent != x.demand) throw runtime_error("infeasible");
        cost = value;
        for (auto e : g.edges()) flow.push_back(e.flow);
    } else {
        cost_scaling g(x);
        cost = g.solve(x, solver == "global");
        done = timer::now();
        for (int u = 0; u < x.n; ++u)
            for (auto& a : g.g[u])
                if (a.cap && g.reduced(u, a) < -1) throw runtime_error("bad price");
        for (size_t i = 0; i < x.edges.size(); ++i) {
            auto e = x.edges[i];
            flow.push_back(e.cap - g.g[e.u][g.pos[i]].cap);
        }
    }
    vector<integer> balance(x.n);
    integer sum = 0;
    for (size_t i = 0; i < flow.size(); ++i) {
        auto [u, v, cap, c] = x.edges[i];
        if (flow[i] < 0 || flow[i] > cap) throw runtime_error("bad capacity");
        balance[u] -= flow[i];
        balance[v] += flow[i];
        sum += flow[i] * c;
    }
    balance[0] += x.demand;
    balance.back() -= x.demand;
    if (sum != cost || balance != vector<integer>(x.n)) throw runtime_error("bad flow");
    cout << x.n << ' ' << x.edges.size() << ' ' << x.demand << ' ' << cost << ' '
         << chrono::duration<double, milli>(done - start).count() << endl;
}

// 少数の辺に 0〜2 を流す全パターンと比較する。直接辺で実行可能性を保証する。
void check_small() {
    // 頂点 0,1 の余剰を 3,4 の不足に送る。5 は孤立し、6 は打ち切り距離より遠い。
    instance probe{7, 0, {{0, 2, 1, 1}, {2, 3, 1, 0}, {1, 4, 1, 0}, {6, 3, 1, 9}}};
    cost_scaling g(probe);
    g.eps = 8;
    g.price[2] = -1;
    g.price[0] = -1;
    g.excess = {1, 1, 0, -1, -1, 0, 0};
    g.global_relabel(2);
    if (g.price != vector<integer>{-17, -8, -1, 0, 0, -16, -16})
        throw runtime_error("bad global relabel");

    mt19937 rng(391);
    for (int rep = 0; rep < 1000; ++rep) {
        int n = 2 + rng() % 5;
        instance x{n, rep % 3, {{0, n - 1, 2, 5}}};
        for (int i = 0; i < 7; ++i) {
            int u = rng() % n, v = rng() % n;
            if (u != v) x.edges.push_back({u, v, integer(rng() % 3), integer(rng() % 7)});
        }
        vector<integer> balance(n);
        balance[0] = x.demand;
        balance.back() = -x.demand;
        integer best = LLONG_MAX;
        auto search = [&](auto&& self, size_t i, integer cost) -> void {
            if (i == x.edges.size()) {
                if (ranges::all_of(balance, [](integer b) { return b == 0; }))
                    best = min(best, cost);
                return;
            }
            auto [u, v, cap, c] = x.edges[i];
            for (int f = 0; f <= cap; ++f) {
                balance[u] -= f;
                balance[v] += f;
                self(self, i + 1, cost + f * c);
                balance[u] += f;
                balance[v] -= f;
            }
        };
        search(search, 0, 0);
        for (bool global : {false, true})
            if (cost_scaling(x).solve(x, global) != best) throw runtime_error("small case mismatch");
    }
}

int main(int argc, char** argv) {
    if (argc == 2 && string_view(argv[1]) == "check") {
        check_small();
        return 0;
    }
    if (argc != 4) return 1;
    string_view solver = argv[3];
    if (solver != "acl" && solver != "scaling" && solver != "global") return 1;
    run(generate(argv[1], stoul(argv[2])), solver);
}
