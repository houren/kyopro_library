#pragma once

template<class Cap = long long>
struct max_flow {
    static_assert((is_integral_v<Cap> || is_same_v<Cap, __int128>) && !is_same_v<Cap, bool>);
private:
    friend struct min_cut_structure;
    struct arc {
        int to, rev;
        Cap cap;
    };
    vector<vector<arc>> adj;
    vector<pair<int, int>> pos;

    void check(int v) const { assert(0 <= v && v < (int)adj.size()); }

    void bfs(int s, int t, vector<int>& level, vector<int>& q) const {
        fill(level.begin(), level.end(), -1);
        q.clear();
        q.push_back(s);
        level[s] = 0;
        for (size_t i = 0; i < q.size(); ++i) {
            int v = q[i];
            for (const auto& a : adj[v]) {
                if (!a.cap || level[a.to] != -1) continue;
                level[a.to] = level[v] + 1;
                if (a.to == t) return;
                q.push_back(a.to);
            }
        }
    }

    struct frame {
        int v;
        Cap limit, sent;
    };

    template<bool backward, bool hybrid>
    Cap block(int start, int goal, Cap limit, vector<int>& level,
              vector<int>& next, vector<frame>& path, size_t& updates) {
        fill(next.begin(), next.end(), 0);
        path.push_back({start, limit, 0});
        while (true) {
            auto& f = path.back();
            int v = f.v;
            int& i = next[v];
            if (f.sent < f.limit) {
                int target = level[v] + (backward ? -1 : 1);
                for (; i < (int)adj[v].size(); ++i) {
                    const auto& a = adj[v][i];
                    if (level[a.to] != target) continue;
                    Cap available = backward ? adj[a.to][a.rev].cap : a.cap;
                    if (!available) continue;
                    Cap amount = min<Cap>(f.limit - f.sent, available);
                    path.push_back({a.to, amount, a.to == goal ? amount : Cap(0)});
                    break;
                }
                if (i < (int)adj[v].size()) continue;
                level[v] = -1;
            }
            // 子で流せた合計を一度だけ親に返し、共通経路の再走査を避ける。
            Cap sent = f.sent;
            path.pop_back();
            if (path.empty()) return sent;
            auto& parent = path.back();
            int& j = next[parent.v];
            if (sent) {
                if constexpr (hybrid) ++updates;
                auto& a = adj[parent.v][j];
                auto& rev = adj[v][a.rev];
                (backward ? rev : a).cap -= sent;
                (backward ? a : rev).cap += sent;
                parent.sent += sent;
            }
            if (parent.sent < parent.limit) ++j;
        }
    }

    template<bool hybrid>
    Cap dinic(int s, int t, Cap limit) {
        check(s);
        check(t);
        assert(s != t && limit >= 0);
        Cap total = 0;
        vector<int> level(adj.size()), next(adj.size()), q;
        vector<frame> path;
        int phases = 0;
        bool use_fifo = false;
        while (total < limit) {
            bfs(s, t, level, q);
            if (level[t] < 0) break;
            if (use_fifo) return total + push_relabel(s, t, limit - total);
            size_t updates = 0, distance = level[t];
            path.reserve(size_t(level[t]) + 1);
            // 通常は終点から逆向きに探索し、始点側の分岐が少ないときは順方向にする。
            if (adj[s].size() * 2 < adj[t].size())
                total += block<false, hybrid>(s, t, limit - total, level, next, path, updates);
            else
                total += block<true, hybrid>(t, s, limit - total, level, next, path, updates);
            if constexpr (hybrid) {
                ++phases;
                // 1 本の長い増加路だけでは切り替えず、辺の反復更新や分岐の多さを見る。
                use_fifo = updates > pos.size() ||
                           (phases >= 4 && updates > adj.size() / 8 + 4 * distance);
            }
        }
        return total;
    }

public:
    explicit max_flow(int n) {
        assert(n >= 0);
        adj.resize(n);
    }

