#pragma once

template<class T = long long>
struct dijkstra {
    static_assert(is_integral_v<T> && !is_same_v<T, bool>);
    struct result {
        vector<T> dist;
        vector<int> parent, edge_id;

        bool reachable(int v) const {
            assert(0 <= v && v < int(parent.size()));
            return parent[v] >= 0;
        }

        vector<int> path(int v) const {
            if (!reachable(v)) return {};
            vector<int> p{v};
            while (parent[v] != v) {
                v = parent[v];
                p.push_back(v);
            }
            reverse(p.begin(), p.end());
            return p;
        }
    };

private:
    struct edge { int to, id; T cost; };
    vector<vector<edge>> g;
    int m = 0;
    void check(int v) const { assert(0 <= v && v < int(g.size())); }

public:
    explicit dijkstra(int n) {
        assert(n >= 0);
        g.resize(n);
    }

    int add_edge(int u, int v, T cost) {
        check(u);
        check(v);
        assert(cost >= 0 && m < INT_MAX);
        g[u].push_back({v, m, cost});
        return m++;
    }

    result solve(int s) const {
        check(s);
        int n = g.size();
        constexpr T inf = numeric_limits<T>::max();
        result ans{vector<T>(n, inf), vector<int>(n, -1), vector<int>(n, -1)};
        using item = pair<T, int>;
        priority_queue<item, vector<item>, greater<item>> q;
        ans.dist[s] = 0;
        ans.parent[s] = s;
        q.emplace(0, s);
        while (!q.empty()) {
            auto [d, u] = q.top();
            q.pop();
            if (d != ans.dist[u]) continue;
            for (auto [v, id, cost] : g[u]) {
                if (cost > inf - d) continue;
                T nd = d + cost;
                if (ans.reachable(v) && ans.dist[v] <= nd) continue;
                ans.dist[v] = nd;
                ans.parent[v] = u;
                ans.edge_id[v] = id;
                q.emplace(nd, v);
            }
        }
        return ans;
    }
};
