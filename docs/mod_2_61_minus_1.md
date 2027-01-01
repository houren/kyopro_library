# 法 2^61−1 の演算

[一覧](../library/README.md) · [実装](../library/math/mod_2_61_minus_1.cpp) · [テスト](../test/mod_2_61_minus_1.cpp)

32 ビットの法を前提とする modint で扱えない $M=2^{61}-1$ に対し、上位ビットを折り返して剰余を取る。

```cpp
using m = mod_2_61_minus_1;
static_assert(m::mul(m::MOD - 1, m::MOD - 1) == 1);
static_assert(m::reduce(UINT64_MAX) == 7);
```

## 剰余と積

```cpp
static constexpr uint64_t MOD = (uint64_t(1) << 61) - 1;
static constexpr uint64_t reduce(uint64_t x);
static constexpr uint64_t mul(uint64_t a, uint64_t b);
```

`mod_2_61_minus_1` の静的メンバ。`reduce` は任意の `uint64_t` の剰余、`mul` は $0 \le a,b < M$ に対して積の剰余を返す。戻り値は $[0,M)$ 。
積の計算には `unsigned __int128` を使う。各時間・領域は $O(1)$ 。
