#pragma once

struct union_find {
private:
    vector<int> data;
    int components;

public:
    explicit union_find(int n) : components(n) {
        assert(n >= 0);
        data.assign(n, -1);
    }

    int count() const { return components; }

    int root(int x) {
        assert(0 <= x && x < (int)data.size());
        if (data[x] < 0) return x;
        return data[x] = root(data[x]);
    }

    bool same(int x, int y) { return root(x) == root(y); }
    int size(int x) { return -data[root(x)]; }

    bool unite(int x, int y) {
        x = root(x);
        y = root(y);
        if (x == y) return false;
        if (data[x] > data[y]) swap(x, y);
        data[x] += data[y];
        data[y] = x;
        --components;
        return true;
    }
};
