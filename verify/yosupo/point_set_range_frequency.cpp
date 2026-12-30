// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/point_set_range_frequency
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
    struct query {
        int type, l, r, x;
    };
    vector<query> queries(q);
    vector<pair<int, int>> updates;
    for(auto& [type, l, r, x] : queries){
        cin >> type >> l;
        if(type == 1) cin >> r;
        cin >> x;
        if(type == 0) updates.emplace_back(l, x);
    }
    offline_wavelet_matrix wm(a, updates);
    for(auto [type, l, r, x] : queries){
        if(type == 0) wm.set(l, x);
        else cout << wm.range(l, r).count(x) << '\n';
    }
}
