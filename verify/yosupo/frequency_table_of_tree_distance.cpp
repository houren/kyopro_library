// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/centroid_decomposition.cpp"
#include "library/math/number_theoretic_transform.cpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<long long> ans(n + 1);
    auto count = [&](const vector<int>& freq, int sign) {
        using ntt = number_theoretic_transform;
        using mint = ntt::mint;
        int sum = accumulate(freq.begin(), freq.end(), 0);
        vector<mint> small(freq.begin(), freq.end());
        // 一方の係数が大きい項だけ直接足し、残る各係数を法未満に抑える。
        for (int i = 0; i < int(freq.size()); ++i) if (1LL * freq[i] * sum >= mint::mod()) {
            small[i] = 0;
            for (int j = 0; j < int(freq.size()); ++j)
                ans[i + j] += 1LL * sign * freq[i] * freq[j];
        }
        auto pairs = ntt::convolution(move(small), vector<mint>(freq.begin(), freq.end()));
        for (int i = 1; i < int(pairs.size()); ++i) ans[i] += sign * pairs[i].val();
    };
    centroid_decomposition cd(g, [&](int, auto branches) {
        if (branches.empty()) return;
        vector<int> all{1};
        for (auto branch : branches) {
            vector<int> freq(branch.back().dist + 1);
            if (all.size() < freq.size()) all.resize(freq.size());
            for (auto x : branch) {
                ++freq[x.dist];
                ++all[x.dist];
            }
            count(freq, -1);
        }
        count(all, 1);
    });
    for (int i = 1; i < n; ++i) cout << ans[i] / 2 << ' ';
    cout << '\n';
}
