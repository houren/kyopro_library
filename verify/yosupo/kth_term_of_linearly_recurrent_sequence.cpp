// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/kth_term_of_linearly_recurrent_sequence
#include <bits/stdc++.h>
using namespace std;
#include "library/math/bostan_mori.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int d;
    long long k;
    cin >> d >> k;
    fps a(d), c(d);
    for(auto& x : a) cin >> x;
    for(auto& x : c) cin >> x;
    cout << linear_recurrence(a, c, k) << '\n';
}
