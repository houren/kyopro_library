#include <bits/stdc++.h>
using namespace std;
#include "library/math/mod_2_61_minus_1.cpp"

int main() {
    using m = mod_2_61_minus_1;
    static_assert(m::mul(m::MOD - 1, m::MOD - 1) == 1);
    static_assert(m::reduce(UINT64_MAX) == 7);
    vector<uint64_t> v{0, 1, (1ULL << 31) - 1, 1ULL << 31, m::MOD - 1,
                       m::MOD, m::MOD + 1, UINT64_MAX};
    auto check = [](uint64_t x, uint64_t y) {
        assert(m::reduce(x) == x % m::MOD);
        assert(m::mul(m::reduce(x), m::reduce(y)) == (unsigned __int128)x * y % m::MOD);
    };
    for (auto x : v) for (auto y : v) check(x, y);
    mt19937_64 rng(17);
    for (int i = 0; i < 100000; ++i) check(rng(), rng());
}
