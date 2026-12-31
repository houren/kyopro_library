// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/find_linear_recurrence
#include <bits/stdc++.h>
using namespace std;
#include "library/math/berlekamp_massey.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    fps a(n);
    for(auto& x : a) cin >> x;
    auto c = berlekamp_massey(a);
    cout << c.size() << '\n';
    for(auto x : c) cout << x << ' ';
    cout << '\n';
}
