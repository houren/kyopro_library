#include <bits/stdc++.h>
using namespace std;
#include "library/tree/euler_tour.cpp"
#include "library/tree/heavy_light_decomposition.cpp"
#include "library/data_structure/range_add_binary_indexed_tree.cpp"

void check_edge_updates(){
    vector<vector<int>> g = {{1, 2}, {0, 3}, {0}, {1}};
    heavy_light_decomposition tree(g);
    range_add_binary_indexed_tree<> fw(g.size());
    tree.path(3, 2, [&](int l, int r){ fw.add(l, r, 5); }, true);
    long long sum = 0;
    tree.path(1, 2, [&](int l, int r){ sum += fw.sum(l, r); }, true);
    assert(sum == 10);
}

int main(){
    check_edge_updates();
    vector<vector<int>> single(1);
    heavy_light_decomposition zero(single);
    euler_tour plain(single);
    zero.add(0, 4);
    plain.add(0, 4);
    assert(zero.prod(0, 0) == 4 && plain.prod(0, 0) == 4);
    assert(zero.prod(0, 0, true) == 0 && plain.prod(0, 0, true) == 0);
    mt19937 rng(42);
    for(int n : {1, 2, 3, 7, 16, 37, 100}){
        vector<vector<int>> g(n);
        for(int i = 1; i < n; ++i){
            int p = rng() % i;
            g[p].push_back(i);
            g[i].push_back(p);
        }
        int root = rng() % n;
        vector<int> parent(n, -1), depth(n);
        auto dfs = [&](auto& self, int v) -> void {
            for(int u : g[v]){
                if(u == parent[v]) continue;
                parent[u] = v;
                depth[u] = depth[v] + 1;
                self(self, u);
            }
        };
        dfs(dfs, root);
        vector<long long> a(n);
        iota(a.begin(), a.end(), 1LL);
        euler_tour et(g, a, root);
        heavy_light_decomposition hld(g, a, root);
        vector<string> label(n);
        for(int i = 0; i < n; ++i) label[i] = to_string(i) + ",";
        heavy_light_decomposition words(g, label, plus<string>{}, string{}, root);
        range_add_binary_indexed_tree<> fw(n);
        vector<long long> weight(n);
        for(int t = 0; t < 500; ++t){
            int u = rng() % n, v = rng() % n;
            long long x = int(rng() % 100) - 50;
            if(t % 2){
                a[u] += x;
                et.add(u, x);
                hld.add(u, x);
            }else{
                a[u] = x;
                et.set(u, x);
                hld.set(u, x);
            }
            label[u] = to_string(x) + ",";
            words.set(u, label[u]);
            vector<int> path, tail;
            int l = u, r = v;
            while(l != r){
                if(depth[l] >= depth[r]){
                    path.push_back(l);
                    l = parent[l];
                }else{
                    tail.push_back(r);
                    r = parent[r];
                }
            }
            int ancestor = l;
            path.push_back(ancestor);
            path.insert(path.end(), tail.rbegin(), tail.rend());
            if(t % 3){
                hld.path(u, v, [&](int i, int j){ fw.add(i, j, x); }, true);
                for(int w : path) if(w != ancestor) weight[w] += x;
            }
            long long expected = 0, actual = 0;
            for(int w : path) if(w != ancestor) expected += weight[w];
            hld.path(u, v, [&](int i, int j){ actual += fw.sum(i, j); }, true);
            assert(expected == actual);
            auto check = [&](const auto& tree){
                assert(tree.get(u) == a[u]);
                assert(tree.lca(u, v) == ancestor);
                assert(tree.dist(u, v) == int(path.size()) - 1);
                for(int i = 0; i < int(path.size()); ++i)
                    assert(tree.jump(u, v, i) == path[i]);
                assert(tree.jump(u, v, path.size()) == -1);
                assert(tree.prev(u, depth[u]) == root);
                assert(tree.prev(u, depth[u] + 1) == -1);
                long long total = 0;
                for(int w : path) total += a[w];
                assert(tree.prod(u, v) == total);
                assert(tree.prod(u, v, true) == total - a[ancestor]);
                long long subtree = 0;
                for(int w = 0; w < n; ++w){
                    int p = w;
                    while(p != -1 && p != v) p = parent[p];
                    if(p == v) subtree += a[w];
                }
                assert(tree.subtree_prod(v) == subtree);
                assert(tree.subtree_prod(v, true) == subtree - a[v]);
            };
            check(et);
            check(hld);
            string vertices, edges;
            for(int w : path){
                vertices += label[w];
                if(w != ancestor) edges += label[w];
            }
            assert(words.prod(u, v) == vertices);
            assert(words.prod(u, v, true) == edges);
            int count = 0;
            hld.path(u, v, [&](int start, int end){ count += end - start; });
            assert(count == int(path.size()));
        }
    }
}
