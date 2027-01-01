#include <bits/stdc++.h>
using namespace std;
#include "library/tree/rerooting.cpp"

int main() {
    vector<vector<int>> g{{1}, {0, 2}, {1}};
    auto height = rerooting(g, 0, [](int a, int b) { return max(a, b); },
                            [](int h, int, int) { return h + 1; });
    assert(height == vector<int>({2, 1, 2}));
    auto flags = rerooting(g, false, logical_or<bool>{},
                           [](bool has, int v, int) { return has || v == 0; });
    assert(flags == vector<bool>({false, true, true}));
    auto lift = [](const string& s, int v, int u) {
        return "(" + to_string(v) + ">" + to_string(u) + s + ")";
    };
    mt19937 rng(7);
    for (int t = 0; t < 500; ++t) {
        int n = t % 25;
        vector<vector<int>> adj(n);
        for (int v = 1; v < n; ++v) {
            int p = rng() % v;
            adj[p].push_back(v);
            adj[v].push_back(p);
        }
        for (auto& row : adj) shuffle(row.begin(), row.end(), rng);
        auto ans = rerooting(adj, string{}, plus<string>{}, lift);
        assert((int)ans.size() == n);
        auto dfs = [&](auto&& self, int v, int p) -> string {
            string res;
            for (int u : adj[v])
                if (u != p) res += lift(self(self, u, v), u, v);
            return res;
        };
        for (int v = 0; v < n; ++v) assert(ans[v] == dfs(dfs, v, -1));
    }
    int n = 200000;
    for (bool star : {false, true}) {
        vector<vector<int>> adj(n);
        for (int i = 1; i < n; ++i) {
            int p = star ? 0 : i - 1;
            adj[p].push_back(i);
            adj[i].push_back(p);
        }
        auto sizes = rerooting(adj, 0, plus<int>{}, [](int s, int, int) { return s + 1; });
        for (int s : sizes) assert(s == n - 1);
    }
}
