// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/multipoint_evaluation
#include <bits/stdc++.h>
using namespace std;
#include "library/math/formal_power_series.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, m;
    cin >> n >> m;
    fps f(n);
    for(auto& x : f) cin >> x;
    fps g(m);
    for(auto& x : g) cin >> x;
    for(auto x : f.eval(g)) cout << x.val() << ' ';
    cout << '\n';
}
