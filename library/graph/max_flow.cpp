#pragma once

template<class Cap = long long>
struct max_flow {
    static_assert(is_integral_v<Cap> && !is_same_v<Cap, bool>);
private:
    struct arc {
        int to;
        Cap cap;
    };
    vector<arc> arcs;
    vector<vector<int>> adj;

    void check(int v) const { assert(0 <= v && v < (int)adj.size()); }

    vector<int> levels(int s) const {
        vector<int> level(adj.size(), -1), q;
        level[s] = 0;
        q.push_back(s);
        for (size_t i = 0; i < q.size(); ++i) {
            int v = q[i];
            for (int id : adj[v]) {
                auto [u, cap] = arcs[id];
                if (cap && level[u] == -1) {
                    level[u] = level[v] + 1;
                    q.push_back(u);
                }
            }
        }
        return level;
    }

public:
    explicit max_flow(int n) {
        assert(n >= 0);
        adj.resize(n);
    }

    int add_edge(int from, int to, Cap cap) {
        check(from);
        check(to);
        assert(cap >= 0 && arcs.size() <= INT_MAX - 2);
        int id = arcs.size();
        adj[from].push_back(id);
        adj[to].push_back(id + 1);
        arcs.push_back({to, cap});
        arcs.push_back({from, 0});
        return id / 2;
    }

    Cap flow(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        check(s);
        check(t);
        assert(s != t && limit >= 0);
        Cap total = 0;
        vector<int> next(adj.size()), path;
        while (total < limit) {
            auto level = levels(s);
            if (level[t] < 0) break;
            fill(next.begin(), next.end(), 0);
            int v = s;
            while (total < limit) {
                if (v == t) {
                    Cap delta = limit - total;
                    for (int id : path) delta = min(delta, arcs[id].cap);
                    for (int id : path) {
                        arcs[id].cap -= delta;
                        arcs[id ^ 1].cap += delta;
                    }
                    total += delta;
                    path.clear();
                    v = s;
                    continue;
                }
                int& i = next[v];
                while (i < (int)adj[v].size()) {
                    const auto& a = arcs[adj[v][i]];
                    if (a.cap && level[a.to] == level[v] + 1) break;
                    ++i;
                }
                if (i == (int)adj[v].size()) {
                    if (path.empty()) break;
                    // 同じ層グラフの中では行き止まりへの辺を再訪しない。
                    v = arcs[path.back() ^ 1].to;
                    path.pop_back();
                    ++next[v];
                } else {
                    path.push_back(adj[v][i]);
                    v = arcs[path.back()].to;
                }
            }
        }
        return total;
    }

    Cap get_edge(int i) const {
        assert(0 <= i && i < (int)arcs.size() / 2);
        return arcs[2 * i + 1].cap;
    }

    vector<Cap> edges() const {
        vector<Cap> result(arcs.size() / 2);
        for (int i = 0; i < (int)result.size(); ++i) result[i] = get_edge(i);
        return result;
    }

    vector<bool> min_cut(int s) const {
        check(s);
        auto level = levels(s);
        vector<bool> side(adj.size());
        for (size_t i = 0; i < adj.size(); ++i) side[i] = level[i] >= 0;
        return side;
    }
};
