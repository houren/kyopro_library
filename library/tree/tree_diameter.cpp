#pragma once

namespace tree_detail {
template<class Edge, class T, class Decode>
pair<T, vector<int>> diameter(const vector<vector<Edge>>& g, Decode decode) {
    assert(!g.empty() && g.size() <= INT_MAX);
    int n = g.size();
    vector<int> parent(n), order;
    vector<T> dist(n);
    auto farthest = [&](int s) {
        order.clear();
        order.push_back(s);
        parent[s] = -1;
        dist[s] = 0;
        int best = s;
        for (int i = 0; i < int(order.size()); ++i) {
            int v = order[i];
            if (dist[v] > dist[best]) best = v;
            for (auto e : g[v]) {
                auto [u, w] = decode(e);
                assert(0 <= u && u < n && w >= 0);
                if (u == parent[v]) continue;
                parent[u] = v;
                dist[u] = dist[v] + w;
                order.push_back(u);
            }
        }
        assert(int(order.size()) == n);
        return best;
    };
    int t = farthest(farthest(0));
    vector<int> path;
    for (int v = t; v != -1; v = parent[v]) path.push_back(v);
    return {dist[t], move(path)};
}
}

inline pair<int, vector<int>> tree_diameter(const vector<vector<int>>& g) {
    return tree_detail::diameter<int, int>(g, [](int v) { return pair{v, 1}; });
}

template<class T>
pair<T, vector<int>> tree_diameter(const vector<vector<pair<int, T>>>& g) {
    return tree_detail::diameter<pair<int, T>, T>(g, [](auto e) { return e; });
}
