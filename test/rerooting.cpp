#include <bits/stdc++.h>
using namespace std;
#include "library/tree/rerooting.cpp"

int main() {
    vector<vector<pair<int, int>>> tree{{{1, 0}}, {{0, 1}, {2, 2}}, {{1, 3}}};
    vector<int> weight{2, 3, 5, 7};
    auto farthest = rerooting(tree, 0, [](int a, int b) { return max(a, b); },
        [&](pair<int, int> x, int i) { return x.first + weight[i]; },
        [](int d, int v) { return pair{d, v}; });
    assert((farthest == vector<pair<int, int>>{{7, 0}, {5, 1}, {10, 2}}));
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
        vector<vector<pair<int, int>>> indexed(n);
        for (int v = 0; v < n; ++v)
            for (int u : adj[v]) indexed[v].emplace_back(u, v * n + u);
        auto apply = [](const string& x, int i) { return to_string(i) + x; };
        auto finish = [](const string& x, int v) { return "(" + to_string(v) + ":" + x + ")"; };
        auto values = rerooting(indexed, string{}, plus<string>{}, apply, finish);
        auto brute = [&](auto&& self, int v, int p) -> string {
            string res;
            for (auto [u, i] : indexed[v]) if (u != p) res += apply(self(self, u, v), i);
            return finish(res, v);
        };
        for (int v = 0; v < n; ++v) assert(values[v] == brute(brute, v, -1));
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
