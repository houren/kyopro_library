// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/polynomial_interpolation
#include <bits/stdc++.h>
using namespace std;
#include "library/math/formal_power_series.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    fps x(n), y(n);
    for(auto& v : x) cin >> v;
    for(auto& v : y) cin >> v;
    for(auto v : interpolate(x, y)) cout << v << ' ';
    cout << '\n';
}
