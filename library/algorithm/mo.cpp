#pragma once

struct mo {
private:
    int n;
    vector<pair<int, int>> ranges;

public:
    explicit mo(int n) : n(n) { assert(n >= 0); }

    int add(int l, int r) {
        assert(0 <= l && l <= r && r <= n && ranges.size() < INT_MAX);
        ranges.emplace_back(l, r);
        return (int)ranges.size() - 1;
    }

    template<class AL, class AR, class EL, class ER, class Out>
    void build(AL&& al, AR&& ar, EL&& el, ER&& er, Out&& out) const {
        int q = ranges.size();
        if (!q) return;
        int width = max(1, n / (int)sqrt(q));
        // 隣り合うブロックで右端の走査方向を反転する。
        vector<array<int, 3>> order;
        order.reserve(q);
        for (int i = 0; i < q; ++i) {
            auto [l, r] = ranges[i];
            int block = l / width;
            order.push_back({block, block & 1 ? -r : r, i});
        }
        sort(order.begin(), order.end());
        int l = 0, r = 0;
        for (auto [block, key, i] : order) {
            auto [a, b] = ranges[i];
            while (a < l) al(--l);
            while (r < b) ar(r++);
            while (l < a) el(l++);
            while (b < r) er(--r);
            out(i);
        }
    }

    template<class Add, class Erase, class Out>
    void build(Add&& insert, Erase&& erase, Out&& out) const {
        build(insert, insert, erase, erase, out);
    }
};
