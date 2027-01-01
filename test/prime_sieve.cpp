#include <bits/stdc++.h>
using namespace std;
#include "library/math/prime_sieve.cpp"

bool naive(long long n) {
    if (n < 2) return false;
    for (long long d = 2; d * d <= n; ++d) if (n % d == 0) return false;
    return true;
}

int main() {
    prime_sieve s(10);
    assert(s.primes() == vector<int>({2, 3, 5, 7}));
    assert(s.is_prime(97) && !s.is_prime(100));
    for (int n : {0, 1, 2, 3, 4, 7, 8, 9, 31, 64, 97, 100, 1, 0}) {
        s.init(n);
        vector<int> expected;
        for (int x = -1; x <= n*n; ++x) {
            assert(s.is_prime(x) == naive(x));
            if (x <= n && naive(x)) expected.push_back(x);
        }
        assert(s.primes() == expected);
    }
    s.init(100000);
    assert(!s.is_prime(99991LL * 99991));
    mt19937_64 rng(41);
    for (int i = 0; i < 2000; ++i) {
        long long x = rng() % 10000000001LL;
        assert(s.is_prime(x) == naive(x));
    }
}
