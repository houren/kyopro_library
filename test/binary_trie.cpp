#include <bits/stdc++.h>
using namespace std;
#include "library/data_structure/binary_trie.cpp"

int main() {
    binary_trie t(4);
    t.add(2, 2);
    t.add(7);
    assert(t.xor_min(6) == 1 && t.kth(1, 6) == 4);
    auto removed = t.erase(2, 3);
    assert(removed == 2 && t.size() == 1);
    binary_trie large(64);
    large.add(UINT64_MAX, LLONG_MAX);
    assert(large.kth(LLONG_MAX - 1) == UINT64_MAX);
    large.add(UINT64_MAX, -LLONG_MAX);
    large.add(0);
    assert(large.xor_min(UINT64_MAX) == UINT64_MAX);
    mt19937_64 rng(100);
    for (int b : {1, 2, 5, 31, 32, 63, 64}) {
        uint64_t mask = UINT64_MAX >> (64 - b);
        binary_trie tr(b);
        vector<uint64_t> a;
        for (int step = 0; step < 1000; ++step) {
            uint64_t x = rng() & mask;
            if (!a.empty() && rng() % 2) x = a[rng() % a.size()];
            int c = rng() % 4;
            if (rng() % 2) {
                a.insert(a.end(), c, x);
                tr.add(x, c);
            } else {
                int want = min<long long>(c, count(a.begin(), a.end(), x));
                auto got = tr.erase(x, c);
                assert(got == want);
                for (int i = 0; i < want; ++i) a.erase(find(a.begin(), a.end(), x));
            }
            assert(tr.count(x) == count(a.begin(), a.end(), x));
            assert(tr.size() == (long long)a.size());
            if (a.empty()) continue;
            uint64_t y = rng() & mask;
            auto v = a;
            for (auto& value : v) value ^= y;
            sort(v.begin(), v.end());
            size_t k = rng() % v.size();
            assert(tr.kth(k, y) == v[k] && tr.xor_min(y) == v.front());
        }
    }
}
