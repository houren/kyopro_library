#pragma once

// 各ケースで始点は 0、終点は n-1。既知の最小カット値は生成時に記録する。
struct flow_case {
    struct edge { int u, v; long long cap; };
    vector<edge> edges;
    int n = 0;
    long long expected = -1;

    int vertices(int k) {
        n += k;
        return n - k;
    }

    void add(int u, int v, long long cap) { edges.push_back({u, v, cap}); }

    void chain(int first, int last, long long cap) {
        int step = first < last ? 1 : -1;
        for (int i = first; i != last; i += step) add(i, i + step, cap);
    }

    // 中央の完全二部グラフを交互に逆流させる。入口と出口の距離は毎回 2 ずつ増す。
    pair<int, int> alternating(int left, int right, int width, int phases, long long unit) {
        int l = vertices(2 * phases - 1), r = vertices(2 * phases - 1);
        int in = vertices(2), out = vertices(2);
        int a = vertices(width), b = vertices(width);
        add(left, l, expected);
        add(r, right, expected);
        int tail = 2 * phases - 2;
        chain(l, l + tail, expected);
        chain(r + tail, r, expected);
        for (int i = 0; i < phases; ++i) {
            long long cap = unit * width * width;
            add(l + 2 * i, in + i % 2, cap);
            add(out + 1 - i % 2, r + 2 * i, cap);
        }
        for (int i = 0; i < width; ++i) {
            add(in, a + i, expected);
            add(in + 1, b + i, expected);
            add(a + i, out, expected);
            add(b + i, out + 1, expected);
            for (int j = 0; j < width; ++j) add(a + i, b + j, unit);
        }
        return {l + tail, r + tail};
    }

    void anti_dinic(int scale, bool scaling) {
        int w = 12 * scale, phases = 64 * scale;
        int x = vertices(1), y = vertices(1);
        if (!scaling) {
            expected = 1LL * w * w * phases;
            alternating(x, y, w, phases, 1);
        } else {
            // 容量のビットごとに奥の層を使う。各層の総容量を入口側の辺数に揃える。
            int bits = 12, width = w * 4;
            long long cap = (1LL << bits) - 1;
            expected = cap * width * width;
            int a = vertices(width), b = vertices(width), hub = vertices(1);
            for (int i = 0; i < width; ++i) {
                add(x, a + i, expected);
                add(b + i, hub, expected);
                for (int j = 0; j < width; ++j) add(a + i, b + j, cap);
            }
            x = hub;
            for (int bit = bits - 1; bit >= 0; --bit)
                tie(x, y) = alternating(x, y, w, 16, 1LL << bit);
        }
        add(1, vertices(1), expected);
    }

    void anti_fifo(int k) {
        expected = 2LL * k * k;
        int s = vertices(1), p = vertices(1), q = vertices(1);
        int a = vertices(k), b = vertices(k);
        add(s, p, expected);
        // 容量の大きい枝は最後に登録する。辺順を変えると挙動も変わる。
        for (int i = 0; i < k; ++i) {
            add(a + i, b + i, i == k - 1 ? expected : 1);
            add(p, a + i, expected);
            add(b + i, q, expected);
        }
        int first = vertices(8 * k - 3), t = n - 1;
        chain(first, t, expected);
        for (int i = 0; i < k; ++i) {
            add(q, t - 8 * i, k);
            add(p, t - 8 * i - 4, k);
        }
    }

    // 始点と終点だけを共有し、各部分の最小カット値を足せるようにする。
    void anti_both(int scale) {
        anti_dinic(scale, false);
        flow_case other;
        other.anti_fifo(80 * scale);
        int t = n - 1;
        vertices(other.n - 2);
        for (auto& e : edges) if (e.v == t) e.v = n - 1;
        auto map_vertex = [&](int v) { return v == 0 ? 0 : t + v - 1; };
        for (auto [u, v, c] : other.edges) add(map_vertex(u), map_vertex(v), c);
        expected += other.expected;
    }

    void ak(int k) {
        int s = vertices(1), a = vertices(2 * k + 2), b = vertices(2 * k + 2), t = vertices(1);
        expected = 2 * k + 3;
        for (int start : {a, b}) {
            add(s, start, expected);
            add(start + 2 * k + 1, t, expected);
        }
        for (int i = 0; i < k; ++i) {
            add(a + i, a + i + 1, k + 1 - i);
            add(a + i, a + k + 1, 1);
        }
        add(a + k, a + 2 * k + 1, 1);
        add(a + k, a + k + 1, 1);
        chain(a + k + 1, a + 2 * k + 1, k + 1);
        chain(b, b + 2 * k + 1, k);
        for (int i = 0; i < k; ++i) add(b + i, b + 2 * k + 1 - i, 1);
    }

