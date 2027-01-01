#include <bits/stdc++.h>
using namespace std;
#include "library/math/combination.cpp"

#include "library/math/montgomery_modint.cpp"

template<int Mod>
void check(int limit) {
    using mint = montgomery_modint<Mod>;
    combination<mint> c(limit);
    vector<mint> row(limit + 1);
    row[0] = 1;
    for (int n = 0; n <= limit; ++n) {
        for (int i = n; i > 0; --i) row[i] += row[i - 1];
        mint p = 1;
        for (int k = 0; k <= n; ++k) {
            assert(c.comb(n, k) == row[k]);
            assert(c.perm(n, k) == p);
            p *= n - k;
        }
        assert(c.factorial(n) * c.inv_factorial(n) == 1);
        assert(c.comb(n, -1) == 0 && c.perm(n, n + 1) == 0);
    }
    assert(c.comb(INT_MIN, INT_MIN) == 0 && c.perm(-1, 0) == 0);
}

int main() {
    combination<montgomery_modint<>> c(200000);
    assert(c.comb(5, 2) == 10 && c.perm(5, 2) == 20);
    assert(c.comb(200000, 1) == 200000);
    check<3>(0);
    check<17>(16);
    check<1000000007>(300);
}
