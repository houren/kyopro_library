#pragma once

struct mod_2_61_minus_1 {
    static constexpr uint64_t MOD = (uint64_t(1) << 61) - 1;

    static constexpr uint64_t reduce(uint64_t x) {
        uint64_t r = (x & MOD) + (x >> 61);
        return r >= MOD ? r - MOD : r;
    }

    static constexpr uint64_t mul(uint64_t a, uint64_t b) {
        assert(a < MOD && b < MOD);
        unsigned __int128 p = (unsigned __int128)a * b;
        return reduce((uint64_t(p) & MOD) + uint64_t(p >> 61));
    }
};
