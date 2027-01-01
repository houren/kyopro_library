#include <bits/stdc++.h>
using namespace std;
#include "library/tree/cartesian_tree.cpp"

void check(const vector<int>& a, auto comp) {
    cartesian_tree tree(a, comp);
    auto visit = [&](auto&& self, int l, int r, int parent) -> int {
        if (l == r) return -1;
        int m = min_element(a.begin() + l, a.begin() + r, comp) - a.begin();
        assert(tree.par[m] == parent);
        int left = self(self, l, m, m);
        int right = self(self, m + 1, r, m);
        assert(tree.l[m] == left && tree.r[m] == right);
        return m;
    };
    int root = visit(visit, 0, a.size(), -1);
    assert(tree.root == root);
}

int main() {
    vector<int> a{3, 1, 1, 2};
    cartesian_tree tree(a);
    assert(tree.root == 1 && tree.l[1] == 0 && tree.r[1] == 2);
    assert(tree.par[0] == 1);
    for (auto v : vector<vector<int>>{{}, {1}, {2, 1}, {1, 3, 4, 2}, {INT_MAX, INT_MIN}})
        check(v, less<>());
    mt19937 rng(42);
    for (int t = 0; t < 2000; ++t) {
        vector<int> v(rng() % 80);
        for (int& x : v) x = rng() % 9;
        check(v, less<>());
        check(v, greater<>());
    }
    vector<int> v(200000, 0);
    v.back() = -1;
    cartesian_tree chain(v);
    assert(chain.root == 199999 && chain.par[0] == 199999);
    for (int i = 1; i < 199999; ++i) assert(chain.par[i] == i - 1);
}
