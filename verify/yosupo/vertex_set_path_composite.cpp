// competitive-verifier: PROBLEM https://judge.yosupo.jp/problem/vertex_set_path_composite
#include <bits/stdc++.h>
using namespace std;
#include "library/tree/heavy_light_decomposition.cpp"

constexpr long long MOD = 998244353;
struct affine {
    long long a, b;
    long long operator()(long long x) const { return (a * x + b) % MOD; }
};

affine compose(affine f, affine g){
    return {g.a * f.a % MOD, g(f.b)};
}

int main(){
    cin.tie(nullptr);
    ios::sync_with_stdio(false);
    int n, q;
    cin >> n >> q;
    vector<affine> a(n);
    for(auto& f : a) cin >> f.a >> f.b;
    vector<vector<int>> g(n);
    for(int i = 1; i < n; ++i){
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    heavy_light_decomposition tree(g, a, compose, affine{1, 0});
    while(q--){
        int type, u, v, x;
        cin >> type >> u >> v >> x;
        if(type == 0) tree.set(u, {v, x});
        else cout << tree.prod(u, v)(x) << '\n';
    }
}
