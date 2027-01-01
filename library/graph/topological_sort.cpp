#pragma once

inline optional<vector<int>> topological_sort(const vector<vector<int>>& g) {
    assert(g.size() <= INT_MAX);
    int n = g.size();
    vector<int> degree(n);
    for (const auto& edges : g) {
        for (int v : edges) {
            assert(0 <= v && v < n && degree[v] < INT_MAX);
            ++degree[v];
        }
    }
    // 出力の未処理部分を入次数 0 の頂点のキューとして使う。
    vector<int> order;
    order.reserve(n);
    for (int v = 0; v < n; ++v)
        if (!degree[v]) order.push_back(v);
    for (int i = 0; i < (int)order.size(); ++i)
        for (int v : g[order[i]])
            if (!--degree[v]) order.push_back(v);
    if ((int)order.size() != n) return nullopt;
    return order;
}
