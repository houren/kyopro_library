#include <bits/stdc++.h>
using namespace std;
#include "library/algorithm/mo.cpp"

int main() {
    vector<int> a{2, 1, 2}, freq(3), ans(2);
    mo m(a.size());
    m.add(0, 3);
    m.add(1, 1);
    int distinct = 0;
    m.build([&](int i) { distinct += ++freq[a[i]] == 1; },
            [&](int i) { distinct -= --freq[a[i]] == 0; },
            [&](int id) { ans[id] = distinct; });
    assert(ans[0] == 2 && ans[1] == 0);

    mt19937 rng(2027);
    for (int n : {0, 1, 2, 15, 16, 17, 100}) {
        for (int q : {0, 1, 2, 99, 100, 101, 1024}) {
            mo queries(n);
            vector<pair<int, int>> ranges;
            for (int i = 0; i < q; ++i) {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) swap(l, r);
                if (!i) l = 0, r = n;
                int id = queries.add(l, r);
                assert(id == i);
                ranges.emplace_back(l, r);
            }
            for (int repeat = 0; repeat < 2; ++repeat) {
                deque<int> d;
                vector<int> count(q);
                queries.build(
                    [&](int i) { d.push_front(i); },
                    [&](int i) { d.push_back(i); },
                    [&](int i) { assert(!d.empty() && d.front() == i); d.pop_front(); },
                    [&](int i) { assert(!d.empty() && d.back() == i); d.pop_back(); },
                    [&](int id) {
                        ++count.at(id);
                        auto [l, r] = ranges[id];
                        assert((int)d.size() == r - l);
                        for (int i = l; i < r; ++i) assert(d[i - l] == i);
                    });
                for (int c : count) assert(c == 1);
            }
        }
    }
}
