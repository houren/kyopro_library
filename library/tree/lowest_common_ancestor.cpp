#pragma once
#include "euler_tour.cpp"
#include "../data_structure/sparse_table.cpp"

struct lowest_common_ancestor {
private:
    static int minimum(int a, int b){ return min(a, b); }
    static int identity(){ return INT_MAX; }
    sparse_table<int, minimum, identity> rmq;
    vector<int> in, order, depth;

    int ancestor_between(int l, int r) const {
        return order[rmq.prod(l, r)];
    }

public:
    explicit lowest_common_ancestor(const vector<vector<int>>& g, int root = 0){
        init(g, root);
    }

    void init(const vector<vector<int>>& g, int root = 0){
        tree_detail::layout tour(g, root);
        in = move(tour.in);
        order = move(tour.order);
        depth = move(tour.depth);
        // 訪問順 l < r の間で最も早く訪れた親が LCA。各降下辺だけを記録する。
        vector<int> parents(order.size() - 1);
        for(int i = 1; i < int(order.size()); ++i)
            parents[i - 1] = in[tour.parent[order[i]]];
        rmq.init(parents);
    }

    int lca(int u, int v) const {
        assert(0 <= u && u < int(in.size()) && 0 <= v && v < int(in.size()));
        if(u == v) return u;
        auto [l, r] = minmax(in[u], in[v]);
        return ancestor_between(l, r);
    }

    int dist(int u, int v) const {
        int a = lca(u, v);
        return depth[u] + depth[v] - 2 * depth[a];
    }

    int prev(int u, int k) const {
        assert(0 <= u && u < int(in.size()) && k >= 0);
        if(k == 0) return u;
        if(k > depth[u]) return -1;
        // 左端を右に動かすと LCA の深さは単調に増加する。
        int l = 0, r = in[u];
        while(r - l > 1){
            int mid = midpoint(l, r);
            if(depth[ancestor_between(mid, in[u])] <= depth[u] - k) l = mid;
            else r = mid;
        }
        return ancestor_between(l, in[u]);
    }
};
