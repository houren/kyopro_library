#pragma once
#include "binary_indexed_tree.cpp"

template<class T = long long>
struct range_add_binary_indexed_tree {
private:
    int n;
    binary_indexed_tree<T> diff, weighted;

    void add_diff(int i, T x){
        diff.add(i, x);
        weighted.add(i, x * i);
    }

public:
    explicit range_add_binary_indexed_tree(int n = 0) : n(n), diff(n), weighted(n){}

    explicit range_add_binary_indexed_tree(const vector<T>& a) : n(a.size()){
        assert(a.size() < INT_MAX);
        vector<T> d(n);
        adjacent_difference(a.begin(), a.end(), d.begin());
        diff = binary_indexed_tree<T>(d);
        for(int i = 0; i < n; ++i) d[i] = d[i] * i;
        weighted = binary_indexed_tree<T>(d);
    }

    void add(int l, int r, T x){
        assert(0 <= l && l <= r && r <= n);
        if(l == r) return;
        add_diff(l, x);
        if(r < n) add_diff(r, -x);
    }

    T sum(int r) const {
        // 差分 d[i] は先頭 r 個の和に r-i 回寄与する。
        return diff.sum(r) * r - weighted.sum(r);
    }

    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= n);
        return sum(r) - sum(l);
    }
};
