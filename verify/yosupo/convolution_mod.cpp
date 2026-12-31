// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/convolution_mod
#include <bits/stdc++.h>
using namespace std;
#include "library/math/number_theoretic_transform.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    using ntt = number_theoretic_transform;
    int n, m;
    cin >> n >> m;
    vector<ntt::mint> a(n), b(m);
    for(auto& x : a) cin >> x;
    for(auto& x : b) cin >> x;
    for(auto x : ntt::convolution(move(a), move(b))) cout << x << ' ';
    cout << '\n';
}
