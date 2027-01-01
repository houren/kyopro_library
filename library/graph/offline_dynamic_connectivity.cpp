#pragma once

#include "../data_structure/undoable_union_find.cpp"

template<class S, auto op, auto e>
struct offline_dynamic_connectivity {
private:
    struct interval { int u, v, l, r; };
    struct query { int u, v; };
    struct update_record { int v, l; S value; };
    vector<S> initial;
    map<pair<int, int>, pair<int, int>> active;
    vector<interval> closed;
    vector<update_record> updates;
    vector<query> queries;

    void check(int x) const { assert(0 <= x && x < (int)initial.size()); }
    int time() const { return queries.size(); }
    int ask(int u, int v) {
        assert(time() < INT_MAX);
        queries.push_back({u, v});
        return time() - 1;
    }

public:
    explicit offline_dynamic_connectivity(int n = 0) {
        assert(n >= 0);
        initial.assign(n, e());
    }

    explicit offline_dynamic_connectivity(vector<S> a) : initial(move(a)) {
        assert(initial.size() <= INT_MAX);
    }

    void add_edge(int u, int v) {
        check(u);
        check(v);
        auto& [start, count] = active[minmax(u, v)];
        assert(count < INT_MAX);
        if (count++ == 0) start = time();
    }

    void erase_edge(int u, int v) {
        check(u);
        check(v);
        auto it = active.find(minmax(u, v));
        assert(it != active.end());
        auto& [start, count] = it->second;
        if (--count == 0) {
            if (start != time()) closed.push_back({u, v, start, time()});
            active.erase(it);
        }
    }

    void update(int v, const S& value) {
        check(v);
        updates.push_back({v, time(), value});
    }

    int same(int u, int v) { check(u); check(v); return ask(u, v); }
    int size(int v) { check(v); return ask(-1, v); }
    int num() { return ask(-1, -1); }
    int prod(int v) { check(v); return ask(-2, v); }

    vector<pair<int, S>> run() const {
        if (queries.empty()) return {};
        // 時刻は問い合わせ番号。更新だけが続く区間に葉を割り当てない。
        size_t base = bit_ceil(queries.size());
        vector<vector<pair<int, int>>> events(2 * base);
        auto put = [&](int l, int r, int u, int v) {
            for (size_t a = base + l, b = base + r; a < b; a /= 2, b /= 2) {
                if (a & 1) events[a++].emplace_back(u, v);
                if (b & 1) events[--b].emplace_back(u, v);
            }
        };
        for (auto [u, v, l, r] : closed) put(l, r, u, v);
        for (const auto& [edge, state] : active)
            put(state.first, time(), edge.first, edge.second);
        assert(updates.size() <= INT_MAX);
        for (int i = 0; i < (int)updates.size(); ++i)
            put(updates[i].l, time(), -1, i);

        undoable_union_find<S, op, e> uf(initial);
        vector<pair<int, S>> answers;
        answers.reserve(queries.size());
        auto visit = [&](auto&& self, size_t node) -> void {
            auto pos = uf.snapshot();
            for (auto [u, v] : events[node]) {
                if (u == -1) uf.update(updates[v].v, updates[v].value);
                else uf.unite(u, v);
            }
            if (node < base) {
                self(self, node * 2);
                self(self, node * 2 + 1);
            } else if (node - base < queries.size()) {
                auto [u, v] = queries[node - base];
                if (u == -2) answers.emplace_back(-1, uf.prod(v));
                else if (u == -1) answers.emplace_back(v == -1 ? uf.count() : uf.size(v), e());
                else answers.emplace_back(uf.same(u, v), e());
            }
            uf.rollback(pos);
        };
        visit(visit, 1);
        return answers;
    }
};
