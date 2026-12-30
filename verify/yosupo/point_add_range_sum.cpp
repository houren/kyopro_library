// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/point_add_range_sum
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/binary_indexed_tree.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for(auto& x : a) cin >> x;
    binary_indexed_tree fw(a);
    while(q--){
        int type, l, r;
        cin >> type >> l >> r;
        if(type == 0) fw.add(l, r);
        else cout << fw.sum(l, r) << '\n';
    }
}
