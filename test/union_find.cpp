#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/union_find.cpp"

int main() {
    union_find uf(4);
    bool merged = uf.unite(0, 1);
    assert(merged && uf.count() == 3);
    uf.unite(2, 3);
    assert(!uf.same(0, 3));
    uf.unite(1, 3);
    merged = uf.unite(0, 2);
    assert(!merged && uf.size(3) == 4 && uf.count() == 1);
    assert(union_find(0).count() == 0);
    mt19937 rng(23);
    for (int n : {1, 2, 7, 31, 128}) {
        for (int rep = 0; rep < 20; ++rep) {
            union_find d(n);
            vector<int> label(n);
            iota(label.begin(), label.end(), 0);
            int groups = n;
            for (int i = 0; i < n * 3; ++i) {
                int a = rng() % n, b = rng() % n;
                int x = label[a], y = label[b];
                bool changed = d.unite(a, b);
                assert(changed == (x != y));
                groups -= x != y;
                for (int& id : label) if (id == x) id = y;
                assert(groups == d.count());
                assert(d.size(a) == count(label.begin(), label.end(), y));
                for (int j = 0; j < n; ++j) assert(d.same(j, a) == (label[j] == y));
            }
        }
    }
}
