// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_count_distinct
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/wavelet_matrix.cpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> previous(n);
    map<int, int> last;
    for(int i = 0; i < n; ++i){
        int x;
        cin >> x;
        previous[i] = last[x];
        last[x] = i + 1;
    }
    wavelet_matrix wm(previous);
    while(q--){
        int l, r;
        cin >> l >> r;
        // 前回の出現位置 + 1 が l 以下なら区間内の初出。
        cout << wm.range(l, r).count_less(l + 1) << '\n';
    }
}
