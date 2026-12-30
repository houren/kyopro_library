// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/lca
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/lowest_common_ancestor.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);
    for(int v = 1; v < n; ++v){
        int p;
        cin >> p;
        g[p].push_back(v);
    }
    lowest_common_ancestor tree(g);
    while(q--){
        int u, v;
        cin >> u >> v;
        cout << tree.lca(u, v) << '\n';
    }
}
