// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/staticrmq
#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/sparse_table.cpp"

int minimum(int x, int y){ return min(x, y); }
int identity_value(){ return INT_MAX; }

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for(int& x : a) cin >> x;
    sparse_table<int, minimum, identity_value> st(a);
    while(q--){
        int l, r;
        cin >> l >> r;
        cout << st.prod(l, r) << '\n';
    }
}
