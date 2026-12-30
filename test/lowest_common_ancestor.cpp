#include <bits/stdc++.h>
using namespace std;
#include "library/tree/lowest_common_ancestor.cpp"

int main(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    lowest_common_ancestor tree(g);
    assert(tree.lca(3, 2) == 0 && tree.lca(1, 3) == 1);
    assert(tree.dist(3, 2) == 3 && tree.prev(3, 2) == 0);
    tree.init(g, 3);
    assert(tree.lca(0, 2) == 0 && tree.prev(2, 3) == 3);
    tree.init({{}});
    assert(tree.lca(0, 0) == 0 && tree.dist(0, 0) == 0);
    assert(tree.prev(0, 0) == 0 && tree.prev(0, 1) == -1);
    mt19937 rng(42);
    for(int n = 2; n <= 100; ++n){
        g.assign(n, {});
        vector<int> ids(n), parent(n, -1), depth(n);
        iota(ids.begin(), ids.end(), 0);
        shuffle(ids.begin(), ids.end(), rng);
        for(int i = 1; i < n; ++i){
            int v = ids[i], p = ids[rng() % i];
            parent[v] = p;
            depth[v] = depth[p] + 1;
            g[p].push_back(v);
            g[v].push_back(p);
        }
        tree.init(g, ids[0]);
        for(int u = 0; u < n; ++u){
            int a = u;
            for(int k = 0; k <= depth[u]; ++k){
                assert(tree.prev(u, k) == a);
                a = parent[a];
            }
            assert(tree.prev(u, depth[u] + 1) == -1);
            for(int v = 0; v < n; ++v){
                int x = u, y = v, distance = 0;
                while(x != y){
                    if(depth[x] >= depth[y]) x = parent[x];
                    else y = parent[y];
                    ++distance;
                }
                assert(tree.lca(u, v) == x);
                assert(tree.dist(u, v) == distance);
            }
        }
    }
}
