// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/shortest_path
#include <bits/stdc++.h>
using namespace std;
#include "library/graph/dijkstra.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    dijkstra<> g(n);
    while (m--) {
        int u, v, c;
        cin >> u >> v >> c;
        g.add_edge(u, v, c);
    }
    auto ans = g.solve(s);
    if (!ans.reachable(t)) {
        cout << -1 << '\n';
        return 0;
    }
    auto path = ans.path(t);
    cout << ans.dist[t] << ' ' << path.size() - 1 << '\n';
    for (size_t i = 1; i < path.size(); ++i) cout << path[i - 1] << ' ' << path[i] << '\n';
}
