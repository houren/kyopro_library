// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_add_path_sum
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/euler_tour.cpp"

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for(auto& x : a) cin >> x;
    vector<vector<int>> g(n);
    for(int i = 1; i < n; ++i){
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    euler_tour tree(g, a);
    while(q--){
        int type, u, x;
        cin >> type >> u >> x;
        if(type == 0) tree.add(u, x);
        else cout << tree.prod(u, x) << '\n';
    }
}
