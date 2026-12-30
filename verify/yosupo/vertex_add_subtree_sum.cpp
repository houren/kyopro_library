// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_add_subtree_sum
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
    for(int v = 1; v < n; ++v){
        int p;
        cin >> p;
        g[p].push_back(v);
    }
    euler_tour tree(g, a);
    while(q--){
        int type, v;
        cin >> type >> v;
        if(type == 0){
            long long x;
            cin >> x;
            tree.add(v, x);
        }else{
            cout << tree.subtree_prod(v) << '\n';
        }
    }
}
