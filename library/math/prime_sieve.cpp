#pragma once

struct prime_sieve {
private:
    int limit;
    vector<bool> prime;
    vector<int> list;

public:
    explicit prime_sieve(int n = 0) { init(n); }

    void init(int n) {
        assert(n >= 0);
        limit = n;
        list.clear();
        prime.assign(size_t(n) + 1, true);
        prime[0] = false;
        if (n >= 1) prime[1] = false;
        for (long long i = 2; i <= n; ++i) {
            if (!prime[i]) continue;
            list.push_back(int(i));
            for (long long j = i * i; j <= n; j += i) prime[j] = false;
        }
    }

    const vector<int>& primes() const { return list; }

    bool is_prime(long long x) const {
        if (x < 2) return false;
        assert(x <= 1LL * limit * limit);
        if (x <= limit) return prime[x];
        for (int p : list) {
            if (1LL * p * p > x) break;
            if (x % p == 0) return false;
        }
        return true;
    }
};
