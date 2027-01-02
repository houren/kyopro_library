#pragma once

template<class T = long long>
struct edge {
    int to;
    T cost;
    int id;

    operator int() const { return to; }
};

template<class T = long long>
class graph {
    vector<vector<edge<T>>> adj;
    int m = 0;

public:
    explicit graph(int n) {
        assert(n >= 0);
        adj.resize(n);
    }

    int size() const { return int(adj.size()); }
    int edge_count() const { return m; }

    const vector<edge<T>>& operator[](int v) const {
        assert(0 <= v && v < size());
        return adj[v];
    }

    int add_directed_edge(int u, int v, T cost = T(1)) {
        assert(0 <= u && u < size() && 0 <= v && v < size() && m < INT_MAX);
        adj[u].push_back({v, cost, m});
        return m++;
    }

    int add_edge(int u, int v, T cost = T(1)) {
        int id = add_directed_edge(u, v, cost);
        adj[v].push_back({u, cost, id});
        return id;
    }
};
