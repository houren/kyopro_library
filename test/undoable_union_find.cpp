#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/undoable_union_find.cpp"

int zero() { return 0; }
using uf_type = undoable_union_find<int, plus<int>{}, zero>;

int main() {
    uf_type uf(vector<int>{1, 2, 4});
    uf.unite(0, 1);
    auto pos = uf.snapshot();
    uf.update(1, 5);
    uf.unite(1, 2);
    assert(uf.prod(2) == 12);
    uf.rollback(pos);
    assert(uf.prod(1) == 3 && uf.count() == 2);
    bool merged = uf.unite(1, 0);
    assert(!merged);
    bool ok = uf.undo();
    assert(ok && uf.same(0, 1) && uf.snapshot() == pos);
    uf_type empty(0);
    ok = empty.undo();
    assert(!ok && empty.count() == 0);

    mt19937 rng(2026);
    for (int n : {1, 2, 7, 20}) {
        uf_type d(n);
        vector<int> ids(n);
        iota(ids.begin(), ids.end(), 0);
        vector states{pair{ids, vector<int>(n)}};
        for (int t = 0; t < 5000; ++t) {
            int x = rng() % n, y = rng() % n, action = rng() % 10;
            if (action < 6) {
                auto [label, weight] = states.back();
                if (action < 4) {
                    bool changed = d.unite(x, y);
                    assert(changed == (label[x] != label[y]));
                    int from = label[y], to = label[x];
                    for (int& v : label) if (v == from) v = to;
                } else {
                    int delta = int(rng() % 21) - 10;
                    d.update(x, delta);
                    weight[x] += delta;
                }
                states.emplace_back(label, weight);
            } else if (action < 9) {
                bool undone = d.undo();
                assert(undone == (states.size() > 1));
                if (undone) states.pop_back();
            } else {
                size_t mark = rng() % states.size();
                d.rollback(mark);
                states.resize(mark + 1);
            }
            const auto& [label, weight] = states.back();
            assert(d.snapshot() + 1 == states.size());
            assert(d.count() == (int)set<int>(label.begin(), label.end()).size());
            for (int i = 0; i < n; ++i) {
                int sum = 0, size = 0;
                for (int j = 0; j < n; ++j) {
                    bool same = label[i] == label[j];
                    assert(d.same(i, j) == same);
                    if (same) sum += weight[j], ++size;
                }
                assert(d.size(i) == size && d.prod(i) == sum);
            }
        }
    }
}
