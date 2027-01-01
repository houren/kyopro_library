// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/tree_diameter
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/tree_diameter.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<pair<int, long long>>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].emplace_back(v, w);
        g[v].emplace_back(u, w);
    }
    auto [len, path] = tree_diameter(g);
    cout << len << ' ' << path.size() << '\n';
    for (int v : path) cout << v << ' ';
    cout << '\n';
}
