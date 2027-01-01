#pragma once

template<class Mint>
struct combination {
private:
    vector<Mint> fac, ifac;

public:
    explicit combination(int n) {
        assert(0 <= n && n < Mint::mod());
        fac.resize(n + 1);
        ifac.resize(n + 1);
        fac[0] = 1;
        for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i;
        ifac[n] = fac[n].inv();
        for (int i = n; i > 0; --i) ifac[i - 1] = ifac[i] * i;
    }

    Mint factorial(int n) const {
        assert(0 <= n && n < (int)fac.size());
        return fac[n];
    }

    Mint inv_factorial(int n) const {
        assert(0 <= n && n < (int)ifac.size());
        return ifac[n];
    }

    Mint comb(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return factorial(n) * ifac[k] * ifac[n - k];
    }

    Mint perm(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return factorial(n) * ifac[n - k];
    }
};
