// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/min_cost_b_flow
#include <bits/stdc++.h>
using namespace std;
#include "library/graph/min_cost_circulation.cpp"

void print_integer(__int128 value) {
    if (value < 0) cout << '-';
    string digits;
    do {
        digits += char('0' + abs(int(value % 10)));
        value /= 10;
    } while (value);
    reverse(digits.begin(), digits.end());
    cout << digits << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    min_cost_circulation<long long, long long, __int128> g(n);
    for (int i = 0; i < n; ++i) {
        long long b;
        cin >> b;
        g.add_supply(i, b);
    }
    while (m--) {
        int u, v;
        long long lo, hi, c;
        cin >> u >> v >> lo >> hi >> c;
        g.add_edge(u, v, lo, hi, c);
    }
    auto ans = g.solve();
    if (!ans) {
        cout << "infeasible\n";
        return 0;
    }
    print_integer(ans->cost);
    for (auto p : ans->potential) print_integer(p);
    for (auto f : ans->flow) cout << f << '\n';
}
