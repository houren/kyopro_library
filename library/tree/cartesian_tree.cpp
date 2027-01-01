#pragma once

struct cartesian_tree {
    int root = -1;
    vector<int> l, r, par;

    template<class T, class Compare = less<>>
    explicit cartesian_tree(const vector<T>& a, Compare comp = {})
        : l(a.size(), -1), r(a.size(), -1), par(a.size(), -1) {
        assert(a.size() <= INT_MAX);
        // 直前の頂点から親をたどると、構築済みの木の右端の経路になる。
        for (int i = 0; i < (int)a.size(); ++i) {
            int p = i - 1;
            while (p != -1 && comp(a[i], a[p])) {
                l[i] = p;
                p = par[p];
            }
            if (l[i] != -1) par[l[i]] = i;
            par[i] = p;
            if (p == -1) root = i;
            else r[p] = i;
        }
    }
};
