#include <bits/stdc++.h>
using namespace std;
#include "library/tree/tree_diameter.cpp"

int main() {
    vector<vector<int>> g{{1}, {0, 2, 3}, {1}, {1}};
    auto [len, path] = tree_diameter(g);
    assert(len == 2 && path.size() == 3);
    mt19937 rng(12);
    for (int rep = 0; rep < 500; ++rep) {
        int n = 1 + rng() % 30;
        vector<vector<pair<int, long long>>> tree(n);
        vector<vector<long long>> d(n, vector<long long>(n));
        long long best = 0;
        for (int i = 1; i < n; ++i) {
            int p = rng() % i;
            long long w = (rng() % 4) * 1000000000LL;
            tree[p].emplace_back(i, w);
            tree[i].emplace_back(p, w);
            for (int j = 0; j < i; ++j) {
                d[i][j] = d[j][i] = d[p][j] + w;
                best = max(best, d[i][j]);
            }
        }
        auto [value, seq] = tree_diameter(tree);
        assert(!seq.empty() && value == best && d[seq.front()][seq.back()] == best);
        assert(set<int>(seq.begin(), seq.end()).size() == seq.size());
        for (int i = 1; i < int(seq.size()); ++i) {
            int u = seq[i - 1], v = seq[i];
            assert(ranges::find(tree[u], pair{v, d[u][v]}) != tree[u].end());
        }
    }
}
