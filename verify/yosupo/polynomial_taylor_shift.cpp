// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/polynomial_taylor_shift
#include <bits/stdc++.h>
using namespace std;
#include "library/math/formal_power_series.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    fps::mint c;
    cin >> c;
    fps f(n);
    for(auto& x : f) cin >> x;
    for(auto x : f.taylor_shift(c)) cout << x << ' ';
    cout << '\n';
}
