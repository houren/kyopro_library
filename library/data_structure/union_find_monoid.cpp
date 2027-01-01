#pragma once

#include "union_find.cpp"

template<class S, auto op, auto e>
struct union_find_monoid {
private:
    union_find uf;
    vector<S> values;

    static int length(size_t n) {
        assert(n <= INT_MAX);
        return int(n);
    }

public:
    explicit union_find_monoid(int n) : uf(n), values(n, e()) {}
    explicit union_find_monoid(vector<S> a) : uf(length(a.size())), values(move(a)) {}

    int root(int x) { return uf.root(x); }
    int count() const { return uf.count(); }
    int size(int x) { return uf.size(x); }
    bool same(int x, int y) { return uf.same(x, y); }

    bool unite(int x, int y) {
        x = root(x);
        y = root(y);
        if (!uf.unite(x, y)) return false;
        values[root(x)] = op(values[x], values[y]);
        return true;
    }

    void add(int x, const S& v) {
        x = root(x);
        values[x] = op(values[x], v);
    }

    S val(int x) { return values[root(x)]; }
};
