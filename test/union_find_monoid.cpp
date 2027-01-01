#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/union_find_monoid.cpp"

int zero() { return 0; }
using groups_type = union_find_monoid<int, plus<int>{}, zero>;

int main() {
    groups_type uf(vector<int>{2, 3, 7});
    uf.unite(0, 1);
    uf.add(1, 5);
    assert(uf.val(0) == 10 && uf.count() == 2);
    uf.unite(2, 1);
    assert(uf.val(2) == 17);
    assert(groups_type(0).count() == 0);
    groups_type single(1);
    single.add(0, 5);
    single.unite(0, 0);
    assert(single.val(0) == 5);
    mt19937 rng(61);
    for (int n = 1; n <= 50; ++n) {
        vector<int> label(n), w(n);
        iota(label.begin(), label.end(), 0);
        for (int& x : w) x = rng() % 15;
        groups_type d(w);
        for (int step = 0; step < n * 5; ++step) {
            int a = rng() % n, b = rng() % n;
            if (rng() % 2) {
                int x = label[a], y = label[b];
                bool ok = d.unite(a, b);
                assert(ok == (x != y));
                for (int& z : label) if (z == x) z = y;
            } else {
                int delta = int(rng() % 100) - 50;
                d.add(a, delta);
                w[a] += delta;
            }
            int sum = 0, size = 0;
            for (int i = 0; i < n; ++i) {
                assert(d.same(i, b) == (label[i] == label[b]));
                if (label[i] == label[b]) sum += w[i], ++size;
            }
            assert(d.val(b) == sum && d.size(b) == size);
        }
    }
}