    int add_edge(int from, int to, Cap cap) {
        check(from);
        check(to);
        assert(cap >= 0 && pos.size() < INT_MAX / 2);
        int i = adj[from].size(), j = adj[to].size();
        pos.emplace_back(from, i);
        adj[from].push_back({to, j + (from == to), cap});
        adj[to].push_back({from, i, 0});
        return int(pos.size()) - 1;
    }

    Cap flow(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        return dinic<false>(s, t, limit);
    }

    Cap hybrid_flow(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        assert(adj.size() < INT_MAX / 2);
        return dinic<true>(s, t, limit);
    }

    Cap push_relabel(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        check(s);
        check(t);
        assert(s != t && limit >= 0 && adj.size() < INT_MAX / 2);
        if (!limit) return 0;
        int n = adj.size(), first = 0, last = 0;
        vector<Cap> excess(n);
        // 仮想始点から容量 limit の辺で s に供給した状態。超過量の総和は limit。
        excess[s] = limit;
        vector<int> h(n), cur(n), fifo(n), q;
        auto activate = [&](int v) {
            if (v == t || (v == s && h[s] >= n)) return;
            fifo[last] = v;
            if (++last == n) last = 0;
        };
        auto global_relabel = [&] {
            fill(h.begin(), h.end(), 2 * n);
            // t に届かない頂点には s へ余剰を戻すための高さを付ける。
            h[t] = 0;
            for (int root : {t, s}) {
                if (root == s) {
                    if (h[s] < n) break;
                    h[s] = n;
                }
                q.clear();
                q.push_back(root);
                for (size_t i = 0; i < q.size(); ++i) {
                    int v = q[i];
                    for (const auto& a : adj[v]) {
                        if (h[a.to] == 2 * n && adj[a.to][a.rev].cap) {
                            h[a.to] = h[v] + 1;
                            q.push_back(a.to);
                        }
                    }
                }
            }

            fill(cur.begin(), cur.end(), 0);
            first = last = 0;
            for (int i = 0; i < n; ++i) if (excess[i]) activate(i);
        };
        global_relabel();
        size_t work = 0;
        while (first != last) {
            int v = fifo[first];
            if (++first == n) first = 0;
            auto& edges = adj[v];
            while (excess[v]) {
                int& i = cur[v];
                if (i == int(edges.size())) {
                    // s は高さ n で供給を止める。未使用分は仮想始点へ戻したものとみなす。
                    int low = v == s ? n - 1 : 2 * n;
                    for (int j = 0; j < int(edges.size()); ++j) {
                        const auto& a = edges[j];
                        if (a.cap && h[a.to] < low && a.to != v) {
                            low = h[a.to];
                            i = j;
                        }
                    }
                    assert(low < 2 * n - 1);
                    h[v] = low + 1;
                    work += edges.size();
                    if (v == s && h[v] == n) break;
                    continue;
                }
                auto& a = edges[i];
                if (!a.cap || h[v] != h[a.to] + 1) {
                    ++i;
                    continue;
                }
                Cap d = min<Cap>(excess[v], a.cap);
                if (!excess[a.to]) activate(a.to);
                excess[a.to] += d;
                excess[v] -= d;
                a.cap -= d;
                adj[a.to][a.rev].cap += d;
            }
            // 高さの更新で走査した辺数に応じて逆 BFS のコストを償却する。
            if (work > pos.size() / 2 + n) {
                global_relabel();
                work = 0;
            }
        }
        return excess[t];
    }

    Cap get_edge(int i) const {
        assert(0 <= i && i < (int)pos.size());
        auto [v, j] = pos[i];
        const auto& a = adj[v][j];
        return adj[a.to][a.rev].cap;
    }

    vector<Cap> edges() const {
        vector<Cap> result(pos.size());
        for (int i = 0; i < (int)result.size(); ++i) result[i] = get_edge(i);
        return result;
    }

    vector<bool> min_cut(int s) const {
        check(s);
        vector<int> level(adj.size()), q;
        bfs(s, -1, level, q);
        vector<bool> side(adj.size());
        for (int v : q) side[v] = true;
        return side;
    }
};
