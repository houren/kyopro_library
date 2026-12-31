// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/division_of_polynomials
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
    auto [q, r] = f.divmod(g);
    cout << q.size() << ' ' << r.size() << '\n';
    for(auto x : q) cout << x.val() << ' ';
    cout << '\n';
    for(auto x : r) cout << x.val() << ' ';
    cout << '\n';
}
