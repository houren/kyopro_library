// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/log_of_formal_power_series
#include <bits/stdc++.h>
using namespace std;
#include "library/math/formal_power_series.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n;
    cin >> n;
    fps f(n);
    for(auto& x : f) cin >> x;
    for(auto x : f.log()) cout << x.val() << ' ';
    cout << '\n';
}
