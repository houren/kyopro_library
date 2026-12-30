// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/range_kth_smallest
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
        int l, r, k;
        cin >> l >> r >> k;
        cout << wm.range(l, r).kth(k) << '\n';
    }
}