    void genrmf(int w, int layers, mt19937& rng) {
        int area = w * w;
        vertices(area * layers);
        vector<int> perm(area);
        for (int base = 0; base < n; base += area) {
            auto link = [&](int u, int v) {
                add(u, v, 1000 * area);
                add(v, u, 1000 * area);
            };
            for (int i = 0; i < area; ++i) {
                if (i % w) link(base + i, base + i - 1);
                if (i >= w) link(base + i, base + i - w);
            }
            if (base == 0) continue;
            for (int u : {base, base - area}) {
                int v = u == base ? base - area : base;
                iota(perm.begin(), perm.end(), 0);
                shuffle(perm.begin(), perm.end(), rng);
                for (int j = 0; j < area; ++j) add(u + j, v + perm[j], 1 + rng() % 1000);
            }
        }
    }

    void bipartite(int k, int degree, bool weighted, mt19937& rng) {
        vertices(2 * k + 2);
        for (int i = 1; i <= k; ++i) {
            add(0, i, weighted ? rng() % 101 : 1);
            add(i + k, n - 1, weighted ? rng() % 101 : 1);
        }
        for (int i = 1; i <= k; ++i)
            for (int j = 0; j < degree; ++j)
                add(i, k + 1 + rng() % k, weighted ? 1'000'000'000 : 1);
    }

    void grid(int w, int h, bool labels, mt19937& rng) {
        vertices(w * h + 2);
        for (int i = 1; i <= w * h; ++i) {
            if (labels) {
                if ((i - 1) % w) add(i, i - 1, 1'000'000'000);
                if (rng() & 1) add(0, i, rng() % 50);
                else add(i, n - 1, rng() % 50);
            } else {
                add(0, i, rng() % 100);
                add(i, n - 1, rng() % 100);
                if (i % w) {
                    add(i, i + 1, 30);
                    add(i + 1, i, 30);
                }
            }
            if (i > w) {
                add(i, i - w, labels ? 15 : 30);
                add(i - w, i, labels ? 15 : 30);
            }
        }
    }

    void shared(int k, bool reverse) {
        int len = k / 2;
        vertices(len + k + 2);
        expected = k;
        chain(0, len, k);
        for (int i = len + 1; i < n - 1; ++i) {
            add(len, i, 1);
            add(i, n - 1, 1);
        }
        if (reverse)
            for (auto& e : edges) e = {n - 1 - e.v, n - 1 - e.u, e.cap};
    }

    // 長い経路に流し込んだ余剰のほとんどを始点に戻す必要がある。
    void bottleneck(int k) {
        vertices(k + 2);
        expected = 1;
        chain(0, k, 1'000'000'000'000LL);
        add(k, k + 1, 1);
    }

    // 各支流で近くの需要を先に満たし、残りの 1 を長い共通経路へ送る。
    void tributaries(int k) {
        int s = vertices(1), a = vertices(k), b = vertices(k);
        int start = vertices(k), t = vertices(1);
        expected = 2 * k + 1;
        add(s, start, 1);
        chain(start, t, expected);
        for (int i = 0; i < k; ++i) {
            add(s, a + i, 2);
            add(a + i, b + i, 1);
            add(b + i, t, 1);
            add(a + i, start, 1);
        }
    }

    void random_graph(int k, mt19937& rng) {
        vertices(k);
        for (int i = 0; i < 9 * k; ++i) {
            int u = rng() % k, v = rng() % k;
            if (u != v) add(u, v, 1 + rng() % 1000);
        }
    }

    void parallel(int k) {
        vertices(k + 2);
        expected = 0;
        for (int i = 1; i <= k; ++i) {
            long long c = 1LL << (i % 40);
            add(0, i, c);
            add(0, i, c);
            add(i, n - 1, c + 1);
            add(i, n - 1, c - 1);
            expected += 2 * c;
        }
    }
};

inline flow_case generate(string_view name, int scale, unsigned seed, bool reorder) {
    mt19937 rng(seed);
    flow_case g;
    if (name == "anti_dinic") g.anti_dinic(scale, false);
    else if (name == "anti_scaling") g.anti_dinic(scale, true);
    else if (name == "anti_fifo") g.anti_fifo(80 * scale);
    else if (name == "anti_both") g.anti_both(scale);
    else if (name == "ak") g.ak(500 * scale);
    else if (name == "genrmf") g.genrmf(16, 32 * scale, rng);
    else if (name == "shared_head" || name == "shared_tail") g.shared(4000 * scale, name == "shared_tail");
    else if (name == "bottleneck") g.bottleneck(5000 * scale);
    else if (name == "tributaries") g.tributaries(1200 * scale);
    else if (name == "parallel") g.parallel(10000 * scale);
    else if (name == "sparse") g.bipartite(10000 * scale, 8, false, rng);
    else if (name == "dense") g.bipartite(1500 * scale, 350, false, rng);
    else if (name == "cover") g.bipartite(20000 * scale, 5, true, rng);
    else if (name == "labels") g.grid(10, 3000 * scale, true, rng);
    else if (name == "grid") g.grid(150, 150 * scale, false, rng);
    else if (name == "random") g.random_graph(20000 * scale, rng);
    else throw invalid_argument("unknown case");
    if (reorder) shuffle(g.edges.begin(), g.edges.end(), rng);
    return g;
}
