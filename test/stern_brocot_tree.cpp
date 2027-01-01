#include <bits/stdc++.h>
using namespace std;
#include "library/math/stern_brocot_tree.cpp"

using sb = stern_brocot_tree;

int main() {
    auto path = sb::encode(5, 2);
    assert(path == sb::path({2, 1}));
    assert(sb::decode(path) == sb::fraction(5, 2));
    assert(sb::ancestor(2, 5, 2) == sb::fraction(3, 1));
    assert(sb::lca(5, 2, 4, 1) == sb::fraction(3, 1));
    assert(sb::encode(3, 3).empty());
    assert(sb::decode(sb::encode(1, LLONG_MAX)) == sb::fraction(1, LLONG_MAX));
    assert(sb::ancestor(LLONG_MAX - 1, LLONG_MAX, 1) == sb::fraction(LLONG_MAX, 1));
    assert(!sb::ancestor(LLONG_MAX, LLONG_MAX, 1));
    auto walk = [](int a, int b) {
        vector<sb::fraction> nodes;
        int x = 0, y = 1, u = 1, v = 0;
        while (true) {
            int p = x + u, q = y + v;
            nodes.emplace_back(p, q);
            if (a*q == b*p) return nodes;
            if (a*q < b*p) u = p, v = q;
            else x = p, y = q;
        }
    };
    mt19937 rng(2);
    for (int t = 0; t < 5000; ++t) {
        int a = 1 + rng()%80, b = 1 + rng()%80, c = 1 + rng()%80, d = 1 + rng()%80;
        auto p = walk(a,b), q = walk(c,d);
        assert(sb::decode(sb::encode(a,b)) == p.back());
        for (size_t i = 0; i < p.size(); ++i) assert(sb::ancestor(i,a,b) == p[i]);
        assert(!sb::ancestor(p.size(),a,b));
        size_t i = 1;
        while (i < min(p.size(), q.size()) && p[i] == q[i]) ++i;
        assert(sb::lca(a,b,c,d) == p[i-1]);
    }
}
