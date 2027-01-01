#pragma once

struct rolling_hash_f2 {
private:
    vector<uint64_t> suffix, power;

    static uint64_t mul(uint64_t a, uint64_t b) {
        constexpr uint64_t POLY = 0x247f43cb7ULL;
        uint64_t result = 0;
        while (b) {
            if (b & 1) result ^= a;
            b >>= 1;
            a = (a << 1) ^ ((a >> 63) * POLY);
        }
        return result;
    }

public:
    explicit rolling_hash_f2(const vector<uint64_t>& a, uint64_t base = 123456789) {
        assert(a.size() <= INT_MAX && base > 1);
        int n = a.size();
        suffix.resize(a.size() + 1);
        power.resize(a.size() + 1);
        power[0] = 1;
        // 右から計算すると先頭の係数を常に 1 にでき、逆元表が不要になる。
        for (int i = n; i > 0; --i) {
            suffix[i - 1] = a[i - 1] ^ mul(suffix[i], base);
            power[n - i + 1] = mul(power[n - i], base);
        }
    }

    uint64_t prod(int l, int r) const {
        assert(0 <= l && l <= r && (size_t)r < suffix.size());
        return suffix[l] ^ mul(suffix[r], power[r - l]);
    }
};
