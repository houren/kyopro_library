#include <bits/stdc++.h>
using namespace std;
#include "library/math/montgomery_modint.cpp"

template<int MOD>
void check(){
    using mint = montgomery_modint<MOD>;
    assert(mint(LLONG_MIN).val() == (LLONG_MIN % MOD + MOD) % MOD);
    assert(mint(ULLONG_MAX).val() == int(ULLONG_MAX % MOD));
    assert(mint(-1) == MOD - 1 && -mint(0) == 0);
    assert(mint(0).pow(0) == 1);
    mt19937 rng(317);
    mint x = 0;
    long long a = 0;
    for(int i = 0; i < 20000; ++i){
        long long b = i < 50 ? MOD - 1 : rng() % MOD;
        mint y = b;
        assert((x + y).val() == (a + b) % MOD);
        assert((x - y).val() == (a + MOD - b) % MOD);
        if(gcd(b, MOD) == 1) assert((x / y) * y == x);
        x = (x + y) * y;
        a = (a + b) * b % MOD;
        assert(x.val() == a && x == a);
    }
}

int main(){
    check<3>();
    check<15>();
    check<998244353>();
    check<1000000007>();
    check<(1 << 30) - 1>();
    using mint = montgomery_modint<>;
    mint x;
    stringstream io("-3");
    io >> x;
    assert(x.pow(2) / 3 == 3);
    ostringstream out;
    out << x;
    assert(out.str() == "998244350");
}
