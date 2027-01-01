#include <bits/stdc++.h>
using namespace std;
#include "library/string/rolling_hash_f2.cpp"

uint64_t naive_mul(uint64_t x, uint64_t y) {
    using wide = unsigned __int128;
    wide p = 0;
    for (int i = 0; i < 64; ++i) if (y >> i & 1) p ^= wide(x) << i;
    constexpr wide mod = (wide(1) << 64) | 0x247f43cb7ULL;
    for (int i = 126; i >= 64; --i) if (p >> i & 1) p ^= mod << (i - 64);
    return uint64_t(p);
}

int main() {
    rolling_hash_f2 a({1, 2, 3}), b({4, 5}), c({6, 6});
    assert((a.prod(1, 3) ^ b.prod(0, 2)) == c.prod(0, 2));
    mt19937_64 rng(22);
    for (int n : {0, 1, 2, 7, 63, 64, 65}) {
        vector<uint64_t> v(n);
        for (auto& x : v) x = rng();
        if (n) v[0] = UINT64_MAX;
        for (uint64_t base : vector<uint64_t>{2, 123456789, UINT64_MAX, rng() | 2}) {
            rolling_hash_f2 h(v, base);
            for (int l = 0; l <= n; ++l) {
                uint64_t power = 1, expected = 0;
                assert(h.prod(l, l) == 0);
                for (int r = l; r < n; ++r) {
                    expected ^= naive_mul(v[r], power);
                    power = naive_mul(power, base);
                    assert(h.prod(l, r + 1) == expected);
                }
            }
        }
    }
}
