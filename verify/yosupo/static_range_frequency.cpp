// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/static_range_frequency
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/wavelet_matrix.cpp"

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for(int& x : a) cin >> x;
    wavelet_matrix wm(a);
    while(q--){
        int l, r, x;
        cin >> l >> r >> x;
        cout << wm.range(l, r).count(x) << '\n';
    }
}
