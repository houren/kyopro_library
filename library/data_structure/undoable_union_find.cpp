#pragma once

template<class S, auto op, auto e>
struct undoable_union_find {
private:
    struct change {
        int parent, child, old_size;
        S value;
    };
    vector<int> data;
    vector<S> values;
    vector<change> history;
    int components;

public:
    explicit undoable_union_find(int n) : components(n) {
        assert(n >= 0);
        data.assign(n, -1);
        values.assign(n, e());
    }

    explicit undoable_union_find(vector<S> a) : data(a.size(), -1), values(move(a)) {
        assert(values.size() <= INT_MAX);
        components = values.size();
    }

    int root(int x) const {
        assert(0 <= x && x < (int)data.size());
        // 経路圧縮をせず、併合ごとの変更箇所を定数個に保つ。
        while (data[x] >= 0) x = data[x];
        return x;
    }

    int count() const { return components; }
    int size(int x) const { return -data[root(x)]; }
    bool same(int x, int y) const { return root(x) == root(y); }
    S prod(int x) const { return values[root(x)]; }

    bool unite(int x, int y) {
        x = root(x);
        y = root(y);
        if (x == y) {
            history.push_back({-1, -1, 0, e()});
            return false;
        }
        if (data[x] > data[y]) swap(x, y);
        history.push_back({x, y, data[x], values[x]});
        data[x] += data[y];
        data[y] = x;
        values[x] = op(values[x], values[y]);
        --components;
        return true;
    }

    void update(int x, const S& v) {
        x = root(x);
        history.push_back({x, -1, data[x], values[x]});
        values[x] = op(values[x], v);
    }

    size_t snapshot() const { return history.size(); }

    bool undo() {
        if (history.empty()) return false;
        auto [x, y, old_size, value] = move(history.back());
        history.pop_back();
        if (x < 0) return true;
        if (y >= 0) {
            data[y] = data[x] - old_size;
            data[x] = old_size;
            ++components;
        }
        values[x] = move(value);
        return true;
    }

    void rollback(size_t pos) {
        assert(pos <= snapshot());
        while (snapshot() > pos) undo();
    }
};
