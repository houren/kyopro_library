// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/rectangle_sum
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/wavelet_matrix.cpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<tuple<int, int, int>> points(n);
    for(auto& [x, y, w] : points) cin >> x >> y >> w;
    sort(points.begin(), points.end());
    vector<int> xs(n), ys(n), weights(n);
    for(int i = 0; i < n; ++i) tie(xs[i], ys[i], weights[i]) = points[i];

    wavelet_matrix wm(ys);
    vector<vector<long long>> sums(wm.range(0, n).d + 1);
    wm.for_each_layer([&](int d, const vector<int>& order){
        sums[d].resize(n + 1);
        for(int i = 0; i < n; ++i)
            sums[d][i + 1] = sums[d][i] + weights[order[i]];
    });
    auto index = [&](int x){
        return int(lower_bound(xs.begin(), xs.end(), x) - xs.begin());
    };
    while(q--){
        int l, bottom, r, top;
        cin >> l >> bottom >> r >> top;
        long long answer = 0;
        wm.range(index(l), index(r)).visit(bottom, top, [&](int d, int i, int j){
            answer += sums[d][j] - sums[d][i];
        });
        cout << answer << '\n';
    }
}
