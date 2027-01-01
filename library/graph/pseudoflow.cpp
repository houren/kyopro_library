#pragma once

template<class Cap = long long>
struct pseudoflow {
    static_assert(is_integral_v<Cap> && !is_same_v<Cap, bool> && sizeof(Cap) <= 8);

private:
    struct arc { int to, rev; Cap cap; };
    struct node {
        int parent = -1, child = -1, prev = -1, next = -1;
        int scan = 0, height = 0, active = -1;
    };
    int n, s, t, top = -1;
    bool solved = false;
    vector<vector<arc>> adj;
    vector<node> a;
    vector<__int128> excess;
    vector<int> count, head;
    __int128 total = 0;

    void enqueue(int v) {
        int h = a[v].height;
        if (excess[v] <= 0 || h == n) return;
        a[v].active = head[h];
        head[h] = v;
        top = max(top, h);
    }

    void detach(int v) {
        auto& x = a[v];
        int p = adj[v][x.parent].to;
        if (x.prev < 0) a[p].child = x.next;
        else a[x.prev].next = x.next;
        if (x.next >= 0) a[x.next].prev = x.prev;
        x.parent = -1;
    }

    void attach(int v, int i) {
        auto& x = a[v];
        auto& p = a[adj[v][i].to];
        x.parent = i;
        x.prev = -1;
        x.next = p.child;
        if (x.next >= 0) a[x.next].prev = v;
        p.child = v;
    }

    // 同じ高さの経路を反転し、余剰のある根から別の木の根へ向ける。
    void merge(int v, int id) {
        while (a[v].parent != -1) {
            auto& e = adj[v][a[v].parent];
            detach(v);
            attach(v, id);
            id = e.rev;
            v = e.to;
        }
        attach(v, id);
        while (a[v].parent != -1) {
            auto& edge = adj[v][a[v].parent];
            int u = edge.to;
            Cap d = min<__int128>(excess[v], edge.cap);
            bool was_active = excess[u] > 0;
            excess[v] -= d;
            excess[u] += d;
            edge.cap -= d;
            adj[u][edge.rev].cap += d;
            // 飽和して親に送れなくなった頂点は新しい木の根になる。
            if (!edge.cap) {
                detach(v);
                enqueue(v);
            }
            v = u;
            if (a[v].parent == -1) {
                if (!was_active) enqueue(v);
                break;
            }
        }
    }

public:
    pseudoflow(int n, int s, int t) : n(n), s(s), t(t) {
        assert(0 <= s && s < n && 0 <= t && t < n && s != t);
        adj.resize(n);
        a.resize(n);
        excess.resize(n);
        count.resize(size_t(n) + 1);
        head.assign(n, -1);
    }

    void add_edge(int u, int v, Cap c) {
        assert(!solved);
        assert(0 <= u && u < n && 0 <= v && v < n && c >= 0);
        if (u == v || v == s || u == t || !c) return;
        // 始点・終点に接続する辺を飽和させ、内部頂点の収支だけを持つ。
        if (u == s) {
            total += c;
            if (v != t) excess[v] += c;
        } else if (v == t) {
            excess[u] -= c;
        } else {
            assert(adj[u].size() < INT_MAX && adj[v].size() < INT_MAX);
            int i = adj[u].size(), j = adj[v].size();
            adj[u].push_back({v, j, c});
            adj[v].push_back({u, i, 0});
        }
    }

    pair<Cap, vector<bool>> solve() {
        assert(!solved);
        solved = true;
        // 不足している頂点までの残余距離を高さの初期値にする。
        vector<int> q;
        for (int v = 0; v < n; ++v) {
            a[v].height = excess[v] < 0 ? 0 : n;
            if (excess[v] < 0) q.push_back(v);
        }
        for (size_t i = 0; i < q.size(); ++i) {
            int v = q[i];
            for (const auto& e : adj[v]) if (a[e.to].height == n && adj[e.to][e.rev].cap) {
                a[e.to].height = a[v].height + 1;
                q.push_back(e.to);
            }
        }
        for (int v : q) {
            ++count[a[v].height];
            enqueue(v);
        }
        while (top >= 0) {
            int v = head[top];
            if (v == -1) { --top; continue; }
            head[top] = a[v].active;
            // 直下の高さが空なら、この木から不足頂点への経路はない。
            if (top > 0 && !count[top - 1]) {
                q.clear();
                q.push_back(v);
                for (size_t i = 0; i < q.size(); ++i) {
                    int w = q[i];
                    --count[a[w].height];
                    a[w].height = n;
                    for (int j = a[w].child; j >= 0; j = a[j].next) q.push_back(j);
                }
                continue;
            }
            // 木のうち根と同じ高さの部分を DFS で探索し、帰りがけに高さを上げる。
            int finished = -1;
            while (true) {
                auto& x = a[v];
                while (x.scan < (int)adj[v].size()) {
                    auto& e = adj[v][x.scan];
                    if (e.cap && a[e.to].height == x.height - 1) break;
                    ++x.scan;
                }
                if (x.scan < (int)adj[v].size()) {
                    merge(v, x.scan++);
                    break;
                }
                int u = finished < 0 ? x.child : a[finished].next;
                while (u >= 0 && a[u].height != x.height) u = a[u].next;
                if (u >= 0) {
                    finished = -1;
                    v = u;
                    continue;
                }
                --count[x.height];
                ++count[++x.height];
                x.scan = 0;
                if (x.parent == -1) {
                    enqueue(v);
                    break;
                }
                finished = v;
                v = adj[v][x.parent].to;
            }
        }
        // 余剰から残余辺で到達する集合には不足がなく、外向きの辺がすべて飽和する。
        vector<bool> side(n);
        q.clear();
        side[s] = true;
        for (int i = 0; i < n; ++i) if (excess[i] > 0) {
            total -= excess[i];
            side[i] = true;
            q.push_back(i);
        }
        for (size_t i = 0; i < q.size(); ++i) {
            int v = q[i];
            assert(excess[v] >= 0);
            for (const auto& e : adj[v]) if (e.cap && !side[e.to]) {
                side[e.to] = true;
                q.push_back(e.to);
            }
        }
        assert(total >= 0 && total <= numeric_limits<Cap>::max());
        return {Cap(total), move(side)};
    }
};
