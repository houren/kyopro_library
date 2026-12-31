# 数論変換（NTT）

`#include "library/math/number_theoretic_transform.cpp"`

```cpp
using ntt = number_theoretic_transform;
using mint = ntt::mint;
vector<mint> a{1, 2}, b{3, 4};
auto c = ntt::convolution(a, b);  // 3, 10, 8
```

`mint` は [montgomery_modint<998244353>](montgomery_modint.md)。

## 畳み込み

```cpp
static vector<mint> convolution(vector<mint> a, vector<mint> b)
```

次数の昇順に並べた係数列の積を返す。片方が空なら空、その他は末尾の 0 を含め長さ n = a.size() + b.size() - 1。入力を使い終えたら move で渡せる。

- 空でないとき n ≤ 2^23。
- 時間 O(n log n)、領域 O(n)。短い側が 40 項以下なら直接計算する。

## 変換

```cpp
static void forward(vector<mint>& a)
static void inverse(vector<mint>& a)
```

原始根 3 の (998244352 / n) 乗を使い、変換結果を添字のビット反転順で上書きする。逆変換は同じ順で受け取り、n で割って元の順に戻す。

- 長さ n は 1 以上 2^23 以下の 2 の冪。
- 時間 O(n log n)、追加領域 O(1)。

radix-4 を基本に、段数が奇数なら最も広い段を radix-2 にする。ブロック内で回転因子を共有し、連続した独立な演算をまとめる。
