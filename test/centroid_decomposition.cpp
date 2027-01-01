#include <bits/stdc++.h>
using namespace std;
#include "library/tree/centroid_decomposition.cpp"

long long count_pairs(const vector<vector<int>>& g, int k) {
    long long ans = 0;
    centroid_decomposition cd(g, [&](int, auto branches) {
        vector<int> freq{1};  // 距離 0 は重心自身
        for (auto branch : branches) {
            for (auto x : branch) {
                int need = k - x.dist;
                if (0 <= need && need < int(freq.size())) ans += freq[need];
            }
            if (int(freq.size()) <= branch.back().dist) freq.resize(branch.back().dist + 1);
            for (auto x : branch) ++freq[x.dist];
        }
    });
    return ans;
}

int main() {
    assert(count_pairs({}, 1) == 0);
    vector<vector<int>> sample{{1}, {0, 2, 3}, {1}, {1, 4}, {3}};
    assert(count_pairs(sample, 2) == 4);
    mt19937 rng(21);
    for (int rep = 0; rep < 300; ++rep) {
        int n = 1 + rng() % 32;
        vector<vector<int>> g(n), d(n, vector<int>(n));
        vector<int> freq(n + 1);
        for (int v = 1; v < n; ++v) {
            int p = rng() % v;
            g[p].push_back(v);
            g[v].push_back(p);
            for (int i = 0; i < v; ++i) {
                d[i][v] = d[v][i] = d[p][i] + 1;
                ++freq[d[i][v]];
            }
        }
        for (int k = 0; k <= n; ++k) assert(count_pairs(g, k) == freq[k]);
        vector<int> order, size(n);
        centroid_decomposition cd(g, [&](int c, auto branches) {
            assert(!size[c]);
            order.push_back(c);
            size[c] = 1;
            for (auto b : branches) {
                size[c] += b.size();
                int last = 0;
                for (auto [v, p, dist] : b) {
                    assert(!size[v] && d[c][v] == dist && d[c][p] + 1 == dist && d[p][v] == 1);
                    assert(last <= dist);
                    last = dist;
                }
            }
            for (auto b : branches) assert(2 * int(b.size()) <= size[c]);
        });
        centroid_decomposition plain(g);
        assert(int(order.size()) == n && cd.parent(order[0]) == -1);
        vector<int> subtree(n, 1);
        for (int v : views::reverse(order)) {
            int p = cd.parent(v);
            assert(plain.parent(v) == p && subtree[v] == size[v]);
            if (p != -1) subtree[p] += subtree[v];
        }
    }
    int n = 200000;
    for (bool star : {false, true}) {
        vector<vector<int>> g(n);
        for (int i = 1; i < n; ++i) {
            int p = star ? 0 : i - 1;
            g[p].push_back(i);
            g[i].push_back(p);
        }
        assert(count_pairs(g, 2) == (star ? 1LL * (n - 1) * (n - 2) / 2 : n - 2));
    }
}
