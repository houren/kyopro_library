#include <bits/stdc++.h>
using namespace std;
#include "library/tree/euler_tour.cpp"

void check(const vector<vector<int>>& g, int root){
    euler_tour tour(g, root);
    vector<int> order, walk, events;
    auto dfs = [&](auto& self, int v, int p, int depth) -> void {
        assert(tour.parent[v] == p && tour.depth[v] == depth);
        auto [l, r] = tour.subtree(v);
        assert(l == int(order.size()) && tour.enter(v) == int(events.size()));
        order.push_back(v);
        events.push_back(v);
        walk.push_back(v);
        for(int u : g[v]){
            if(u == p) continue;
            self(self, u, v, depth + 1);
            walk.push_back(v);
        }
        assert(r == int(order.size()) && tour.leave(v) == int(events.size()));
        events.push_back(v);
    };
    dfs(dfs, root, -1, 0);
    assert(tour.order == order && tour.walk() == walk);
}

int main(){
    check({{}}, 0);
    check({{1, 2}, {3}, {}, {}}, 0);
    check({{1}, {0, 2, 3}, {1}, {1}}, 2);
    mt19937 rng(42);
    for(int n = 1; n <= 200; ++n){
        vector<vector<int>> g(n);
        for(int v = 1; v < n; ++v){
            int p = rng() % v;
            g[v].push_back(p);
            g[p].push_back(v);
        }
        for(auto& edges : g) shuffle(edges.begin(), edges.end(), rng);
        check(g, rng() % n);
    }
    constexpr int n = 500000;
    vector<vector<int>> path(n);
    for(int i = 1; i < n; ++i) path[i - 1].push_back(i);
    euler_tour tour(path);
    assert(tour.depth.back() == n - 1 && tour.leave(0) == 2 * n - 1);
    assert(tour.walk().back() == 0);
}
