# Montgomery Modint

`#include "library/math/montgomery_modint.cpp"`

```cpp
using mint = montgomery_modint<>;
mint x = -3;
cout << x.pow(2) / 3 << '\n';  // 3
```

## 型と変換

```cpp
template<int MOD = 998244353> class montgomery_modint;
mint()
template<integral T> mint(T x)
static int mod()
int val() const
```

以下、`mint` は `montgomery_modint<MOD>`。既定値は 0。整数を法 MOD で正規化する。`mod()` は法、`val()` は [0, MOD) の代表元を返す。入出力は `cin >> x`、`cout << x` に対応する。

- 制約は 1 < MOD < 2^30 の奇数。入力は long long の範囲、コンストラクタは符号なし 64 bit も可。
- 計算量は O(1)。

## 演算

```cpp
mint operator+(mint a, mint b)  // -, *, / も同様
mint& operator+=(mint b)       // -=, *=, /= も同様
mint operator-() const
bool operator==(mint a, mint b) // != も可
mint pow(long long k) const
mint inv() const
```

法 MOD の四則演算、比較、非負整数乗、乗法逆元。0 の 0 乗は 1。逆元は拡張 Euclid で求める。

- k は非負。除数と逆元を取る値は MOD と互いに素。
- 累乗は O(log(k+1))、逆元・除算は O(log MOD)、他は O(1)。

内部では R = 2^32 として xR mod MOD を [0, 2 MOD) に保持する。積に MOD の倍数を足して下位 32 bit を消し、右シフトで余分な R を取り除く。
