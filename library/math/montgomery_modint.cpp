#pragma once

template<int MOD = 998244353>
class montgomery_modint {
    static_assert(MOD > 1 && MOD < (1 << 30) && MOD % 2);
    using u32 = uint32_t;
    using u64 = uint64_t;
    using mint = montgomery_modint;
    static constexpr u32 NEG_INV = []{
        u32 x = 1;
        for(int i = 0; i < 5; ++i) x *= 2 - MOD * x;
        return -x;
    }();
    static constexpr u32 R2 = (u64(0) - MOD) % MOD;
    // [0, 2*MOD) の積は MOD * 2^32 未満。補正後も同じ範囲に収まる。
    u32 v = 0;
    static constexpr u32 reduce(u64 t){
        u32 q = u32(t) * NEG_INV;
        return (t + u64(q) * MOD) >> 32;
    }
    static constexpr u32 normalize(u32 x){
        return x >= 2 * MOD ? x - 2 * MOD : x;
    }
public:
    static constexpr int mod(){ return MOD; }
    constexpr montgomery_modint() = default;
    template<integral T>
    constexpr montgomery_modint(T x){
        long long a;
        if constexpr(is_signed_v<T>) a = (long long)x % MOD;
        else a = (u64)x % MOD;
        v = reduce(u64(a < 0 ? a + MOD : a) * R2);
    }
    constexpr int val() const {
        u32 x = reduce(v);
        return x >= MOD ? x - MOD : x;
    }
    constexpr mint& operator+=(mint b){ v = normalize(v + b.v); return *this; }
    constexpr mint& operator-=(mint b){ v = normalize(v + 2 * MOD - b.v); return *this; }
    constexpr mint& operator*=(mint b){ v = reduce(u64(v) * b.v); return *this; }
    constexpr mint& operator/=(mint b){ return *this *= b.inv(); }
    constexpr mint operator-() const { return mint() -= *this; }
    friend constexpr mint operator+(mint a, mint b){ return a += b; }
    friend constexpr mint operator-(mint a, mint b){ return a -= b; }
    friend constexpr mint operator*(mint a, mint b){ return a *= b; }
    friend constexpr mint operator/(mint a, mint b){ return a /= b; }
    friend constexpr bool operator==(mint a, mint b){
        return (a.v >= MOD ? a.v - MOD : a.v) == (b.v >= MOD ? b.v - MOD : b.v);
    }
    constexpr mint pow(long long k) const {
        assert(k >= 0);
        mint x = *this, r = 1;
        for(; k; k >>= 1, x *= x) if(k & 1) r *= x;
        return r;
    }
    constexpr mint inv() const {
        long long a = MOD, b = val(), x = 0, y = 1;
        while(b){
            long long q = a / b;
            a -= q * b;
            x -= q * y;
            swap(a, b);
            swap(x, y);
        }
        assert(a == 1);
        return x;
    }
    friend istream& operator>>(istream& in, mint& a){
        long long x;
        if(in >> x) a = x;
        return in;
    }
    friend ostream& operator<<(ostream& out, mint a){ return out << a.val(); }
};
